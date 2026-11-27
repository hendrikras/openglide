//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*
//*            MiniGL passthrough — host-side entry points
//*
//*   Creates an off-screen CGL context with an FBO render target
//*   — no NSWindow or SDL_SetVideoMode needed.
//*
//*         OpenGLide is OpenSource under LGPL license
//**************************************************************

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <dlfcn.h>
#include <stdlib.h>
#include <stdarg.h>

#ifdef __APPLE__
#  include <OpenGL/gl.h>
#  include <OpenGL/gl3.h>
#  include <OpenGL/OpenGL.h>
#  include <OpenGL/CGLTypes.h>
#  include <OpenGL/CGLContext.h>
#else
#  include <GL/gl.h>
#endif

#include "GlOgl.h"
#include "platform/dosbox/minigl_proto.h"

typedef uint32_t FxU32;
typedef int      FxBool;
typedef int      FxI32;

// ------------------------------------------------------------------
// State
// ------------------------------------------------------------------

static bool         s_minigl_active   = false;
static FxU32        s_next_context_id = 1;
static FxU32        s_current_ctx     = 0;

static CGLContextObj s_cgl_ctx = NULL;
static GLuint        s_fbo     = 0;
static GLuint        s_color_rb = 0;
static GLuint        s_depth_rb  = 0;

// ------------------------------------------------------------------
// CGL + FBO setup  (no NSWindow, no SDL_SetVideoMode)
// ------------------------------------------------------------------

