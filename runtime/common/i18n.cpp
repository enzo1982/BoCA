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

#include <boca/common/i18n.h>
#include <boca/core/core.h>

BoCA::I18n *BoCA::I18n::instance = NIL;

BoCA::I18n::I18n() : S::I18n::Translator(BoCA::GetApplicationPrefix())
{
	SetInternalLanguageInfo("English", "Robert Kausch <robert.kausch@freac.org>", "https://www.freac.org/", False);
}

BoCA::I18n::~I18n()
{
}

BoCA::I18n *BoCA::I18n::Get()
{
	if (instance == NIL)
	{
		instance = new I18n();
	}

	return instance;
}

Void BoCA::I18n::Free()
{
	if (instance != NIL)
	{
		delete instance;

		instance = NIL;
	}
}

String BoCA::I18n::AddColon(const String &string)
{
	return TranslateString("%1:", "Characters").Replace("%1", string);
}

String BoCA::I18n::AddEllipsis(const String &string)
{
	return TranslateString("%1...", "Characters").Replace("%1", string);
}

String BoCA::I18n::AddBrackets(const String &string, const String &bracketed)
{
	return TranslateString("%1 (%2)", "Characters").Replace("%1", string).Replace("%2", bracketed);
}

/* Converts a number to a localized numeric string according to the
 * currently active localization. Numbers padded to a minimum number
 * of digits are not grouped, as they are usually parts of times or
 * identifiers like track numbers.
 */
String BoCA::I18n::LocalizeNumber(Int64 number, Int digits)
{
	if (digits <= 0) return S::I18n::Number::GetLocalizedNumberString(number);

	String	 nString = String::FromInt(number >= 0 ? number : -number);

	nString = String().FillN('0', digits - nString.Length()).Append(nString);

	if (number < 0) nString = String("-").Append(nString);

	return S::I18n::Number::LocalizeNumberString(nString, False);
}

/* Converts a numeric string in the form [+|-]123[.45], a percentage like
 * 50% or a time in the form 12:34:56 to its localized equivalent without
 * group separators.
 */
String BoCA::I18n::LocalizeNumberString(const String &number)
{
	return S::I18n::Number::LocalizeNumberString(number, False);
}

/* Parse numbers entered in the currently active localization. Digits of
 * any script as well as localized and ASCII separators are accepted.
 */
Int64 BoCA::I18n::ParseLocalizedInt(const String &number)
{
	return S::I18n::Number::ParseLocalizedInt(number);
}

Float BoCA::I18n::ParseLocalizedFloat(const String &number)
{
	return S::I18n::Number::ParseLocalizedFloat(number);
}
