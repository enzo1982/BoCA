# System libraries used by the components. Most components load their codec
# libraries at runtime and only need the headers in include/support.
#
# The libraries are provided as interface targets named system-<name>, as the
# imported targets of CMake's find modules need newer versions of CMake.

# boca_find_library(<target> HEADER <header> NAMES <library>... [PATH_SUFFIXES <suffix>...])
function(boca_find_library target)
	cmake_parse_arguments(arg "" "HEADER" "NAMES;PATH_SUFFIXES" ${ARGN})

	string(REGEX REPLACE "^system-" "" name "${target}")
	string(TOUPPER "${name}" name)
	string(REPLACE "-" "_" name "${name}")

	find_path(BOCA_${name}_INCLUDE_DIR ${arg_HEADER} PATH_SUFFIXES ${arg_PATH_SUFFIXES})

	if(NOT BOCA_${name}_INCLUDE_DIR)
		message(FATAL_ERROR "${arg_HEADER} was not found. Install the development package of ${arg_NAMES}.")
	endif()

	set(libs)

	foreach(lib IN LISTS arg_NAMES)
		string(TOUPPER "${lib}" var)

		find_library(BOCA_${var}_LIBRARY ${lib})

		if(NOT BOCA_${var}_LIBRARY)
			message(FATAL_ERROR "lib${lib} was not found. Install its development package.")
		endif()

		list(APPEND libs "${BOCA_${var}_LIBRARY}")
	endforeach()

	add_library(${target} INTERFACE)
	target_include_directories(${target} INTERFACE "${BOCA_${name}_INCLUDE_DIR}")
	target_link_libraries(${target} INTERFACE ${libs})
endfunction()

# CD ripping
if(BOCA_OPENBSD)
	boca_find_library(system-cdda-interface HEADER cdda_interface.h PATH_SUFFIXES cdda NAMES cdda_interface)
	boca_find_library(system-cdda-paranoia  HEADER cdda_paranoia.h  PATH_SUFFIXES cdda NAMES cdda_paranoia)
elseif(NOT WIN32 AND NOT BOCA_HAIKU)
	boca_find_library(system-cdio HEADER cdio/cdio.h NAMES cdio)

	# libcdio-paranoia moved its headers to cdio/paranoia in version 10.2+0.90.
	find_path(BOCA_CDIO_PARANOIA_INCLUDE_DIR cdio/paranoia/paranoia.h)

	if(BOCA_CDIO_PARANOIA_INCLUDE_DIR)
		boca_find_library(system-cdio-paranoia HEADER cdio/paranoia/paranoia.h NAMES cdio_cdda cdio_paranoia)
	else()
		boca_find_library(system-cdio-paranoia HEADER cdio/paranoia.h NAMES cdio_cdda cdio_paranoia)
		target_compile_definitions(system-cdio-paranoia INTERFACE HAVE_OLD_PARANOIA_INCLUDE=1)
	endif()
endif()

# Audio output
if(BOCA_LINUX)
	boca_find_library(system-pulse HEADER pulse/pulseaudio.h NAMES pulse)

	if(BOCA_LEGACY_COMPONENTS)
		boca_find_library(system-alsa HEADER alsa/asoundlib.h NAMES asound)
	endif()
elseif(BOCA_OPENBSD OR BOCA_NETBSD)
	boca_find_library(system-ossaudio HEADER soundcard.h NAMES ossaudio)
endif()

# XSPF playlists
if(NOT BOCA_BUNDLED_LIBEXPAT)
	boca_find_library(system-expat HEADER expat.h NAMES expat)
endif()

if(NOT BOCA_BUNDLED_LIBURIPARSER)
	boca_find_library(system-uriparser HEADER uriparser/Uri.h NAMES uriparser)
endif()

if(NOT BOCA_BUNDLED_LIBXSPF)
	boca_find_library(system-xspf HEADER xspf/Xspf.h NAMES xspf)
endif()

# ID3v2 tags
if(NOT BOCA_BUNDLED_ZLIB)
	find_package(ZLIB REQUIRED)
endif()
