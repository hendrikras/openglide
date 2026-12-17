/* opengl32.c — MiniGL passthrough shim for Windows 9x guests.
 *
 * Each exported entry point writes its args to a shared scratch page obtained
 * from DOSBox-X at DLL load, then triggers the host via outp(0x603, INDEX).
 * The host (DOSBox-X + libglide3x.dylib) unpacks the args and calls the
 * matching native OpenGL function.
 */

#include <stdarg.h>
#include <stddef.h>

#include "minigl_proto.h"

/* ---- Trace: disabled ----------------------------------------------------- */
#define TRACE(id) ((void)0)

/* ---- Minimal Windows types (avoid <windows.h> dllimport trouble) -------- */
typedef unsigned int   UINT;
typedef unsigned long  DWORD;
typedef unsigned short WORD;
typedef unsigned char  BYTE;
typedef unsigned long  ULONG_PTR;
typedef int            BOOL;
typedef void*          HDC;
typedef void*          HGLRC;
typedef const char*    LPCSTR;
typedef void*          PROC;
typedef void*          HANDLE;
typedef long           LONG;

#define WINAPI      __stdcall
#define FALSE       0
#define TRUE        1

/* Export all OpenGL entry points so the game can resolve imports without DEF file */
#define MINGL_EXPORT __declspec(dllexport)

/* ---- Inline I/O port primitives ----------------------------------------- */
static __inline void minigl_outp(unsigned short port, unsigned char val)
{
    __asm__ __volatile__ ("outb %b0, %w1" : : "a"(val), "Nd"(port));
}
static __inline unsigned char minigl_inp(unsigned short port)
{
    unsigned char v;
    __asm__ __volatile__ ("inb %w1, %b0" : "=a"(v) : "Nd"(port));
    return v;
}

/* Scratch obtained at fixed segment 0x3000 (matches DOSBox-X host). */
#define MINIGL_SEGMENT 0x3000u

static void  *memory    = NULL;
static short  mglport   = 0x603;
static int    initialised = 0;

#define SCRATCH_SIZE  1024        /* DWORDs */

/* Safe scratch — uses plain DS memory access without segment override.
 * Setting ES selector 0x0020 causes GPF in hw.dll context (GDT/LDT issue).
 * DS normally has base 0 in ring-3 Win98, so plain (%[addr]) works. */
static void safe_scratch_write4(unsigned long offset, unsigned long v)
{
    if (offset < SCRATCH_SIZE) {
        unsigned long addr = ((unsigned long)memory) + offset * 4;
        __asm__ __volatile__ (
            "mov %[val], (%[addr])\n"
            : : [addr]"r"(addr), [val]"r"(v) : "memory"
        );
    }
}

static unsigned long safe_scratch_read4(unsigned long offset)
{
    if (offset < SCRATCH_SIZE) {
        unsigned long addr = ((unsigned long)memory) + offset * 4;
        unsigned long ret;
        __asm__ __volatile__ (
            "mov (%[addr]), %[ret]\n"
            : [ret]"=r"(ret) : [addr]"r"(addr) : "memory"
        );
        return ret;
    }
    return 0;
}

/* Parameter marshaling. Start writing at index 1; index 0 is return slot. */
#define ARGS() do { \
    if (!initialised) MiniGL_Init(); \
} while(0); unsigned long p_idx = 1; safe_scratch_write4(0, 0)

#define IPARAM(x) do { safe_scratch_write4(p_idx, (unsigned long)(x)); p_idx++; } while(0)
#define FPARAM(x) do { \
    union { float f; unsigned long u; } _u; \
    _u.f = (float)(x); \
    safe_scratch_write4(p_idx, _u.u); \
    p_idx++; \
} while(0)
#define PPARAM(x) do { safe_scratch_write4(p_idx, (unsigned long)(ULONG_PTR)(x)); p_idx++; } while(0)

/* Helpers ------------------------------------------------------------------*/
static __inline void TRIGGER(int idx) { minigl_outp(mglport, (unsigned char)idx); }

static __inline DWORD RetU32(void) {
    /* Read 32-bit return value from port 0x603 */
    unsigned long ret;
    __asm__ __volatile__ (
        "mov $0x603, %%edx\n"
        "in %%dx, %%eax\n"
        : "=a"(ret) : : "edx"
    );
    return ret;
}

/* ---- Simple string helpers (avoid msvcrt dependency) ---------------------- */
static int minigl_strcmp(const char *a, const char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *(unsigned char*)a - *(unsigned char*)b;
}

/* ---- Kernel32 imports (basic, for module patching) ------------------------- */
extern void* __stdcall GetModuleHandleA(const char*);
extern void* __stdcall GetProcAddress(void*, const char*);
extern long __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*);
extern void* __stdcall LoadLibraryA(const char*);
extern int __stdcall IsBadReadPtr(const void*, unsigned long);

static int MiniGL_Init(void)
{
    unsigned long old_prot = 0;
    memory = (void *)((unsigned long)MINIGL_SEGMENT << 4);
    if (memory) {
        VirtualProtect(memory, 4096, 0x40 /* PAGE_EXECUTE_READWRITE */, &old_prot);
    }
    initialised = 1;
    return 1;
}

