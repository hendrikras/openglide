/*
 * opengl32.dll — MiniGL passthrough shim for Windows 9x guests.
 *
 * Each exported entry point writes its args to a shared scratch page obtained
 * from DOSBox-X at DLL load, then triggers the host via outp(0x601, INDEX).
 * The host (DOSBox-X + libglide3x.dylib) unpacks the args and calls the
 * matching native OpenGL function.
 *
 * Shape deliberately mirrors glidedll.c — same IPARAM/FPARAM/PPARAM macros,
 * same Init() handshake (0xff to the port returns a memory segment).
 */

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <stdarg.h>
#include <stdio.h>

#include "minigl_proto.h"

/* Parameter marshaling — identical to glidedll.c, kept inline for clarity. */
#define IPARAM(a) { *p_temp = (int)(a); p_temp++; }
#define FPARAM(a) { *(float *)p_temp = (float)(a); p_temp++; }
#define PPARAM(a) { *(void **)p_temp = (void *)(a); p_temp++; }

/* Scratch memory obtained via the same 0xff handshake as glide2x.dll. */
static void  *memory    = NULL;
static int   *p_temp    = NULL;
static short  mglport   = MINIGL_PORT;
static int    initialised = 0;

static int MiniGL_Init(void)
{
    unsigned short seg;

    /* Ping the port — DOSBox-X responds with a segment for our scratch page. */
    outp(mglport, 0xff);
    seg  =  inp(mglport) & 0xFF;
    seg |= (inp(mglport) << 8);
    memory = (void *)(seg << 4);

    if (!memory) return 0;
    initialised = 1;
    return 1;
}

/* Helpers ------------------------------------------------------------------*/
static __inline int *ARGS(void) { p_temp = (int *)memory; return p_temp; }
static __inline void TRIGGER(int idx) { outp(mglport, (unsigned char)idx); }

/* Scratch-memory layout for return values:
 *   ((int*)memory)[0]  — u32 return slot used by call handlers. */
static __inline DWORD RetU32(void) { return ((DWORD *)memory)[0]; }

/* --- wgl / lifecycle ------------------------------------------------------*/

HGLRC WINAPI wglCreateContext(HDC hdc)
{
    if (!initialised && !MiniGL_Init()) return NULL;
    (void)hdc;
    ARGS();
    TRIGGER(MINIGL_wglCreateContext);
    return (HGLRC)(ULONG_PTR)RetU32();
}

BOOL WINAPI wglMakeCurrent(HDC hdc, HGLRC hglrc)
{
    (void)hdc;
    ARGS(); IPARAM((ULONG_PTR)hglrc);
    TRIGGER(MINIGL_wglMakeCurrent);
    return (BOOL)RetU32();
}

BOOL WINAPI wglDeleteContext(HGLRC hglrc)
{
    ARGS(); IPARAM((ULONG_PTR)hglrc);
    TRIGGER(MINIGL_wglDeleteContext);
    return (BOOL)RetU32();
}

BOOL WINAPI wglSwapBuffers(HDC hdc)
{
    (void)hdc;
    ARGS();
    TRIGGER(MINIGL_wglSwapBuffers);
    return (BOOL)RetU32();
}

/* Intentionally minimal: games rarely call wglGetProcAddress during rendering.
 * For now return NULL so games fall back to the statically-linked functions
 * we already export. We'll add extension-function stubs in phase 2. */
PROC WINAPI wglGetProcAddress(LPCSTR name)
{
    (void)name;
    return NULL;
}

/* Games often require these to "succeed" even if we don't implement them. */
BOOL WINAPI wglShareLists(HGLRC a, HGLRC b)              { (void)a;(void)b; return TRUE; }
BOOL WINAPI wglCopyContext(HGLRC a, HGLRC b, UINT mask)  { (void)a;(void)b;(void)mask; return TRUE; }
HGLRC WINAPI wglGetCurrentContext(void)                  { return (HGLRC)1; }
HDC   WINAPI wglGetCurrentDC(void)                       { return (HDC)1; }
BOOL  WINAPI wglUseFontBitmapsA(HDC a,DWORD b,DWORD c,DWORD d){ (void)a;(void)b;(void)c;(void)d; return FALSE; }
BOOL  WINAPI wglUseFontBitmapsW(HDC a,DWORD b,DWORD c,DWORD d){ (void)a;(void)b;(void)c;(void)d; return FALSE; }

