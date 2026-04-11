//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*              Glide 3 Exclusive Functions
//*
//*         OpenGLide is OpenSource under LGPL license
//**************************************************************

#ifdef GLIDE3

#include "GlOgl.h"
#include "GLRender.h"
#include "platform/window.h"

//*************************************************
//* Glide 3 draw wrappers (void* instead of GrVertex*)
//*************************************************
FX_ENTRY void FX_CALL
grDrawPoint( void *pt )
{
    const GrVertex *v = (const GrVertex *)pt;
    RenderAddPoint( v, true );
    if ( Glide.State.RenderBuffer == GR_BUFFER_FRONTBUFFER )
    {
        RenderDrawTriangles( );
        glFlush( );
    }
}

FX_ENTRY void FX_CALL
grDrawLine( void *v1, void *v2 )
{
    const GrVertex *a = (const GrVertex *)v1;
    const GrVertex *b = (const GrVertex *)v2;
    RenderAddLine( a, b, true );
    if ( Glide.State.RenderBuffer == GR_BUFFER_FRONTBUFFER )
    {
        RenderDrawTriangles( );
        glFlush( );
    }
}

FX_ENTRY void FX_CALL
grDrawTriangle( void *a, void *b, void *c )
{
    RenderAddTriangle( (const GrVertex *)a, (const GrVertex *)b, (const GrVertex *)c, true );
    if ( Glide.State.RenderBuffer == GR_BUFFER_FRONTBUFFER )
    {
        RenderDrawTriangles( );
        glFlush( );
    }
}

//*************************************************
//* grFinish - flush GPU pipeline
//*************************************************
FX_ENTRY void FX_CALL
grFinish( void )
{
#ifdef OGL_DONE
    GlideMsg( "grFinish()\n" );
#endif
    glFinish();
}

//*************************************************
//* grGet - query board/driver capabilities
//*************************************************
FX_ENTRY FxBool FX_CALL
grGet( FxU32 pname, FxU32 plength, FxI32 *params )
{
#ifdef OGL_DONE
    GlideMsg( "grGet( %u, %u, --- )\n", pname, plength );
#endif

    if ( !params || plength < 4 )
        return FXFALSE;

    switch ( pname )
    {
    case GR_BITS_DEPTH:                params[0] = 16; break;
    case GR_BITS_RGBA:                 params[0] = 0x08080808; break;
    case GR_FIFO_FULLNESS:             params[0] = 0; break;
    case GR_FOG_TABLE_ENTRIES:         params[0] = GR_FOG_TABLE_SIZE; break;
    case GR_GAMMA_TABLE_ENTRIES:       params[0] = 0; break;
    case GR_IS_BUSY:                   params[0] = FXFALSE; break;
    case GR_LFB_PIXEL_PIPE:            params[0] = FXFALSE; break;
    case GR_MAX_TEXTURE_SIZE:          params[0] = 256; break;
    case GR_MAX_TEXTURE_ASPECT_RATIO:  params[0] = 3; break;
    case GR_MEMORY_FB:                 params[0] = 4 * 1024 * 1024; break;
    case GR_MEMORY_TMU:                params[0] = 4 * 1024 * 1024; break;
    case GR_MEMORY_UMA:                params[0] = FXFALSE; break;
    case GR_NUM_BOARDS:                params[0] = 1; break;
    case GR_NUM_POWER_OF_TWO_TEXTURES: params[0] = 1; break;
    case GR_NUM_FB:                    params[0] = 2; break;
    case GR_NUM_TMU:                   params[0] = 1; break;
    case GR_PENDING_BUFFERSWAPS:       params[0] = 0; break;
    case GR_REVISION_FB:               params[0] = 1; break;
    case GR_REVISION_TMU:              params[0] = 1; break;
    case GR_STATS_LINES:               params[0] = 0; break;
    case GR_STATS_PIXELS:              params[0] = 0; break;
    case GR_STATS_POINTS:              params[0] = 0; break;
    case GR_STATS_TRIANGLES:           params[0] = 0; break;
    case GR_TEXTURE_ALIGN:             params[0] = 8; break;
    default: return FXFALSE;
    }
    return FXTRUE;
}

//*************************************************
//* grGetString - query version/vendor strings
//*************************************************
FX_ENTRY const char * FX_CALL
grGetString( FxU32 pname )
{
#ifdef OGL_DONE
    GlideMsg( "grGetString( %u )\n", pname );
#endif

    switch ( pname )
    {
    case GR_EXTENSION:  return "";
    case GR_HARDWARE:   return "Voodoo2";
    case GR_RENDERER:   return "OpenGLide";
    case GR_VENDOR:     return "3Dfx Interactive";
    case GR_VERSION:    return "3.00";
    default:            return NULL;
    }
}

