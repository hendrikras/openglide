//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*              Glide 3 Exclusive Functions
//*
//*         OpenGLide is OpenSource under LGPL license
//**************************************************************

#ifdef GLIDE3

#include <string.h>
#include "GlOgl.h"
#include "GLRender.h"
#include "platform/window.h"


//*************************************************
//* Vertex layout table (Glide 3 grVertexLayout)
//*   Stores the mapping declared by grVertexLayout so
//*   grDrawTriangle can remap the game's custom vertex
//*   struct into OpenGLide's GrVertex.
//*************************************************
#define VL_MAX_PARAMS 20

static struct {
    FxU32 param;
    FxI32 offset;
    FxU32 mode;   /* 1 = enabled, 0 = disabled */
} s_vl[ VL_MAX_PARAMS ];
static int s_vl_count = 0;

/* Extract fields from a raw game vertex (arbitrary layout)
 * into OpenGLide's GrVertex using the stored layout table. */
static void ExtractGrVertex( GrVertex *dst, const void *raw )
{
    const uint8_t *src = (const uint8_t *)raw;
    memset( dst, 0, sizeof(*dst) );

    bool has_st0 = false;

    for ( int i = 0; i < s_vl_count; i++ )
    {
        if ( !s_vl[i].mode ) continue;
        const uint8_t *p = src + s_vl[i].offset;

        switch ( s_vl[i].param )
        {
        case 0x01: /* GR_PARAM_XY  — two floats */
            dst->x = *(const float *)(p);
            dst->y = *(const float *)(p + 4);
            break;
        case 0x02: /* GR_PARAM_Z */
            dst->z = *(const float *)(p);
            dst->ooz = *(const float *)(p) > 0.0f
                       ? ( 65535.0f / *(const float *)(p) )
                       : 65535.0f;
            break;
        case 0x03: /* GR_PARAM_W */
        case 0x04: /* GR_PARAM_Q  — reciprocal W */
            dst->oow = *(const float *)(p);
            /* derive ooz so depth-buffered primitives work */
            dst->ooz = dst->oow > 0.0f ? ( 65535.0f * dst->oow ) : 65535.0f;
            break;
        case 0x10: /* GR_PARAM_A */
            dst->a = *(const float *)(p);
            break;
        case 0x20: /* GR_PARAM_RGB — three floats */
            dst->r = *(const float *)(p);
            dst->g = *(const float *)(p + 4);
            dst->b = *(const float *)(p + 8);
            break;
        case 0x30: /* GR_PARAM_PARGB — packed ARGB DWORD */
        {
            FxU32 argb = *(const FxU32 *)(p);
            dst->a = (float)((argb >> 24) & 0xFF);
            dst->r = (float)((argb >> 16) & 0xFF);
            dst->g = (float)((argb >>  8) & 0xFF);
            dst->b = (float)( argb        & 0xFF);
            break;
        }
        case 0x40: /* GR_PARAM_ST0 — two floats s, t */
            dst->tmuvtx[0].sow = *(const float *)(p);
            dst->tmuvtx[0].tow = *(const float *)(p + 4);
            has_st0 = true;
            break;
        case 0x50: /* GR_PARAM_Q0 — perspective-correct texture W */
            dst->tmuvtx[0].oow = *(const float *)(p);
            break;
#if GLIDE_NUM_TMU > 1
        case 0x60: /* GR_PARAM_ST1 */
            dst->tmuvtx[1].sow = *(const float *)(p);
            dst->tmuvtx[1].tow = *(const float *)(p + 4);
            break;
        case 0x61: /* GR_PARAM_Q1 */
            dst->tmuvtx[1].oow = *(const float *)(p);
            break;
#endif
        default:
            break;
        }
    }

    // DOSBox-X copies sizeof(GrVertex)=60 bytes from the guest vertex pointer into
    // a host GrVertex before calling grDrawTriangle. In the host GrVertex layout,
    // tmuvtx[0].sow sits at byte 36 and .tow at byte 40. When the game uses a custom
    // vertex layout that does NOT include ST0 (mode=GR_PARAM_DISABLE), the guest still
    // fills the standard GrVertex positions — but our layout loop skips them.
    // Fall back to the standard GrVertex offsets so texture coordinates are not lost.
    if ( !has_st0 )
    {
        static const size_t SOW_OFF = 36;   /* offsetof(GrVertex, tmuvtx[0].sow) */
        static const size_t TOW_OFF = 40;   /* offsetof(GrVertex, tmuvtx[0].tow) */
        dst->tmuvtx[0].sow = *(const float *)(src + SOW_OFF);
        dst->tmuvtx[0].tow = *(const float *)(src + TOW_OFF);
    }
}

