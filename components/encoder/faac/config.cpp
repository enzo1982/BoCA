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

#include "config.h"
#include "dllinterface.h"

const String	 BoCA::ConfigureFAAC::ConfigID = "FAAC";

BoCA::ConfigureFAAC::ConfigureFAAC()
{
	const Config	*config = Config::Get();

	Int	 aacType = config->GetIntValue(ConfigID, "AACType", FAAC_OBJ_AUTO);

	mpegVersion	= config->GetIntValue(ConfigID, "MPEGVersion", 0);
	bitrate		= config->GetIntValue(ConfigID, "Bitrate", 64);
	allowjs		= config->GetIntValue(ConfigID, "AllowJS", True);
	usetns		= config->GetIntValue(ConfigID, "UseTNS", False);
	setQuality	= config->GetIntValue(ConfigID, "SetQuality", True);
	aacQuality	= config->GetIntValue(ConfigID, "AACQuality", 150);
	allowID3	= config->GetIntValue(ConfigID, "AllowID3v2", False);
	fileFormat	= config->GetIntValue(ConfigID, "MP4Container", True);
	fileExtension	= config->GetIntValue(ConfigID, "MP4FileExtension", 0);

	I18n	*i18n = I18n::Get();

	tabwidget		= new TabWidget(Point(7, 7), Size(525, 208));

	i18n->SetContext("Encoders::AAC::Format");

	layer_format		= new Layer(i18n->TranslateString("Format"));

	group_mp4		= new GroupBox(i18n->TranslateString("File format"), Point(7, 11), Size(120, 65));

	option_mp4		= new OptionBox("MP4", Point(10, 13), Size(99, 0), &fileFormat, 1);
	option_mp4->onAction.Connect(&ConfigureFAAC::SetFileFormat, this);

	if (!AS::Registry::Get().ComponentExists("mp4-mux"))
	{
		option_mp4->Deactivate();

		fileFormat = 0;
	}

	option_aac		= new OptionBox("AAC", Point(10, 38), Size(99, 0), &fileFormat, 0);
	option_aac->onAction.Connect(&ConfigureFAAC::SetFileFormat, this);

	group_mp4->Add(option_mp4);
	group_mp4->Add(option_aac);

	group_id3v2		= new GroupBox(i18n->TranslateString("Tags"), Point(7, 88), Size(279, 90));

	check_id3v2		= new CheckBox(i18n->TranslateString("Allow ID3v2 tags in AAC files"), Point(10, 13), Size(200, 0), &allowID3);
	check_id3v2->SetWidth(check_id3v2->GetUnscaledTextWidth() + 20);

	text_note		= new Text(i18n->AddColon(i18n->TranslateString("Note")), Point(10, 38));
	text_id3v2		= new Text(i18n->TranslateString("Some players may have problems playing AAC\nfiles with ID3 tags attached. Please use this option only\nif you are sure that your player can handle these tags."), Point(text_note->GetUnscaledTextWidth() + 12, 38));

	group_version		= new GroupBox(i18n->TranslateString("MPEG version"), Point(135, 11), Size(116, 65));
	group_extension		= new GroupBox(i18n->TranslateString("File extension"), Point(259, 11), Size(116, 65));

	Int	 maxFormatTitleWidth = Math::Max(group_version->GetUnscaledTextWidth(), group_extension->GetUnscaledTextWidth()) + 24;

	group_id3v2->SetSize(Size(Math::Max(Math::Max(368, (maxFormatTitleWidth + 68) * 2), text_note->GetUnscaledTextWidth() + text_id3v2->GetUnscaledTextWidth() + 22), Math::Max(text_note->GetUnscaledTextHeight(), text_id3v2->GetUnscaledTextHeight()) + 48));

	group_id3v2->Add(check_id3v2);
	group_id3v2->Add(text_note);
	group_id3v2->Add(text_id3v2);

	group_version->SetWidth(group_id3v2->GetWidth() / 2 - 68);

	option_version_mpeg2	= new OptionBox("MPEG 2", Point(10, 13), Size(group_version->GetWidth() - 21, 0), &mpegVersion, 1);
	option_version_mpeg4	= new OptionBox("MPEG 4", Point(10, 38), Size(group_version->GetWidth() - 21, 0), &mpegVersion, 0);

	group_version->Add(option_version_mpeg2);
	group_version->Add(option_version_mpeg4);

	group_extension->SetMetrics(Point(group_version->GetWidth() + 143 + (group_id3v2->GetWidth() % 2), 11), Size(group_id3v2->GetWidth() / 2 - 68, 65));

	option_extension_m4a	= new OptionBox(".m4a", Point(10, 13),					Size(group_extension->GetWidth() / 2 - 14, 0), &fileExtension, 0);
	option_extension_m4b	= new OptionBox(".m4b", Point(10, 38),					Size(group_extension->GetWidth() / 2 - 14, 0), &fileExtension, 1);
	option_extension_m4r	= new OptionBox(".m4r", Point(group_extension->GetWidth() / 2 + 4, 13), Size(group_extension->GetWidth() / 2 - 14, 0), &fileExtension, 2);
	option_extension_mp4	= new OptionBox(".mp4", Point(group_extension->GetWidth() / 2 + 4, 38), Size(group_extension->GetWidth() / 2 - 14, 0), &fileExtension, 3);

	group_extension->Add(option_extension_m4a);
	group_extension->Add(option_extension_m4b);
	group_extension->Add(option_extension_m4r);
	group_extension->Add(option_extension_mp4);

	i18n->SetContext("Encoders::AAC::Codec");

	layer_codec		= new Layer(i18n->TranslateString("Codec"));

	group_codec		= new GroupBox(i18n->TranslateString("Audio codec"), Point(7, 11), Size(517, 43));

	text_codec		= new Text(i18n->AddColon(i18n->TranslateString("Audio codec")), Point(10, 15));

	combo_codec		= new ComboBox(Point(text_codec->GetUnscaledTextSize().cx + 17, 12), Size(group_codec->GetWidth() - text_codec->GetUnscaledTextSize().cx - 27, 0));

	FillCodecs();

	/* Select configured codec or fall back to AAC-LC if unavailable.
	 */
	foreach (Int codec, codecs) if (codec == FAAC_OBJ_LC) combo_codec->SelectNthEntry(foreachindex);
	foreach (Int codec, codecs) if (codec == aacType    ) combo_codec->SelectNthEntry(foreachindex);

	combo_codec->onSelectEntry.Connect(&ConfigureFAAC::SetCodec, this);

	group_codec->Add(text_codec);
	group_codec->Add(combo_codec);

	i18n->SetContext("Encoders::AAC::Quality");

	group_bitrate		= new GroupBox(i18n->TranslateString("Bitrate / Quality"), Point(7, 66), Size(320, 65));

	option_bitrate		= new OptionBox(i18n->AddColon(i18n->TranslateString("Bitrate per channel")), Point(10, 13), Size(150, 0), &setQuality, 0);
	option_bitrate->onAction.Connect(&ConfigureFAAC::ToggleBitrateQuality, this);

	option_quality		= new OptionBox(i18n->AddColon(i18n->TranslateString("Set quality")), Point(10, 38), Size(150, 0), &setQuality, 1);
	option_quality->onAction.Connect(&ConfigureFAAC::ToggleBitrateQuality, this);

	option_bitrate->SetWidth(Math::Max(option_bitrate->GetUnscaledTextWidth(), option_quality->GetUnscaledTextWidth()) + 19);
	option_quality->SetWidth(option_bitrate->GetWidth());

	text_bitrate_kbps	= new Text(i18n->TranslateString("%1 kbps", "Technical").Replace("%1", NIL).Trim(), Point(35, 15));
	text_bitrate_kbps->SetX(text_bitrate_kbps->GetUnscaledTextWidth() + 10);
	text_bitrate_kbps->SetOrientation(OR_UPPERRIGHT);

	edit_bitrate		= new EditBox(Point(text_bitrate_kbps->GetX() + 32, 12), Size(25, 0), 3);
	edit_bitrate->SetFlags(EDB_NUMERIC);
	edit_bitrate->SetOrientation(OR_UPPERRIGHT);
	edit_bitrate->onInput.Connect(&ConfigureFAAC::SetBitrateByEditBox, this);

	slider_bitrate		= new Slider(Point(option_bitrate->GetWidth() + 18, 13), Size(group_bitrate->GetWidth() - edit_bitrate->GetX() - 26 - option_bitrate->GetWidth(), 0), OR_HORZ, &bitrate, 8, 256);
	slider_bitrate->onValueChange.Connect(&ConfigureFAAC::SetBitrate, this);

	slider_quality		= new Slider(Point(option_quality->GetWidth() + 18, 38), Size(slider_bitrate->GetWidth(), 0), OR_HORZ, &aacQuality, 10, 500);
	slider_quality->onValueChange.Connect(&ConfigureFAAC::SetQuality, this);

	edit_quality		= new EditBox(Point(edit_bitrate->GetX(), 37), Size(25, 0), 3);
	edit_quality->SetFlags(EDB_NUMERIC);
	edit_quality->SetOrientation(OR_UPPERRIGHT);
	edit_quality->onInput.Connect(&ConfigureFAAC::SetQualityByEditBox, this);

	text_quality_percent	= new Text(I18n::LocalizeNumberString(i18n->TranslateString("%1%", "Technical").Replace("%1", NIL).Trim()), Point(text_bitrate_kbps->GetX(), 40));
	text_quality_percent->SetOrientation(OR_UPPERRIGHT);

	group_bitrate->Add(option_bitrate);
	group_bitrate->Add(slider_bitrate);
	group_bitrate->Add(edit_bitrate);
	group_bitrate->Add(text_bitrate_kbps);
	group_bitrate->Add(option_quality);
	group_bitrate->Add(slider_quality);
	group_bitrate->Add(edit_quality);
	group_bitrate->Add(text_quality_percent);

	group_js		= new GroupBox(i18n->TranslateString("Stereo mode"), Point(335, 66), Size(189, 42));

	check_js		= new CheckBox(i18n->TranslateString("Allow Joint Stereo"), Point(10, 13), Size(168, 0), &allowjs);

	group_js->Add(check_js);

	group_tns		= new GroupBox(i18n->TranslateString("Temporal Noise Shaping"), Point(335, 120), Size(189, 42));

	check_tns		= new CheckBox(i18n->TranslateString("Use Temporal Noise Shaping"), Point(10, 13), Size(168, 0), &usetns);

	group_tns->Add(check_tns);

	group_bandwidth		= new GroupBox(i18n->TranslateString("Maximum bandwidth"), Point(7, 143), Size(320, 43));

	text_bandwidth		= new Text(i18n->AddColon(i18n->TranslateString("Maximum AAC frequency bandwidth to use (Hz)")), Point(11, 15));

	edit_bandwidth		= new EditBox(I18n::LocalizeNumberString(String::FromInt(config->GetIntValue(ConfigID, "BandWidth", 18500))), Point(text_bandwidth->GetUnscaledTextWidth() + 19, 12), Size(291 - text_bandwidth->GetUnscaledTextWidth(), 0), 5);
	edit_bandwidth->SetFlags(EDB_NUMERIC);

	group_bandwidth->Add(text_bandwidth);
	group_bandwidth->Add(edit_bandwidth);

	/* Adjust column widths to fit the translated texts.
	 */
	Int	 leftWidth     = Math::Max(Math::Max(320, text_bandwidth->GetUnscaledTextWidth() + 79), option_bitrate->GetWidth() + edit_bitrate->GetX() + 126);

	Int	 maxCheckWidth = Math::Max(check_js->GetUnscaledTextWidth(), check_tns->GetUnscaledTextWidth()) + 21;
	Int	 maxTitleWidth = Math::Max(group_js->GetUnscaledTextWidth(), group_tns->GetUnscaledTextWidth()) + 24;
	Int	 rightWidth    = Math::Max(189, Math::Max(maxCheckWidth + 21, maxTitleWidth));

	group_bitrate->SetWidth(leftWidth);
	group_bandwidth->SetWidth(leftWidth);

	slider_bitrate->SetWidth(leftWidth - edit_bitrate->GetX() - 26 - option_bitrate->GetWidth());
	slider_quality->SetWidth(slider_bitrate->GetWidth());

	edit_bandwidth->SetWidth(leftWidth - 29 - text_bandwidth->GetUnscaledTextWidth());

	group_js->SetMetrics(Point(leftWidth + 15, group_js->GetY()), Size(rightWidth, group_js->GetHeight()));
	group_tns->SetMetrics(Point(leftWidth + 15, group_tns->GetY()), Size(rightWidth, group_tns->GetHeight()));

	check_js->SetWidth(rightWidth - 21);
	check_tns->SetWidth(rightWidth - 21);

	group_codec->SetWidth(leftWidth + rightWidth + 8);
	combo_codec->SetWidth(group_codec->GetWidth() - text_codec->GetUnscaledTextSize().cx - 27);

	SetCodec();
	SetBitrate();
	SetQuality();
	SetFileFormat();

	ToggleBitrateQuality();

	tabwidget->SetSize(Size(Math::Max(Math::Max(535, group_codec->GetWidth() + 18), group_id3v2->GetWidth() + 18), Math::Max(248, group_id3v2->GetHeight() + 118)));

	Add(tabwidget);

	tabwidget->Add(layer_codec);
	tabwidget->Add(layer_format);

	layer_format->Add(group_version);
	layer_format->Add(group_mp4);
	layer_format->Add(group_extension);
	layer_format->Add(group_id3v2);

	layer_codec->Add(group_codec);
	layer_codec->Add(group_bitrate);
	layer_codec->Add(group_js);
	layer_codec->Add(group_tns);
	layer_codec->Add(group_bandwidth);

	SetSize(tabwidget->GetSize() + Size(14, 14));
}

