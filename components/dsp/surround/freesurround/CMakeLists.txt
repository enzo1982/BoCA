# FreeSurround decoder library

boca_add_static_library(libfreesurround
	channelmaps.cpp
	freesurround_decoder.cpp
	kiss_fft/kiss_fft.c
	kiss_fft/kiss_fftr.c)

target_include_directories(libfreesurround PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}" PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/kiss_fft")
target_compile_definitions(libfreesurround PUBLIC kiss_fft_scalar=double)

if(NOT MSVC)
	target_compile_options(libfreesurround PRIVATE -Wno-unused-variable)
endif()