//*************************************************
//* Glide 3 draw wrappers (void* instead of GrVertex*)
//*   When a vertex layout has been declared via
//*   grVertexLayout, remap the raw game vertex into
//*   OpenGLide's GrVertex before forwarding to the
//*   render pipeline.
//*************************************************
FX_ENTRY void FX_CALL
grDrawPoint( void *pt )
{
    if ( s_vl_count > 0 ) {
        GrVertex v;
        ExtractGrVertex( &v, pt );
        RenderAddPoint( &v, true );
    } else {
        RenderAddPoint( (const GrVertex *)pt, true );
    }
    if ( Glide.State.RenderBuffer == GR_BUFFER_FRONTBUFFER )
    {
        RenderDrawTriangles( );
        glFlush( );
    }
}

FX_ENTRY void FX_CALL
grDrawLine( void *v1, void *v2 )
{
    if ( s_vl_count > 0 ) {
        GrVertex va, vb;
        ExtractGrVertex( &va, v1 );
        ExtractGrVertex( &vb, v2 );
        RenderAddLine( &va, &vb, true );
    } else {
        RenderAddLine( (const GrVertex *)v1, (const GrVertex *)v2, true );
    }
    if ( Glide.State.RenderBuffer == GR_BUFFER_FRONTBUFFER )
    {
        RenderDrawTriangles( );
        glFlush( );
    }
}

extern int g_triangles_this_frame;  // grguBuffer.cpp — used to detect 3D vs 2D frames