BoCA::ConfigureFAAC::~ConfigureFAAC()
{
	DeleteObject(tabwidget);
	DeleteObject(layer_format);
	DeleteObject(layer_codec);

	DeleteObject(group_version);
	DeleteObject(option_version_mpeg2);
	DeleteObject(option_version_mpeg4);
	DeleteObject(group_mp4);
	DeleteObject(option_mp4);
	DeleteObject(option_aac);
	DeleteObject(group_extension);
	DeleteObject(option_extension_m4a);
	DeleteObject(option_extension_m4b);
	DeleteObject(option_extension_m4r);
	DeleteObject(option_extension_mp4);
	DeleteObject(group_id3v2);
	DeleteObject(check_id3v2);
	DeleteObject(text_note);
	DeleteObject(text_id3v2);

	DeleteObject(group_codec);
	DeleteObject(text_codec);
	DeleteObject(combo_codec);
	DeleteObject(group_bitrate);
	DeleteObject(option_bitrate);
	DeleteObject(slider_bitrate);
	DeleteObject(edit_bitrate);
	DeleteObject(text_bitrate_kbps);
	DeleteObject(option_quality);
	DeleteObject(slider_quality);
	DeleteObject(edit_quality);
	DeleteObject(text_quality_percent);
	DeleteObject(group_js);
	DeleteObject(check_js);
	DeleteObject(group_tns);
	DeleteObject(check_tns);
	DeleteObject(group_bandwidth);
	DeleteObject(text_bandwidth);
	DeleteObject(edit_bandwidth);
}

