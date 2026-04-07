# openglide

OpenGLide is a Glide to OpenGL wrapper. It emulates a Voodoo board so you can run old Windows Glide games by translating Glide calls into OpenGL.

This is a git mirror of the original CVS

Upstream site:http://openglide.sourceforge.net/


**Dependencies:**

Step 1: Install Xcode command-line tools

You need Xcode command-line tools from Apple in order to install Home Brew. You can install Xcode from the App Store or, when you run the Home Brew install script (step 2), it will install the command-line tools for you.

Step 2: Install Home Brew

Home Brew is the package manager for macOS that makes it easy to install the required packages needed for OpenGlide to compile successfully. You can get it from https://brew.sh or run the following command from a Terminal shell:

/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/master/install.sh)"

Step 3: Install the required packages needed by OpenGlide:

brew install SDL1

**To compile on macOS 10.4 (Mojave) and 10.15 (Catalina):**

1. Download the source code, unzip to your desktop and then cd into the source code folder using Terminal.
2. Run the command: 

./bootstrap

3. Run the command: 

./configure

4. Run the command: 

make install

__If there is an error generated about a missing "features.h" file, you can download the following blank file and place it in your /usr/local/include/ folder. This file is not needed directly by OpenGlide but sometimes the macOS command line tools require it but cannot locate it.__

https://www.dropbox.com/s/ksdw6k4vx6i4ljx/features.h.zip?dl=0

If the build is successful, the resulting libraries are installed to usr/local/lib/:

libglide.so.2
libglide2x.0.dylib
libglide2x.a
libglide2x.dylib
libglide2x.la

These files can remain in your library folder and will be automatically detected by apps such as DOSBox SVN (with Glide patch) or DOSBox-X.

A good way to test the functionality of your OpenGlide library is to download DOSBox-X and enable glide within the configuration/settings. If the OpenGlide library is detected, DOSBox-X will generate two output files called OpenGLid.ini and OpenGLid.log. (the former providing options to adjust the OpenGlide settings)

**To compile on macOS 11 (Big Sur):**

I understand that these instructions should also work on Big Sur. If anyone experiences problems, please contact me by raising an issue. I have a report of the build working by using "sudo make install" for Step 4, and being sure to download the source code to the Desktop first.

---

## macOS arm64 (Apple Silicon) — DOSBox-X Glide passthrough

This branch adds native arm64 support so DOSBox-X can use `libglide2x.dylib` for Glide
passthrough on Apple Silicon Macs. No SDL is required; the library creates its own
NSOpenGLContext window (Metal-backed on Apple Silicon).

### Building libglide2x.dylib

```bash
./bootstrap
./configure --host=aarch64-apple-darwin
make
```

The output library is `.libs/libglide2x.0.dylib`. Copy it (or symlink) to the same
directory as the DOSBox-X executable:

```bash
cp .libs/libglide2x.0.dylib /path/to/dosbox-x/libglide2x.dylib
```

Enable Glide in your DOSBox-X configuration (`dosbox-x.conf`):

```ini
[voodoo]
voodoo_card=software
glide=true
```

### Building GLIDE2X.DLL (Windows guest-side)

The guest-side DLL (`platform/dosbox/glide2x.dll`) is a thin 32-bit Windows DLL that
communicates with DOSBox-X via I/O port 0x600. It must be present inside the Win9x
guest OS (e.g. placed in `C:\Windows\System\`) for Glide games to run.

**Requirements:** `mingw-w64` with i686 target. On macOS with Homebrew:

```bash
brew install mingw-w64
```

**Build:**

```bash
MINGW_LIB=$(i686-w64-mingw32-gcc -print-file-name=crtbegin.o | xargs dirname)
cd /path/to/openglide

i686-w64-mingw32-gcc -m32 -DWIN32 -I. -I./platform/dosbox \
    -c platform/dosbox/dll_entry.c   -o /tmp/dll_entry.o
i686-w64-mingw32-gcc -m32 -DWIN32 -I. -I./platform/dosbox \
    -c platform/dosbox/glidedll.c    -o /tmp/glidedll.o
i686-w64-mingw32-gcc -m32 \
    -c platform/dosbox/vsnprintf_stub.c -o /tmp/vsnprintf_stub.o
i686-w64-mingw32-as --32 \
    platform/dosbox/glide_exports.s  -o /tmp/glide_exports.o

i686-w64-mingw32-gcc -shared -m32 -nostdlib \
    $MINGW_LIB/crtbegin.o \
    /tmp/dll_entry.o /tmp/glidedll.o /tmp/vsnprintf_stub.o /tmp/glide_exports.o \
    $MINGW_LIB/crtend.o \
    -Wl,--add-stdcall-alias \
    -lmingw32 -lkernel32 -luser32 \
    -o platform/dosbox/glide2x.dll
```

Copy `platform/dosbox/glide2x.dll` into the Win9x guest as `C:\Windows\System\glide2x.dll`.

### Debug logging patch

A patch that re-enables verbose logging to `/tmp/openglide.log` (host) and
`C:\glide2x.log` (guest) is saved at `patches/debug-logging.patch`. Apply with:

```bash
git apply patches/debug-logging.patch
```
