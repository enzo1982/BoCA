# The BoCA library

set(sources
	application/external/configlayer.cpp
	application/external/decodercomponent.cpp
	application/external/encodercomponent.cpp

	application/component.cpp
	application/componentspecs.cpp
	application/decodercomponent.cpp
	application/deviceinfocomponent.cpp
	application/dspcomponent.cpp
	application/encodercomponent.cpp
	application/extensioncomponent.cpp
	application/metadatacomponent.cpp
	application/muxercomponent.cpp
	application/outputcomponent.cpp
	application/playlistcomponent.cpp
	application/registry.cpp
	application/streamcomponent.cpp
	application/taggercomponent.cpp
	application/verifiercomponent.cpp

	common/communication/application.cpp
	common/communication/engine.cpp
	common/communication/joblist.cpp
	common/communication/menu.cpp
	common/communication/settings.cpp

	common/metadata/device.cpp
	common/metadata/format.cpp
	common/metadata/info.cpp
	common/metadata/mcdi.cpp
	common/metadata/picture.cpp
	common/metadata/picturedata.cpp
	common/metadata/remote.cpp
	common/metadata/track.cpp

	common/config.cpp
	common/configlayer.cpp
	common/formatconverter.cpp
	common/i18n.cpp
	common/protocol.cpp
	common/utilities.cpp

	component/component.cpp
	component/decodercomponent.cpp
	component/deviceinfocomponent.cpp
	component/dspcomponent.cpp
	component/encodercomponent.cpp
	component/extensioncomponent.cpp
	component/metadatacomponent.cpp
	component/muxercomponent.cpp
	component/outputcomponent.cpp
	component/playlistcomponent.cpp
	component/streamcomponent.cpp
	component/taggercomponent.cpp
	component/verifiercomponent.cpp

	core/core.cpp
	core/main.cpp)

if(WIN32)
	list(APPEND sources
		application/external/win32/decodercomponentfile.cpp
		application/external/win32/decodercomponentstdio.cpp
		application/external/win32/encodercomponentfile.cpp
		application/external/win32/encodercomponentstdio.cpp
		application/external/win32/utilities.cpp)
else()
	list(APPEND sources
		application/external/posix/decodercomponentfile.cpp
		application/external/posix/decodercomponentstdio.cpp
		application/external/posix/encodercomponentfile.cpp
		application/external/posix/encodercomponentstdio.cpp
		application/external/posix/utilities.cpp)
endif()

# Headers for IDEs
if(MSVC)
	file(GLOB_RECURSE headers "${PROJECT_SOURCE_DIR}/include/boca/*.h" *.h)
	list(APPEND sources "${PROJECT_SOURCE_DIR}/include/boca.h" ${headers})
endif()

add_library(boca SHARED ${sources})

boca_configure_target(boca)

target_compile_definitions(boca PRIVATE BOCA_CDK_BUILD)
target_include_directories(boca INTERFACE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>)
target_link_libraries(boca PUBLIC smooth::smooth PRIVATE ${CMAKE_DL_LIBS})

if(WIN32)
	target_link_libraries(boca PRIVATE ws2_32)
endif()

# File names on each platform:
#
#   MSVC:    boca.1.0.dll, boca.1.0.lib
#   MinGW:   boca.1.0.dll, libboca.a
#   macOS:   libboca-1.0.3.dylib
#   others:  libboca-1.0.so.3
set_target_properties(boca PROPERTIES DEFINE_SYMBOL "")

if(WIN32)
	set_target_properties(boca PROPERTIES OUTPUT_NAME boca.${BOCA_VERSION} PREFIX "")

	if(NOT MSVC)
		set_target_properties(boca PROPERTIES ARCHIVE_OUTPUT_NAME boca IMPORT_PREFIX "lib" IMPORT_SUFFIX ".a")
	endif()
else()
	set_target_properties(boca PROPERTIES
		OUTPUT_NAME boca-${BOCA_VERSION}
		VERSION     ${BOCA_REVISION}
		SOVERSION   ${BOCA_REVISION})

	# Install from the folder creating the target, as needed before CMake 3.13.
	install(TARGETS boca EXPORT BoCATargets
		LIBRARY  DESTINATION ${CMAKE_INSTALL_LIBDIR}
		INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})
endif()
