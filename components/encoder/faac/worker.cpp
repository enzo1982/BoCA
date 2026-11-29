 /* BoCA - BonkEnc Component Architecture
  * Copyright (C) 2007-2026 Robert Kausch <robert.kausch@freac.org>
  *
  * This program is free software; you can redistribute it and/or
  * modify it under the terms of the GNU General Public License as
  * published by the Free Software Foundation, either version 2 of
  * the License, or (at your option) any later version.
  *
  * THIS PACKAGE IS PROVIDED "AS IS" AND WITHOUT ANY EXPRESS OR
  * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
  * WARRANTIES OF MERCHANTIBILITY AND FITNESS FOR A PARTICULAR PURPOSE. */

#include <smooth.h>

#include "worker.h"
#include "config.h"

BoCA::SuperWorker::SuperWorker(const Config *config, const Format &iFormat) : processSignal(1), readySignal(1)
{
	processSignal.Wait();

	flush	= False;
	quit	= False;

	format	= iFormat;

	handle	      = NIL;

	frameSize     = 0;
	maxPacketSize = 0;

	threadMain.Connect(&SuperWorker::Run, this);

	/* Create FAAC encoder.
	 */
	faac_params	 params;

	if (!SetupEncoderParameters(config, format, &params) ||
	    ex_faac_encoder_open(&params, &handle) != FAAC_OK) return;

	/* Get encoder information.
	 */
	faac_encoder_info	 info = { sizeof(faac_encoder_info) };

	if (ex_faac_encoder_get_info(handle, &info) != FAAC_OK) { ex_faac_encoder_close(&handle); return; }

	frameSize     = info.frame_samples;
	maxPacketSize = info.max_output_bytes;
}

Bool BoCA::SuperWorker::SetupEncoderParameters(const Config *config, const Format &format, faac_params *params)
{
	if (params == NIL) return False;

	/* Get configuration.
	 */
	Bool	 mp4Container = config->GetIntValue(ConfigureFAAC::ConfigID, "MP4Container", True);
	Int	 mpegVersion  = config->GetIntValue(ConfigureFAAC::ConfigID, "MPEGVersion", 0);
	Int	 aacType      = config->GetIntValue(ConfigureFAAC::ConfigID, "AACType", FAAC_OBJ_AUTO);
	Bool	 setQuality   = config->GetIntValue(ConfigureFAAC::ConfigID, "SetQuality", True);
	Int	 aacQuality   = config->GetIntValue(ConfigureFAAC::ConfigID, "AACQuality", 150);
	Int	 bitrate      = config->GetIntValue(ConfigureFAAC::ConfigID, "Bitrate", 64);
	Bool	 allowJS      = config->GetIntValue(ConfigureFAAC::ConfigID, "AllowJS", True);
	Bool	 useTNS	      = config->GetIntValue(ConfigureFAAC::ConfigID, "UseTNS", False);
	Int	 bandwidth    = config->GetIntValue(ConfigureFAAC::ConfigID, "BandWidth", 18500);

	/* Query library capabilities.
	 */
	faac_library_info	 info = { sizeof(faac_library_info) };

	ex_faac_get_library_info(&info);

	/* Fall back to supported object types. HE-AAC v2 (Parametric Stereo)
	 * requires stereo input and HE-AAC requires at least 32 kHz.
	 */
	if (aacType == FAAC_OBJ_HE_AAC_V2 && (!(info.flags & FAAC_LIB_PS ) || format.channels != 2)) aacType = FAAC_OBJ_HE_AAC_V1;
	if (aacType == FAAC_OBJ_HE_AAC_V1 && (!(info.flags & FAAC_LIB_SBR) || format.rate  < 32000)) aacType = FAAC_OBJ_LC;

	/* Initialize parameters with library defaults.
	 */
	faac_status	 status = ex_faac_params_init(params, sizeof(faac_params));

	if (status != FAAC_OK) return False;

	/* Set encoder parameters.
	 */
	params->sample_rate = format.rate;
	params->channels    = format.channels;

	params->object_type = (faac_object_type) aacType;
	params->stereo_mode = allowJS ? FAAC_STEREO_AUTO : FAAC_STEREO_LR;

	if (useTNS) params->flags |=  FAAC_FLAG_TNS;
	else	    params->flags &= ~FAAC_FLAG_TNS;

	if (setQuality)
	{
		params->rate_control = FAAC_RC_VBR;
		params->quality	     = aacQuality;
		params->bit_rate     = 0;
	}
	else
	{
		/* FAAC expects a whole-stream bitrate.
		 */
		params->rate_control = FAAC_RC_ABR;
		params->quality	     = 0;
		params->bit_rate     = bitrate * 1000 * format.channels;
	}

	/* Use configured bandwidth for AAC-LC only and let
	 * the library choose a suitable value for HE-AAC.
	 */
	if (aacType == FAAC_OBJ_LC) params->bandwidth = Math::Max(0, Math::Min(bandwidth, format.rate / 2));
	else			    params->bandwidth = 0;

	params->input_format   = FAAC_INPUT_16BIT;
	params->channel_layout = FAAC_LAYOUT_AAC;

	if	(mp4Container	 ) params->stream_format = FAAC_STREAM_RAW;
	else if (mpegVersion == 1) params->stream_format = FAAC_STREAM_ADTS_MPEG2;
	else			   params->stream_format = FAAC_STREAM_ADTS;

	return True;
}

BoCA::SuperWorker::~SuperWorker()
{
	/* Destroy FAAC encoder.
	 */
	ex_faac_encoder_close(&handle);
}

Int BoCA::SuperWorker::Run()
{
	while (!Threads::Access::Value(quit))
	{
		processSignal.Wait();

		if (Threads::Access::Value(quit)) break;

		packetBuffer.Resize(0);
		packetSizes.RemoveAll();

		if (handle == NIL) { readySignal.Release(); continue; }

		Int	 samplesLeft	 = samplesBuffer.Size();
		Int	 samplesPerFrame = frameSize * format.channels;

		Int	 framesProcessed = 0;

		while (flush || samplesLeft >= samplesPerFrame)
		{
			packetBuffer.Resize(packetBuffer.Size() + maxPacketSize);

			uint32_t	 dataLength = 0;

			if (samplesLeft > 0) ex_faac_encoder_encode(handle, samplesBuffer + framesProcessed * samplesPerFrame, Math::Min(samplesLeft, samplesPerFrame), packetBuffer + packetBuffer.Size() - maxPacketSize, maxPacketSize, &dataLength);
			else		     ex_faac_encoder_encode(handle, NIL,					       0,					packetBuffer + packetBuffer.Size() - maxPacketSize, maxPacketSize, &dataLength);

			packetBuffer.Resize(packetBuffer.Size() - maxPacketSize + dataLength);

			if (samplesLeft < 0 && dataLength == 0) break;

			packetSizes.Add(dataLength);

			framesProcessed++;
			samplesLeft -= samplesPerFrame;
		}

		readySignal.Release();
	}

	return Success();
}

Void BoCA::SuperWorker::Encode(const Buffer<int16_t> &buffer, Int offset, Int size, Bool last)
{
	samplesBuffer.Resize(size);

	memcpy(samplesBuffer, buffer + offset, size * sizeof(int16_t));

	flush = last;

	processSignal.Release();
}

Void BoCA::SuperWorker::WaitUntilReady()
{
	readySignal.Wait();
}

Int BoCA::SuperWorker::Quit()
{
	Threads::Access::Set(quit, True);

	processSignal.Release();

	return Success();
}
