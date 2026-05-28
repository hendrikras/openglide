#!/bin/bash
# Build opengl32.dll for Windows 9x guest using MinGW-w64 cross compiler.
# Run this on a Linux/macOS host that has mingw-w64 installed.
#
#   brew install mingw-w64        # macOS
#   apt install mingw-w64         # Debian/Ubuntu

set -e

CC=${CC:-i686-w64-mingw32-gcc}
DLLTOOL=${DLLTOOL:-i686-w64-mingw32-dlltool}

echo "Compiler: $CC"
$CC --version | head -1

# Build the DLL with stdcall exports described in the .def file.
# MinGW gcc recognises the _name@NN decorations directly when given
# the .def file; no separate .lib is required for the DLL itself.
$CC -shared -O2 -s \
    -o opengl32.dll \
    -nostdlib -e _DllMain@12 -Wl,-u,_GetModuleHandleA@4 \
    -Wl,--subsystem,windows \
    -Wl,--enable-stdcall-fixup \
    -Wl,--add-stdcall-alias \
    opengl32.c \
    -lkernel32 -luser32

echo "Built: opengl32.dll"
ls -la opengl32.dll

# Optional: create an import library (.lib) for tools that need it.
# $DLLTOOL -D opengl32.dll -d opengl32.def -l opengl32.lib