Int BoCA::ConfigureFAAC::SaveSettings()
{
	Config	*config = Config::Get();

	if (bitrate    <   8) bitrate	 =   8;
	if (bitrate    > 256) bitrate	 = 256;

	if (aacQuality <  10) aacQuality =  10;
	if (aacQuality > 500) aacQuality = 500;

	Int	 aacType = codecs.GetNth(combo_codec->GetSelectedEntryNumber());

	config->SetIntValue(ConfigID, "MPEGVersion", mpegVersion);
	config->SetIntValue(ConfigID, "AACType", aacType);
	config->SetIntValue(ConfigID, "Bitrate", bitrate);
	config->SetIntValue(ConfigID, "AllowJS", allowjs);
	config->SetIntValue(ConfigID, "UseTNS", usetns);
	config->SetIntValue(ConfigID, "BandWidth", I18n::ParseLocalizedInt(edit_bandwidth->GetText()));
	config->SetIntValue(ConfigID, "SetQuality", setQuality);
	config->SetIntValue(ConfigID, "AACQuality", aacQuality);
	config->SetIntValue(ConfigID, "AllowID3v2", allowID3);
	config->SetIntValue(ConfigID, "MP4Container", fileFormat);
	config->SetIntValue(ConfigID, "MP4FileExtension", fileExtension);

	return Success();
}

