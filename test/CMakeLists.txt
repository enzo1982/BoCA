# Tests, built and run by the check target. picturedata is a stress test for
# manual use.
#
# The tests load the tagger components from the boca folder next to them and
# read the reference data from the data folder here.

set(tests multivalue picturedata protocol remotemetadata)
set(plugins fakemetadata minimalmetadata)

foreach(test IN LISTS tests)
	add_executable(${test} EXCLUDE_FROM_ALL ${test}.cpp)
	boca_configure_target(${test})
	target_link_libraries(${test} PRIVATE boca)

	# smooth defines WinMain on Windows. Unlike MinGW, MSVC does not fall back to
	# it for console programs.
	if(MSVC)
		boca_link_flags(${test} /ENTRY:WinMainCRTStartup)
	endif()
endforeach()

foreach(plugin IN LISTS plugins)
	boca_add_module(${plugin} ${plugin}.cpp)
	set_target_properties(${plugin} PROPERTIES EXCLUDE_FROM_ALL ON)
endforeach()

set_target_properties(${tests} ${plugins} PROPERTIES FOLDER tests)

if(NOT MSVC)
	set_target_properties(${tests} ${plugins} PROPERTIES
		RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
		LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}")
endif()

# Copy the taggers to the boca folder, one at a time before CMake 3.5.
get_property(components GLOBAL PROPERTY BOCA_COMPONENTS)

set(commands COMMAND "${CMAKE_COMMAND}" -E make_directory "$<TARGET_FILE_DIR:multivalue>/boca")

foreach(component IN LISTS components)
	if(component MATCHES "^boca_tagger_")
		list(APPEND commands COMMAND "${CMAKE_COMMAND}" -E copy_if_different
			"$<TARGET_FILE:${component}>" "$<TARGET_FILE_DIR:multivalue>/boca")

		add_dependencies(multivalue ${component})
	endif()
endforeach()

add_custom_command(TARGET multivalue POST_BUILD ${commands} VERBATIM)

set(commands)

foreach(test multivalue protocol remotemetadata)
	list(APPEND commands COMMAND "${CMAKE_COMMAND}"
		"-DTEST=$<TARGET_FILE:${test}>"
		"-DBOCA_DIR=$<TARGET_FILE_DIR:boca>"
		"-DSMOOTH_DIR=$<TARGET_FILE_DIR:smooth::smooth>"
		-P "${PROJECT_SOURCE_DIR}/cmake/RunTest.cmake")
endforeach()

add_custom_target(check ${commands}
	WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
	COMMENT "Running the tests"
	VERBATIM)

add_dependencies(check multivalue protocol remotemetadata ${plugins})
set_target_properties(check PROPERTIES FOLDER tests)
