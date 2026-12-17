# Decoder components

add_subdirectory(alac/alac)

boca_add_component(decoder alac SOURCES alac/alac.cpp)
target_include_directories(boca_decoder_alac PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/alac")
target_link_libraries(boca_decoder_alac PRIVATE libalac)

boca_add_component(decoder cuesheet SOURCES cuesheet/config.cpp cuesheet/cuesheet.cpp)

boca_add_component(decoder faad2 SUPPORT SOURCES faad2/dllinterface.cpp faad2/faad2.cpp)
boca_add_component(decoder fdkaac SUPPORT SOURCES fdkaac/dllinterface.cpp fdkaac/fdkaac.cpp)
boca_add_component(decoder flac SUPPORT SOURCES flac/dllinterface.cpp flac/flac.cpp)
boca_add_component(decoder mac SUPPORT SOURCES mac/dllinterface.cpp mac/mac.cpp)

boca_add_component(decoder mpg123 SUPPORT SOURCES
	../shared/mp3frame.cpp
	../shared/vbrtag.cpp
	mpg123/config.cpp
	mpg123/dllinterface.cpp
	mpg123/mpg123.cpp)

boca_add_component(decoder opus SUPPORT SOURCES opus/config.cpp opus/dllinterface.cpp opus/opus.cpp)
boca_add_component(decoder sndfile SUPPORT SOURCES sndfile/dllinterface.cpp sndfile/sndfile.cpp)
boca_add_component(decoder speex SUPPORT SOURCES speex/dllinterface.cpp speex/speex.cpp)
boca_add_component(decoder vorbis SUPPORT SOURCES vorbis/dllinterface.cpp vorbis/vorbis.cpp)

if(NOT MSVC)
	foreach(name alac faad2 fdkaac)
		target_compile_options(boca_decoder_${name} PRIVATE -Wno-multichar)
	endforeach()
endif()

# Monkey's Audio needs to know the platform.
if(MSVC)
	target_compile_definitions(boca_decoder_mac PRIVATE NO_DEFINE_ENVIRONMENT_VARIABLES)
elseif(WIN32)
	target_compile_definitions(boca_decoder_mac PRIVATE PLATFORM_WINDOWS WINVER=0x0500)
else()
	target_compile_definitions(boca_decoder_mac PRIVATE PLATFORM_LINUX)
endif()

# MSVC has no ssize_t.
if(MSVC)
	target_compile_definitions(boca_decoder_mpg123 PRIVATE MPG123_DEF_SSIZE_T)
endif()

# CD ripping
if(WIN32)
	boca_add_component(decoder cdrip SUPPORT SOURCES
		cdrip/cdrip.cpp
		cdrip/config.cpp
		cdrip/dllinterface.cpp
		cdrip/info/cdinfo.cpp
		cdrip/info/cdplayerini.cpp
		cdrip/info/cdtext.cpp)
	target_link_libraries(boca_decoder_cdrip PRIVATE ws2_32)
elseif(BOCA_OPENBSD)
	boca_add_component(decoder cdparanoia SOURCES cdparanoia/cdparanoia.cpp cdparanoia/config.cpp)
	target_link_libraries(boca_decoder_cdparanoia PRIVATE system-cdda-interface system-cdda-paranoia)
elseif(NOT BOCA_HAIKU)
	boca_add_component(decoder cdio SOURCES cdio/cdio.cpp cdio/config.cpp cdio/info/cdinfo.cpp cdio/info/cdtext.cpp)
	target_link_libraries(boca_decoder_cdio PRIVATE system-cdio system-cdio-paranoia)
endif()

# Windows codecs
if(WIN32)
	boca_add_component(decoder mediafoundation SOURCES
		mediafoundation/dllinterface.cpp
		mediafoundation/mediafoundation.cpp
		mediafoundation/mfbytestream.cpp)
	target_link_libraries(boca_decoder_mediafoundation PRIVATE ole32 uuid mfuuid)

	boca_add_component(decoder wma SUPPORT SOURCES wma/dllinterface.cpp wma/wma.cpp wma/wmareader.cpp)
	target_link_libraries(boca_decoder_wma PRIVATE ole32 uuid)

	# Winamp plugins are 32 bit only.
	if(BOCA_ARCH STREQUAL "x86")
		boca_add_component(decoder winamp SUPPORT SOURCES winamp/config.cpp winamp/dllinterface.cpp winamp/winamp.cpp)
	endif()
endif()

if(BOCA_LEGACY_COMPONENTS)
	boca_add_component(decoder aiff SOURCES aiff/aiff.cpp)
	boca_add_component(decoder au SOURCES au/au.cpp)
	boca_add_component(decoder bonk SUPPORT SOURCES bonk/bonk.cpp bonk/dllinterface.cpp)
	boca_add_component(decoder lame SUPPORT SOURCES lame/dllinterface.cpp lame/lame.cpp)

	# mad.h uses inline assembly with MSVC, which it supports for x86 only.
	if(NOT MSVC OR BOCA_ARCH STREQUAL "x86")
		boca_add_component(decoder mad SUPPORT SOURCES
			../shared/mp3frame.cpp
			../shared/vbrtag.cpp
			mad/config.cpp
			mad/dllinterface.cpp
			mad/mad.cpp)
	endif()

	boca_add_component(decoder voc SOURCES voc/voc.cpp)
	boca_add_component(decoder wave SOURCES wave/wave.cpp)
endif()
