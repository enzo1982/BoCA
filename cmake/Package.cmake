# CMake package for projects using BoCA, like fre:ac.
#
# The package is also created in the build folder, so BoCA can be used without
# installing it, which is how it is used on Windows:
#
#   cmake -DBoCA_DIR=<BoCA build folder> ...

set(BOCA_RELEASE ${BOCA_VERSION}.${BOCA_REVISION})

configure_file(cmake/BoCAConfig.cmake.in "${PROJECT_BINARY_DIR}/BoCAConfig.cmake" @ONLY)
configure_file(cmake/BoCAConfigVersion.cmake.in "${PROJECT_BINARY_DIR}/BoCAConfigVersion.cmake" @ONLY)

export(TARGETS boca NAMESPACE BoCA:: FILE "${PROJECT_BINARY_DIR}/BoCATargets.cmake")
