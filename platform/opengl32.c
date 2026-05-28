/* platform/dosbox/opengl32.c - Guest-side Windows DLL shim */
/* Contains 62 GL function stubs using IPARAM/FPARAM/PPARAM pattern */
/* Mirrors the pattern used in glidedll.c for MiniGL passthrough */

#include "palulib.h"
#include <stddef.h>

/* Scratch page protocol */
#define MINIGL_PORT        0x601u
#define MINIGL_wglCreateContext     0
#define MINIGL_glClear              16
#define MINIGL_glBegin              64
#define MINIGL_glTexImage2D           99
#define MINIGL_glGetString          128
/* ... other dispatch indices ... */

/* Memory management for scratch pages */
static void* memory_base;
static void* memory_ptr;

/* Initialize the DLL */
void Init(void) {
    /* Initialize memory allocation for scratch pages */
}

/* Standard stdcall exported functions */
void __stdcall glClear(unsigned int mask) {
    ARGS(); IPARAM(mask);
    TRIGGER(MINIGL_glClear);
}

void __stdcall wglCreateContext(void) {
    ARGS();
    TRIGGER(MINIGL_wglCreateContext);
}

void __stdcall glTexImage2D(unsigned int target, int level, int internalFormat,
                          int width, int height, int border,
                          unsigned int format, unsigned int type,
                          const void *pixels) {
    ARGS();
    IPARAM(target); IPARAM(level); IPARAM(internalFormat);
    IPARAM(width); IPARAM(height); IPARAM(border);
    IPARAM(format); IPARAM(type);
    PPARAM(pixels);
    TRIGGER(MINIGL_glTexImage2D);
}

/* Macros for argument marshalling */
#define ARGS() memory_ptr = memory_base;
#define IPARAM(i) (*(unsigned int*)memory_ptr++ = i)
#define PPARAM(p) (*(unsigned int*)memory_ptr++ = (unsigned int)(uintptr_t)(p))

/* Return value helper */
unsigned int RetU32(void) {
    return ((unsigned int*)memory_base)[0];
}

/* Export functions for the DLL */
#ifdef BUILD_DOSBOX_MINIGL
void __attribute__((visibility("default"))) glClear(void);
void __attribute__((visibility("default"))) wglCreateContext(void);
void __attribute__((visibility("default"))) glTexImage2D(void);
#endif