/* ---- ADVAPI32 imports (ICD registry self-registration) -------------------- */
extern long __stdcall RegCreateKeyExA(unsigned long, const char*, unsigned long,
    char*, unsigned long, unsigned long, void*, unsigned long*, unsigned long*);
extern long __stdcall RegSetValueExA(unsigned long, const char*, unsigned long,
    unsigned long, const unsigned char*, unsigned long);
extern long __stdcall RegCloseKey(unsigned long);

/* ---- ICD Registry Self-Registration -------------------------------------- */
static void RegisterAsICD(void)
{
    const char *keyPath = "Software\\Microsoft\\Windows\\CurrentVersion\\OpenGL\\Drivers";
    unsigned long hKey = 0;
    long ret = RegCreateKeyExA(0x80000002UL, keyPath, 0, NULL, 0, 0xF003F, NULL, &hKey, NULL);
    if (ret != 0) { TRACE(0xFB); return; }
    TRACE(0xFC);

    unsigned long one = 1;
    RegSetValueExA(hKey, "minigl32.dll", 0, 4, (const unsigned char*)&one, 4);
    TRACE(0xFD);

    RegSetValueExA(hKey, "opengl32.dll", 0, 4, (const unsigned char*)&one, 4);
    TRACE(0xFE);

    RegCloseKey(hKey);
}

/* Forward declarations of our GDI32-replacement wgl functions */
extern int WINAPI wglDescribePixelFormat(HDC, int, UINT, void*);
extern BOOL WINAPI wglSetPixelFormat(HDC, int, const void*);
extern int WINAPI wglChoosePixelFormat(HDC, const void*);
extern int WINAPI wglSwapBuffers(HDC);

/* ---- Scan for GDI32 function pointers in process memory, patch them ----- */
static void PatchIAT_GDI32(void)
{
    void* hGDI = LoadLibraryA("GDI32.dll");
    if (!hGDI) { TRACE(0xD1); return; }
    
    /* Target addresses: GDI32 functions that we intercept */
    DWORD targets[4];
    DWORD patches[4];
    targets[0] = (DWORD)(ULONG_PTR)GetProcAddress(hGDI, "DescribePixelFormat");
    targets[1] = (DWORD)(ULONG_PTR)GetProcAddress(hGDI, "SetPixelFormat");
    targets[2] = (DWORD)(ULONG_PTR)GetProcAddress(hGDI, "ChoosePixelFormat");
    targets[3] = (DWORD)(ULONG_PTR)GetProcAddress(hGDI, "SwapBuffers");
    patches[0] = (DWORD)(ULONG_PTR)wglDescribePixelFormat;
    patches[1] = (DWORD)(ULONG_PTR)wglSetPixelFormat;
    patches[2] = (DWORD)(ULONG_PTR)wglChoosePixelFormat;
    patches[3] = (DWORD)(ULONG_PTR)wglSwapBuffers;
    
    unsigned long oldProt = 0;
    unsigned char *scan = (unsigned char*)0x00400000;
    unsigned char *end  = (unsigned char*)0x02000000;
    
    while (scan < end) {
        if (IsBadReadPtr(scan, 4)) {
            scan += 0x1000;
            continue;
        }
        unsigned long val = *(unsigned long*)scan;
        for (int k = 0; k < 4; k++) {
            if (val == targets[k]) {
                TRACE(0x4A + k);
                if (VirtualProtect(scan, 4, 0x04, &oldProt)) {
                    *(unsigned long*)scan = patches[k];
                    VirtualProtect(scan, 4, oldProt, &oldProt);
                }
                break;
            }
        }
        scan += 4;
    }
    TRACE(0xD0);
}

/* --- wgl / lifecycle ------------------------------------------------------*/

MINGL_EXPORT HGLRC WINAPI wglCreateContext(HDC hdc)
{
    TRACE(0x10);
    if (!initialised && !MiniGL_Init()) return NULL;
    TRACE(0x1A);
    (void)hdc;
    /* ARGS() skipped — no scratch access needed; wglCreateContext reads nothing */
    TRACE(0x1B);
    TRIGGER(MINIGL_wglCreateContext);
    TRACE(0x1C);
    return (HGLRC)(ULONG_PTR)RetU32();
}

MINGL_EXPORT BOOL WINAPI wglMakeCurrent(HDC hdc, HGLRC hglrc)
{
    TRACE(0x11);
    (void)hdc;
    ARGS(); IPARAM((ULONG_PTR)hglrc);
    TRIGGER(MINIGL_wglMakeCurrent);
    return (BOOL)RetU32();
}

MINGL_EXPORT BOOL WINAPI wglDeleteContext(HGLRC hglrc)
{
    TRACE(0x12);
    ARGS(); IPARAM((ULONG_PTR)hglrc);
    TRIGGER(MINIGL_wglDeleteContext);
    return (BOOL)RetU32();
}

/* ---- Extensions stubs (called via wglGetProcAddress) --------------------- */
MINGL_EXPORT void __stdcall glActiveTexture(unsigned int texture)
{
    ARGS(); IPARAM(texture);
    TRIGGER(132);
}

MINGL_EXPORT void __stdcall glClientActiveTexture(unsigned int texture)
{
    ARGS(); IPARAM(texture);
    TRIGGER(133);
}

