BoCA - fre:ac Component Architecture
====================================================================================================
[![Build Status](https://img.shields.io/github/actions/workflow/status/enzo1982/BoCA/verify-build.yml?branch=master)](https://github.com/enzo1982/BoCA/actions?query=workflow%3A%22Verify+build%22+branch%3Amaster) [![Last commit](https://img.shields.io/github/last-commit/enzo1982/BoCA.svg)](https://github.com/enzo1982/BoCA/commits/master) [![License](https://img.shields.io/github/license/enzo1982/BoCA.svg)](https://github.com/enzo1982/BoCA/blob/master/COPYING)

BoCA is the component framework behind the fre:ac audio converter. It provides unified interfaces
for components like encoders, decoders, taggers and extensions as well as code to support
communication between the application and its components.


Contents
--------
The code for the main library can be found in the `runtime` directory with headers in the `include`
folder.

The `components` directory contains various components of different types that can be used with
audio software like fre:ac and also serve as examples on how to implement BoCA components.

The `scripts` directory contains XML scripts that are interpreted by BoCA in order to use various
external command line encoders and decoders.


Installation
------------

BoCA is built using CMake 3.3 or later and is tested with versions up to 4.5.1.

### Linux, *BSD, Solaris, Hurd, Haiku

The following packages must be installed in order to compile BoCA:

- CMake
- the _smooth_ Class Library
- libcdio and libcdio-paranoia development packages (except OpenBSD and Haiku)
- libcdparanoia development package (OpenBSD only)
- libexpat development package
- libpulse development package (Linux only)
- liburiparser development package

After installing these prerequisites, compile and install BoCA with:

    mkdir build && cd build
    cmake -DCMAKE_BUILD_TYPE=Release ..
    make -j8
    sudo make install

Add `-DCMAKE_PREFIX_PATH=<prefix>` if _smooth_ is installed to a non-standard prefix. To uninstall, run
`sudo make uninstall` in the build folder.

### macOS

Use the same commands after installing _smooth_, libcdio and libcdio-paranoia. Building is supported on macOS 10.5.8
Leopard and later using the Xcode Command Line Tools and CMake. To create universal binaries, set
`CMAKE_OSX_ARCHITECTURES` to the architectures _smooth_ was built for, e.g. `-DCMAKE_OSX_ARCHITECTURES="x86_64;arm64"`.

### Windows with MinGW

Windows builds use _smooth_ from its build folder, which needs to be for the same architecture. MinGW builds need a
native Windows CMake, not the MSYS or Cygwin version.

In a MinGW environment (x64, i686 or Arm64), use a separate build folder for each architecture:

    mkdir build-x64 && cd build-x64
    cmake -DCMAKE_BUILD_TYPE=Release -Dsmooth_DIR=<smooth build folder> ..
    make -j8

This creates `bin` and `lib` folders in the build folder, with the components and the BoCA DLL in `bin`. Add
`-DBOCA_OUTPUT_DIR=..` to create them in the source folder instead. You may also choose a different generator, e.g.
`-G Ninja`.

### Windows with Visual Studio

    mkdir build-vs-x64
    cd build-vs-x64
    cmake -G "Visual Studio 17 2022" -A x64 -Dsmooth_DIR=<smooth build folder> ..
    cmake --build . --config Release

The supported architectures and CMake versions are the same as for _smooth_. The solution for use in the IDE is created
in the build folder. Output is written to `[<platform>/]<configuration>`. Add `-DBOCA_OUTPUT_DIR=<folder>` to write the
output to a different folder.

### Build types

- `Release`: optimized for size, stripped and without assertions
- `Debug`: debug information and the `DEBUG` macro
- none (the default): only your own `CFLAGS`, `CXXFLAGS` and `LDFLAGS`

### Options

Pass these as `-D<option>=<value>` when configuring:

- `BOCA_BUNDLED_<library>`: use the bundled (`ON`) or system (`OFF`) `LIBEXPAT`, `LIBURIPARSER`, `LIBXSPF` or `ZLIB`.
  libxspf is bundled by default on all systems, other libraries only on some.
- `BOCA_LEGACY_COMPONENTS`: build components superseded by others, like the AIFF, AU, VOC and WAVE decoders replaced
  by the libsndfile decoder (default `OFF`)
- `BOCA_COREAUDIOCONNECT`: build the encoder using the Windows version of Core Audio through Wine or on Windows on Arm
  (default `ON` if Wine's `winegcc` is found and for MinGW builds for Arm64). The connector program itself is only
  built for x86 and x86-64.
- `BOCA_EXCEPTIONS`: keep C++ exceptions enabled (default `OFF`). RTTI is disabled if _smooth_ was built without it.
- `BOCA_OUTPUT_DIR`: where to create the output folders

Additional targets are `boca` (only the library) and `check` (build and run the tests).

The Core Audio connector can also be built on its own. Use this to build the x86 and x86-64 connectors for Windows on
Arm with the respective compilers, or the 32 bit connector for Wine on x86-64 by adding
`-DCMAKE_C_FLAGS=-m32 -DCMAKE_CXX_FLAGS=-m32`:

    cmake -S components/encoder/coreaudioconnect/connector -B build-connector
    cmake --build build-connector


Using BoCA
----------

On Unix-like systems, `make install` installs a CMake package and a pkg-config file. On Windows, the build folder
contains the CMake package. With CMake, use:

    find_package(BoCA 1.0 REQUIRED)
    target_link_libraries(myapp PRIVATE BoCA::boca)

Set `CMAKE_PREFIX_PATH` or `BoCA_DIR` if BoCA is installed to a non-standard prefix or used from its build folder. With
other build systems, use `pkg-config --cflags --libs boca`.


----------------------------------------------------------------------------------------------------
The official fre:ac homepage: https://www.freac.org/

robert.kausch@freac.org,<br>
Robert Kausch