static bool CreateCGLFBO(int w, int h)
{
    CGLError err;

    // 1) Create a pixel format descriptor
    CGLPixelFormatAttribute attrs[] = {
        (CGLPixelFormatAttribute)kCGLPFAAccelerated,
        (CGLPixelFormatAttribute)kCGLPFAOpenGLProfile, (CGLPixelFormatAttribute)kCGLOGLPVersion_3_2_Core,
        (CGLPixelFormatAttribute)kCGLPFAColorSize,   (CGLPixelFormatAttribute)24,
        (CGLPixelFormatAttribute)kCGLPFAAlphaSize,   (CGLPixelFormatAttribute)8,
        (CGLPixelFormatAttribute)kCGLPFADepthSize,   (CGLPixelFormatAttribute)24,
        (CGLPixelFormatAttribute)kCGLPFAStencilSize, (CGLPixelFormatAttribute)8,
        (CGLPixelFormatAttribute)kCGLPFADoubleBuffer,
        (CGLPixelFormatAttribute)0
    };
    CGLPixelFormatObj pixfmt = NULL;
    GLint nPix = 0;
    err = CGLChoosePixelFormat(attrs, &pixfmt, &nPix);
    if (err != kCGLNoError || !pixfmt) {
        fprintf(stderr, "MiniGL: CGLChoosePixelFormat error %d\n", err);
        return false;
    }

    // 2) Create CGL context
    err = CGLCreateContext(pixfmt, NULL, &s_cgl_ctx);
    CGLDestroyPixelFormat(pixfmt);
    if (err != kCGLNoError || !s_cgl_ctx) {
        fprintf(stderr, "MiniGL: CGLCreateContext error %d\n", err);
        return false;
    }

    // 3) Set as current
    err = CGLSetCurrentContext(s_cgl_ctx);
    if (err != kCGLNoError) {
        fprintf(stderr, "MiniGL: CGLSetCurrentContext error %d\n", err);
        return false;
    }

    // We need a legacy-compatible context for glBegin/glEnd.
    // The 3.2 Core profile doesn't have them. Create a legacy (2.1) context.
    // Re-do with compatibility profile.
    CGLReleaseContext(s_cgl_ctx);
    s_cgl_ctx = NULL;

    CGLPixelFormatAttribute legacy_attrs[] = {
        (CGLPixelFormatAttribute)kCGLPFAAccelerated,
        (CGLPixelFormatAttribute)kCGLPFAOpenGLProfile, (CGLPixelFormatAttribute)kCGLOGLPVersion_Legacy,
        (CGLPixelFormatAttribute)kCGLPFAColorSize,   (CGLPixelFormatAttribute)24,
        (CGLPixelFormatAttribute)kCGLPFAAlphaSize,   (CGLPixelFormatAttribute)8,
        (CGLPixelFormatAttribute)kCGLPFADepthSize,   (CGLPixelFormatAttribute)24,
        (CGLPixelFormatAttribute)kCGLPFAStencilSize, (CGLPixelFormatAttribute)8,
        (CGLPixelFormatAttribute)kCGLPFADoubleBuffer,
        (CGLPixelFormatAttribute)0
    };
    err = CGLChoosePixelFormat(legacy_attrs, &pixfmt, &nPix);
    if (err != kCGLNoError || !pixfmt) {
        fprintf(stderr, "MiniGL: legacy CGLChoosePixelFormat error %d\n", err);
        return false;
    }
    err = CGLCreateContext(pixfmt, NULL, &s_cgl_ctx);
    CGLDestroyPixelFormat(pixfmt);
    if (err != kCGLNoError || !s_cgl_ctx) {
        fprintf(stderr, "MiniGL: legacy CGLCreateContext error %d\n", err);
        return false;
    }
    err = CGLSetCurrentContext(s_cgl_ctx);
    if (err != kCGLNoError) {
        fprintf(stderr, "MiniGL: legacy CGLSetCurrentContext error %d\n", err);
        return false;
    }

    // 4) Create FBO + renderbuffers (use color renderbuffer so guest texture IDs cannot collide)
    glGenFramebuffersEXT(1, &s_fbo);
    glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, s_fbo);

    glGenRenderbuffersEXT(1, &s_color_rb);
    glBindRenderbufferEXT(GL_RENDERBUFFER_EXT, s_color_rb);
    glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT, GL_RGBA8, w, h);
    glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, GL_COLOR_ATTACHMENT0_EXT, GL_RENDERBUFFER_EXT, s_color_rb);

    glGenRenderbuffersEXT(1, &s_depth_rb);
    glBindRenderbufferEXT(GL_RENDERBUFFER_EXT, s_depth_rb);
    glRenderbufferStorageEXT(GL_RENDERBUFFER_EXT, GL_DEPTH24_STENCIL8_EXT, w, h);
    glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, GL_DEPTH_ATTACHMENT_EXT, GL_RENDERBUFFER_EXT, s_depth_rb);
    glFramebufferRenderbufferEXT(GL_FRAMEBUFFER_EXT, GL_STENCIL_ATTACHMENT_EXT, GL_RENDERBUFFER_EXT, s_depth_rb);

    GLenum status = glCheckFramebufferStatusEXT(GL_FRAMEBUFFER_EXT);
    if (status != GL_FRAMEBUFFER_COMPLETE_EXT) {
        fprintf(stderr, "MiniGL: FBO incomplete status=0x%x\n", status);
        return false;
    }

    glViewport(0, 0, w, h);
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    fprintf(stderr, "MiniGL: CGL+FBO context ready (%dx%d)\n", w, h);
    return true;
}

// ------------------------------------------------------------------
// Lifecycle
// ------------------------------------------------------------------

static void *get_proc( const char *name )
{
    if ( !name ) return NULL;
    void *p = dlsym( RTLD_DEFAULT, name );
    if ( !p ) {
        char prefixed[512];
        if ( strlen(name) < 500 ) {
            prefixed[0] = '_';
            strcpy( prefixed + 1, name );
            p = dlsym( RTLD_DEFAULT, prefixed );
        }
    }
    return p;
}

extern "C" FxU32 minigl_wglCreateContext( void )
{
    return s_next_context_id++;
}

extern "C" void* minigl_wglGetProcAddress( const char *name )
{
    void *p = get_proc( name );
    if ( p )
        fprintf( stderr, "MiniGL: wglGetProcAddress(\"%s\") -> %p\n", name, p );
    return p;
}