MINGL_EXPORT void __stdcall glMultiTexCoord2f(unsigned int texture, float s, float t)
{
    ARGS(); IPARAM(texture); FPARAM(s); FPARAM(t);
    TRIGGER(134);
}

MINGL_EXPORT void __stdcall glLockArraysEXT(int first, int count)
{
    ARGS(); IPARAM(first); IPARAM(count);
    TRIGGER(135);
}

MINGL_EXPORT void __stdcall glUnlockArraysEXT(void)
{
    ARGS();
    TRIGGER(136);
}

MINGL_EXPORT void __stdcall glBlendEquation(unsigned int mode)
{
    ARGS(); IPARAM(mode);
    TRIGGER(137);
}

MINGL_EXPORT HGLRC WINAPI wglGetCurrentContext(void) { TRACE(0x14); return (HGLRC)0x1; } /* single context hack */
MINGL_EXPORT HDC   WINAPI wglGetCurrentDC(void)      { TRACE(0x15); return (HDC)0x1; }

MINGL_EXPORT BOOL WINAPI wglShareLists(HGLRC hglrc1, HGLRC hglrc2) {
    (void)hglrc1; (void)hglrc2;
    return FALSE;
}

MINGL_EXPORT BOOL WINAPI wglCopyContext(HGLRC hglrcSrc, HGLRC hglrcDst, UINT mask) {
    (void)hglrcSrc; (void)hglrcDst; (void)mask;
    return FALSE;
}

MINGL_EXPORT BOOL WINAPI wglUseFontBitmapsA(HDC hdc, DWORD first, DWORD count, DWORD listBase) {
    (void)hdc; (void)first; (void)count; (void)listBase;
    return FALSE;
}

MINGL_EXPORT BOOL WINAPI wglUseFontBitmapsW(HDC hdc, DWORD first, DWORD count, DWORD listBase) {
    (void)hdc; (void)first; (void)count; (void)listBase;
    return FALSE;
}

MINGL_EXPORT int WINAPI wglChoosePixelFormat(HDC hdc, const void *ppfd) {
    (void)hdc; (void)ppfd;
    return 1;
}
MINGL_EXPORT BOOL WINAPI wglSetPixelFormat(HDC hdc, int format, const void *ppfd) {
    (void)hdc; (void)format; (void)ppfd;
    return TRUE;
}
MINGL_EXPORT int WINAPI wglGetPixelFormat(HDC hdc) { (void)hdc; TRACE(0x33); return 1; }
MINGL_EXPORT int WINAPI wglDescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, void *ppfd) {
    (void)hdc;
    if (iPixelFormat == 0) return 2;
    if (ppfd && nBytes >= 40) {
        WORD *pw = (WORD*)ppfd;
        DWORD *pd = (DWORD*)ppfd;
        BYTE *pb = (BYTE*)ppfd;
        int i;
        for (i = 0; i < 40; i++) pb[i] = 0;
        pw[0] = 40; /* nSize */
        pw[1] = 1;  /* nVersion */
        /* PFD_DOUBLEBUFFER | PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_GENERIC_FORMAT */
        pd[1] = 0x0025;
        pb[8] = 0;  /* iPixelType: PFD_TYPE_RGBA */
        if (iPixelFormat == 1) {
            pb[9] = 32; /* cColorBits */
            pb[10] = 8; /* cRedBits */
            pb[11] = 16;/* cRedShift */
            pb[12] = 8; /* cGreenBits */
            pb[13] = 8; /* cGreenShift */
            pb[14] = 8; /* cBlueBits */
            pb[15] = 0; /* cBlueShift */
            pb[16] = 8; /* cAlphaBits */
            pb[17] = 24;/* cAlphaShift */
        } else {
            pb[9] = 16; /* cColorBits */
            pb[10] = 5; /* cRedBits */
            pb[11] = 11;/* cRedShift */
            pb[12] = 6; /* cGreenBits */
            pb[13] = 5; /* cGreenShift */
            pb[14] = 5; /* cBlueBits */
            pb[15] = 0; /* cBlueShift */
            pb[16] = 0; /* cAlphaBits */
        }
        pb[23] = 24;/* cDepthBits */
        pb[24] = 8; /* cStencilBits */
    }
    return 2;
}

MINGL_EXPORT int WINAPI wglSwapBuffers(HDC hdc)
{
    (void)hdc;
    ARGS();
    TRIGGER(MINIGL_wglSwapBuffers);
    return (int)RetU32();
}

/* --- GL / rendering -------------------------------------------------------*/