//*************************************************
//* grReset - reset performance counters (noop)
//*************************************************
FX_ENTRY FxBool FX_CALL
grReset( FxU32 what )
{
#ifdef OGL_DONE
    GlideMsg( "grReset( %u )\n", what );
#endif
    (void)what;
    return FXTRUE;
}

//*************************************************
//* grGetProcAddress - extension lookup (none)
//*************************************************
FX_ENTRY GrProc FX_CALL
grGetProcAddress( char *procName )
{
#ifdef OGL_DONE
    GlideMsg( "grGetProcAddress( %s )\n", procName ? procName : "(null)" );
#endif
    (void)procName;
    return NULL;
}

//*************************************************
//* grEnable / grDisable - optional mode toggles
//*************************************************
FX_ENTRY void FX_CALL
grEnable( GrEnableMode_t mode )
{
#ifdef OGL_DONE
    GlideMsg( "grEnable( %u )\n", mode );
#endif
    (void)mode;
}

FX_ENTRY void FX_CALL
grDisable( GrEnableMode_t mode )
{
#ifdef OGL_DONE
    GlideMsg( "grDisable( %u )\n", mode );
#endif
    (void)mode;
}

//*************************************************
//* grCoordinateSpace - coordinate system select
//*************************************************
FX_ENTRY void FX_CALL
grCoordinateSpace( GrCoordinateSpaceMode_t mode )
{
#ifdef OGL_DONE
    GlideMsg( "grCoordinateSpace( %u )\n", mode );
#endif
    (void)mode;
}

//*************************************************
//* guGammaCorrectionRGB - per-channel gamma adjust
//*************************************************
FX_ENTRY void FX_CALL
guGammaCorrectionRGB( FxFloat red, FxFloat green, FxFloat blue )
{
#ifdef OGL_DONE
    GlideMsg( "guGammaCorrectionRGB( %f, %f, %f )\n", red, green, blue );
#endif
    // Collapse to a single value; SetGamma is a no-op on macOS
    SetGamma( ( red + green + blue ) / 3.0f );
}

//*************************************************
//* grVertexLayout - declare vertex component layout
//*************************************************
FX_ENTRY void FX_CALL
grVertexLayout( FxU32 param, FxI32 offset, FxU32 mode )
{
#ifdef OGL_DONE
    GlideMsg( "grVertexLayout( %u, %d, %u )\n", param, offset, mode );
#endif
    (void)param; (void)offset; (void)mode;
}

//*************************************************
//* grDrawVertexArray - draw vertex pointer array
//*************************************************
FX_ENTRY void FX_CALL
grDrawVertexArray( FxU32 mode, FxU32 count, void *pointers )
{
#ifdef OGL_DONE
    GlideMsg( "grDrawVertexArray( %u, %u, --- )\n", mode, count );
#endif
    (void)mode; (void)count; (void)pointers;
}

//*************************************************
//* grDrawVertexArrayLinear - draw packed vertex array
//*************************************************
FX_ENTRY void FX_CALL
grDrawVertexArrayLinear( FxU32 mode, FxU32 count, void *pointers, FxU32 stride )
{
#ifdef OGL_DONE
    GlideMsg( "grDrawVertexArrayLinear( %u, %u, ---, %u )\n", mode, count, stride );
#endif
    (void)mode; (void)count; (void)pointers; (void)stride;
}

//*************************************************
//* grQueryResolutions - enumerate display resolutions (none reported)
//*************************************************
FX_ENTRY FxBool FX_CALL
grQueryResolutions( const void *resTemplate, void *output )
{
#ifdef OGL_DONE
    GlideMsg( "grQueryResolutions()\n" );
#endif
    (void)resTemplate; (void)output;
    return FXFALSE;
}

//*************************************************
//* grSelectContext - select rendering context (noop: single context)
//*************************************************
FX_ENTRY FxBool FX_CALL
grSelectContext( FxU32 context )
{
#ifdef OGL_DONE
    GlideMsg( "grSelectContext( %u )\n", context );
#endif
    (void)context;
    return FXTRUE;
}

//*************************************************
//* grDepthRange - map Glide depth to OpenGL
//*************************************************
FX_ENTRY void FX_CALL
grDepthRange( FxFloat n, FxFloat f )
{
#ifdef OGL_DONE
    GlideMsg( "grDepthRange( %f, %f )\n", n, f );
#endif
    glDepthRange( (GLclampd)(n / 65535.0), (GLclampd)(f / 65535.0) );
}

//*************************************************
//* grViewport - set the rendering viewport
//*************************************************
FX_ENTRY void FX_CALL
grViewport( FxI32 x, FxI32 y, FxI32 width, FxI32 height )
{
#ifdef OGL_DONE
    GlideMsg( "grViewport( %d, %d, %d, %d )\n", x, y, width, height );
#endif
    glViewport( x, y, width, height );
}

#endif /* GLIDE3 */
