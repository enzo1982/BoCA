# Encoder components

boca_add_component(encoder faac SUPPORT SOURCES faac/config.cpp faac/dllinterface.cpp faac/faac.cpp faac/worker.cpp)
boca_add_component(encoder fdkaac SUPPORT SOURCES fdkaac/config.cpp fdkaac/dllinterface.cpp fdkaac/fdkaac.cpp fdkaac/worker.cpp)
boca_add_component(encoder flac SUPPORT SOURCES flac/config.cpp flac/dllinterface.cpp flac/flac.cpp)

boca_add_component(encoder lame SUPPORT SOURCES
	lame/config.cpp
	lame/dllinterface.cpp
	lame/framecrc.cpp
	lame/lame.cpp
	lame/repacker.cpp
	lame/worker.cpp)

boca_add_component(encoder mac SUPPORT SOURCES mac/config.cpp mac/dllinterface.cpp mac/mac.cpp)
boca_add_component(encoder meh SOURCES meh/config.cpp meh/config_encoder.cpp meh/meh.cpp)
boca_add_component(encoder opus SUPPORT SOURCES opus/config.cpp opus/dllinterface.cpp opus/opus.cpp opus/worker.cpp)

# The WAVE encoder is the libsndfile encoder limited to WAVE files.
boca_add_component(encoder sndfile SUPPORT SOURCES sndfile/config.cpp sndfile/dllinterface.cpp sndfile/sndfile.cpp)
boca_add_component(encoder sndfile_wave SUPPORT SOURCES sndfile/config-wave.cpp sndfile/dllinterface.cpp sndfile/sndfile-wave.cpp)

boca_add_component(encoder speex SUPPORT SOURCES speex/config.cpp speex/dllinterface.cpp speex/speex.cpp speex/worker.cpp)
boca_add_component(encoder vorbis SUPPORT SOURCES vorbis/config.cpp vorbis/dllinterface.cpp vorbis/vorbis.cpp)

# Monkey's Audio needs to know the platform.
if(MSVC)
	target_compile_definitions(boca_encoder_mac PRIVATE NO_DEFINE_ENVIRONMENT_VARIABLES)
elseif(WIN32)
	target_compile_definitions(boca_encoder_mac PRIVATE PLATFORM_WINDOWS WINVER=0x0500)
else()
	target_compile_definitions(boca_encoder_mac PRIVATE PLATFORM_LINUX)
endif()

# Core Audio on macOS and with Apple's Windows version of it
if(APPLE OR WIN32)
	boca_add_component(encoder coreaudio SUPPORT SOURCES
		coreaudio/config.cpp
		coreaudio/coreaudio.cpp
		coreaudio/dllinterface.cpp
		coreaudio/worker.cpp)

	if(APPLE)
		target_link_libraries(boca_encoder_coreaudio PRIVATE "-framework CoreFoundation" "-framework AudioToolbox")
	else()
		target_include_directories(boca_encoder_coreaudio PRIVATE "${PROJECT_SOURCE_DIR}/include/support/apple")
		target_compile_definitions(boca_encoder_coreaudio PRIVATE UNICODE)
		target_link_libraries(boca_encoder_coreaudio PRIVATE ole32)
	endif()

	if(NOT MSVC)
		target_compile_options(boca_encoder_coreaudio PRIVATE -Wno-multichar)
	endif()
endif()

if(BOCA_COREAUDIOCONNECT)
	# Core Audio is only available for x86 and x86-64. Other architectures need
	# connectors built separately, e.g. Windows on Arm uses x86 and x86-64 ones.
	if(BOCA_ARCH STREQUAL "x86" OR BOCA_ARCH STREQUAL "x86_64")
		add_subdirectory(coreaudioconnect/connector)
	endif()

	boca_add_component(encoder coreaudioconnect SUPPORT SOURCES coreaudioconnect/config.cpp coreaudioconnect/coreaudioconnect.cpp)

	target_include_directories(boca_encoder_coreaudioconnect PRIVATE
		"${PROJECT_SOURCE_DIR}/include/support/apple"
		"${CMAKE_CURRENT_SOURCE_DIR}/coreaudioconnect/connector")

	if(NOT MSVC)
		target_compile_options(boca_encoder_coreaudioconnect PRIVATE -Wno-multichar)
	endif()

	if(TARGET boca_encoder_coreaudioconnect_connector)
		add_dependencies(boca_encoder_coreaudioconnect boca_encoder_coreaudioconnect_connector)
	endif()
endif()

if(WIN32)
	boca_add_component(encoder wma SUPPORT SOURCES wma/config.cpp wma/dllinterface.cpp wma/wma.cpp)
	target_link_libraries(boca_encoder_wma PRIVATE ole32)
endif()

if(BOCA_LEGACY_COMPONENTS)
	boca_add_component(encoder bladeenc SUPPORT SOURCES bladeenc/bladeenc.cpp bladeenc/config.cpp bladeenc/dllinterface.cpp)
	boca_add_component(encoder bonk SUPPORT SOURCES bonk/bonk.cpp bonk/config.cpp bonk/dllinterface.cpp)
	boca_add_component(encoder wave SOURCES wave/wave.cpp)
	boca_add_component(encoder voaacenc SUPPORT SOURCES voaacenc/config.cpp voaacenc/dllinterface.cpp voaacenc/voaacenc.cpp)
endif()