MINGL_EXPORT void __stdcall glClear(unsigned int mask) { ARGS(); IPARAM(mask); TRIGGER(MINIGL_glClear); }
MINGL_EXPORT void __stdcall glClearColor(float r, float g, float b, float a) { ARGS(); FPARAM(r); FPARAM(g); FPARAM(b); FPARAM(a); TRIGGER(MINIGL_glClearColor); }
MINGL_EXPORT void __stdcall glClearDepth(double depth) { ARGS(); FPARAM((float)depth); TRIGGER(MINIGL_glClearDepth); }
MINGL_EXPORT void __stdcall glDepthRange(double n, double f) { ARGS(); FPARAM((float)n); FPARAM((float)f); TRIGGER(MINIGL_glDepthRange); }
MINGL_EXPORT void __stdcall glViewport(int x, int y, int w, int h) { ARGS(); IPARAM(x); IPARAM(y); IPARAM(w); IPARAM(h); TRIGGER(MINIGL_glViewport); }
MINGL_EXPORT void __stdcall glEnable(unsigned int cap) { ARGS(); IPARAM(cap); TRIGGER(MINIGL_glEnable); }
MINGL_EXPORT void __stdcall glDisable(unsigned int cap) { ARGS(); IPARAM(cap); TRIGGER(MINIGL_glDisable); }
MINGL_EXPORT void __stdcall glBlendFunc(unsigned int s, unsigned int d) { ARGS(); IPARAM(s); IPARAM(d); TRIGGER(MINIGL_glBlendFunc); }
MINGL_EXPORT void __stdcall glDepthFunc(unsigned int fn) { ARGS(); IPARAM(fn); TRIGGER(MINIGL_glDepthFunc); }
MINGL_EXPORT void __stdcall glDepthMask(unsigned char flag) { ARGS(); IPARAM(flag); TRIGGER(MINIGL_glDepthMask); }
MINGL_EXPORT void __stdcall glAlphaFunc(unsigned int fn, float ref) { ARGS(); IPARAM(fn); FPARAM(ref); TRIGGER(MINIGL_glAlphaFunc); }
MINGL_EXPORT void __stdcall glCullFace(unsigned int mode) { ARGS(); IPARAM(mode); TRIGGER(MINIGL_glCullFace); }
MINGL_EXPORT void __stdcall glShadeModel(unsigned int mode) { ARGS(); IPARAM(mode); TRIGGER(MINIGL_glShadeModel); }
MINGL_EXPORT void __stdcall glColorMask(unsigned char r, unsigned char g, unsigned char b, unsigned char a) { ARGS(); IPARAM(r); IPARAM(g); IPARAM(b); IPARAM(a); TRIGGER(MINIGL_glColorMask); }
MINGL_EXPORT void __stdcall glScissor(int x, int y, int w, int h) { ARGS(); IPARAM(x); IPARAM(y); IPARAM(w); IPARAM(h); TRIGGER(MINIGL_glScissor); }

MINGL_EXPORT void __stdcall glMatrixMode(unsigned int mode) { ARGS(); IPARAM(mode); TRIGGER(MINIGL_glMatrixMode); }
MINGL_EXPORT void __stdcall glLoadIdentity(void) { ARGS(); TRIGGER(MINIGL_glLoadIdentity); }
MINGL_EXPORT void __stdcall glPushMatrix(void) { ARGS(); TRIGGER(MINIGL_glPushMatrix); }
MINGL_EXPORT void __stdcall glPopMatrix(void) { ARGS(); TRIGGER(MINIGL_glPopMatrix); }
MINGL_EXPORT void __stdcall glOrtho(double l, double r, double b, double t, double n, double f) { ARGS(); FPARAM((float)l); FPARAM((float)r); FPARAM((float)b); FPARAM((float)t); FPARAM((float)n); FPARAM((float)f); TRIGGER(MINIGL_glOrtho); }
MINGL_EXPORT void __stdcall glFrustum(double l, double r, double b, double t, double n, double f) { ARGS(); FPARAM((float)l); FPARAM((float)r); FPARAM((float)b); FPARAM((float)t); FPARAM((float)n); FPARAM((float)f); TRIGGER(MINIGL_glFrustum); }
MINGL_EXPORT void __stdcall glTranslatef(float x, float y, float z) { ARGS(); FPARAM(x); FPARAM(y); FPARAM(z); TRIGGER(MINIGL_glTranslatef); }
MINGL_EXPORT void __stdcall glRotatef(float a, float x, float y, float z) { ARGS(); FPARAM(a); FPARAM(x); FPARAM(y); FPARAM(z); TRIGGER(MINIGL_glRotatef); }
MINGL_EXPORT void __stdcall glScalef(float x, float y, float z) { ARGS(); FPARAM(x); FPARAM(y); FPARAM(z); TRIGGER(MINIGL_glScalef); }
MINGL_EXPORT void __stdcall glLoadMatrixf(const float *m) { 
    ARGS(); 
    FPARAM(m[0]); FPARAM(m[1]); FPARAM(m[2]); FPARAM(m[3]);
    FPARAM(m[4]); FPARAM(m[5]); FPARAM(m[6]); FPARAM(m[7]);
    FPARAM(m[8]); FPARAM(m[9]); FPARAM(m[10]); FPARAM(m[11]);
    FPARAM(m[12]); FPARAM(m[13]); FPARAM(m[14]); FPARAM(m[15]);
    TRIGGER(MINIGL_glLoadMatrixf); 
}
MINGL_EXPORT void __stdcall glMultMatrixf(const float *m) { 
    ARGS(); 
    FPARAM(m[0]); FPARAM(m[1]); FPARAM(m[2]); FPARAM(m[3]);
    FPARAM(m[4]); FPARAM(m[5]); FPARAM(m[6]); FPARAM(m[7]);
    FPARAM(m[8]); FPARAM(m[9]); FPARAM(m[10]); FPARAM(m[11]);
    FPARAM(m[12]); FPARAM(m[13]); FPARAM(m[14]); FPARAM(m[15]);
    TRIGGER(MINIGL_glMultMatrixf); 
}

