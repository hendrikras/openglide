/*
 * MiniGL passthrough protocol — shared between guest opengl32.dll and the
 * DOSBox-X handler.
 *
 * Wire: guest writes args into a scratch area, then triggers the host with
 * `outp(MINIGL_PORT, index)`. DOSBox-X reads args from guest memory, calls
 * the host-side handler, and writes any return value back to scratch.
 */
#ifndef MINIGL_PROTO_H
#define MINIGL_PROTO_H

#define MINIGL_PORT             0x601u   /* Glide uses 0x600 */

/* Dispatch indices. Kept stable — never reorder. Append new calls at the end. */
enum {
    MINIGL_wglCreateContext        = 0,   /* HGLRC (hdc)      → guest HGLRC  */
    MINIGL_wglMakeCurrent          = 1,   /* BOOL (hdc, hglrc)                */
    MINIGL_wglDeleteContext        = 2,   /* BOOL (hglrc)                     */
    MINIGL_wglSwapBuffers          = 3,   /* BOOL (hdc)                       */
    MINIGL_wglGetProcAddress       = 4,   /* PROC (name)      → guest stub    */

    MINIGL_glClear                 = 16,  /* void (mask)                      */
    MINIGL_glClearColor            = 17,  /* void (r,g,b,a : f32)             */
    MINIGL_glClearDepth            = 18,  /* void (d : f64)                   */
    MINIGL_glViewport              = 19,  /* void (x,y,w,h)                   */
    MINIGL_glEnable                = 20,  /* void (cap)                       */
    MINIGL_glDisable               = 21,  /* void (cap)                       */
    MINIGL_glBlendFunc             = 22,  /* void (sfactor, dfactor)          */
    MINIGL_glDepthFunc             = 23,  /* void (func)                      */
    MINIGL_glDepthMask             = 24,  /* void (flag)                      */
    MINIGL_glAlphaFunc             = 25,  /* void (func, ref:f32)             */
    MINIGL_glCullFace              = 26,  /* void (mode)                      */
    MINIGL_glShadeModel            = 27,  /* void (mode)                      */
    MINIGL_glColorMask             = 28,  /* void (r,g,b,a : bool)            */
    MINIGL_glScissor               = 29,  /* void (x,y,w,h)                   */

    MINIGL_glMatrixMode            = 40,  /* void (mode)                      */
    MINIGL_glLoadIdentity          = 41,  /* void ()                          */
    MINIGL_glPushMatrix            = 42,  /* void ()                          */
    MINIGL_glPopMatrix             = 43,  /* void ()                          */
    MINIGL_glOrtho                 = 44,  /* void (l,r,b,t,n,f : f64)         */
    MINIGL_glFrustum               = 45,  /* void (l,r,b,t,n,f : f64)         */
    MINIGL_glTranslatef            = 46,  /* void (x,y,z : f32)               */
    MINIGL_glRotatef               = 47,  /* void (ang,x,y,z : f32)           */
    MINIGL_glScalef                = 48,  /* void (x,y,z : f32)               */
    MINIGL_glLoadMatrixf           = 49,  /* void (ptr → 16xf32)              */
    MINIGL_glMultMatrixf           = 50,  /* void (ptr → 16xf32)              */

    MINIGL_glBegin                 = 64,  /* void (mode)                      */
    MINIGL_glEnd                   = 65,  /* void ()                          */
    MINIGL_glVertex2f              = 66,  /* void (x,y : f32)                 */
    MINIGL_glVertex3f              = 67,  /* void (x,y,z : f32)               */
    MINIGL_glVertex3fv             = 68,  /* void (ptr → 3xf32)               */
    MINIGL_glTexCoord2f            = 69,  /* void (s,t : f32)                 */
    MINIGL_glTexCoord2fv           = 70,  /* void (ptr → 2xf32)               */
    MINIGL_glColor3f               = 71,  /* void (r,g,b : f32)               */
    MINIGL_glColor4f               = 72,  /* void (r,g,b,a : f32)             */
    MINIGL_glColor3ubv             = 73,  /* void (ptr → 3xu8)                */
    MINIGL_glColor4ubv             = 74,  /* void (ptr → 4xu8)                */
    MINIGL_glNormal3f              = 75,  /* void (x,y,z : f32)               */
    MINIGL_glNormal3fv             = 76,  /* void (ptr → 3xf32)               */

    MINIGL_glGenTextures           = 96,  /* void (n, ptr → n*u32 out)        */
    MINIGL_glDeleteTextures        = 97,  /* void (n, ptr → n*u32)            */
    MINIGL_glBindTexture           = 98,  /* void (target, tex)               */
    MINIGL_glTexImage2D            = 99,  /* void (target,level,ifmt,w,h,bdr,fmt,type,ptr) */
    MINIGL_glTexSubImage2D         = 100, /* void (target,level,xo,yo,w,h,fmt,type,ptr)    */
    MINIGL_glTexParameteri         = 101, /* void (target,pname,param)        */
    MINIGL_glTexParameterf         = 102, /* void (target,pname,param:f32)    */
    MINIGL_glTexEnvi               = 103, /* void (target,pname,param)        */
    MINIGL_glTexEnvf               = 104, /* void (target,pname,param:f32)    */

    MINIGL_glGetString             = 128, /* const char* (name) → guest str   */
    MINIGL_glGetIntegerv           = 129, /* void (pname, ptr out)            */
    MINIGL_glGetError              = 130, /* GLenum ()                        */
    MINIGL_glGetFloatv             = 131, /* void (pname, ptr out)            */
    MINIGL_glFogi                  = 138, /* void (pname, param)              */
    MINIGL_glFogf                  = 139, /* void (pname, param : f32)        */
    MINIGL_glFogfv                 = 140, /* void (pname, ptr params)         */
    MINIGL_glFogiv                 = 141, /* void (pname, ptr params)         */

    MINIGL_glFinish                = 144, /* void ()                          */
    MINIGL_glFlush                 = 145, /* void ()                          */
    MINIGL_glReadPixels            = 146, /* void (x,y,w,h,fmt,type,ptr)      */
    MINIGL_glPolygonMode           = 147, /* void (face, mode)                */
    MINIGL_glPolygonOffset         = 148, /* void (factor, units : f32)       */
    MINIGL_glHint                  = 149, /* void (target, mode)              */
    MINIGL_glPixelStorei           = 150, /* void (pname, param)              */
    MINIGL_glDepthRange            = 151, /* void (n, f : f64)                */

    MINIGL_CALL_MAX
};

/*
 * Scratch-region layout.
 *
 * Guest allocates a single page in its own addr space and publishes the linear
 * address via MINIGL_wglCreateContext's first "call" (we repurpose the arg
 * slot). DOSBox-X reads args from / writes return values to that page.
 *
 * Layout (offsets within the page):
 *   0x000  .. 0x0FF   return-value slot (u32 return) + reserved
 *   0x100  .. 0x3FF   call-arg slots: up to 8 dwords per arg slot
 *   0x400  .. 0xFFF   bulk-pointer staging (strings, matrices, pixel data)
 *
 * This mirrors the Glide `memory[]` scratch pattern but with a larger bulk
 * area since GL calls often carry 16-float matrices or small textures inline.
 */
#define MINIGL_SCRATCH_SIZE     0x1000u

#endif /* MINIGL_PROTO_H */
