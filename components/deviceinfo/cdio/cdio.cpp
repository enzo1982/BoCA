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
#include <smooth/dll.h>

#include <cdio/cdio.h>
#include <cdio/mmc.h>

#include <unistd.h>
#include <limits.h>

#ifndef __WIN32__
#	include <arpa/inet.h>
#endif

#ifndef PATH_MAX
#	define PATH_MAX 32768
#endif

#include "cdio.h"

static Int	 numDrives = 0;

const String &BoCA::DeviceInfoCDIO::GetComponentSpecs()
{
	static String	 componentSpecs;

#ifndef __APPLE__
	if (numDrives >= 1)
#endif
	{
		componentSpecs = "				\
								\
		  <?xml version=\"1.0\" encoding=\"UTF-8\"?>	\
		  <component>					\
		    <name>CDIO Device Info Component</name>	\
		    <version>1.0</version>			\
		    <id>cdio-info</id>				\
		    <type>deviceinfo</type>			\
		    <replace>cdparanoia-info</replace>		\
		  </component>					\
								\
		";
	}

	return componentSpecs;
}

const Array<String> &BoCA::DeviceInfoCDIO::FindDrives()
{
	static Array<String>	 driveNames;
	static Bool		 initialized = False;

#ifndef __APPLE__
	if (initialized) return driveNames;
#else
	/* Do not query drives again if the last request
	 * was less than a quarter of a second ago.
	 */
	static UnsignedInt64	 lastAccess = 0;

	{
		UnsignedInt64	 clockValue = S::System::System::Clock();

		if (clockValue - lastAccess < 250)
		{
			lastAccess = clockValue;

			return driveNames;
		}
	}
#endif

	driveNames.RemoveAll();

#ifndef __NetBSD__
	char	**deviceNames = cdio_get_devices(DRIVER_DEVICE);
#else
	char	*deviceNames[3] = { "/dev/cd0d", "/dev/cd1d", NIL };
#endif

	for (Int i = 0; deviceNames != NIL && deviceNames[i] != NIL; i++)
	{
		String		 deviceName = deviceNames[i];

#ifndef __WIN32__
		/* Resolve link if it is one.
		 */
		Buffer<char>	 buffer(PATH_MAX + 1);

		buffer.Zero();

		if (readlink(deviceName, buffer, buffer.Size() - 1) >= 0)
		{
			if (buffer[0] == '/') deviceName = buffer;
			else		      deviceName = File(deviceName).GetFilePath().Append("/").Append((char *) buffer);
		}
#endif

		/* Check if we aleady know this device.
		 */
		foreach (const String &driveName, driveNames)
		{
			if (driveName == deviceName)
			{
				deviceName = NIL;

				break;
			}
		}

		if (deviceName == NIL) continue;

		/* Try to open device and add it to the list.
		 */
		CdIo_t	*cd = cdio_open(deviceName, DRIVER_UNKNOWN);

		if (cd != NIL)
		{
			driveNames.Add(deviceName);

			cdio_destroy(cd);
		}
	}

#ifndef __NetBSD__
	cdio_free_device_list(deviceNames);
#endif

#ifdef __APPLE__
	lastAccess = S::System::System::Clock();
#endif

	initialized = True;

	return driveNames;
}

Void smooth::AttachDLL(Void *instance)
{
	BoCA::Config		*config	    = BoCA::Config::Get();
	const Array<String>	&driveNames = BoCA::DeviceInfoCDIO::FindDrives();

	numDrives = driveNames.Length();

	if (numDrives <= config->GetIntValue("Ripper", "ActiveDrive", 0)) config->SetIntValue("Ripper", "ActiveDrive", 0);
}

Void smooth::DetachDLL()
{
}

namespace BoCA
{
	static Bool OpenDriveTray(Int n)
	{
		const Array<String>	&driveNames = DeviceInfoCDIO::FindDrives();

		/* Eject.
		 */
		if (cdio_eject_media_drive(driveNames.GetNth(n)) == DRIVER_OP_SUCCESS) return True;
		else								       return False;
	}
};