MINGL_EXPORT void __stdcall glBegin(unsigned int mode) { ARGS(); IPARAM(mode); TRIGGER(MINIGL_glBegin); }
MINGL_EXPORT void __stdcall glEnd(void) { ARGS(); TRIGGER(MINIGL_glEnd); }
MINGL_EXPORT void __stdcall glVertex2f(float x, float y) { ARGS(); FPARAM(x); FPARAM(y); TRIGGER(MINIGL_glVertex2f); }
MINGL_EXPORT void __stdcall glVertex3f(float x, float y, float z) { ARGS(); FPARAM(x); FPARAM(y); FPARAM(z); TRIGGER(MINIGL_glVertex3f); }
MINGL_EXPORT void __stdcall glVertex3fv(const float *v) {
    ARGS();
    FPARAM(v[0]); FPARAM(v[1]); FPARAM(v[2]);
    TRIGGER(MINIGL_glVertex3f);
}
MINGL_EXPORT void __stdcall glTexCoord2f(float s, float t) { ARGS(); FPARAM(s); FPARAM(t); TRIGGER(MINIGL_glTexCoord2f); }
MINGL_EXPORT void __stdcall glTexCoord2fv(const float *v) {
    ARGS();
    FPARAM(v[0]); FPARAM(v[1]);
    TRIGGER(MINIGL_glTexCoord2f);
}
MINGL_EXPORT void __stdcall glColor3f(float r, float g, float b) { ARGS(); FPARAM(r); FPARAM(g); FPARAM(b); TRIGGER(MINIGL_glColor3f); }
MINGL_EXPORT void __stdcall glColor4f(float r, float g, float b, float a) { ARGS(); FPARAM(r); FPARAM(g); FPARAM(b); FPARAM(a); TRIGGER(MINIGL_glColor4f); }
MINGL_EXPORT void __stdcall glColor3ubv(const unsigned char *v) {
    ARGS();
    FPARAM((float)v[0] * (1.0f / 255.0f));
    FPARAM((float)v[1] * (1.0f / 255.0f));
    FPARAM((float)v[2] * (1.0f / 255.0f));
    TRIGGER(MINIGL_glColor3f);
}
MINGL_EXPORT void __stdcall glColor4ubv(const unsigned char *v) {
    ARGS();
    FPARAM((float)v[0] * (1.0f / 255.0f));
    FPARAM((float)v[1] * (1.0f / 255.0f));
    FPARAM((float)v[2] * (1.0f / 255.0f));
    FPARAM((float)v[3] * (1.0f / 255.0f));
    TRIGGER(MINIGL_glColor4f);
}
MINGL_EXPORT void __stdcall glNormal3f(float x, float y, float z) { ARGS(); FPARAM(x); FPARAM(y); FPARAM(z); TRIGGER(MINIGL_glNormal3f); }
MINGL_EXPORT void __stdcall glNormal3fv(const float *v) {
    ARGS();
    FPARAM(v[0]); FPARAM(v[1]); FPARAM(v[2]);
    TRIGGER(MINIGL_glNormal3f);
}

MINGL_EXPORT void __stdcall glGenTextures(int n, unsigned int *out) { ARGS(); IPARAM(n); PPARAM(out); TRIGGER(MINIGL_glGenTextures); }
MINGL_EXPORT void __stdcall glDeleteTextures(int n, const unsigned int *ids) { ARGS(); IPARAM(n); PPARAM(ids); TRIGGER(MINIGL_glDeleteTextures); }
MINGL_EXPORT void __stdcall glBindTexture(unsigned int target, unsigned int tex) { ARGS(); IPARAM(target); IPARAM(tex); TRIGGER(MINIGL_glBindTexture); }
MINGL_EXPORT void __stdcall glTexImage2D(unsigned int tgt, int lv, int ifmt, int w, int h, int bdr, unsigned int fmt, unsigned int type, const void *pix) { ARGS(); IPARAM(tgt); IPARAM(lv); IPARAM(ifmt); IPARAM(w); IPARAM(h); IPARAM(bdr); IPARAM(fmt); IPARAM(type); PPARAM(pix); TRIGGER(MINIGL_glTexImage2D); }
MINGL_EXPORT void __stdcall glTexSubImage2D(unsigned int tgt, int lv, int x, int y, int w, int h, unsigned int fmt, unsigned int type, const void *pix) { ARGS(); IPARAM(tgt); IPARAM(lv); IPARAM(x); IPARAM(y); IPARAM(w); IPARAM(h); IPARAM(fmt); IPARAM(type); PPARAM(pix); TRIGGER(MINIGL_glTexSubImage2D); }
MINGL_EXPORT void __stdcall glTexParameteri(unsigned int t, unsigned int p, int v) { ARGS(); IPARAM(t); IPARAM(p); IPARAM(v); TRIGGER(MINIGL_glTexParameteri); }
MINGL_EXPORT void __stdcall glTexParameterf(unsigned int t, unsigned int p, float v) { ARGS(); IPARAM(t); IPARAM(p); FPARAM(v); TRIGGER(MINIGL_glTexParameterf); }
MINGL_EXPORT void __stdcall glTexEnvi(unsigned int t, unsigned int p, int v) { ARGS(); IPARAM(t); IPARAM(p); IPARAM(v); TRIGGER(MINIGL_glTexEnvi); }
MINGL_EXPORT void __stdcall glTexEnvf(unsigned int t, unsigned int p, float v) { ARGS(); IPARAM(t); IPARAM(p); FPARAM(v); TRIGGER(MINIGL_glTexEnvf); }

