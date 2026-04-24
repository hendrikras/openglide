# MiniGL Passthrough — Design Notes

## Goal

Let Win9x-era OpenGL/MiniGL games (Quake, Quake 2, Half-Life, GLQuake, Messiah
when it uses the opengl32 path, etc.) render through the host's OpenGL context
directly, bypassing the Glide → OpenGL translation layer.

Today: `guest Glide call → libglide3x.dll (port 0x600) → DOSBox-X → libglide3x.dylib (OpenGLide) → OpenGL`

Proposed: `guest GL call → opengl32.dll (port 0x601) → DOSBox-X → host OpenGL`

We keep OpenGLide's window and context management on the host — the guest just
drives it with real GL commands instead of Glide ones.

## Architecture

### Guest-side (Windows 9x)

A replacement `opengl32.dll` cross-compiled with MinGW, living alongside the
existing `glide3x.dll`. Each GL entry point marshals its args into a small
scratch area in guest memory and triggers the host via `outp(0x601, index)`.

- Pointer args (vertex arrays, texture data, string params) are passed as
  guest linear addresses; DOSBox-X reads from them via `MEM_BlockRead32`.
- Return values are written back to a fixed slot in scratch memory, same as
  the Glide path does today.
- State that's pure local — `glGetError()`, `wglGetProcAddress()` — can be
  serviced inside the DLL without a host round-trip.

### DOSBox-X side (`src/hardware/mingl.cpp`)

Mirrors `src/hardware/glide.cpp`:
- Registers I/O port `0x601` (Glide uses `0x600`).
- Dispatch table maps call indices to per-function handlers.
- Each handler reads args from guest memory, calls the host GL function, and
  writes any return value back.
- Uses the same NSOpenGLContext/NSWindow as OpenGLide, so we don't fight over
  the rendering window.

### Host-side (OpenGLide)

The existing window + GL context plumbing (`platform/macos/window.mm`,
`InitialiseOpenGLWindow`, `SwapBuffers`, etc.) is reused verbatim. Add a thin
`MiniGL_Init()` / `MiniGL_Shutdown()` that DOSBox-X can call when the guest
triggers `wglCreateContext` / `wglDeleteContext`.

## Call-surface scope (Phase 1)

Quake 1 / GLQuake uses ~35 GL calls. Implement these first:

- Context/window: `wglCreateContext`, `wglMakeCurrent`, `wglDeleteContext`,
  `wglSwapBuffers`, `wglGetProcAddress`.
- Immediate mode: `glBegin`, `glEnd`, `glVertex{2,3,4}{f,fv}`,
  `glTexCoord{1,2}{f,fv}`, `glColor{3,4}{f,fv,ub,ubv}`.
- Texture: `glGenTextures`, `glBindTexture`, `glDeleteTextures`,
  `glTexImage2D`, `glTexSubImage2D`, `glTexParameter{i,f}`, `glTexEnv{i,f}`.
- State: `glEnable`, `glDisable`, `glBlendFunc`, `glDepthFunc`, `glAlphaFunc`,
  `glShadeModel`, `glCullFace`, `glDepthMask`, `glColorMask`.
- Buffer: `glClear`, `glClearColor`, `glClearDepth`, `glViewport`,
  `glScissor`, `glReadPixels`.
- Matrix: `glMatrixMode`, `glLoadIdentity`, `glPushMatrix`, `glPopMatrix`,
  `glOrtho`, `glFrustum`, `glTranslatef`, `glRotatef`, `glScalef`,
  `glMultMatrixf`, `glLoadMatrixf`.
- Queries: `glGetString`, `glGetIntegerv`, `glGetError`.

## Phase 2: Vertex arrays + extensions

Quake 2 adds `glVertexPointer`, `glColorPointer`, `glTexCoordPointer`,
`glDrawArrays`, `glDrawElements`, plus `GL_ARB_multitexture` via
`glActiveTextureARB` / `glMultiTexCoord2fARB`.

## Phase 3: Batched command buffer

Each guest-side GL call costs one `outp` + one port-trap switch into DOSBox-X.
Quake 1 submits ~5000 immediate-mode calls per frame — per-call overhead will
dominate. Long-term: marshal calls into a shared scratch buffer and flush the
whole batch at `glEnd` / `SwapBuffers`.

## Open questions

- **Context sharing with Glide**: if a game ever mixes Glide and OpenGL in one
  session (unlikely but possible), the window lifetimes need to coordinate.
  Easiest rule: whichever subsystem opened the window owns it until closed.
- **Extensions advertised**: should `glGetString(GL_EXTENSIONS)` return the
  host's string or a filtered subset? Filter, to avoid guest games requesting
  functions we haven't wrapped yet.
- **Threading**: Win9x is cooperatively multitasked and games generally call
  GL from one thread. DOSBox-X is single-threaded at the CPU-emulation layer
  so we inherit that — no locking needed initially.

## Build

Guest DLL: same MinGW toolchain as `glide3x.dll`.

```bash
MINGW_LIB=$HOME/homebrew/Cellar/mingw-w64/13.0.0_2/toolchain-i686/i686-w64-mingw32/lib
cd platform/dosbox
i686-w64-mingw32-gcc -m32 -DWIN32 -nostdlib \
  opengl32.c dll_entry.c vsnprintf_stub.c opengl32_exports.s \
  $MINGW_LIB/crtbegin.o $MINGW_LIB/crtend.o \
  -Wl,--add-stdcall-alias -lmingw32 -lkernel32 -luser32 \
  -o opengl32.dll
```