extern "C" int minigl_wglMakeCurrent( FxU32 hglrc )
{
    if ( !s_minigl_active )
    {
        if ( ! CreateCGLFBO( 640, 480 ) )
        {
            fprintf( stderr, "MiniGL: CGL context creation FAILED\n" );
            return 0;
        }
        s_minigl_active = true;
    }
    else
    {
        glBindFramebuffer( GL_FRAMEBUFFER, s_fbo );
        glClearColor( 0.0f, 0.0f, 0.0f, 1.0f );
        glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
    }
    s_current_ctx = hglrc;
    return 1;
}

extern "C" int minigl_wglDeleteContext( FxU32 hglrc )
{
    (void)hglrc; s_current_ctx = 0; return 1;
}

extern "C" FxU32 minigl_wglGetCurrentContext( void )
{
    return s_current_ctx;
}

extern "C" FxU32 minigl_wglGetCurrentDC( void )
{
    return 1;  /* dummy HDC */
}

extern "C" int minigl_wglSwapBuffers( void )
{
    glFlush();
    return 1;
}

extern "C" int minigl_readFBO( void *dst, int w, int h )
{
    if ( !dst || w < 1 || h < 1 ) return 0;
    CGLContextObj old_ctx = CGLGetCurrentContext();
    CGLSetCurrentContext( s_cgl_ctx );
    glBindFramebuffer( GL_FRAMEBUFFER, s_fbo );
    glPixelStorei( GL_PACK_ALIGNMENT, 4 );
    glPixelStorei( GL_PACK_ROW_LENGTH, 0 );
    glPixelStorei( GL_PACK_SKIP_PIXELS, 0 );
    glPixelStorei( GL_PACK_SKIP_ROWS, 0 );
    glReadPixels( 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, dst );
    CGLSetCurrentContext( old_ctx );
    return 1;
}

extern "C" int minigl_wglUseFontBitmaps( FxU32 hdc, FxU32 first, FxU32 count, FxU32 listBase )
{
    (void)hdc; (void)first; (void)count; (void)listBase;
    return 1;  /* stub — no bitmap fonts */
}

extern "C" int minigl_wglUseFontOutlinesA( FxU32 hdc, FxU32 first, FxU32 count, FxU32 listBase,
    FxU32 deviation, FxU32 extrusion, FxU32 format, void *glyphMetrics )
{
    (void)hdc; (void)first; (void)count; (void)listBase;
    (void)deviation; (void)extrusion; (void)format; (void)glyphMetrics;
    return 1;  /* stub — no outline fonts */
}

extern "C" int minigl_wglShareLists( FxU32 hglrc1, FxU32 hglrc2 )
{
    (void)hglrc1; (void)hglrc2;
    return 1;  /* stub */
}

// ------------------------------------------------------------------
// GL pass-through
// ------------------------------------------------------------------

extern "C" void minigl_glClear( FxU32 m )                 { glClear( m ); }
extern "C" void minigl_glClearColor( float r, float g, float b, float a )
                                                           { glClearColor( r, g, b, a ); }
extern "C" void minigl_glClearDepth( double d )            { glClearDepth( d ); }
extern "C" void minigl_glViewport( int x, int y, int w, int h )
                                                           { glViewport( x, y, w, h ); }
extern "C" void minigl_glEnable( FxU32 c )                { glEnable( c ); }
extern "C" void minigl_glDisable( FxU32 c )               { glDisable( c ); }
extern "C" void minigl_glBlendFunc( FxU32 s, FxU32 d )    { glBlendFunc( s, d ); }
extern "C" void minigl_glDepthFunc( FxU32 f )              { glDepthFunc( f ); }
extern "C" void minigl_glDepthRange( double n, double f )  { glDepthRange( n, f ); }
extern "C" void minigl_glDepthMask( int f )                { glDepthMask( (GLboolean)f ); }
extern "C" void minigl_glAlphaFunc( FxU32 f, float r )    { glAlphaFunc( f, r ); }
extern "C" void minigl_glCullFace( FxU32 m )               { glCullFace( m ); }
extern "C" void minigl_glShadeModel( FxU32 m )             { glShadeModel( m ); }
extern "C" void minigl_glColorMask( int r, int g, int b, int a )
                                                           { glColorMask( r, g, b, a ); }
