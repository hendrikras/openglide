/*
 * opengl32.dll — MiniGL passthrough shim for Windows 9x guests.
 *
 * Each exported entry point writes its args to a shared scratch page obtained
 * from DOSBox-X at DLL load, then triggers the host via outp(0x601, INDEX).
 * The host (DOSBox-X + libglide3x.dylib) unpacks the args and calls the
 * matching native OpenGL function.
 */

#include <stdarg.h>
#include <stddef.h>

#include "minigl_proto.h"

/* ---- Trace: write unique ID to port 0x602 for DOSBox-X logging ------- */
#define TRACE(id) do { minigl_outp(0x602, (unsigned char)(id)); } while(0)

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

/* Scratch memory obtained via the same 0xff handshake as glide2x.dll. */
static void  *memory    = NULL;
static int   *p_temp    = NULL;
static short  mglport   = MINIGL_PORT;
static int    initialised = 0;

/* Parameter marshaling. Start writing at index 1; index 0 is return slot. */
static __inline void ARGS(void) { p_temp = (int *)memory; p_temp[0] = 0; p_temp++; }

#define IPARAM(x) do { *p_temp = (int)(x); p_temp++; } while(0)
#define FPARAM(x) do { *(float *)p_temp = (float)(x); p_temp++; } while(0)
#define PPARAM(x) do { *(void **)p_temp = (void *)(x); p_temp++; } while(0)

static int MiniGL_Init(void)
{
    unsigned short seg;
    
    /* Ping the port — DOSBox-X responds with a segment for our scratch page. */
    minigl_outp(mglport, 0xff);
    seg  =  minigl_inp(mglport) & 0xFF;
    seg |= (minigl_inp(mglport) << 8);
    
    if (seg == 0x0000 || seg == 0xFFFF) return 0;
    
    memory = (void *)(seg << 4);
    initialised = 1;
    return 1;
}

/* Helpers ------------------------------------------------------------------*/
static __inline void TRIGGER(int idx) { minigl_outp(mglport, (unsigned char)idx); }
static __inline DWORD RetU32(void) { return ((DWORD *)memory)[0]; }

/* --- wgl / lifecycle ------------------------------------------------------*/

