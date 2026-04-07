//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*            macOS specific clock functions
//*
//*         OpenGLide is OpenSource under LGPL license
//*              Originally made by Fabio Barros
//*      Modified by Paul for Glidos (http://www.glidos.net)
//**************************************************************
#ifndef WIN32

#include <sys/sysctl.h>
#include "platform/clock.h"

float ClockFrequency( void )
{
    uint64_t freq = 0;
    size_t len = sizeof(freq);
    // Available on Intel Macs
    if (sysctlbyname("hw.cpufrequency_max", &freq, &len, NULL, 0) == 0) {
        return (float)freq;
    }
    // Apple Silicon does not expose cpufrequency_max;
    // return a nominal 3 GHz value for timing purposes
    return 3000000000.0f;
}

#endif // WIN32
