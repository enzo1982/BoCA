# Installation. Windows builds are used directly from the output folders.
#
# Before CMake 3.13, targets can only be installed by the folder creating them,
# so the library is installed by runtime and the components by the function
# adding them.

if(WIN32)
	return()
endif()

install(DIRECTORY include/boca
	DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
	FILE_PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ
	DIRECTORY_PERMISSIONS OWNER_READ OWNER_WRITE OWNER_EXECUTE GROUP_READ GROUP_EXECUTE WORLD_READ WORLD_EXECUTE)

install(FILES include/boca.h DESTINATION ${CMAKE_INSTALL_INCLUDEDIR})

add_subdirectory(scripts)

# pkg-config file and CMake package for projects using BoCA. Package.cmake
# creates the CMake package.
if(CMAKE_SYSTEM_NAME STREQUAL "FreeBSD")
	set(default libdata/pkgconfig)
else()
	set(default ${CMAKE_INSTALL_LIBDIR}/pkgconfig)
endif()

set(BOCA_INSTALL_PKGCONFIGDIR ${default}                         CACHE STRING "Folder for the pkg-config file")
set(BOCA_INSTALL_CMAKEDIR     ${CMAKE_INSTALL_LIBDIR}/cmake/BoCA CACHE STRING "Folder for the CMake package")

set(BOCA_PC_PREFIX "${CMAKE_INSTALL_PREFIX}")

foreach(dir LIBDIR INCLUDEDIR)
	if(IS_ABSOLUTE "${CMAKE_INSTALL_${dir}}")
		set(BOCA_PC_${dir} "${CMAKE_INSTALL_${dir}}")
	else()
		set(BOCA_PC_${dir} "\${prefix}/${CMAKE_INSTALL_${dir}}")
	endif()
endforeach()

configure_file(cmake/boca.pc.in "${PROJECT_BINARY_DIR}/boca.pc" @ONLY)

install(FILES "${PROJECT_BINARY_DIR}/boca.pc" DESTINATION ${BOCA_INSTALL_PKGCONFIGDIR})

install(EXPORT BoCATargets NAMESPACE BoCA:: DESTINATION ${BOCA_INSTALL_CMAKEDIR})
install(FILES "${PROJECT_BINARY_DIR}/BoCAConfig.cmake"
	      "${PROJECT_BINARY_DIR}/BoCAConfigVersion.cmake"
	DESTINATION ${BOCA_INSTALL_CMAKEDIR})

# Update the linker cache, unless installing to a staging folder
set(run_ldconfig OFF)

if(NOT APPLE AND NOT BOCA_SUNOS AND NOT BOCA_HAIKU)
	set(run_ldconfig ON)

	install(CODE [[
		if("$ENV{DESTDIR}" STREQUAL "" AND EXISTS /sbin/ldconfig)
			execute_process(COMMAND /sbin/ldconfig RESULT_VARIABLE ignored ERROR_QUIET)
		endif()
	]])
endif()

# Uninstallation
configure_file(cmake/Uninstall.cmake.in "${PROJECT_BINARY_DIR}/Uninstall.cmake" @ONLY)

add_custom_target(uninstall
	COMMAND "${CMAKE_COMMAND}" -P "${PROJECT_BINARY_DIR}/Uninstall.cmake"
	VERBATIM)