Void BoCA::ConfigureFAAC::FillCodecs()
{
	I18n	*i18n = I18n::Get();

	i18n->SetContext("Encoders::AAC::Codec");

	/* Query library for supported object types.
	 */
	faac_library_info	 info = { sizeof(faac_library_info) };

	ex_faac_get_library_info(&info);

	codecs.RemoveAll();
	combo_codec->RemoveAllEntries();

	if (info.flags & FAAC_LIB_SBR) { combo_codec->AddEntry(i18n->TranslateString("auto select"));	codecs.Add(FAAC_OBJ_AUTO);	}

				       { combo_codec->AddEntry("MPEG AAC Low Complexity");		codecs.Add(FAAC_OBJ_LC);	}

	if (info.flags & FAAC_LIB_SBR) { combo_codec->AddEntry("MPEG AAC High Efficiency");		codecs.Add(FAAC_OBJ_HE_AAC_V1); }
	if (info.flags & FAAC_LIB_PS ) { combo_codec->AddEntry("MPEG AAC High Efficiency v2");		codecs.Add(FAAC_OBJ_HE_AAC_V2); }
}

Void BoCA::ConfigureFAAC::SetCodec()
{
	Int	 aacType = codecs.GetNth(combo_codec->GetSelectedEntryNumber());

	/* Bandwidth setting applies to AAC-LC only.
	 */
	if (aacType == FAAC_OBJ_LC) group_bandwidth->Activate();
	else			    group_bandwidth->Deactivate();

	/* Set bitrate range for AAC type.
	 */
	switch (aacType)
	{
		case FAAC_OBJ_AUTO:
		case FAAC_OBJ_LC:
			slider_bitrate->SetRange(8, 256);

			break;
		case FAAC_OBJ_HE_AAC_V1:
			slider_bitrate->SetRange(8, 64);

			break;
		case FAAC_OBJ_HE_AAC_V2:
			slider_bitrate->SetRange(8, 32);

			break;
	}

	SetBitrate();
}

