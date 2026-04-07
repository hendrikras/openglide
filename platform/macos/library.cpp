//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*     macOS specific functions for library initialisation
//*
//*         OpenGLide is OpenSource under LGPL license
//*              Originally made by Fabio Barros
//*      Modified by Paul for Glidos (http://www.glidos.net)
//**************************************************************
#ifndef WIN32

#include <stdlib.h>
#include "GlOgl.h"

class InitLibrary
{
public:
    InitLibrary( )
    {
        if ( !ClearAndGenerateLogFile( ) )
        {
            exit( 0 );
        }
        InitMainVariables( );
    }
    ~InitLibrary( )
    {
        grGlideShutdown( );
        CloseLogFile( );
    }
};

static InitLibrary initLibrary;

#endif // WIN32
