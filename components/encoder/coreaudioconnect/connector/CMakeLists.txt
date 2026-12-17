# The Core Audio connector, a Windows program loading Apple's Core Audio DLLs
# for the coreaudioconnect encoder. It is built with Wine on other systems.
#
# The connector can also be built on its own, e.g. the x86 and x86-64 ones used
# on Windows on Arm with the respective compilers, or the 32 bit one with Wine
# on x86-64 using -DCMAKE_C_FLAGS=-m32 -DCMAKE_CXX_FLAGS=-m32:
#
#   cmake -S components/encoder/coreaudioconnect/connector -B build-connector

# The range selects the policies of up to CMake 4.5. Versions before 3.12 only
# see the 3.3, while CMake 4 refuses projects without a maximum of at least 3.5.
cmake_minimum_required(VERSION 3.3...4.5)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	get_filename_component(boca_dir "${CMAKE_CURRENT_SOURCE_DIR}/../../../.." ABSOLUTE)

	set(CMAKE_USER_MAKE_RULES_OVERRIDE "${boca_dir}/cmake/CompilerDefaults.cmake")

	# These need to be known before the compilers are initialized.
	include("${boca_dir}/cmake/ToolchainDefaults.cmake")
endif()

project(BoCA_CoreAudioConnector LANGUAGES C CXX)

if(CMAKE_SOURCE_DIR STREQUAL CMAKE_CURRENT_SOURCE_DIR)
	include("${boca_dir}/cmake/Version.cmake")
	include("${boca_dir}/cmake/Platform.cmake")
	include("${boca_dir}/cmake/Options.cmake")
	include("${boca_dir}/cmake/BuildFlags.cmake")

	if(NOT BOCA_ARCH STREQUAL "x86" AND NOT BOCA_ARCH STREQUAL "x86_64")
		message(FATAL_ERROR "The Core Audio connector can only be built for x86 and x86-64.")
	endif()

	if(NOT WIN32 AND NOT BOCA_WINEGCC)
		message(FATAL_ERROR "Building the Core Audio connector needs winegcc. Set BOCA_WINEGCC to its path.")
	endif()
endif()

set(target boca_encoder_coreaudioconnect_connector)
set(name   boca_encoder_coreaudioconnect)

if(BOCA_ARCH STREQUAL "x86_64")
	set(name ${name}64)
endif()

set(name ${name}.${BOCA_VERSION})

set(sources dllinterface.cpp main.cpp)

set(includes
	"${BOCA_SOURCE_DIR}/include"
	"${BOCA_SOURCE_DIR}/include/support/apple")

if(WIN32)
	add_executable(${target} ${sources})
	boca_configure_target(${target})

	set_target_properties(${target} PROPERTIES OUTPUT_NAME ${name} FOLDER components/encoder)

	target_include_directories(${target} PRIVATE ${includes})
	target_compile_definitions(${target} PRIVATE UNICODE)
	target_link_libraries(${target} PRIVATE ole32 shell32)

	if(NOT MSVC)
		target_compile_options(${target} PRIVATE -Wno-multichar)
	endif()

	return()
endif()

# Building with Wine. winegcc creates the program as <name>.so.
string(TOUPPER "${CMAKE_BUILD_TYPE}" config)
separate_arguments(flags UNIX_COMMAND "${CMAKE_CXX_FLAGS} ${CMAKE_CXX_FLAGS_${config}}")

list(APPEND flags -Wall -Wno-multichar -DUNICODE)

foreach(dir IN LISTS includes)
	list(APPEND flags "-I${dir}")
endforeach()

if(BOCA_ARCH STREQUAL "x86")
	list(APPEND flags -m32)
endif()

if(config STREQUAL "RELEASE")
	list(APPEND flags -s)
endif()

set(libs -lole32 -lshell32)

if(BOCA_LINUX)
	list(APPEND libs -lrt)
endif()

set(output "${BOCA_BINDIR}/${name}")

add_custom_command(OUTPUT "${output}"
	COMMAND "${CMAKE_COMMAND}" -E make_directory "${BOCA_BINDIR}"
	COMMAND "${BOCA_WINEGCC}" ${flags} -o "${output}.so" ${sources} ${libs}
	COMMAND "${CMAKE_COMMAND}" -E rename "${output}.so" "${output}"
	WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
	DEPENDS ${sources} communication.h dllinterface.h
	COMMENT "Building the Core Audio connector using Wine"
	VERBATIM)

add_custom_target(${target} ALL DEPENDS "${output}")

install(FILES "${output}" DESTINATION ${CMAKE_INSTALL_LIBDIR}/boca)