/* --- State & buffer -------------------------------------------------------*/

void __stdcall glClear(unsigned int mask)
{
    ARGS(); IPARAM(mask);
    TRIGGER(MINIGL_glClear);
}

void __stdcall glClearColor(float r, float g, float b, float a)
{
    ARGS(); FPARAM(r); FPARAM(g); FPARAM(b); FPARAM(a);
    TRIGGER(MINIGL_glClearColor);
}

void __stdcall glClearDepth(double d)
{
    /* Pack double as two dwords. */
    ARGS();
    *(double *)p_temp = d; p_temp += 2;
    TRIGGER(MINIGL_glClearDepth);
}

void __stdcall glViewport(int x, int y, int w, int h)
{
    ARGS(); IPARAM(x); IPARAM(y); IPARAM(w); IPARAM(h);
    TRIGGER(MINIGL_glViewport);
}

void __stdcall glEnable(unsigned int cap)  { ARGS(); IPARAM(cap); TRIGGER(MINIGL_glEnable);  }
void __stdcall glDisable(unsigned int cap) { ARGS(); IPARAM(cap); TRIGGER(MINIGL_glDisable); }

void __stdcall glBlendFunc(unsigned int s, unsigned int d)
{
    ARGS(); IPARAM(s); IPARAM(d);
    TRIGGER(MINIGL_glBlendFunc);
}

void __stdcall glDepthFunc(unsigned int f)  { ARGS(); IPARAM(f); TRIGGER(MINIGL_glDepthFunc); }
void __stdcall glDepthMask(unsigned char f) { ARGS(); IPARAM(f); TRIGGER(MINIGL_glDepthMask); }

void __stdcall glAlphaFunc(unsigned int f, float ref)
{
    ARGS(); IPARAM(f); FPARAM(ref);
    TRIGGER(MINIGL_glAlphaFunc);
}

void __stdcall glCullFace(unsigned int m)   { ARGS(); IPARAM(m); TRIGGER(MINIGL_glCullFace);   }
void __stdcall glShadeModel(unsigned int m) { ARGS(); IPARAM(m); TRIGGER(MINIGL_glShadeModel); }

void __stdcall glColorMask(unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    ARGS(); IPARAM(r); IPARAM(g); IPARAM(b); IPARAM(a);
    TRIGGER(MINIGL_glColorMask);
}

void __stdcall glScissor(int x, int y, int w, int h)
{
    ARGS(); IPARAM(x); IPARAM(y); IPARAM(w); IPARAM(h);
    TRIGGER(MINIGL_glScissor);
}

/* --- Matrix ---------------------------------------------------------------*/

void __stdcall glMatrixMode(unsigned int m) { ARGS(); IPARAM(m); TRIGGER(MINIGL_glMatrixMode); }
void __stdcall glLoadIdentity(void)         { ARGS(); TRIGGER(MINIGL_glLoadIdentity); }
void __stdcall glPushMatrix(void)           { ARGS(); TRIGGER(MINIGL_glPushMatrix);   }
void __stdcall glPopMatrix(void)            { ARGS(); TRIGGER(MINIGL_glPopMatrix);    }

void __stdcall glOrtho(double l, double r, double b, double t, double n, double f)
{
    ARGS();
    *(double *)p_temp = l; p_temp += 2;
    *(double *)p_temp = r; p_temp += 2;
    *(double *)p_temp = b; p_temp += 2;
    *(double *)p_temp = t; p_temp += 2;
    *(double *)p_temp = n; p_temp += 2;
    *(double *)p_temp = f; p_temp += 2;
    TRIGGER(MINIGL_glOrtho);
}

void __stdcall glFrustum(double l, double r, double b, double t, double n, double f)
{
    ARGS();
    *(double *)p_temp = l; p_temp += 2;
    *(double *)p_temp = r; p_temp += 2;
    *(double *)p_temp = b; p_temp += 2;
    *(double *)p_temp = t; p_temp += 2;
    *(double *)p_temp = n; p_temp += 2;
    *(double *)p_temp = f; p_temp += 2;
    TRIGGER(MINIGL_glFrustum);
}

