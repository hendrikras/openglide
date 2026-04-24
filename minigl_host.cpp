//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*
//*            MiniGL passthrough — host-side entry points
//*
//*   DOSBox-X forwards Win9x OpenGL calls to this module. We reuse the
//*   NSOpenGLContext / NSWindow plumbing from the Glide path so the guest
//*   gets a proper host GL context without any Glide translation in the
//*   middle.
//*
//*         OpenGLide is OpenSource under LGPL license
//**************************************************************

#include <stdio.h>
#include <string.h>

#ifdef __APPLE__
#  include <OpenGL/gl.h>
#  include <OpenGL/glu.h>
#else
#  include <GL/gl.h>
#  include <GL/glu.h>
#endif

#include "GlOgl.h"
#include "platform/window.h"

// Dispatch indices shared with the guest DLL.
#include "platform/dosbox/minigl_proto.h"

// ------------------------------------------------------------------
// Lifecycle
// ------------------------------------------------------------------

static bool  s_minigl_active   = false;
static FxU32 s_next_context_id = 1;   // HGLRC value we hand back to the guest
static FxU32 s_current_ctx     = 0;

extern "C" FxU32 minigl_wglCreateContext( void )
{
    if ( ! s_minigl_active )
    {
        // Reuse OpenGLide's window/context creation. The guest hasn't told us
        // a resolution, so default to 640×480 — games override this via
        // glViewport immediately after wglCreateContext anyway.
        OpenGL.WindowWidth  = 640;
        OpenGL.WindowHeight = 480;
        if ( ! InitialiseOpenGLWindow( (FxU)0, 0, 0, 640, 480 ) )
        {
            fprintf( stderr, "MiniGL: InitialiseOpenGLWindow FAILED\n" );
            return 0;
        }
        s_minigl_active = true;
        fprintf( stderr, "MiniGL: context created (renderer=%s)\n",
                 (const char *) glGetString( GL_RENDERER ) );
    }
    return s_next_context_id++;
}

extern "C" int minigl_wglMakeCurrent( FxU32 hglrc )
{
    // Single-context for now; bookkeeping only.
    s_current_ctx = hglrc;
    return 1;
}

extern "C" int minigl_wglDeleteContext( FxU32 hglrc )
{
    (void)hglrc;
    if ( s_minigl_active )
    {
        FinaliseOpenGLWindow( );
        s_minigl_active = false;
    }
    s_current_ctx = 0;
    return 1;
}

extern "C" int minigl_wglSwapBuffers( void )
{
    glFlush( );
    SwapBuffers( );
    return 1;
}

// ------------------------------------------------------------------
// Simple pass-through calls (no pointer args, no return value).
// DOSBox-X unpacks the guest scratch and calls these directly.
// ------------------------------------------------------------------

extern "C" void minigl_glClear( FxU32 mask )              { glClear( mask ); }
extern "C" void minigl_glClearColor( float r, float g, float b, float a )
                                                           { glClearColor( r, g, b, a ); }
extern "C" void minigl_glClearDepth( double d )            { glClearDepth( d ); }
extern "C" void minigl_glViewport( int x, int y, int w, int h )
                                                           { glViewport( x, y, w, h ); }
extern "C" void minigl_glEnable( FxU32 cap )               { glEnable( cap ); }
extern "C" void minigl_glDisable( FxU32 cap )              { glDisable( cap ); }
extern "C" void minigl_glBlendFunc( FxU32 s, FxU32 d )     { glBlendFunc( s, d ); }
extern "C" void minigl_glDepthFunc( FxU32 f )              { glDepthFunc( f ); }
extern "C" void minigl_glDepthMask( int flag )             { glDepthMask( (GLboolean)flag ); }
extern "C" void minigl_glAlphaFunc( FxU32 f, float ref )   { glAlphaFunc( f, ref ); }
extern "C" void minigl_glCullFace( FxU32 m )               { glCullFace( m ); }
extern "C" void minigl_glShadeModel( FxU32 m )             { glShadeModel( m ); }
extern "C" void minigl_glColorMask( int r, int g, int b, int a )
                                                           { glColorMask( r, g, b, a ); }
extern "C" void minigl_glScissor( int x, int y, int w, int h )
                                                           { glScissor( x, y, w, h ); }
extern "C" void minigl_glMatrixMode( FxU32 m )             { glMatrixMode( m ); }
extern "C" void minigl_glLoadIdentity( void )              { glLoadIdentity( ); }
extern "C" void minigl_glPushMatrix( void )                { glPushMatrix( ); }
extern "C" void minigl_glPopMatrix( void )                 { glPopMatrix( ); }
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
extern "C" void minigl_glLoadMatrixf( const float *m )     { glLoadMatrixf( m ); }
extern "C" void minigl_glMultMatrixf( const float *m )     { glMultMatrixf( m ); }

