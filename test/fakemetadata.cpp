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

#include <boca.h>

BoCA_BEGIN_COMPONENT(MetadataFake)

namespace BoCA
{
	/* A metadata component for tests that overrides every function.
	 */
	class MetadataFake : public CS::MetadataComponent
	{
		public:
			static const String	&GetComponentSpecs();

			Int			 GetQueryKeys() const
			{
				return METADATA_QUERY_KEY_TOC | METADATA_QUERY_KEY_ID;
			}

			Int			 Query(const RecordData &known, Array<MetadataMatch> &matches)
			{
				MetadataMatch	 match;

				match.recordID = "fake/1";
				match.title    = String("First for ").Append(known.disc.offsets);

				matches.Add(match);

				match.recordID = "fake/2";
				match.title    = "Second";
				match.fuzzy    = True;

				matches.Add(match);

				return METADATA_QUERY_RESULT_MULTIPLE;
			}

			Bool			 Read(const String &recordID, RecordData &record)
			{
				record.provider = "fake-metadata";
				record.recordID = recordID;
				record.revision = 7;

				record.disc.album = "Fake album";
				record.disc.other.Add(String(INFO_MUSICBRAINZ_ALBUMARTISTID).Append(":id1"));
				record.disc.other.Add(String(INFO_MUSICBRAINZ_ALBUMARTISTID).Append(":id2"));

				Info	 track;

				track.track = 1;
				track.title = "Fake title";

				record.tracks.Add(track);
				record.extensions.Add("KEY=value");

				return recordID == "fake/1";
			}

			Bool			 ReadDetails(RecordData &record)
			{
				record.disc.SetOtherInfo(INFO_COMPOSER, "Fake composer");

				return record.recordID == "fake/1";
			}

			String			 NormalizeRecordID(const String &input)
			{
				if (input.StartsWith("fake:")) return input.Tail(input.Length() - 5);

				return NIL;
			}

			Int			 GetSubmitData() const	 { return METADATA_SUBMIT_DATA_TOC; }
			Int			 GetSubmitMethod() const { return METADATA_SUBMIT_BY_USER; }

			Bool			 Submit(const RecordData &record)
			{
				return record.recordID == "fake/1";
			}

			Bool			 CanReadPictures() const { return True; }

			Bool			 QueryPictures(const RecordData &record, Array<MetadataPicture> &pictures)
			{
				MetadataPicture	 picture;

				picture.pictureID   = String(record.recordID).Append("/front");
				picture.type	    = 3;
				picture.description = "Fake cover";

				picture.sizes.Add(250);
				picture.sizes.Add(500);

				picture.preferredSize = 500;

				pictures.Add(picture);

				/* One that the settings exclude.
				 */
				picture.pictureID = String(record.recordID).Append("/back");
				picture.type	  = 4;
				picture.selected  = False;

				pictures.Add(picture);

				return True;
			}

			/* The data has as many bytes as the size.
			 */
			Bool			 ReadPicture(const String &pictureID, Int size, Picture &picture)
			{
				if (pictureID != "fake/1/front") return False;

				Buffer<UnsignedByte>	 data(size);

				for (Int i = 0; i < size; i++) data[i] = 1 + i % 255;

				picture.type = 3;
				picture.mime = "image/jpeg";
				picture.data = data;

				return True;
			}
	};
};

const String &BoCA::MetadataFake::GetComponentSpecs()
{
	static String	 componentSpecs = "			\
								\
	  <?xml version=\"1.0\" encoding=\"UTF-8\"?>		\
	  <component>						\
	    <name>Fake Metadata Provider</name>			\
	    <version>1.0</version>				\
	    <id>fake-metadata</id>				\
	    <type>metadata</type>				\
	  </component>						\
								\
	";

	return componentSpecs;
}

BoCA_DEFINE_METADATA_COMPONENT(MetadataFake)

BoCA_END_COMPONENT(MetadataFake)
