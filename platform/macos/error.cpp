//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*         macOS specific functions for reporting errors
//*
//*         OpenGLide is OpenSource under LGPL license
//*              Originally made by Fabio Barros
//*      Modified by Paul for Glidos (http://www.glidos.net)
//**************************************************************
#ifndef WIN32

#include <stdio.h>
#include "platform/error.h"

void ReportWarning(const char *message)
{
    printf("Warning: %s\n", message);
}

void ReportError(const char *message)
{
    printf("Error: %s\n", message);
}

#endif // WIN32
