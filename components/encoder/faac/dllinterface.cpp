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

#include <boca.h>
#include "dllinterface.h"

using namespace BoCA;

FAAC_PARAMS_INIT	 ex_faac_params_init		= NIL;
FAAC_ENCODER_OPEN	 ex_faac_encoder_open		= NIL;
FAAC_ENCODER_GET_INFO	 ex_faac_encoder_get_info	= NIL;
FAAC_ENCODER_ASC	 ex_faac_encoder_asc		= NIL;
FAAC_ENCODER_ENCODE	 ex_faac_encoder_encode		= NIL;
FAAC_ENCODER_CLOSE	 ex_faac_encoder_close		= NIL;
FAAC_GET_LIBRARY_INFO	 ex_faac_get_library_info	= NIL;

DynamicLoader *faacdll	= NIL;

Bool LoadFAACDLL()
{
	faacdll = BoCA::Utilities::LoadCodecDLL("faac");

	if (faacdll == NIL) return False;

	ex_faac_params_init		= (FAAC_PARAMS_INIT) faacdll->GetFunctionAddress("faac_params_init");
	ex_faac_encoder_open		= (FAAC_ENCODER_OPEN) faacdll->GetFunctionAddress("faac_encoder_open");
	ex_faac_encoder_get_info	= (FAAC_ENCODER_GET_INFO) faacdll->GetFunctionAddress("faac_encoder_get_info");
	ex_faac_encoder_asc		= (FAAC_ENCODER_ASC) faacdll->GetFunctionAddress("faac_encoder_asc");
	ex_faac_encoder_encode		= (FAAC_ENCODER_ENCODE) faacdll->GetFunctionAddress("faac_encoder_encode");
	ex_faac_encoder_close		= (FAAC_ENCODER_CLOSE) faacdll->GetFunctionAddress("faac_encoder_close");
	ex_faac_get_library_info	= (FAAC_GET_LIBRARY_INFO) faacdll->GetFunctionAddress("faac_get_library_info");

	if (ex_faac_params_init		== NIL ||
	    ex_faac_encoder_open	== NIL ||
	    ex_faac_encoder_get_info	== NIL ||
	    ex_faac_encoder_asc		== NIL ||
	    ex_faac_encoder_encode	== NIL ||
	    ex_faac_encoder_close	== NIL ||
	    ex_faac_get_library_info	== NIL) { FreeFAACDLL(); return False; }

	/* Check library interface version.
	 */
	faac_library_info	 info = { sizeof(faac_library_info) };

	if (ex_faac_get_library_info(&info) != FAAC_OK || info.struct_size != sizeof(info)) { FreeFAACDLL(); return False; }

	return True;
}

Void FreeFAACDLL()
{
	BoCA::Utilities::FreeCodecDLL(faacdll);

	faacdll = NIL;
}
