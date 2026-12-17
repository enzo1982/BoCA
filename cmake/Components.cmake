# Functions for building components

# boca_add_module(<target> <source>...)
#
# Adds a library that is loaded at runtime, like components. macOS builds
# create dynamic libraries rather than bundles, as BoCA looks for .dylib files.
function(boca_add_module target)
	if(APPLE)
		add_library(${target} SHARED ${ARGN})
	else()
		add_library(${target} MODULE ${ARGN})
	endif()

	boca_configure_target(${target})

	target_compile_definitions(${target} PRIVATE BOCA_COMPONENT_BUILD)
	target_link_libraries(${target} PRIVATE boca)

	set_target_properties(${target} PROPERTIES PREFIX "" DEFINE_SYMBOL "")
endfunction()

# boca_add_component(<type> <name> [SUPPORT] SOURCES <source>...)
#
# Adds the component boca_<type>_<name>.1.0, which is also the target name
# without the version. SUPPORT adds the headers in include/support, which
# components loading codec libraries at runtime use.
#
# Components are created in the bin folder and installed to <libdir>/boca.
function(boca_add_component type name)
	cmake_parse_arguments(arg "SUPPORT" "" "SOURCES" ${ARGN})

	set(target boca_${type}_${name})

	boca_add_module(${target} ${arg_SOURCES})

	if(arg_SUPPORT)
		target_include_directories(${target} PRIVATE "${PROJECT_SOURCE_DIR}/include/support")
	endif()

	set_target_properties(${target} PROPERTIES
		OUTPUT_NAME              ${target}.${BOCA_VERSION}
		LIBRARY_OUTPUT_DIRECTORY "${BOCA_BINDIR}"
		FOLDER                   components/${type})

	if(APPLE)
		set_target_properties(${target} PROPERTIES INSTALL_NAME_DIR "${CMAKE_INSTALL_NAME_DIR}/boca")
	endif()

	# Install from the folder creating the target, as needed before CMake 3.13.
	if(NOT WIN32)
		install(TARGETS ${target} LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}/boca)
	endif()

	set_property(GLOBAL APPEND PROPERTY BOCA_COMPONENTS ${target})
endfunction()