/* Bypassed/hardcoded getters to avoid thread context issues and port overhead */
MINGL_EXPORT const unsigned char * __stdcall glGetString(unsigned int name)
{
    TRACE(0x20);
    switch (name) {
    case 0x1F00: /* GL_VENDOR */
        return (const unsigned char *)"3dfx Interactive Inc.";
    case 0x1F01: /* GL_RENDERER */
        return (const unsigned char *)"3dfx Interactive Voodoo2";
    case 0x1F02: /* GL_VERSION */
        return (const unsigned char *)"1.1.0";
    case 0x1F03: /* GL_EXTENSIONS */
        return (const unsigned char *)"GL_ARB_multitexture GL_EXT_compiled_vertex_array";
    default:
        return (const unsigned char *)"";
    }
}

MINGL_EXPORT void __stdcall glGetIntegerv(unsigned int pname, int *out)
{
    TRACE(0x21);
    if (out) {
        switch (pname) {
        case 0x0D33: /* GL_MAX_TEXTURE_SIZE */
            out[0] = 2048;
            break;
        case 0x84E8: /* GL_MAX_TEXTURE_UNITS */
            out[0] = 2;
            break;
        case 0x8869: /* GL_MAX_VERTEX_ATTRIBS */
            out[0] = 16;
            break;
        case 0x84FD: /* GL_MAX_TEXTURE_IMAGE_UNITS */
            out[0] = 16;
            break;
        case 0x84EE: /* GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS */
            out[0] = 16;
            break;
        case 0x0D32: /* GL_MAX_CLIP_PLANES */
            out[0] = 6;
            break;
        case 0x0B21: /* GL_STENCIL_BITS */
            out[0] = 8;
            break;
        case 0x0D1A: /* GL_ALPHA_BITS */
            out[0] = 8;
            break;
        case 0x0D1B: /* GL_DEPTH_BITS */
            out[0] = 24;
            break;
        case 0x0B24: /* GL_GREEN_BITS */
            out[0] = 8;
            break;
        case 0x0B23: /* GL_RED_BITS */
            out[0] = 8;
            break;
        case 0x0B22: /* GL_BLUE_BITS */
            out[0] = 8;
            break;
        case 0x84FF: /* GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT */
            out[0] = 16;
            break;
        case 0x0D30: /* GL_MAX_EVAL_ORDER */
            out[0] = 30;
            break;
        case 0x0D31: /* GL_MAX_LIGHTS */
            out[0] = 8;
            break;
        case 0x0D34: /* GL_MAX_VIEWPORT_DIMS */
            out[0] = 2048;
            out[1] = 2048;
            break;
        case 0x0BA2: /* GL_VIEWPORT */
            out[0] = 0;
            out[1] = 0;
            out[2] = 640;
            out[3] = 480;
            break;
        case 0x0C10: /* GL_SCISSOR_BOX */
            out[0] = 0;
            out[1] = 0;
            out[2] = 640;
            out[3] = 480;
            break;
        case 0x0B20: /* GL_SAMPLE_BUFFERS_ARB? no, GL_AUX_BUFFERS */
            out[0] = 0;
            break;
        default:
            out[0] = 0;
            break;
        }
    }
}

MINGL_EXPORT void __stdcall glGetFloatv(unsigned int pname, float *out)
{
    TRACE(0x22);
    if (out) {
        switch (pname) {
        case 0x0D33: /* GL_MAX_TEXTURE_SIZE */
            out[0] = 2048.0f;
            break;
        case 0x0BA2: /* GL_VIEWPORT */
            out[0] = 0.0f;
            out[1] = 0.0f;
            out[2] = 640.0f;
            out[3] = 480.0f;
            break;
        case 0x0BA6: /* GL_MODELVIEW_MATRIX */
        case 0x0BA7: /* GL_PROJECTION_MATRIX */
        case 0x0BA8: /* GL_TEXTURE_MATRIX */
            ARGS(); IPARAM(pname); PPARAM(out); TRIGGER(MINIGL_glGetFloatv);
            break;
        case 0x0BAA: /* legacy typo alias */
            for (int i = 0; i < 16; i++) out[i] = (i % 5 == 0) ? 1.0f : 0.0f;
            break;
        default:
            out[0] = 0.0f;
            break;
        }
    }
}

MINGL_EXPORT unsigned int __stdcall glGetError(void)
{
    ARGS();
    TRIGGER(MINIGL_glGetError);
    return RetU32();
}

MINGL_EXPORT void __stdcall glFinish(void)                     { ARGS(); TRIGGER(MINIGL_glFinish); }
MINGL_EXPORT void __stdcall glFlush(void)                      { ARGS(); TRIGGER(MINIGL_glFlush);  }

MINGL_EXPORT void __stdcall glReadPixels(int x, int y, int w, int h, unsigned int fmt,
                            unsigned int type, void *out)
{
    ARGS();
    IPARAM(x); IPARAM(y); IPARAM(w); IPARAM(h); IPARAM(fmt); IPARAM(type); PPARAM(out);
    TRIGGER(MINIGL_glReadPixels);
}

