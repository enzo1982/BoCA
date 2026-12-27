 /* BoCA - BonkEnc Component Architecture
  * Copyright (C) 2026 Shen-Ta Hsieh
  *
  * This program is free software; you can redistribute it and/or
  * modify it under the terms of the GNU General Public License as
  * published by the Free Software Foundation, either version 2 of
  * the License, or (at your option) any later version.
  *
  * THIS PACKAGE IS PROVIDED "AS IS" AND WITHOUT ANY EXPRESS OR
  * IMPLIED WARRANTIES, INCLUDING, WITHOUT LIMITATION, THE IMPLIED
  * WARRANTIES OF MERCHANTIBILITY AND FITNESS FOR A PARTICULAR PURPOSE. */

#include <boca/common/metadata/remote.h>

BoCA::MetadataMatch::MetadataMatch()
{
	fuzzy = False;
}

BoCA::MetadataPicture::MetadataPicture()
{
	type	      = 0;
	preferredSize = METADATA_PICTURE_SIZE_ORIGINAL;
	selected      = True;
}

BoCA::MetadataPicture::MetadataPicture(const MetadataPicture &oPicture)
{
	*this = oPicture;
}

BoCA::MetadataPicture::~MetadataPicture()
{
}

BoCA::MetadataPicture &BoCA::MetadataPicture::operator =(const MetadataPicture &oPicture)
{
	if (&oPicture == this) return *this;

	pictureID   = oPicture.pictureID;

	type	    = oPicture.type;
	description = oPicture.description;

	sizes.RemoveAll();

	foreach (Int size, oPicture.sizes) sizes.Add(size);

	preferredSize = oPicture.preferredSize;
	selected      = oPicture.selected;

	return *this;
}

Int BoCA::MetadataPicture::GetBestSize(Int minimum) const
{
	if (minimum == METADATA_PICTURE_SIZE_ORIGINAL) return METADATA_PICTURE_SIZE_ORIGINAL;

	foreach (Int size, sizes) if (size >= minimum) return size;

	return METADATA_PICTURE_SIZE_ORIGINAL;
}

BoCA::RecordData::RecordData()
{
	revision = -1;
}

BoCA::RecordData::RecordData(const RecordData &oRecord)
{
	*this = oRecord;
}

BoCA::RecordData::~RecordData()
{
}

BoCA::RecordData &BoCA::RecordData::operator =(const RecordData &oRecord)
{
	if (&oRecord == this) return *this;

	provider = oRecord.provider;
	recordID = oRecord.recordID;
	revision = oRecord.revision;

	disc	 = oRecord.disc;

	tracks.RemoveAll();
	extensions.RemoveAll();
	pictures.RemoveAll();

	foreach (const Info &track, oRecord.tracks) tracks.Add(track);
	foreach (const String &extension, oRecord.extensions) extensions.Add(extension);
	foreach (const Picture &picture, oRecord.pictures) pictures.Add(picture);

	return *this;
}