MINGL_EXPORT HGLRC WINAPI wglCreateContext(HDC hdc)
{
    TRACE(0x10);
    if (!initialised && !MiniGL_Init()) return NULL;
    (void)hdc;
    ARGS();
    TRIGGER(MINIGL_wglCreateContext);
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

MINGL_EXPORT PROC WINAPI wglGetProcAddress(LPCSTR name)
{
    (void)name;
    return NULL;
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
MINGL_EXPORT int WINAPI wglDescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, void *ppfd) {
    (void)hdc;
    /* Return 2 pixel formats: #1 = 32-bit, #2 = 16-bit */
    if (iPixelFormat == 0) {
        /* Query count: Windows returns number of formats */
        return 2;
    }
    if (ppfd && nBytes >= 40) {
        WORD *pw = (WORD*)ppfd;
        DWORD *pd = (DWORD*)ppfd;
        BYTE *pb = (BYTE*)ppfd;
        int i;
        for (i = 0; i < 40; i++) pb[i] = 0;
        pw[0] = 40; /* nSize */
        pw[1] = 1;  /* nVersion */
        /* PFD_DOUBLEBUFFER | PFD_DRAW_TO_WINDOW | PFD_SUPPORT_OPENGL | PFD_GENERIC_ACCELERATED */
        pd[1] = 0x1025;
        pb[8] = 0;  /* iPixelType: PFD_TYPE_RGBA */
        if (iPixelFormat == 1) {
            pb[9] = 32; /* cColorBits */
        } else {
            pb[9] = 16; /* cColorBits */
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
MINGL_EXPORT void __stdcall glVertex3fv(const float *v) { ARGS(); PPARAM(v); TRIGGER(MINIGL_glVertex3fv); }
MINGL_EXPORT void __stdcall glTexCoord2f(float s, float t) { ARGS(); FPARAM(s); FPARAM(t); TRIGGER(MINIGL_glTexCoord2f); }
MINGL_EXPORT void __stdcall glTexCoord2fv(const float *v) { ARGS(); PPARAM(v); TRIGGER(MINIGL_glTexCoord2fv); }
MINGL_EXPORT void __stdcall glColor3f(float r, float g, float b) { ARGS(); FPARAM(r); FPARAM(g); FPARAM(b); TRIGGER(MINIGL_glColor3f); }
MINGL_EXPORT void __stdcall glColor4f(float r, float g, float b, float a) { ARGS(); FPARAM(r); FPARAM(g); FPARAM(b); FPARAM(a); TRIGGER(MINIGL_glColor4f); }
MINGL_EXPORT void __stdcall glColor3ubv(const unsigned char *v) { ARGS(); PPARAM(v); TRIGGER(MINIGL_glColor3ubv); }
MINGL_EXPORT void __stdcall glColor4ubv(const unsigned char *v) { ARGS(); PPARAM(v); TRIGGER(MINIGL_glColor4ubv); }
MINGL_EXPORT void __stdcall glNormal3f(float x, float y, float z) { ARGS(); FPARAM(x); FPARAM(y); FPARAM(z); TRIGGER(MINIGL_glNormal3f); }
MINGL_EXPORT void __stdcall glNormal3fv(const float *v) { ARGS(); PPARAM(v); TRIGGER(MINIGL_glNormal3fv); }

MINGL_EXPORT void __stdcall glGenTextures(int n, unsigned int *out) { ARGS(); IPARAM(n); PPARAM(out); TRIGGER(MINIGL_glGenTextures); }
MINGL_EXPORT void __stdcall glDeleteTextures(int n, const unsigned int *ids) { ARGS(); IPARAM(n); PPARAM(ids); TRIGGER(MINIGL_glDeleteTextures); }
MINGL_EXPORT void __stdcall glBindTexture(unsigned int target, unsigned int tex) { ARGS(); IPARAM(target); IPARAM(tex); TRIGGER(MINIGL_glBindTexture); }
MINGL_EXPORT void __stdcall glTexImage2D(unsigned int tgt, int lv, int ifmt, int w, int h, int bdr, unsigned int fmt, unsigned int type, const void *pix) { ARGS(); IPARAM(tgt); IPARAM(lv); IPARAM(ifmt); IPARAM(w); IPARAM(h); IPARAM(bdr); IPARAM(fmt); IPARAM(type); PPARAM(pix); TRIGGER(MINIGL_glTexImage2D); }
MINGL_EXPORT void __stdcall glTexSubImage2D(unsigned int tgt, int lv, int x, int y, int w, int h, unsigned int fmt, unsigned int type, const void *pix) { ARGS(); IPARAM(tgt); IPARAM(lv); IPARAM(x); IPARAM(y); IPARAM(w); IPARAM(h); IPARAM(fmt); IPARAM(type); PPARAM(pix); TRIGGER(MINIGL_glTexSubImage2D); }
MINGL_EXPORT void __stdcall glTexParameteri(unsigned int t, unsigned int p, int v) { ARGS(); IPARAM(t); IPARAM(p); IPARAM(v); TRIGGER(MINIGL_glTexParameteri); }
MINGL_EXPORT void __stdcall glTexParameterf(unsigned int t, unsigned int p, float v) { ARGS(); IPARAM(t); IPARAM(p); FPARAM(v); TRIGGER(MINIGL_glTexParameterf); }
MINGL_EXPORT void __stdcall glTexEnvi(unsigned int t, unsigned int p, int v) { ARGS(); IPARAM(t); IPARAM(p); IPARAM(v); TRIGGER(MINIGL_glTexEnvi); }
MINGL_EXPORT void __stdcall glTexEnvf(unsigned int t, unsigned int p, float v) { ARGS(); IPARAM(t); IPARAM(p); FPARAM(v); TRIGGER(MINIGL_glTexEnvf); }

MINGL_EXPORT const unsigned char * __stdcall glGetString(unsigned int name)
{
    ARGS(); IPARAM(name);
    TRIGGER(MINIGL_glGetString);
    return (const unsigned char *)(ULONG_PTR)RetU32();
}

MINGL_EXPORT void __stdcall glGetIntegerv(unsigned int pname, int *out)
{
    ARGS(); IPARAM(pname); PPARAM(out);
    TRIGGER(MINIGL_glGetIntegerv);
}

MINGL_EXPORT unsigned int __stdcall glGetError(void)
{
    ARGS();
    TRIGGER(MINIGL_glGetError);
    return RetU32();
}

MINGL_EXPORT void __stdcall glGetFloatv(unsigned int pname, float *out)
{
    ARGS(); IPARAM(pname); PPARAM(out);
    TRIGGER(MINIGL_glGetFloatv);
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

/* Win98 requires at least one import — reference a KERNEL32 function */
extern unsigned long __stdcall GetModuleHandleA(const char*);

BOOL WINAPI DllMain(HANDLE hinstDLL, DWORD fdwReason, void* lpvReserved) {
    TRACE(0xF0 | (fdwReason & 0x0F)); /* 0xF0=attach, 0xF1=thread, 0xF2=thread_detach, 0xF3=detach */
    (void)hinstDLL; (void)fdwReason; (void)lpvReserved;
    __asm__ __volatile__("" : : "r"(GetModuleHandleA));
    return TRUE;
}

MINGL_EXPORT int WINAPI ChoosePixelFormat(HDC hdc, const void *ppfd) { TRACE(0x30); return wglChoosePixelFormat(hdc, ppfd); }
MINGL_EXPORT BOOL WINAPI SetPixelFormat(HDC hdc, int format, const void *ppfd) { TRACE(0x31); return wglSetPixelFormat(hdc, format, ppfd); }
MINGL_EXPORT int WINAPI DescribePixelFormat(HDC hdc, int iPixelFormat, UINT nBytes, void *ppfd) { return wglDescribePixelFormat(hdc, iPixelFormat, nBytes, ppfd); }
MINGL_EXPORT BOOL WINAPI SwapBuffers(HDC hdc) { return wglSwapBuffers(hdc); }
