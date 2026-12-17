# Code signing, for MinGW builds

if(NOT WIN32 OR MSVC)
	return()
endif()

set(targets boca)
get_property(components GLOBAL PROPERTY BOCA_COMPONENTS)
list(APPEND targets ${components})

if(TARGET boca_encoder_coreaudioconnect_connector)
	list(APPEND targets boca_encoder_coreaudioconnect_connector)
endif()

set(files)

foreach(target IN LISTS targets)
	list(APPEND files "$<TARGET_FILE:${target}>")
endforeach()

add_custom_target(codesign
	COMMAND signtool sign -fd sha1 -tr http://timestamp.digicert.com -td sha1 ${files}
	COMMAND signtool sign -fd sha256 -tr http://timestamp.digicert.com -td sha256 -as ${files}
	VERBATIM)

add_dependencies(codesign ${targets})