MINGL_EXPORT void __stdcall glPolygonMode(unsigned int f, unsigned int m)   { ARGS(); IPARAM(f);IPARAM(m);        TRIGGER(MINIGL_glPolygonMode);   }
MINGL_EXPORT void __stdcall glPolygonOffset(float f, float u)               { ARGS(); FPARAM(f);FPARAM(u);        TRIGGER(MINIGL_glPolygonOffset); }
MINGL_EXPORT void __stdcall glHint(unsigned int t, unsigned int m)          { ARGS(); IPARAM(t);IPARAM(m);        TRIGGER(MINIGL_glHint);          }
MINGL_EXPORT void __stdcall glPixelStorei(unsigned int p, int v)            { ARGS(); IPARAM(p);IPARAM(v);        TRIGGER(MINIGL_glPixelStorei);   }
MINGL_EXPORT void __stdcall glFogi(unsigned int p, int v)                   { ARGS(); IPARAM(p);IPARAM(v);        TRIGGER(MINIGL_glFogi);          }
MINGL_EXPORT void __stdcall glFogf(unsigned int p, float v)                 { ARGS(); IPARAM(p);FPARAM(v);        TRIGGER(MINIGL_glFogf);          }
MINGL_EXPORT void __stdcall glFogfv(unsigned int p, const float *v)         { ARGS(); IPARAM(p);PPARAM(v);        TRIGGER(MINIGL_glFogfv);         }
MINGL_EXPORT void __stdcall glFogiv(unsigned int p, const int *v)           { ARGS(); IPARAM(p);PPARAM(v);        TRIGGER(MINIGL_glFogiv);         }