BoCA::DeviceInfoCDIO::DeviceInfoCDIO()
{
	CollectDriveInfo();
}

BoCA::DeviceInfoCDIO::~DeviceInfoCDIO()
{
}

Bool BoCA::DeviceInfoCDIO::IsNthDeviceTrayOpen(Int n)
{
#ifndef __APPLE__
	const Array<String>	&driveNames = FindDrives();
	CdIo_t			*cd	    = cdio_open(driveNames.GetNth(n), DRIVER_UNKNOWN);

	if (cd == NIL) return False;

	/* Get tray status.
	 */
	Bool	 status = mmc_get_tray_status(cd);

	cdio_destroy(cd);

	return status;
#else
	/* On macOS, drives are available only when closed.
	 */
	return False;
#endif
}

Bool BoCA::DeviceInfoCDIO::OpenNthDeviceTray(Int n)
{
	Int	 nDrives = GetNumberOfDevices();

	if (n >= nDrives) return False;

	NonBlocking1<Int>(&OpenDriveTray).Call(n);

	return True;
}

Bool BoCA::DeviceInfoCDIO::CloseNthDeviceTray(Int n)
{
	const Array<String>	&driveNames = FindDrives();

	/* Close tray.
	 */
	if (cdio_close_tray(driveNames.GetNth(n), NIL) == DRIVER_OP_SUCCESS) return True;
	else								     return False;
}

const Array<String> &BoCA::DeviceInfoCDIO::GetNthDeviceTrackList(Int n)
{
	static Array<String>	 trackList;

	trackList.RemoveAll();

	const MCDI	&mcdi = GetNthDeviceMCDI(n);

	for (Int i = 0; i < mcdi.GetNumberOfEntries(); i++)
	{
		/* Find all valid audio tracks (tracks with a positive length).
		 */
		if (mcdi.GetNthEntryType(i) == ENTRY_AUDIO && mcdi.GetNthEntryOffset(i + 1) - mcdi.GetNthEntryOffset(i) > 0)
		{
			/* Look for hidden track before the first track (HTOA).
			 */
			if (i == 0 && mcdi.GetNthEntryOffset(i) >= 450)
			{
				trackList.Add(String("device://cdda:")
					     .Append(String::FromInt(n))
					     .Append("/")
					     .Append(String::FromInt(0)));
			}

			/* Add CD track to joblist using a device:// URI
			 */
			trackList.Add(String("device://cdda:")
				     .Append(String::FromInt(n))
				     .Append("/")
				     .Append(String::FromInt(mcdi.GetNthEntryTrackNumber(i))));
		}
	}

	return trackList;
}

