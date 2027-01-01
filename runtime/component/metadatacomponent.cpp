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

#include <boca/component/metadatacomponent.h>

BoCA::CS::MetadataComponent::MetadataComponent()
{
	canceled = False;
}

BoCA::CS::MetadataComponent::~MetadataComponent()
{
}

/* Add fields to a record from Read that need further requests, such as
 * the people involved. Applications call this only for the record that
 * they use, not for previews. It does not need a Query or Read with the
 * same component object. Returns False after an error; the record then
 * keeps its fields and can have some of the additional ones.
 */
Bool BoCA::CS::MetadataComponent::ReadDetails(RecordData &)
{
	return True;
}

/* Turn an ID or URL that the user entered into the ID that Query
 * reads from INFO_METADATA_RECORDID. Returns NIL if the input is
 * not valid.
 */
String BoCA::CS::MetadataComponent::NormalizeRecordID(const String &)
{
	return NIL;
}

Int BoCA::CS::MetadataComponent::GetSubmitData() const
{
	return METADATA_SUBMIT_DATA_NONE;
}

Int BoCA::CS::MetadataComponent::GetSubmitMethod() const
{
	return METADATA_SUBMIT_BY_PROVIDER;
}

Bool BoCA::CS::MetadataComponent::Submit(const RecordData &)
{
	return False;
}

/* Whether the provider can find pictures for its records.
 */
Bool BoCA::CS::MetadataComponent::CanReadPictures() const
{
	return False;
}

/* List the pictures for a record that this provider returned earlier.
 * This does not read the picture data and does not need a Query or Read
 * with the same component object. Pictures of the same type are ordered
 * by preference. Set the preferred size of each picture if the provider
 * has a setting for it. If the user can choose which pictures to use,
 * list the others too, but mark them as not selected. Returns True with
 * an empty list if there are none, and False after an error.
 */
Bool BoCA::CS::MetadataComponent::QueryPictures(const RecordData &, Array<MetadataPicture> &)
{
	return False;
}

/* Read a picture from the list of QueryPictures. The size is one of the
 * sizes of the picture or METADATA_PICTURE_SIZE_ORIGINAL. Applications
 * can read a small version for a preview first and a larger one later.
 */
Bool BoCA::CS::MetadataComponent::ReadPicture(const String &, Int, Picture &)
{
	return False;
}

/* Ask a running Query, Read or Submit to stop. The application calls
 * this from another thread. A provider stops its network requests
 * when the canceled flag is set. After Cancel, the component is not
 * used again.
 */
Void BoCA::CS::MetadataComponent::Cancel()
{
	Threads::Access::Set(canceled, True);
}

Bool BoCA::CS::MetadataComponent::IsCanceled()
{
	return Threads::Access::Value(canceled);
}