FX_ENTRY void FX_CALL
grDrawTriangle( void *a, void *b, void *c )
{
    g_triangles_this_frame++;
    if ( s_vl_count > 0 ) {
        GrVertex va, vb, vc;
        ExtractGrVertex( &va, a );
        ExtractGrVertex( &vb, b );
        ExtractGrVertex( &vc, c );
        RenderAddTriangle( &va, &vb, &vc, true );
    } else {
        const GrVertex *va = (const GrVertex *)a;
        const GrVertex *vb = (const GrVertex *)b;
        const GrVertex *vc = (const GrVertex *)c;
        RenderAddTriangle( va, vb, vc, true );
    }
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
    case GR_MEMORY_FB:                 params[0] = 8 * 1024 * 1024; break;
    case GR_MEMORY_TMU:                params[0] = 8 * 1024 * 1024; break;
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
//*   Stores each param/offset/mode in the layout table
//*   so ExtractGrVertex() can remap fields later.
//*   Calling with mode=0 disables that component.
//*   Called from grGlideShutdown (via grVertexLayout
//*   reset) with count=0 to clear the table.
//*************************************************
FX_ENTRY void FX_CALL
grVertexLayout( FxU32 param, FxI32 offset, FxU32 mode )
{
    GlideMsg( "grVertexLayout( param=%u, offset=%d, mode=%u )\n", param, offset, mode );

    /* Find and update existing entry for this param */
    for ( int i = 0; i < s_vl_count; i++ )
    {
        if ( s_vl[i].param == param )
        {
            s_vl[i].offset = offset;
            s_vl[i].mode   = mode;
            return;
        }
    }
    /* Add new entry */
    if ( s_vl_count < VL_MAX_PARAMS )
    {
        s_vl[ s_vl_count ].param  = param;
        s_vl[ s_vl_count ].offset = offset;
        s_vl[ s_vl_count ].mode   = mode;
        s_vl_count++;
    }
}

//*************************************************
//* grDrawVertexArray - draw vertex pointer array
//*   (array of pointers to vertices, not yet implemented)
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
//*   Vertices are laid out linearly at `stride` bytes
//*   apart. Dispatches triangles via RenderAddTriangle
//*   after remapping with the stored vertex layout.
//*
//*   Glide 3 draw modes (GrLfbBypassMode_t):
//*     0 = GR_POINTS
//*     1 = GR_LINE_STRIP
//*     2 = GR_LINES
//*     3 = GR_POLYGON
//*     4 = GR_TRIANGLE_STRIP
//*     5 = GR_TRIANGLE_FAN
//*     6 = GR_TRIANGLES
//*     7 = GR_TRIANGLE_STRIP_CONTINUE
//*     8 = GR_TRIANGLE_FAN_CONTINUE
//*************************************************
FX_ENTRY void FX_CALL
grDrawVertexArrayLinear( FxU32 mode, FxU32 count, void *pointers, FxU32 stride )
{
    static int s_logged = 0;
    if ( !s_logged++ )
        GlideMsg( "grDrawVertexArrayLinear( mode=%u, count=%u, stride=%u )\n",
                  mode, count, stride );

    if ( count == 0 || pointers == NULL ) return;
    if ( stride == 0 ) stride = sizeof( GrVertex );

    const uint8_t *base = (const uint8_t *)pointers;
    GrVertex va, vb, vc;

#define VTX(n) (base + (n) * stride)

    switch ( mode )
    {
    case 6: /* GR_TRIANGLES — groups of 3 */
        for ( FxU32 i = 0; i + 2 < count; i += 3 )
        {
            ExtractGrVertex( &va, VTX(i)   );
            ExtractGrVertex( &vb, VTX(i+1) );
            ExtractGrVertex( &vc, VTX(i+2) );
            RenderAddTriangle( &va, &vb, &vc, true );
        }
        break;

    case 4: /* GR_TRIANGLE_STRIP */
    case 7: /* GR_TRIANGLE_STRIP_CONTINUE */
        for ( FxU32 i = 0; i + 2 < count; i++ )
        {
            if ( i & 1 ) {
                ExtractGrVertex( &va, VTX(i+1) );
                ExtractGrVertex( &vb, VTX(i)   );
                ExtractGrVertex( &vc, VTX(i+2) );
            } else {
                ExtractGrVertex( &va, VTX(i)   );
                ExtractGrVertex( &vb, VTX(i+1) );
                ExtractGrVertex( &vc, VTX(i+2) );
            }
            RenderAddTriangle( &va, &vb, &vc, true );
        }
        break;

    case 5: /* GR_TRIANGLE_FAN */
    case 8: /* GR_TRIANGLE_FAN_CONTINUE */
        ExtractGrVertex( &va, VTX(0) );
        for ( FxU32 i = 1; i + 1 < count; i++ )
        {
            ExtractGrVertex( &vb, VTX(i)   );
            ExtractGrVertex( &vc, VTX(i+1) );
            RenderAddTriangle( &va, &vb, &vc, true );
        }
        break;

    case 3: /* GR_POLYGON — fan from first vertex */
        ExtractGrVertex( &va, VTX(0) );
        for ( FxU32 i = 1; i + 1 < count; i++ )
        {
            ExtractGrVertex( &vb, VTX(i)   );
            ExtractGrVertex( &vc, VTX(i+1) );
            RenderAddTriangle( &va, &vb, &vc, true );
        }
        break;

    case 0: /* GR_POINTS */
        for ( FxU32 i = 0; i < count; i++ )
        {
            ExtractGrVertex( &va, VTX(i) );
            RenderAddPoint( &va, true );
        }
        break;

    case 1: /* GR_LINE_STRIP */
        for ( FxU32 i = 0; i + 1 < count; i++ )
        {
            ExtractGrVertex( &va, VTX(i)   );
            ExtractGrVertex( &vb, VTX(i+1) );
            RenderAddLine( &va, &vb, true );
        }
        break;

    case 2: /* GR_LINES — pairs */
        for ( FxU32 i = 0; i + 1 < count; i += 2 )
        {
            ExtractGrVertex( &va, VTX(i)   );
            ExtractGrVertex( &vb, VTX(i+1) );
            RenderAddLine( &va, &vb, true );
        }
        break;

    default:
        GlideMsg( "grDrawVertexArrayLinear: unknown mode %u\n", mode );
        break;
    }

#undef VTX

    if ( Glide.State.RenderBuffer == GR_BUFFER_FRONTBUFFER )
    {
        RenderDrawTriangles( );
        glFlush( );
    }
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

//*************************************************
//* grTexManAddress — return managed tex start address for a TMU
//*   Equivalent to grTexMinAddress; always 0 in this implementation.
//*************************************************
FX_ENTRY FxU32 FX_CALL
grTexManAddress( GrChipID_t tmu )
{
#ifdef OGL_DONE
    GlideMsg( "grTexManAddress( %d ) = 0\n", tmu );
#endif
    (void)tmu;
    return 0;
}

#endif /* GLIDE3 */