const BoCA::MCDI &BoCA::DeviceInfoCDIO::GetNthDeviceMCDI(Int n)
{
	/* Return an empty MCDI for invalid drive numbers.
	 */
	if (n < 0) return CS::DeviceInfoComponent::GetNthDeviceMCDI(n);

	/* Keep one MCDI per drive, so references returned for one
	 * drive are not affected by reading the TOC of another.
	 *
	 * Entries are never removed and do not move when the
	 * arrays grow, so references to them stay valid.
	 */
	static Threads::Mutex		 mutex;
	static Array<MCDI>		 mcdis;
	static Array<UnsignedInt64>	 accessTimes;

	mutex.Lock();

	while (mcdis.Length() <= n)
	{
		mcdis.Add(MCDI());
		accessTimes.Add(0);
	}

	MCDI		&mcdi	    = mcdis.GetNthReference(n);
	UnsignedInt64	&lastAccess = accessTimes.GetNthReference(n);

	mutex.Release();

	/* Do not read the TOC again if the last request for
	 * this drive was less than a quarter of a second ago.
	 */
	{
		UnsignedInt64	 clockValue = S::System::System::Clock();

		if (clockValue - lastAccess < 250)
		{
			lastAccess = clockValue;

			return mcdi;
		}
	}

	mcdi.SetData(Buffer<UnsignedByte>());

	const Array<String>	&driveNames = FindDrives();
	CdIo_t			*cd	    = cdio_open(driveNames.GetNth(n), DRIVER_UNKNOWN);

	if (cd != NIL)
	{
		typedef struct
		{
			uint8_t		 rsvd;
			uint8_t		 ADR;
			uint8_t		 trackNumber;
			uint8_t		 rsvd2;
			uint32_t	 addr;
		} __attribute__((__packed__)) TOCTRACK;

		typedef struct
		{
			uint16_t	 tocLen;
			uint8_t		 firstTrack;
			uint8_t		 lastTrack;
			TOCTRACK	 tracks[100];
		} __attribute__((__packed__)) TOC;

		if (cdio_get_discmode(cd) != CDIO_DISC_MODE_ERROR && cdio_get_num_tracks(cd) != CDIO_INVALID_TRACK)
		{
			TOC	 toc;

			toc.tocLen	= htons(2 + cdio_get_num_tracks(cd) * 8 + 8);
			toc.firstTrack	= cdio_get_first_track_num(cd);
			toc.lastTrack	= cdio_get_last_track_num(cd);

			for (Int i = 0; i <= toc.lastTrack - toc.firstTrack; i++)
			{
				toc.tracks[i].rsvd	  = 0;
				toc.tracks[i].ADR	  = (0x01 << 4) | ((cdio_get_track_format(cd, toc.firstTrack + i) != TRACK_FORMAT_AUDIO) << 2) | (cdio_get_track_copy_permit(cd, toc.firstTrack + i) << 1) | (cdio_get_track_preemphasis(cd, toc.firstTrack + i));
				toc.tracks[i].trackNumber = toc.firstTrack + i;
				toc.tracks[i].rsvd2	  = 0;
				toc.tracks[i].addr	  = htonl(cdio_get_track_lsn(cd, toc.firstTrack + i));
			}

			toc.tracks[toc.lastTrack - toc.firstTrack + 1].rsvd	   = 0;
			toc.tracks[toc.lastTrack - toc.firstTrack + 1].ADR	   = (0x01 << 4) | ((cdio_get_track_format(cd, CDIO_CDROM_LEADOUT_TRACK) != TRACK_FORMAT_AUDIO) << 2) | (cdio_get_track_copy_permit(cd, CDIO_CDROM_LEADOUT_TRACK) << 1) | (cdio_get_track_preemphasis(cd, CDIO_CDROM_LEADOUT_TRACK));
			toc.tracks[toc.lastTrack - toc.firstTrack + 1].trackNumber = 0xAA;
			toc.tracks[toc.lastTrack - toc.firstTrack + 1].rsvd2	   = 0;
			toc.tracks[toc.lastTrack - toc.firstTrack + 1].addr	   = htonl(cdio_get_track_lsn(cd, CDIO_CDROM_LEADOUT_TRACK));

			Buffer<UnsignedByte>	 buffer(ntohs(toc.tocLen) + 2);

			memcpy(buffer, &toc, ntohs(toc.tocLen) + 2);

			mcdi.SetData(buffer);
		}

		cdio_destroy(cd);
	}

	lastAccess = S::System::System::Clock();

	return mcdi;
}

Void BoCA::DeviceInfoCDIO::CollectDriveInfo()
{
	static Bool	 initialized = False;

#ifndef __APPLE__
	if (initialized) return;
#endif

	devices.RemoveAll();

	const Array<String>	&driveNames = FindDrives();

	foreach (const String &driveName, driveNames)
	{
		CdIo_t		*cd = cdio_open(driveName, DRIVER_UNKNOWN);
		cdio_hwinfo_t	 device;

		if (cd == NIL) continue;

		cdio_get_hwinfo(cd, &device);

		Device	 drive;

		drive.type	  = DEVICE_CDROM;

		drive.vendor	  = String(device.psz_vendor).Trim();
		drive.model	  = String(device.psz_model).Trim();
		drive.revision	  = String(device.psz_revision).Trim();

		drive.path	  = driveName;

		drive.canOpenTray = True;

		devices.Add(drive);

		cdio_destroy(cd);
	}

	initialized = True;
}
