//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*
//*            MiniGL passthrough — host-side entry points
//*
//*   Creates a real NSOpenGL context using OpenGLide's
//*   window/CGL infrastructure so the game renders to a
//*   host window.  No separate NSWindow is created — we
//*   reuse the OpenGLide framework's internal context.
//*
//*         OpenGLide is OpenSource under LGPL license
//**************************************************************

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <dlfcn.h>

#ifdef __APPLE__
#  include <OpenGL/gl.h>
#  include <OpenGL/gl3.h>
#  include <OpenGL/OpenGL.h>
#else
#  include <GL/gl.h>
#endif

#include "GlOgl.h"
#include "platform/window.h"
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
    if ( ! s_minigl_active )
    {
        /*
         * Use OpenGLide's window/context creation.  This gives us a
         * real NSOpenGL context backed by a proper drawable.
         * Default 640x480 — the game will override via glViewport.
         */
        OpenGL.WindowWidth  = 640;
        OpenGL.WindowHeight = 480;
        if ( ! InitialiseOpenGLWindow( (FxU)0, 0, 0, 640, 480 ) )
        {
            fprintf( stderr, "MiniGL: InitialiseOpenGLWindow FAILED\n" );
            return 0;
        }
        s_minigl_active = true;
        fprintf( stderr, "MiniGL: context created, renderer=%s\n",
                 (const char *) glGetString( GL_RENDERER ) );
    }
    s_current_ctx = hglrc;
    return 1;
}

extern "C" int minigl_wglDeleteContext( FxU32 hglrc )
{
    (void)hglrc; s_current_ctx = 0; return 1;
}

extern "C" int minigl_wglSwapBuffers( void )
{
    glFlush();
    SwapBuffers();
    return 1;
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
extern "C" void minigl_glBegin( FxU32 m )                 { glBegin( m ); }
extern "C" void minigl_glEnd( void )                      { glEnd(); }
extern "C" void minigl_glVertex2f( float x, float y )     { glVertex2f( x, y ); }
extern "C" void minigl_glVertex3f( float x, float y, float z ) { glVertex3f( x, y, z ); }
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
extern "C" void minigl_glPolygonOffset( float f, float u ) { glPolygonOffset( f, u ); }
extern "C" void minigl_glHint( FxU32 t, FxU32 m )         { glHint( t, m ); }
extern "C" void minigl_glPixelStorei( FxU32 p, int v )    { glPixelStorei( p, v ); }
