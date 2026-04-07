//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*             macOS Specific includes and macros
//*
//*         OpenGLide is OpenSource under LGPL license
//*              Originally made by Fabio Barros
//*      Modified by Paul for Glidos (http://www.glidos.net)
//*               Linux version by Simon White
//**************************************************************
#ifndef WIN32

#ifndef __PLATFORM_H__
#define __PLATFORM_H__

#include <string.h>
#define __STDC_LIMIT_MACROS
#include <stdint.h>
#include <stdlib.h>
#include <unistd.h>
#define _strtime(s) {time_t t = time(0); strftime(s, 99, "%H:%M:%S", localtime (&t));}
#define _strdate(s) {time_t t = time(0); strftime(s, 99, "%d %b %Y", localtime (&t));}
#define ZeroMemory(d,l) memset(d,0,l)
#define CopyMemory(d,s,l) memcpy(d,s,l)
#ifndef max
#define max(x,y) ((x) < (y) ? (y) : (x))
#endif

// No fastcall on arm64 / x86-64
#define FASTCALL

#define VARARGDECL(t) extern "C" t
typedef void (*ExtFn)();

#endif // __PLATFORM_H__

#endif // WIN32
