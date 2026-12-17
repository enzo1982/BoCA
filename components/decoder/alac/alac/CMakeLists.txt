# Apple Lossless decoder library

boca_add_static_library(libalac
	ag_dec.c
	ALACBitUtilities.c
	ALACDecoder.cpp
	dp_dec.c
	EndianPortable.c
	matrix_dec.c)

if(NOT MSVC)
	target_compile_options(libalac PRIVATE -Wno-multichar -O3 -funroll-loops)
endif()
