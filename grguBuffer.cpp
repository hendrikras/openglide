//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*                    Buffer functions
//*
//*         OpenGLide is OpenSource under LGPL license
//*              Originally made by Fabio Barros
//*      Modified by Paul for Glidos (http://www.glidos.net)
//*               Linux version by Simon White
//**************************************************************

#include <stdio.h>
#include <string.h>

#include "GlOgl.h"
#include "GLRender.h"

#include "platform/window.h"

// extern functions
void ConvertColorF( GrColor_t GlideColor, float &R, float &G, float &B, float &A );

#define BLUE_SCREEN     (0x07FF)   // sentinel marking unwritten LFB pixels

// Triangles submitted since last grBufferSwap. Used to distinguish 3D frames
// (skip LFB autoblit — the "pixel" values are garbage from engine init) from
// 2D/video frames (do autoblit — the LFB contains real pixel data).
int g_triangles_this_frame = 0;

// Blit DstBuffer (RGB565 pixels from the LFB page handler) to the GL backbuffer
// as a textured quad covering all non-sentinel pixels.
static void AutoblitLFB( void )
{
    if ( ! Glide.DstBuffer.Address ) return;

    FxU32 ii, x, y;
    FxU32 maxx = 0, maxy = 0;
    FxU32 minx = Glide.WindowWidth, miny = Glide.WindowHeight;

    for ( ii = 0, x = 0, y = 0; ii < Glide.WindowTotalPixels; ii++ )
    {
        if ( Glide.DstBuffer.Address[ ii ] != BLUE_SCREEN )
        {
            if ( x > maxx ) maxx = x;
            if ( y > maxy ) maxy = y;
            if ( x < minx ) minx = x;
            if ( y < miny ) miny = y;

            OpenGL.tmpBuf[ ii ] =
                ( Glide.DstBuffer.Address[ ii ] & 0x001F ) << 19 |  // B
                ( Glide.DstBuffer.Address[ ii ] & 0x07E0 ) << 5  |  // G
                ( Glide.DstBuffer.Address[ ii ] >> 8 );             // R
            Glide.DstBuffer.Address[ ii ] = BLUE_SCREEN;
        }
        else
        {
            OpenGL.tmpBuf[ ii ] = 0xFFFFFFFF;
        }

        x++;
        if ( x == Glide.WindowWidth ) { x = 0; y++; }
    }

    if ( maxx < minx ) return;   // no dirty pixels

    maxx++; maxy++;
    FxU32 ysize = maxy - miny;

    glPushAttrib( GL_COLOR_BUFFER_BIT | GL_TEXTURE_BIT | GL_DEPTH_BUFFER_BIT );
    glDisable( GL_BLEND );
    glEnable( GL_TEXTURE_2D );
    glAlphaFunc( GL_EQUAL, 0.0f );
    glEnable( GL_ALPHA_TEST );
    glDepthMask( GL_FALSE );
    glDisable( GL_DEPTH_TEST );

    glBindTexture( GL_TEXTURE_2D, Glide.LFBTexture );
    glTexSubImage2D( GL_TEXTURE_2D, 0, 0, 0, Glide.WindowWidth, ysize, GL_RGBA,
        GL_UNSIGNED_BYTE, OpenGL.tmpBuf + ( miny * Glide.WindowWidth ) );

    glTexEnvi( GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE );

    glBegin( GL_QUADS );
        glColor3f( 1.0f, 1.0f, 1.0f );
        glTexCoord2f( (float)minx / Glide.LFBTextureSize, 0.0f );
        glVertex2f( (float)minx, (float)miny );
        glTexCoord2f( (float)maxx / Glide.LFBTextureSize, 0.0f );
        glVertex2f( (float)maxx, (float)miny );
        glTexCoord2f( (float)maxx / Glide.LFBTextureSize, (float)ysize / Glide.LFBTextureSize );
        glVertex2f( (float)maxx, (float)maxy );
        glTexCoord2f( (float)minx / Glide.LFBTextureSize, (float)ysize / Glide.LFBTextureSize );
        glVertex2f( (float)minx, (float)maxy );
    glEnd( );

    glPopAttrib( );
}


//*************************************************
//* Clear all the Buffers
//*************************************************
FX_ENTRY void FX_CALL
grBufferClear( GrColor_t color, GrAlpha_t alpha, FxU16 depth )
{
    { static int _n=0; if(_n<3) { _n++; GlideMsg( "grBufferClear( 0x%X, %d, %d ) #%d\n", color, alpha, depth, _n ); } }

    static GrColor_t    old_color = 0;
    static float        BR = 0.0f,
                        BG = 0.0f,
                        BB = 0.0f,
                        BA = 0.0f;
    static unsigned int Bits;

    Bits = 0;

    RenderDrawTriangles( );

    if ( OpenGL.ColorMask )
    {
        Bits = GL_COLOR_BUFFER_BIT;
        if ( color != old_color )
        {
            old_color = color;
            ConvertColorF( color, BR, BG, BB, BA );
        }
        glClearColor( BR, BG, BB, BA );
    }

    if ( Glide.State.DepthBufferWritting )
    {
        glClearDepth( depth * D1OVER65535 );
        Bits |= GL_DEPTH_BUFFER_BIT;
    }

	if ( ! OpenGL.Clipping )
	{
	    glClear( Bits );
	}
	else
	{
		glEnable( GL_SCISSOR_TEST );
		glClear( Bits );
		glDisable( GL_SCISSOR_TEST );
	}
#ifdef OPENGL_DEBUG
    GLErro( "grBufferClear" );
#endif
}

//*************************************************
//* Swaps Front and Back Buffers
//*************************************************
FX_ENTRY void FX_CALL
grBufferSwap( int swap_interval )
{
    RenderDrawTriangles( );
    g_triangles_this_frame = 0;

    PresentFrame( );

#ifdef OGL_DEBUG
    static float    Temp = 1.0f;

    if ( OGLRender.FrameTriangles > OGLRender.MaxTriangles )
    {
        OGLRender.MaxTriangles = OGLRender.FrameTriangles;
    }
    OGLRender.FrameTriangles = 0;
#endif

    SwapBuffers( );

#ifdef OGL_DEBUG
    RDTSC( FinalTick );
    Temp = (float)(FinalTick - InitialTick);
    FpsAux += Temp;
    Frame++;
    RDTSC( InitialTick );
#endif

#ifdef OPENGL_DEBUG
    GLErro( "grBufferSwap" );
#endif
}

//*************************************************
//* Return the number of queued buffer swap requests
//* Always 0, never pending
//*************************************************
FX_ENTRY int FX_CALL
grBufferNumPending( void )
{
#ifdef OGL_DONE
    GlideMsg( "grBufferNumPending( ) = 0\n" );
#endif

    return 0; 
}

//*************************************************
//* Defines the Buffer to Render
//*************************************************
FX_ENTRY void FX_CALL
grRenderBuffer( GrBuffer_t dwBuffer )
{
#ifdef OGL_DONE
    GlideMsg( "grRenderBuffer( %d )\n", dwBuffer );
#endif

    RenderDrawTriangles( );

    Glide.State.RenderBuffer = dwBuffer;

    // Valid parameters are only FRONT and BACK ( 0x0 and 0x1 )
    OpenGL.RenderBuffer = GL_FRONT + dwBuffer;

    glDrawBuffer( OpenGL.RenderBuffer );

#ifdef OPENGL_DEBUG
    GLErro( "grRenderBuffer" );
#endif
}
