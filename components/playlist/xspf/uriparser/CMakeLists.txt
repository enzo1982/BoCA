# uriparser library

boca_add_static_library(liburiparser
	UriCommon.c
	UriCompare.c
	UriEscape.c
	UriFile.c
	UriIp4.c
	UriIp4Base.c
	UriMemory.c
	UriNormalize.c
	UriNormalizeBase.c
	UriParse.c
	UriParseBase.c
	UriQuery.c
	UriRecompose.c
	UriResolve.c
	UriShorten.c)

# Included as <uriparser/Uri.h>
get_filename_component(parent "${CMAKE_CURRENT_SOURCE_DIR}" DIRECTORY)
target_include_directories(liburiparser PUBLIC "${parent}")

# Linked statically, so MSVC does not import the functions from a DLL
target_compile_definitions(liburiparser PUBLIC URI_STATIC_BUILD)
