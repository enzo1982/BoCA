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

#ifndef H_BOCA_METADATACOMPONENT
#define H_BOCA_METADATACOMPONENT

#include "component.h"
#include "../common/metadata/remote.h"
#include "../common/metadata/picture.h"

namespace BoCA
{
	namespace CS
	{
		abstract class BOCA_DLL_EXPORT MetadataComponent : public Component
		{
			private:
				Bool		 canceled;
			protected:
				Bool		 IsCanceled();
			public:
						 MetadataComponent();
				virtual		~MetadataComponent();

				virtual Int	 GetQueryKeys() const = 0;

				virtual Int	 Query(const RecordData &, Array<MetadataMatch> &) = 0;
				virtual Bool	 Read(const String &, RecordData &) = 0;
				virtual Bool	 ReadDetails(RecordData &);

				virtual String	 NormalizeRecordID(const String &);

				virtual Int	 GetSubmitData() const;
				virtual Int	 GetSubmitMethod() const;
				virtual Bool	 Submit(const RecordData &);

				virtual Bool	 CanReadPictures() const;
				virtual Bool	 QueryPictures(const RecordData &, Array<MetadataPicture> &);
				virtual Bool	 ReadPicture(const String &, Int, Picture &);

				virtual Void	 Cancel();
		};
	};
};

#endif
