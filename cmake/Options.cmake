# User options and the defaults for each platform.

include(CMakeDependentOption)

option(BOCA_EXCEPTIONS        "Keep C++ exceptions enabled" OFF)
option(BOCA_LEGACY_COMPONENTS "Build components superseded by others, e.g. the WAVE decoder replaced by libsndfile" OFF)

# The Core Audio connector runs the Windows version of Core Audio in a separate
# process. It is built with Wine on Linux and the BSDs and for Windows on Arm.
if(NOT WIN32 AND NOT APPLE)
	find_program(BOCA_WINEGCC winegcc)
	mark_as_advanced(BOCA_WINEGCC)
endif()

if(BOCA_WINEGCC OR (WIN32 AND BOCA_ARCH STREQUAL "arm64" AND NOT MSVC))
	set(default ON)
else()
	set(default OFF)
endif()

option(BOCA_COREAUDIOCONNECT "Build the Core Audio connector encoder" ${default})

# Bundled libraries. MSVC builds always use all of them.
#
#   boca_bundled_option(<name> <description> [<systems bundling it by default>...])
function(boca_bundled_option name description)
	set(default OFF)

	foreach(system IN LISTS ARGN)
		if(system STREQUAL "ALL"
		   OR (system STREQUAL "WIN32" AND WIN32)
		   OR (system STREQUAL "APPLE" AND APPLE)
		   OR (system STREQUAL "SUNOS" AND BOCA_SUNOS))
			set(default ON)
		endif()
	endforeach()

	cmake_dependent_option(BOCA_BUNDLED_${name} "Use the bundled ${description}" ${default} "NOT MSVC" ON)
	set(BOCA_BUNDLED_${name} "${BOCA_BUNDLED_${name}}" PARENT_SCOPE)
endfunction()

boca_bundled_option(LIBEXPAT     libexpat     WIN32)
boca_bundled_option(LIBURIPARSER liburiparser WIN32 APPLE SUNOS)
boca_bundled_option(LIBXSPF      libxspf      ALL)
boca_bundled_option(ZLIB         zlib         WIN32 APPLE)

if(CMAKE_CONFIGURATION_TYPES)
	set(BOCA_CONFIGS ${CMAKE_CONFIGURATION_TYPES})
else()
	set(BOCA_CONFIGS ${CMAKE_BUILD_TYPE})
endif()

# Output folders
#
# MinGW and Unix builds create bin for the components and the Windows DLL and
# lib for the library. Visual C++ builds create [<platform>/]<configuration>.
# Projects using BoCA, like fre:ac, look for boca.1.0.lib in the latter below
# the msvc folder in the source tree.
set(BOCA_OUTPUT_DIR "${PROJECT_BINARY_DIR}" CACHE PATH "Folder to create the output folders in")

if(MSVC)
	if(BOCA_ARCH STREQUAL "x86")
		set(dir "${BOCA_OUTPUT_DIR}")
	elseif(BOCA_ARCH STREQUAL "x86_64")
		set(dir "${BOCA_OUTPUT_DIR}/x64")
	else()
		string(TOUPPER ${BOCA_ARCH} platform)
		set(dir "${BOCA_OUTPUT_DIR}/${platform}")
	endif()

	set(BOCA_BINDIR "${dir}")
	set(BOCA_LIBDIR "${dir}")
else()
	set(BOCA_BINDIR "${BOCA_OUTPUT_DIR}/bin")
	set(BOCA_LIBDIR "${BOCA_OUTPUT_DIR}/lib")
endif()

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${BOCA_BINDIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${BOCA_LIBDIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${BOCA_LIBDIR}")

# Not using $<CONFIG> for this, which needs CMake 3.4
if(MSVC)
	foreach(config IN LISTS BOCA_CONFIGS)
		string(TOUPPER "${config}" name)

		foreach(type RUNTIME LIBRARY ARCHIVE)
			set(CMAKE_${type}_OUTPUT_DIRECTORY_${name} "${dir}/${config}")
		endforeach()
	endforeach()
endif()

# Install folders. Components and scripts are installed to <libdir>/boca.
set(default_includedir include)

if(BOCA_HAIKU)
	set(default_includedir develop/headers)

	if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
		set(CMAKE_INSTALL_PREFIX /system/non-packaged CACHE PATH "Install prefix" FORCE)
	endif()
endif()

# GNUInstallDirs is not used, as it picks lib64 on some systems.
set(CMAKE_INSTALL_LIBDIR     lib                   CACHE STRING "Folder for libraries")
set(CMAKE_INSTALL_INCLUDEDIR ${default_includedir} CACHE STRING "Folder for headers")
