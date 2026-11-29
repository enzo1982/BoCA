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

#include <faac.h>

using namespace smooth;
using namespace smooth::System;

extern DynamicLoader	*faacdll;

Bool			 LoadFAACDLL();
Void			 FreeFAACDLL();

typedef faac_status		(*FAAC_PARAMS_INIT)		(faac_params *, uint32_t);
typedef faac_status		(*FAAC_ENCODER_OPEN)		(const faac_params *, faac_encoder **);
typedef faac_status		(*FAAC_ENCODER_GET_INFO)	(const faac_encoder *, faac_encoder_info *);
typedef faac_status		(*FAAC_ENCODER_ASC)		(const faac_encoder *, const uint8_t **, uint32_t *);
typedef faac_status		(*FAAC_ENCODER_ENCODE)		(faac_encoder *, const void *, uint32_t, uint8_t *, uint32_t, uint32_t *);
typedef faac_status		(*FAAC_ENCODER_CLOSE)		(faac_encoder **);
typedef faac_status		(*FAAC_GET_LIBRARY_INFO)	(faac_library_info *);

extern FAAC_PARAMS_INIT		 ex_faac_params_init;
extern FAAC_ENCODER_OPEN	 ex_faac_encoder_open;
extern FAAC_ENCODER_GET_INFO	 ex_faac_encoder_get_info;
extern FAAC_ENCODER_ASC		 ex_faac_encoder_asc;
extern FAAC_ENCODER_ENCODE	 ex_faac_encoder_encode;
extern FAAC_ENCODER_CLOSE	 ex_faac_encoder_close;
extern FAAC_GET_LIBRARY_INFO	 ex_faac_get_library_info;