MINGL_EXPORT PROC WINAPI wglGetProcAddress(LPCSTR name)
{
    TRACE(0x13);
    if (!name) return NULL;

    /* Extensions & aliases */
    if (minigl_strcmp(name, "glActiveTexture") == 0 || minigl_strcmp(name, "glActiveTextureARB") == 0 || minigl_strcmp(name, "glSelectTextureSGIS") == 0) return (PROC)glActiveTexture;
    if (minigl_strcmp(name, "glClientActiveTexture") == 0 || minigl_strcmp(name, "glClientActiveTextureARB") == 0) return (PROC)glClientActiveTexture;
    if (minigl_strcmp(name, "glMultiTexCoord2f") == 0 || minigl_strcmp(name, "glMultiTexCoord2fARB") == 0) return (PROC)glMultiTexCoord2f;
    if (minigl_strcmp(name, "glLockArraysEXT") == 0) return (PROC)glLockArraysEXT;
    if (minigl_strcmp(name, "glUnlockArraysEXT") == 0) return (PROC)glUnlockArraysEXT;
    if (minigl_strcmp(name, "glBlendEquation") == 0 || minigl_strcmp(name, "glBlendEquationEXT") == 0) return (PROC)glBlendEquation;

    /* Core OpenGL entry points queried via wglGetProcAddress */
    if (minigl_strcmp(name, "glDepthFunc") == 0) return (PROC)glDepthFunc;
    if (minigl_strcmp(name, "glDepthRange") == 0) return (PROC)glDepthRange;
    if (minigl_strcmp(name, "glDepthMask") == 0) return (PROC)glDepthMask;
    if (minigl_strcmp(name, "glAlphaFunc") == 0) return (PROC)glAlphaFunc;
    if (minigl_strcmp(name, "glCullFace") == 0) return (PROC)glCullFace;
    if (minigl_strcmp(name, "glShadeModel") == 0) return (PROC)glShadeModel;
    if (minigl_strcmp(name, "glColorMask") == 0) return (PROC)glColorMask;
    if (minigl_strcmp(name, "glScissor") == 0) return (PROC)glScissor;
    if (minigl_strcmp(name, "glBegin") == 0) return (PROC)glBegin;
    if (minigl_strcmp(name, "glEnd") == 0) return (PROC)glEnd;
    if (minigl_strcmp(name, "glVertex2f") == 0) return (PROC)glVertex2f;
    if (minigl_strcmp(name, "glVertex3f") == 0) return (PROC)glVertex3f;
    if (minigl_strcmp(name, "glVertex3fv") == 0) return (PROC)glVertex3fv;
    if (minigl_strcmp(name, "glTexCoord2f") == 0) return (PROC)glTexCoord2f;
    if (minigl_strcmp(name, "glTexCoord2fv") == 0) return (PROC)glTexCoord2fv;
    if (minigl_strcmp(name, "glColor3f") == 0) return (PROC)glColor3f;
    if (minigl_strcmp(name, "glColor4f") == 0) return (PROC)glColor4f;
    if (minigl_strcmp(name, "glColor3ubv") == 0) return (PROC)glColor3ubv;
    if (minigl_strcmp(name, "glColor4ubv") == 0) return (PROC)glColor4ubv;
    if (minigl_strcmp(name, "glNormal3f") == 0) return (PROC)glNormal3f;
    if (minigl_strcmp(name, "glNormal3fv") == 0) return (PROC)glNormal3fv;
    if (minigl_strcmp(name, "glGenTextures") == 0) return (PROC)glGenTextures;
    if (minigl_strcmp(name, "glDeleteTextures") == 0) return (PROC)glDeleteTextures;
    if (minigl_strcmp(name, "glBindTexture") == 0) return (PROC)glBindTexture;
    if (minigl_strcmp(name, "glTexImage2D") == 0) return (PROC)glTexImage2D;
    if (minigl_strcmp(name, "glTexSubImage2D") == 0) return (PROC)glTexSubImage2D;
    if (minigl_strcmp(name, "glTexParameteri") == 0) return (PROC)glTexParameteri;
    if (minigl_strcmp(name, "glTexParameterf") == 0) return (PROC)glTexParameterf;
    if (minigl_strcmp(name, "glTexEnvi") == 0) return (PROC)glTexEnvi;
    if (minigl_strcmp(name, "glTexEnvf") == 0) return (PROC)glTexEnvf;
    if (minigl_strcmp(name, "glMatrixMode") == 0) return (PROC)glMatrixMode;
    if (minigl_strcmp(name, "glLoadIdentity") == 0) return (PROC)glLoadIdentity;
    if (minigl_strcmp(name, "glPushMatrix") == 0) return (PROC)glPushMatrix;
    if (minigl_strcmp(name, "glPopMatrix") == 0) return (PROC)glPopMatrix;
    if (minigl_strcmp(name, "glViewport") == 0) return (PROC)glViewport;
    if (minigl_strcmp(name, "glEnable") == 0) return (PROC)glEnable;
    if (minigl_strcmp(name, "glDisable") == 0) return (PROC)glDisable;
    if (minigl_strcmp(name, "glBlendFunc") == 0) return (PROC)glBlendFunc;
    if (minigl_strcmp(name, "glClearColor") == 0) return (PROC)glClearColor;
    if (minigl_strcmp(name, "glClearDepth") == 0) return (PROC)glClearDepth;
    if (minigl_strcmp(name, "glClear") == 0) return (PROC)glClear;
    if (minigl_strcmp(name, "glFinish") == 0) return (PROC)glFinish;
    if (minigl_strcmp(name, "glFlush") == 0) return (PROC)glFlush;
    if (minigl_strcmp(name, "glReadPixels") == 0) return (PROC)glReadPixels;
    if (minigl_strcmp(name, "glGetString") == 0) return (PROC)glGetString;
    if (minigl_strcmp(name, "glGetIntegerv") == 0) return (PROC)glGetIntegerv;
    if (minigl_strcmp(name, "glGetFloatv") == 0) return (PROC)glGetFloatv;
    if (minigl_strcmp(name, "glGetError") == 0) return (PROC)glGetError;
    if (minigl_strcmp(name, "glOrtho") == 0) return (PROC)glOrtho;
    if (minigl_strcmp(name, "glFrustum") == 0) return (PROC)glFrustum;
    if (minigl_strcmp(name, "glTranslatef") == 0) return (PROC)glTranslatef;
    if (minigl_strcmp(name, "glRotatef") == 0) return (PROC)glRotatef;
    if (minigl_strcmp(name, "glScalef") == 0) return (PROC)glScalef;
    if (minigl_strcmp(name, "glLoadMatrixf") == 0) return (PROC)glLoadMatrixf;
    if (minigl_strcmp(name, "glMultMatrixf") == 0) return (PROC)glMultMatrixf;
    if (minigl_strcmp(name, "glFogi") == 0) return (PROC)glFogi;
    if (minigl_strcmp(name, "glFogf") == 0) return (PROC)glFogf;
    if (minigl_strcmp(name, "glFogfv") == 0) return (PROC)glFogfv;
    if (minigl_strcmp(name, "glFogiv") == 0) return (PROC)glFogiv;

    void *hMod = GetModuleHandleA("opengl32.dll");
    if (!hMod) hMod = GetModuleHandleA("minigl32.dll");
    if (hMod) {
        PROC p = (PROC)GetProcAddress(hMod, name);
        if (p) return p;
    }
    return NULL;
}

BOOL WINAPI DllMain(HANDLE hinstDLL, DWORD fdwReason, void* lpvReserved) {
    TRACE(0xF0 | (fdwReason & 0x0F));
    (void)hinstDLL; (void)fdwReason; (void)lpvReserved;
    if (fdwReason == 1) {
        MiniGL_Init();
        RegisterAsICD();
        PatchIAT_GDI32();
    }
    __asm__ __volatile__("" : : "r"(GetModuleHandleA));
    return TRUE;
}

MINGL_EXPORT int WINAPI ChoosePixelFormat(HDC hdc, const void *ppfd) { TRACE(0x30); return wglChoosePixelFormat(hdc, ppfd); }
MINGL_EXPORT BOOL WINAPI SetPixelFormat(HDC hdc, int format, const void *ppfd) { TRACE(0x31); return wglSetPixelFormat(hdc, format, ppfd); }
MINGL_EXPORT int WINAPI DescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, void *ppfd) { return wglDescribePixelFormat(hdc, iPixelFormat, nBytes, ppfd); }
MINGL_EXPORT BOOL WINAPI SwapBuffers(HDC hdc) { return wglSwapBuffers(hdc); }
MINGL_EXPORT int WINAPI GetPixelFormat(HDC hdc) { (void)hdc; TRACE(0x32); return 1; }

#include "opengl32_stubs.h"

