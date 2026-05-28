#include "dosbox.h"
#include "inout.h"
#include "mem.h"
#include "dos_inc.h"
#include "setup.h"
#include "control.h"
#include "platform/dosbox/minigl_proto.h"

#include <dlfcn.h>
#include <stdio.h>
#include <string.h>

/* Host function pointers */
static void* h_lib = nullptr;
typedef void (*mgl_func_t)(...);
static mgl_func_t mgl_dispatch_table[MINIGL_CALL_MAX];

/* Scratch memory */
static Bit16u mgl_segment = 0;
static Bit32u mgl_param[32]; // up to 32 dwords

/* Function names for dlsym */
static const char* mgl_names[] = {
    "minigl_wglCreateContext",   // 0
    "minigl_wglMakeCurrent",     // 1
    "minigl_wglDeleteContext",   // 2
    "minigl_wglSwapBuffers",     // 3
    "minigl_wglGetProcAddress",  // 4
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    "minigl_glClear",            // 16
    "minigl_glClearColor",       // 17
    "minigl_glClearDepth",       // 18
    "minigl_glViewport",         // 19
    "minigl_glEnable",           // 20
    "minigl_glDisable",          // 21
    "minigl_glBlendFunc",        // 22
    "minigl_glDepthFunc",        // 23
    "minigl_glDepthMask",        // 24
    "minigl_glAlphaFunc",        // 25
    "minigl_glCullFace",         // 26
    "minigl_glShadeModel",       // 27
    "minigl_glColorMask",        // 28
    "minigl_glScissor",          // 29
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    "minigl_glMatrixMode",       // 40
    "minigl_glLoadIdentity",     // 41
    "minigl_glPushMatrix",       // 42
    "minigl_glPopMatrix",        // 43
    "minigl_glOrtho",            // 44
    "minigl_glFrustum",          // 45
    "minigl_glTranslatef",       // 46
    "minigl_glRotatef",          // 47
    "minigl_glScalef",           // 48
    "minigl_glLoadMatrixf",      // 49
    "minigl_glMultMatrixf",      // 50
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    "minigl_glBegin",            // 64
    "minigl_glEnd",              // 65
    "minigl_glVertex2f",         // 66
    "minigl_glVertex3f",         // 67
    "minigl_glVertex3fv",        // 68
    "minigl_glTexCoord2f",       // 69
    "minigl_glTexCoord2fv",      // 70
    "minigl_glColor3f",          // 71
    "minigl_glColor4f",          // 72
    "minigl_glColor3ubv",        // 73
    "minigl_glColor4ubv",        // 74
    "minigl_glNormal3f",         // 75
    "minigl_glNormal3fv",        // 76
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    "minigl_glGenTextures",      // 96
    "minigl_glDeleteTextures",   // 97
    "minigl_glBindTexture",      // 98
    "minigl_glTexImage2D",       // 99
    "minigl_glTexSubImage2D",    // 100
    "minigl_glTexParameteri",    // 101
    "minigl_glTexParameterf",    // 102
    "minigl_glTexEnvi",          // 103
    "minigl_glTexEnvf",          // 104
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    "minigl_glGetString",        // 128
    "minigl_glGetIntegerv",      // 129
    "minigl_glGetError",         // 130
    "minigl_glGetFloatv",        // 131
    nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr,
    "minigl_glFinish",           // 144
    "minigl_glFlush",            // 145
    "minigl_glReadPixels",       // 146
    "minigl_glPolygonMode",      // 147
    "minigl_glPolygonOffset",    // 148
    "minigl_glHint",             // 149
    "minigl_glPixelStorei",      // 150
};

static float mgl_int_to_float(Bit32u i) {
    float f;
    memcpy(&f, &i, 4);
    return f;
}

