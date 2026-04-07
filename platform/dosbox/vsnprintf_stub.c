/*
 * Minimal vsnprintf stub for the GLIDE2X.DLL MinGW build.
 *
 * glidedll.c uses vsnprintf only to fill tmpstr (a NULL pointer) for
 * non-debug error logging — the output is never actually read.
 * Providing our own implementation avoids any dependency on the UCRT
 * (api-ms-win-crt-*) which is not present in Windows 9x.
 */
#include <stdarg.h>

int vsnprintf(char *buf, unsigned int n, const char *fmt, va_list ap)
{
    (void)fmt; (void)ap;
    if (buf && n > 0) buf[0] = '\0';
    return 0;
}
