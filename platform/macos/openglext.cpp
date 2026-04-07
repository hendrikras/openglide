//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*   macOS specific functions for handling OpenGL extensions
//*
//*         OpenGLide is OpenSource under LGPL license
//*              Originally made by Fabio Barros
//*      Modified by Paul for Glidos (http://www.glidos.net)
//**************************************************************
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#if !defined C_USE_SDL && !defined WIN32

#include <dlfcn.h>
#include "platform/openglext.h"

ExtFn OGLGetProcAddress(const char *x)
{
    static void *handle = NULL;
    if (!handle) {
        handle = dlopen("/System/Library/Frameworks/OpenGL.framework/OpenGL",
                        RTLD_LAZY);
    }
    if (handle) {
        return (ExtFn)dlsym(handle, x);
    }
    return NULL;
}

#endif // !C_USE_SDL && !WIN32