Void BoCA::ConfigureFAAC::SetBitrate()
{
	if (!edit_bitrate->IsFocussed()) edit_bitrate->SetText(I18n::LocalizeNumberString(String::FromInt(bitrate)));
}

Void BoCA::ConfigureFAAC::SetBitrateByEditBox()
{
	slider_bitrate->SetValue(I18n::ParseLocalizedInt(edit_bitrate->GetText()));
}

Void BoCA::ConfigureFAAC::SetQuality()
{
	if (!edit_quality->IsFocussed()) edit_quality->SetText(I18n::LocalizeNumberString(String::FromInt(aacQuality)));
}

Void BoCA::ConfigureFAAC::SetQualityByEditBox()
{
	slider_quality->SetValue(I18n::ParseLocalizedInt(edit_quality->GetText()));
}

Void BoCA::ConfigureFAAC::SetFileFormat()
{
	if (fileFormat == 1)	// MP4 container
	{
		group_version->Deactivate();
		group_id3v2->Deactivate();

		group_extension->Activate();

		if (mpegVersion == 1) // MPEG2
		{
			mpegVersion = 0;

			OptionBox::internalCheckValues.Emit();
		}
	}
	else			// raw AAC file format
	{
		group_version->Activate();
		group_id3v2->Activate();

		group_extension->Deactivate();
	}
}

Void BoCA::ConfigureFAAC::ToggleBitrateQuality()
{
	if (setQuality)
	{
		slider_bitrate->Deactivate();
		edit_bitrate->Deactivate();

		slider_quality->Activate();
		edit_quality->Activate();
	}
	else
	{
		slider_quality->Deactivate();
		edit_quality->Deactivate();

		slider_bitrate->Activate();
		edit_bitrate->Activate();
	}
}
