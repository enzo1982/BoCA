# CMake build for BoCA v1.0

# The range selects the policies of up to CMake 4.5. Versions before 3.12 only
# see the 3.3, while CMake 4 refuses projects without a maximum of at least 3.5.
cmake_minimum_required(VERSION 3.3...4.5)

set(CMAKE_USER_MAKE_RULES_OVERRIDE "${CMAKE_CURRENT_SOURCE_DIR}/cmake/CompilerDefaults.cmake")

# These need to be known before the compilers are initialized.
include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/ToolchainDefaults.cmake")

project(BoCA LANGUAGES C CXX)

# Show components, bundled libraries and tests in folders in IDEs
set_property(GLOBAL PROPERTY USE_FOLDERS ON)

include(cmake/Version.cmake)
include(cmake/Platform.cmake)
include(cmake/Options.cmake)

find_package(smooth 0.9 REQUIRED)

include(cmake/BuildFlags.cmake)

add_subdirectory(runtime)

include(cmake/Dependencies.cmake)
include(cmake/Components.cmake)
add_subdirectory(components)

add_subdirectory(test)

include(cmake/Package.cmake)
include(cmake/Install.cmake)
include(cmake/MaintainerTargets.cmake)