extern "C" void minigl_glBegin( FxU32 mode )               { glBegin( mode ); }
extern "C" void minigl_glEnd( void )                       { glEnd( ); }
extern "C" void minigl_glVertex2f( float x, float y )      { glVertex2f( x, y ); }
extern "C" void minigl_glVertex3f( float x, float y, float z )
                                                           { glVertex3f( x, y, z ); }
extern "C" void minigl_glVertex3fv( const float *v )       { glVertex3fv( v ); }
extern "C" void minigl_glTexCoord2f( float s, float t )    { glTexCoord2f( s, t ); }
extern "C" void minigl_glTexCoord2fv( const float *v )     { glTexCoord2fv( v ); }
extern "C" void minigl_glColor3f( float r, float g, float b )
                                                           { glColor3f( r, g, b ); }
extern "C" void minigl_glColor4f( float r, float g, float b, float a )
                                                           { glColor4f( r, g, b, a ); }
extern "C" void minigl_glColor3ubv( const unsigned char *v ){ glColor3ubv( v ); }
extern "C" void minigl_glColor4ubv( const unsigned char *v ){ glColor4ubv( v ); }
extern "C" void minigl_glNormal3f( float x, float y, float z )
                                                           { glNormal3f( x, y, z ); }
extern "C" void minigl_glNormal3fv( const float *v )       { glNormal3fv( v ); }

// Texture. `glGenTextures` returns IDs allocated by the host driver; we hand
// them straight back to the guest which treats them as opaque.
extern "C" void minigl_glGenTextures( int n, FxU32 *out )
{
    glGenTextures( n, (GLuint *)out );
}
extern "C" void minigl_glDeleteTextures( int n, const FxU32 *ids )
{
    glDeleteTextures( n, (const GLuint *)ids );
}
extern "C" void minigl_glBindTexture( FxU32 target, FxU32 tex )
{
    glBindTexture( target, tex );
}
extern "C" void minigl_glTexImage2D( FxU32 tgt, int lv, int ifmt, int w, int h,
                                     int bdr, FxU32 fmt, FxU32 type,
                                     const void *pix )
{
    glTexImage2D( tgt, lv, ifmt, w, h, bdr, fmt, type, pix );
}
extern "C" void minigl_glTexSubImage2D( FxU32 tgt, int lv, int xo, int yo,
                                        int w, int h, FxU32 fmt, FxU32 type,
                                        const void *pix )
{
    glTexSubImage2D( tgt, lv, xo, yo, w, h, fmt, type, pix );
}
extern "C" void minigl_glTexParameteri( FxU32 t, FxU32 p, int v )
{
    glTexParameteri( t, p, v );
}
extern "C" void minigl_glTexParameterf( FxU32 t, FxU32 p, float v )
{
    glTexParameterf( t, p, v );
}
extern "C" void minigl_glTexEnvi( FxU32 t, FxU32 p, int v )
{
    glTexEnvi( t, p, v );
}
extern "C" void minigl_glTexEnvf( FxU32 t, FxU32 p, float v )
{
    glTexEnvf( t, p, v );
}

// Queries. GetString writes into a guest buffer (supplied by DOSBox-X).
extern "C" const char * minigl_glGetString( FxU32 name )
{
    const char *s = (const char *) glGetString( name );
    return s ? s : "";
}
extern "C" void minigl_glGetIntegerv( FxU32 pname, int *out )
{
    glGetIntegerv( pname, out );
}
extern "C" FxU32 minigl_glGetError( void )
{
    return glGetError( );
}
extern "C" void minigl_glGetFloatv( FxU32 pname, float *out )
{
    glGetFloatv( pname, out );
}

extern "C" void minigl_glFinish( void )                    { glFinish( ); }
extern "C" void minigl_glFlush( void )                     { glFlush( ); }
extern "C" void minigl_glReadPixels( int x, int y, int w, int h, FxU32 fmt,
                                     FxU32 type, void *out )
{
    glReadPixels( x, y, w, h, fmt, type, out );
}
extern "C" void minigl_glPolygonMode( FxU32 f, FxU32 m )   { glPolygonMode( f, m ); }
extern "C" void minigl_glPolygonOffset( float f, float u ) { glPolygonOffset( f, u ); }
extern "C" void minigl_glHint( FxU32 t, FxU32 m )          { glHint( t, m ); }
extern "C" void minigl_glPixelStorei( FxU32 p, int v )     { glPixelStorei( p, v ); }