void __stdcall glTranslatef(float x, float y, float z) { ARGS(); FPARAM(x);FPARAM(y);FPARAM(z);       TRIGGER(MINIGL_glTranslatef); }
void __stdcall glRotatef(float a,float x,float y,float z){ ARGS(); FPARAM(a);FPARAM(x);FPARAM(y);FPARAM(z); TRIGGER(MINIGL_glRotatef);    }
void __stdcall glScalef(float x, float y, float z)     { ARGS(); FPARAM(x);FPARAM(y);FPARAM(z);       TRIGGER(MINIGL_glScalef);     }

/* Matrices: 16 floats staged inline in scratch. */
void __stdcall glLoadMatrixf(const float *m)
{
    int i;
    ARGS();
    for (i = 0; i < 16; i++) { FPARAM(m[i]); }
    TRIGGER(MINIGL_glLoadMatrixf);
}
void __stdcall glMultMatrixf(const float *m)
{
    int i;
    ARGS();
    for (i = 0; i < 16; i++) { FPARAM(m[i]); }
    TRIGGER(MINIGL_glMultMatrixf);
}

/* --- Immediate-mode draw --------------------------------------------------*/

void __stdcall glBegin(unsigned int mode) { ARGS(); IPARAM(mode); TRIGGER(MINIGL_glBegin); }
void __stdcall glEnd(void)                { ARGS(); TRIGGER(MINIGL_glEnd);                 }

void __stdcall glVertex2f(float x, float y)           { ARGS(); FPARAM(x);FPARAM(y);            TRIGGER(MINIGL_glVertex2f); }
void __stdcall glVertex3f(float x, float y, float z)  { ARGS(); FPARAM(x);FPARAM(y);FPARAM(z);  TRIGGER(MINIGL_glVertex3f); }
void __stdcall glVertex3fv(const float *v)            { ARGS(); FPARAM(v[0]);FPARAM(v[1]);FPARAM(v[2]); TRIGGER(MINIGL_glVertex3fv); }

void __stdcall glTexCoord2f(float s, float t)         { ARGS(); FPARAM(s);FPARAM(t);            TRIGGER(MINIGL_glTexCoord2f); }
void __stdcall glTexCoord2fv(const float *v)          { ARGS(); FPARAM(v[0]);FPARAM(v[1]);      TRIGGER(MINIGL_glTexCoord2fv); }

void __stdcall glColor3f(float r, float g, float b)   { ARGS(); FPARAM(r);FPARAM(g);FPARAM(b);  TRIGGER(MINIGL_glColor3f); }
void __stdcall glColor4f(float r,float g,float b,float a){ ARGS(); FPARAM(r);FPARAM(g);FPARAM(b);FPARAM(a); TRIGGER(MINIGL_glColor4f); }
void __stdcall glColor3ubv(const unsigned char *v)    { ARGS(); IPARAM(v[0]);IPARAM(v[1]);IPARAM(v[2]); TRIGGER(MINIGL_glColor3ubv); }
void __stdcall glColor4ubv(const unsigned char *v)    { ARGS(); IPARAM(v[0]);IPARAM(v[1]);IPARAM(v[2]);IPARAM(v[3]); TRIGGER(MINIGL_glColor4ubv); }

void __stdcall glNormal3f(float x, float y, float z)  { ARGS(); FPARAM(x);FPARAM(y);FPARAM(z);  TRIGGER(MINIGL_glNormal3f); }
void __stdcall glNormal3fv(const float *v)            { ARGS(); FPARAM(v[0]);FPARAM(v[1]);FPARAM(v[2]); TRIGGER(MINIGL_glNormal3fv); }

/* --- Textures -------------------------------------------------------------*/
/*
 * Textures are the interesting pointer-heavy calls. The guest passes its own
 * linear address for pixel data; DOSBox-X reads it via MEM_BlockRead32.
 * For arrays (glGenTextures, glDeleteTextures) we pass the guest's array
 * address and let the host read/write through it.
 */

void __stdcall glGenTextures(int n, unsigned int *out)
{
    ARGS(); IPARAM(n); PPARAM(out);
    TRIGGER(MINIGL_glGenTextures);
}

void __stdcall glDeleteTextures(int n, const unsigned int *ids)
{
    ARGS(); IPARAM(n); PPARAM(ids);
    TRIGGER(MINIGL_glDeleteTextures);
}

void __stdcall glBindTexture(unsigned int target, unsigned int tex)
{
    ARGS(); IPARAM(target); IPARAM(tex);
    TRIGGER(MINIGL_glBindTexture);
}