extern "C" void minigl_glScissor( int x, int y, int w, int h )
                                                           { glScissor( x, y, w, h ); }
extern "C" void minigl_glMatrixMode( FxU32 m )             { glMatrixMode( m ); }
extern "C" void minigl_glLoadIdentity( void )              { glLoadIdentity(); }
extern "C" void minigl_glPushMatrix( void )                { glPushMatrix(); }
extern "C" void minigl_glPopMatrix( void )                 { glPopMatrix(); }
extern "C" void minigl_glOrtho( double l, double r, double b, double t, double n, double f )
                                                           { glOrtho( l, r, b, t, n, f ); }
extern "C" void minigl_glFrustum( double l, double r, double b, double t, double n, double f )
                                                           { glFrustum( l, r, b, t, n, f ); }
extern "C" void minigl_glTranslatef( float x, float y, float z )
                                                           { glTranslatef( x, y, z ); }
extern "C" void minigl_glRotatef( float a, float x, float y, float z )
                                                           { glRotatef( a, x, y, z ); }
extern "C" void minigl_glScalef( float x, float y, float z )
                                                           { glScalef( x, y, z ); }
extern "C" void minigl_glLoadMatrixf( const float *m )    { glLoadMatrixf( m ); }
extern "C" void minigl_glMultMatrixf( const float *m )    { glMultMatrixf( m ); }

extern "C" void minigl_glBegin( FxU32 m )                  { glBegin( m ); }
extern "C" void minigl_glEnd( void )                      { glEnd(); }
extern "C" void minigl_glVertex2f( float x, float y )     { glVertex2f( x, y ); }
extern "C" void minigl_glVertex3f( float x, float y, float z )
                                                           { glVertex3f( x, y, z ); }
extern "C" void minigl_glVertex3fv( const float *v )      { glVertex3fv( v ); }
extern "C" void minigl_glTexCoord2f( float s, float t )   { glTexCoord2f( s, t ); }
extern "C" void minigl_glTexCoord2fv( const float *v )    { glTexCoord2fv( v ); }
extern "C" void minigl_glColor3f( float r, float g, float b ) { glColor3f( r, g, b ); }
extern "C" void minigl_glColor4f( float r, float g, float b, float a )
                                                           { glColor4f( r, g, b, a ); }
extern "C" void minigl_glColor3ubv( const unsigned char *v ){ glColor3ubv( v ); }
extern "C" void minigl_glColor4ubv( const unsigned char *v ){ glColor4ubv( v ); }
extern "C" void minigl_glNormal3f( float x, float y, float z )
                                                           { glNormal3f( x, y, z ); }
extern "C" void minigl_glNormal3fv( const float *v )      { glNormal3fv( v ); }
extern "C" void minigl_glGenTextures( int n, FxU32 *out ) { glGenTextures( n, (GLuint*)out ); }
extern "C" void minigl_glDeleteTextures( int n, const FxU32 *ids )
                                                           { glDeleteTextures( n, (const GLuint*)ids ); }
extern "C" void minigl_glBindTexture( FxU32 t, FxU32 tex ){ glBindTexture( t, tex ); }
extern "C" void minigl_glTexImage2D( FxU32 t, int l, int ifmt, int w, int h,
                                     int b, FxU32 f, FxU32 ty, const void *p )
                                                           { glTexImage2D( t, l, ifmt, w, h, b, f, ty, p ); }
