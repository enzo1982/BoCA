# XSPF playlist library

boca_add_static_library(libxspf
	XspfChunkCallback.cpp
	XspfData.cpp
	XspfDataWriter.cpp
	XspfDateTime.cpp
	XspfExtension.cpp
	XspfExtensionReader.cpp
	XspfExtensionReaderFactory.cpp
	XspfExtensionWriter.cpp
	XspfIndentFormatter.cpp
	XspfProps.cpp
	XspfPropsWriter.cpp
	XspfReader.cpp
	XspfReaderCallback.cpp
	XspfSeamlessFormatter.cpp
	XspfSkipExtensionReader.cpp
	XspfStrictReaderCallback.cpp
	XspfToolbox.cpp
	XspfTrack.cpp
	XspfTrackWriter.cpp
	XspfWriter.cpp
	XspfXmlFormatter.cpp)

# Included as <xspf/Xspf.h>
get_filename_component(parent "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)
target_include_directories(libxspf PUBLIC "${parent}")
target_link_libraries(libxspf PUBLIC ${BOCA_EXPAT} ${BOCA_URIPARSER})
