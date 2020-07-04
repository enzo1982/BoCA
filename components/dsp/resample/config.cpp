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

const String	 BoCA::ConfigureResample::ConfigID = "Resample";

BoCA::ConfigureResample::ConfigureResample()
{
	const Config	*config = Config::Get();
	I18n		*i18n	= I18n::Get();

	i18n->SetContext("DSP::Resample");

	group_converter		= new GroupBox(i18n->TranslateString("Converter"), Point(7, 11), Size(480, 59));
	group_samplerate	= new GroupBox(i18n->TranslateString("Output sampling rate"), Point(7, 82), Size(480, 43));

	text_converter		= new Text(i18n->AddColon(i18n->TranslateString("Converter")), Point(17, 27));

	combo_converter		= new ComboBox(Point(24 + text_converter->GetUnscaledTextWidth(), 24), Size(453 - text_converter->GetUnscaledTextWidth(), 0));

	for (Int i = 0; true; i++)
	{
		String	 name = ex_src_get_name(i);

		if (name == NIL) break;

		combo_converter->AddEntry(name);
	}

	combo_converter->SelectNthEntry(config->GetIntValue(ConfigID, "Converter", SRC_SINC_MEDIUM_QUALITY) - SRC_SINC_BEST_QUALITY);
	combo_converter->onSelectEntry.Connect(&ConfigureResample::SetConverter, this);

	text_description	= new Text(NIL, Point(24 + text_converter->GetUnscaledTextWidth(), 49));
	text_samplerate		= new Text(i18n->AddColon(i18n->TranslateString("Sampling rate")), Point(17, 98));

	edit_samplerate		= new EditBox(I18n::LocalizeNumber(config->GetIntValue(ConfigID, "Samplerate", 44100)), Point(24 + text_samplerate->GetUnscaledTextWidth(), 95), Size(70, 0), 7);
	edit_samplerate->SetFlags(EDB_NUMERIC);

	list_samplerate	= new ListBox(Point(24 + text_samplerate->GetUnscaledTextWidth(), 95), Size(70, 0));
	list_samplerate->AddEntry(I18n::LocalizeNumber(  8000));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 11025));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 12000));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 16000));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 22050));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 24000));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 32000));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 44100));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 48000));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 64000));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 88200));
	list_samplerate->AddEntry(I18n::LocalizeNumber( 96000));
	list_samplerate->AddEntry(I18n::LocalizeNumber(128000));
	list_samplerate->AddEntry(I18n::LocalizeNumber(176400));
	list_samplerate->AddEntry(I18n::LocalizeNumber(192000));
	list_samplerate->AddEntry(I18n::LocalizeNumber(256000));
	list_samplerate->AddEntry(I18n::LocalizeNumber(352800));
	list_samplerate->AddEntry(I18n::LocalizeNumber(384000));

	edit_samplerate->SetDropDownList(list_samplerate);

	SetConverter();

	Add(group_converter);
	Add(text_converter);
	Add(combo_converter);
	Add(text_description);

	Add(group_samplerate);
	Add(text_samplerate);
	Add(edit_samplerate);

	SetSize(Size(494, 132));
}

BoCA::ConfigureResample::~ConfigureResample()
{
	DeleteObject(group_converter);
	DeleteObject(text_converter);
	DeleteObject(combo_converter);
	DeleteObject(text_description);

	DeleteObject(group_samplerate);
	DeleteObject(text_samplerate);
	DeleteObject(edit_samplerate);
	DeleteObject(list_samplerate);
}

Int BoCA::ConfigureResample::SaveSettings()
{
	Config	*config = Config::Get();

	config->SetIntValue(ConfigID, "Converter", combo_converter->GetSelectedEntryNumber() + SRC_SINC_BEST_QUALITY);
	config->SetIntValue(ConfigID, "Samplerate", I18n::ParseLocalizedInt(edit_samplerate->GetText()));

	return Success();
}

Void BoCA::ConfigureResample::SetConverter()
{
	text_description->SetText(ex_src_get_description(combo_converter->GetSelectedEntryNumber()));
}