extern "C" void minigl_glTexSubImage2D( FxU32 t, int l, int x, int y,
                                        int w, int h, FxU32 f, FxU32 ty, const void *p )
                                                           { glTexSubImage2D( t, l, x, y, w, h, f, ty, p ); }
extern "C" void minigl_glTexParameteri( FxU32 t, FxU32 p, int v )
                                                           { glTexParameteri( t, p, v ); }
extern "C" void minigl_glTexParameterf( FxU32 t, FxU32 p, float v )
                                                           { glTexParameterf( t, p, v ); }
extern "C" void minigl_glTexEnvi( FxU32 t, FxU32 p, int v )  { glTexEnvi( t, p, v ); }
extern "C" void minigl_glTexEnvf( FxU32 t, FxU32 p, float v ){ glTexEnvf( t, p, v ); }
extern "C" const char * minigl_glGetString( FxU32 name )
{
    const char *s = (const char *) glGetString( name );
    return s ? s : "";
}
extern "C" void minigl_glGetIntegerv( FxU32 p, int *o )   { glGetIntegerv( p, o ); }
extern "C" FxU32 minigl_glGetError( void )                 { return glGetError(); }
extern "C" void minigl_glGetFloatv( FxU32 p, float *o )   { glGetFloatv( p, o ); }
extern "C" void minigl_glFinish( void )                    { glFinish(); }
extern "C" void minigl_glFlush( void )                     { glFlush(); }
extern "C" void minigl_glReadPixels( int x, int y, int w, int h, FxU32 f,
                                     FxU32 t, void *o )   { glReadPixels( x, y, w, h, f, t, o ); }
extern "C" void minigl_glPolygonMode( FxU32 f, FxU32 m )  { glPolygonMode( f, m ); }
extern "C" void minigl_glPolygonOffset( float f, float u )
{
    /* GoldSrc's gl_ztrick alternates depth range each frame and negates units (-4 vs +4)
     * while leaving factor = +1.0, which pushes sloped decals BEHIND walls on LEQUAL frames. */
    if ( u < 0.0f && f > 0.0f ) f = -f;
    glPolygonOffset( f, u );
}
extern "C" void minigl_glHint( FxU32 t, FxU32 m )         { glHint( t, m ); }
extern "C" void minigl_glPixelStorei( FxU32 p, int v )    { glPixelStorei( p, v ); }

extern "C" void minigl_glActiveTexture( FxU32 texture ) {
    glActiveTexture( texture );
}
extern "C" void minigl_glClientActiveTexture( FxU32 texture ) {
    glClientActiveTexture( texture );
}
extern "C" void minigl_glMultiTexCoord2f( FxU32 texture, float s, float t ) {
    glMultiTexCoord2f( texture, s, t );
}
extern "C" void minigl_glLockArraysEXT( int first, int count ) {
    typedef void (*pfnglLockArraysEXT)(int, int);
    static pfnglLockArraysEXT pfn = (pfnglLockArraysEXT)dlsym(RTLD_DEFAULT, "glLockArraysEXT");
    if (pfn) pfn(first, count);
}
extern "C" void minigl_glUnlockArraysEXT( void ) {
    typedef void (*pfnglUnlockArraysEXT)(void);
    static pfnglUnlockArraysEXT pfn = (pfnglUnlockArraysEXT)dlsym(RTLD_DEFAULT, "glUnlockArraysEXT");
    if (pfn) pfn();
}
extern "C" void minigl_glBlendEquation( FxU32 mode ) {
    glBlendEquation( mode );
}

extern "C" void* minigl_get_host_context(void)
{
    return (void*)s_cgl_ctx;
}

extern "C" void* minigl_set_current_context(void* ctx)
{
    void* old = (void*)CGLGetCurrentContext();
    if (old != ctx) {
        CGLSetCurrentContext((CGLContextObj)ctx);
    }
    if (ctx && ctx == (void*)s_cgl_ctx && s_fbo != 0) {
        glBindFramebufferEXT(GL_FRAMEBUFFER_EXT, s_fbo);
    }
    return old;
}