static void mgl_process_msg(Bitu index) {
    if (index >= MINIGL_CALL_MAX || !mgl_dispatch_table[index]) {
        LOG_MSG("MiniGL: Unhandled call index %d", (int)index);
        return;
    }

    /* Args start at offset 4 in scratch page (param[1]) */
    Bit32u *p = &mgl_param[1];
    Bit32u ret_phys = PhysMake(mgl_segment, 0);
    
    #define GET_PTR(x) ((void*)(size_t)(x)) /* Placeholder: in real DOSBox-X we need to translate guest linear to host */
    /* Since the guest is Win9x, we can usually use MEM_GetPtr if paging is simple, 
       but for robustness we should use MEM_BlockRead for transient data or a translation helper. */

    switch (index) {
        case MINIGL_wglCreateContext: {
            uint32_t r = ((uint32_t(*)())mgl_dispatch_table[index])();
            mem_writed(ret_phys, r);
            break;
        }
        case MINIGL_wglMakeCurrent:
            mem_writed(ret_phys, ((int(*)(uint32_t))mgl_dispatch_table[index])(p[0]));
            break;
        case MINIGL_wglDeleteContext:
            mem_writed(ret_phys, ((int(*)(uint32_t))mgl_dispatch_table[index])(p[0]));
            break;
        case MINIGL_wglSwapBuffers:
            mem_writed(ret_phys, ((int(*)())mgl_dispatch_table[index])());
            break;
            
        case MINIGL_glClear:      ((void(*)(uint32_t))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glClearColor: ((void(*)(float,float,float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1]), mgl_int_to_float(p[2]), mgl_int_to_float(p[3])); break;
        case MINIGL_glClearDepth: ((void(*)(double))mgl_dispatch_table[index])((double)mgl_int_to_float(p[0])); break;
        case MINIGL_glViewport:   ((void(*)(int,int,int,int))mgl_dispatch_table[index])(p[0], p[1], p[2], p[3]); break;
        case MINIGL_glEnable:     ((void(*)(uint32_t))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glDisable:    ((void(*)(uint32_t))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glBlendFunc:  ((void(*)(uint32_t,uint32_t))mgl_dispatch_table[index])(p[0], p[1]); break;
        case MINIGL_glDepthFunc:  ((void(*)(uint32_t))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glDepthMask:  ((void(*)(int))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glAlphaFunc:  ((void(*)(uint32_t,float))mgl_dispatch_table[index])(p[0], mgl_int_to_float(p[1])); break;
        case MINIGL_glCullFace:   ((void(*)(uint32_t))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glShadeModel: ((void(*)(uint32_t))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glColorMask:  ((void(*)(int,int,int,int))mgl_dispatch_table[index])(p[0], p[1], p[2], p[3]); break;
        case MINIGL_glScissor:    ((void(*)(int,int,int,int))mgl_dispatch_table[index])(p[0], p[1], p[2], p[3]); break;

        case MINIGL_glMatrixMode:   ((void(*)(uint32_t))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glLoadIdentity: ((void(*)())mgl_dispatch_table[index])(); break;
        case MINIGL_glPushMatrix:   ((void(*)())mgl_dispatch_table[index])(); break;
        case MINIGL_glPopMatrix:    ((void(*)())mgl_dispatch_table[index])(); break;
        case MINIGL_glOrtho:        ((void(*)(double,double,double,double,double,double))mgl_dispatch_table[index])((double)mgl_int_to_float(p[0]), (double)mgl_int_to_float(p[1]), (double)mgl_int_to_float(p[2]), (double)mgl_int_to_float(p[3]), (double)mgl_int_to_float(p[4]), (double)mgl_int_to_float(p[5])); break;
        case MINIGL_glFrustum:      ((void(*)(double,double,double,double,double,double))mgl_dispatch_table[index])((double)mgl_int_to_float(p[0]), (double)mgl_int_to_float(p[1]), (double)mgl_int_to_float(p[2]), (double)mgl_int_to_float(p[3]), (double)mgl_int_to_float(p[4]), (double)mgl_int_to_float(p[5])); break;
        case MINIGL_glTranslatef:   ((void(*)(float,float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1]), mgl_int_to_float(p[2])); break;
        case MINIGL_glRotatef:      ((void(*)(float,float,float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1]), mgl_int_to_float(p[2]), mgl_int_to_float(p[3])); break;
        case MINIGL_glScalef:       ((void(*)(float,float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1]), mgl_int_to_float(p[2])); break;
        case MINIGL_glLoadMatrixf: {
            float m[16];
            MEM_BlockRead32(p[0], m, 64);
            ((void(*)(const float*))mgl_dispatch_table[index])(m);
            break;
        }
        case MINIGL_glMultMatrixf: {
            float m[16];
            MEM_BlockRead32(p[0], m, 64);
            ((void(*)(const float*))mgl_dispatch_table[index])(m);
            break;
        }

        case MINIGL_glBegin:        ((void(*)(uint32_t))mgl_dispatch_table[index])(p[0]); break;
        case MINIGL_glEnd:          ((void(*)())mgl_dispatch_table[index])(); break;
        case MINIGL_glVertex2f:     ((void(*)(float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1])); break;
        case MINIGL_glVertex3f:     ((void(*)(float,float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1]), mgl_int_to_float(p[2])); break;
        case MINIGL_glVertex3fv: {
            float v[3];
            MEM_BlockRead32(p[0], v, 12);
            ((void(*)(const float*))mgl_dispatch_table[index])(v);
            break;
        }
        case MINIGL_glTexCoord2f:   ((void(*)(float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1])); break;
        case MINIGL_glTexCoord2fv: {
            float v[2];
            MEM_BlockRead32(p[0], v, 8);
            ((void(*)(const float*))mgl_dispatch_table[index])(v);
            break;
        }
        case MINIGL_glColor3f:      ((void(*)(float,float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1]), mgl_int_to_float(p[2])); break;
        case MINIGL_glColor4f:      ((void(*)(float,float,float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1]), mgl_int_to_float(p[2]), mgl_int_to_float(p[3])); break;
        case MINIGL_glColor3ubv: {
            uint8_t v[3];
            MEM_BlockRead(p[0], v, 3);
            ((void(*)(const uint8_t*))mgl_dispatch_table[index])(v);
            break;
        }
        case MINIGL_glColor4ubv: {
            uint8_t v[4];
            MEM_BlockRead(p[0], v, 4);
            ((void(*)(const uint8_t*))mgl_dispatch_table[index])(v);
            break;
        }
        case MINIGL_glNormal3f:     ((void(*)(float,float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1]), mgl_int_to_float(p[2])); break;
        case MINIGL_glNormal3fv: {
            float v[3];
            MEM_BlockRead32(p[0], v, 12);
            ((void(*)(const float*))mgl_dispatch_table[index])(v);
            break;
        }

        case MINIGL_glGenTextures: {
            uint32_t id;
            ((void(*)(int, uint32_t*))mgl_dispatch_table[index])(p[0], &id);
            mem_writed(p[1], id);
            break;
        }
        case MINIGL_glDeleteTextures: {
            uint32_t id;
            mem_readb(p[1]); // trigger?
            MEM_BlockRead32(p[1], &id, 4);
            ((void(*)(int, const uint32_t*))mgl_dispatch_table[index])(p[0], &id);
            break;
        }
        case MINIGL_glBindTexture:  ((void(*)(uint32_t, uint32_t))mgl_dispatch_table[index])(p[0], p[1]); break;
        case MINIGL_glTexImage2D: {
            size_t size = 0;
            /* Simple size calculation for common formats (RGBA8) */
            /* In real implementation, use a helper to calculate size based on fmt/type */
            size = p[3] * p[4] * 4; 
            void* host_pix = malloc(size);
            MEM_BlockRead(p[8], host_pix, size);
            ((void(*)(uint32_t,int,int,int,int,int,uint32_t,uint32_t,const void*))mgl_dispatch_table[index])(p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], host_pix);
            free(host_pix);
            break;
        }
        case MINIGL_glTexSubImage2D: {
            size_t size = p[4] * p[5] * 4;
            void* host_pix = malloc(size);
            MEM_BlockRead(p[8], host_pix, size);
            ((void(*)(uint32_t,int,int,int,int,int,uint32_t,uint32_t,const void*))mgl_dispatch_table[index])(p[0], p[1], p[2], p[3], p[4], p[5], p[6], p[7], host_pix);
            free(host_pix);
            break;
        }
        case MINIGL_glTexParameteri: ((void(*)(uint32_t,uint32_t,int))mgl_dispatch_table[index])(p[0], p[1], p[2]); break;
        case MINIGL_glTexParameterf: ((void(*)(uint32_t,uint32_t,float))mgl_dispatch_table[index])(p[0], p[1], mgl_int_to_float(p[2])); break;
        case MINIGL_glTexEnvi:       ((void(*)(uint32_t,uint32_t,int))mgl_dispatch_table[index])(p[0], p[1], p[2]); break;
        case MINIGL_glTexEnvf:       ((void(*)(uint32_t,uint32_t,float))mgl_dispatch_table[index])(p[0], p[1], mgl_int_to_float(p[2])); break;

        case MINIGL_glGetString: {
            const char* s = ((const char*(*)(uint32_t))mgl_dispatch_table[index])(p[0]);
            /* String returned by host is copied to bulk area 0x400 */
            if (s) {
                MEM_BlockWrite(PhysMake(mgl_segment, 0x400), s, strlen(s) + 1);
                mem_writed(ret_phys, (mgl_segment << 4) + 0x400);
            } else {
                mem_writed(ret_phys, 0);
            }
            break;
        }
        case MINIGL_glGetIntegerv: {
            int val;
            ((void(*)(uint32_t, int*))mgl_dispatch_table[index])(p[0], &val);
            mem_writed(p[1], (uint32_t)val);
            break;
        }
        case MINIGL_glGetError:
            mem_writed(ret_phys, ((uint32_t(*)())mgl_dispatch_table[index])());
            break;
        case MINIGL_glGetFloatv: {
            float val;
            ((void(*)(uint32_t, float*))mgl_dispatch_table[index])(p[0], &val);
            MEM_BlockWrite(p[1], &val, 4);
            break;
        }

        case MINIGL_glFinish:      ((void(*)())mgl_dispatch_table[index])(); break;
        case MINIGL_glFlush:       ((void(*)())mgl_dispatch_table[index])(); break;
        case MINIGL_glReadPixels: {
            size_t size = p[2] * p[3] * 4;
            void* host_pix = malloc(size);
            ((void(*)(int,int,int,int,uint32_t,uint32_t,void*))mgl_dispatch_table[index])(p[0], p[1], p[2], p[3], p[4], p[5], host_pix);
            MEM_BlockWrite(p[6], host_pix, size);
            free(host_pix);
            break;
        }
        case MINIGL_glPolygonMode:   ((void(*)(uint32_t,uint32_t))mgl_dispatch_table[index])(p[0], p[1]); break;
        case MINIGL_glPolygonOffset: ((void(*)(float,float))mgl_dispatch_table[index])(mgl_int_to_float(p[0]), mgl_int_to_float(p[1])); break;
        case MINIGL_glHint:          ((void(*)(uint32_t,uint32_t))mgl_dispatch_table[index])(p[0], p[1]); break;
        case MINIGL_glPixelStorei:   ((void(*)(uint32_t,int))mgl_dispatch_table[index])(p[0], p[1]); break;

        default:
            LOG_MSG("MiniGL: Dispatch index %d not implemented in handler", (int)index);
            break;
    }
}

static Bitu mgl_read(Bitu port, Bitu iolen) {
    static int phase = 0;
    if (phase == 0) {
        phase = 1;
        return mgl_segment & 0xFF;
    } else {
        phase = 0;
        return (mgl_segment >> 8) & 0xFF;
    }
}

static void mgl_write(Bitu port, Bitu val, Bitu iolen) {
    if (val == 0xFF) {
        /* Handshake: provide a scratch page segment */
        if (mgl_segment == 0) {
            mgl_segment = DOS_GetMemory(256/16); /* 256 bytes is enough for params, but we want 4KB? */
            /* Actually design says 0x1000 = 4096 bytes = 256 paragraphs */
            mgl_segment = DOS_GetMemory(256); 
            LOG_MSG("MiniGL: Scratch page allocated at segment 0x%04X", mgl_segment);
        }
        return;
    }

    /* Read parameters from guest scratch page */
    MEM_BlockRead32(PhysMake(mgl_segment, 0), mgl_param, sizeof(mgl_param));
    mgl_process_msg(val);
}

void MiniGL_Initialize() {
    /* Register port 0x601 */
    IO_RegisterReadHandler(MINIGL_PORT, mgl_read, IO_MB);
    IO_RegisterWriteHandler(MINIGL_PORT, mgl_write, IO_MB);

    /* Load host library */
    const char* lib_name = "libglide3x.dylib";
    h_lib = dlopen(lib_name, RTLD_NOW);
    if (!h_lib) {
        LOG_MSG("MiniGL: Failed to load host library %s: %s", lib_name, dlerror());
        return;
    }

    /* Populate dispatch table */
    for (int i = 0; i < MINIGL_CALL_MAX; i++) {
        if (mgl_names[i]) {
            mgl_dispatch_table[i] = (mgl_func_t)dlsym(h_lib, mgl_names[i]);
            if (!mgl_dispatch_table[i]) {
                LOG_MSG("MiniGL: Warning, could not find host function %s", mgl_names[i]);
            }
        }
    }
    LOG_MSG("MiniGL: Port 0x%03X handler initialized", MINIGL_PORT);
}
