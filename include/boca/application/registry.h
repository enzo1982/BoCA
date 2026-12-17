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

#ifndef H_BOCA_REGISTRY
#define H_BOCA_REGISTRY

#include "component.h"
#include "decodercomponent.h"
#include "verifiercomponent.h"
#include "deviceinfocomponent.h"

namespace BoCA
{
	namespace AS
	{
		class BOCA_DLL_EXPORT Registry
		{
			private:
				static Registry			*registry;

				Array<ComponentSpecs *, Void *>	 componentSpecs;

								 Registry();
								~Registry();

				Void				 LoadComponents(const Directory &, const String &, const String &);

				Void				 InsertComponent(ComponentSpecs *);

				Void				 CheckComponents();
				Void				 OrderComponents();
			public:
				static Registry			&Get();
				static Bool			 Free();

				static String			 TranslateComponentName(const String &, ComponentType);

				Int				 GetNumberOfComponents();
				Int				 GetNumberOfComponentsOfType(ComponentType);

				const String			&GetComponentName(Int);
				const String			&GetComponentVersion(Int);
				const String			&GetComponentID(Int);
				ComponentType			 GetComponentType(Int);

				const Array<Parameter *>	&GetComponentParameters(Int);

				const Array<FileFormat *>	&GetComponentFormats(Int);
				const Array<TagSpec *>		&GetComponentTagSpecs(Int);

				Bool				 ComponentExists(const String &);

				Component			*CreateComponentByID(const String &);
				Bool				 DeleteComponent(Component *);

				DecoderComponent		*CreateDecoderForStream(const String &, const Config * = NIL);
				VerifierComponent		*CreateVerifierForTrack(const Track &, const Config * = NIL);
				DeviceInfoComponent		*CreateDeviceInfoComponent();
		};
	};
};

#endif