void __stdcall glTexImage2D(unsigned int tgt, int lv, int ifmt, int w, int h,
                            int bdr, unsigned int fmt, unsigned int type,
                            const void *pix)
{
    ARGS();
    IPARAM(tgt); IPARAM(lv); IPARAM(ifmt); IPARAM(w); IPARAM(h);
    IPARAM(bdr); IPARAM(fmt); IPARAM(type); PPARAM(pix);
    TRIGGER(MINIGL_glTexImage2D);
}

void __stdcall glTexSubImage2D(unsigned int tgt, int lv, int xo, int yo,
                               int w, int h, unsigned int fmt, unsigned int type,
                               const void *pix)
{
    ARGS();
    IPARAM(tgt); IPARAM(lv); IPARAM(xo); IPARAM(yo);
    IPARAM(w); IPARAM(h); IPARAM(fmt); IPARAM(type); PPARAM(pix);
    TRIGGER(MINIGL_glTexSubImage2D);
}

void __stdcall glTexParameteri(unsigned int t, unsigned int p, int v)
{
    ARGS(); IPARAM(t); IPARAM(p); IPARAM(v);
    TRIGGER(MINIGL_glTexParameteri);
}

void __stdcall glTexParameterf(unsigned int t, unsigned int p, float v)
{
    ARGS(); IPARAM(t); IPARAM(p); FPARAM(v);
    TRIGGER(MINIGL_glTexParameterf);
}

void __stdcall glTexEnvi(unsigned int t, unsigned int p, int v)
{
    ARGS(); IPARAM(t); IPARAM(p); IPARAM(v);
    TRIGGER(MINIGL_glTexEnvi);
}

void __stdcall glTexEnvf(unsigned int t, unsigned int p, float v)
{
    ARGS(); IPARAM(t); IPARAM(p); FPARAM(v);
    TRIGGER(MINIGL_glTexEnvf);
}

/* --- Queries --------------------------------------------------------------*/

/* Host fills a static guest-visible buffer and we return its address. */
static char s_string_buf[4096];

const unsigned char * __stdcall glGetString(unsigned int name)
{
    ARGS(); IPARAM(name); PPARAM(s_string_buf);
    TRIGGER(MINIGL_glGetString);
    s_string_buf[sizeof(s_string_buf)-1] = 0;
    return (const unsigned char *)s_string_buf;
}

void __stdcall glGetIntegerv(unsigned int pname, int *out)
{
    ARGS(); IPARAM(pname); PPARAM(out);
    TRIGGER(MINIGL_glGetIntegerv);
}

unsigned int __stdcall glGetError(void)
{
    ARGS();
    TRIGGER(MINIGL_glGetError);
    return RetU32();
}

void __stdcall glGetFloatv(unsigned int pname, float *out)
{
    ARGS(); IPARAM(pname); PPARAM(out);
    TRIGGER(MINIGL_glGetFloatv);
}

/* --- Misc -----------------------------------------------------------------*/

void __stdcall glFinish(void)                     { ARGS(); TRIGGER(MINIGL_glFinish); }
void __stdcall glFlush(void)                      { ARGS(); TRIGGER(MINIGL_glFlush);  }

void __stdcall glReadPixels(int x, int y, int w, int h, unsigned int fmt,
                            unsigned int type, void *out)
{
    ARGS();
    IPARAM(x); IPARAM(y); IPARAM(w); IPARAM(h); IPARAM(fmt); IPARAM(type); PPARAM(out);
    TRIGGER(MINIGL_glReadPixels);
}

void __stdcall glPolygonMode(unsigned int f, unsigned int m)   { ARGS(); IPARAM(f);IPARAM(m);        TRIGGER(MINIGL_glPolygonMode);   }
void __stdcall glPolygonOffset(float f, float u)               { ARGS(); FPARAM(f);FPARAM(u);        TRIGGER(MINIGL_glPolygonOffset); }
void __stdcall glHint(unsigned int t, unsigned int m)          { ARGS(); IPARAM(t);IPARAM(m);        TRIGGER(MINIGL_glHint);          }
void __stdcall glPixelStorei(unsigned int p, int v)            { ARGS(); IPARAM(p);IPARAM(v);        TRIGGER(MINIGL_glPixelStorei);   }
