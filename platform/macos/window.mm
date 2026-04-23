//**************************************************************
//*            OpenGLide - Glide to OpenGL Wrapper
//*             http://openglide.sourceforge.net
//*
//*    macOS specific functions for handling display window
//*
//*    Rendering: NSOpenGLContext (Metal-backed on Apple Silicon)
//*    Display:   [NSOpenGLContext flushBuffer] (main thread)
//*
//*         OpenGLide is OpenSource under LGPL license
//*              Originally made by Fabio Barros
//*      Modified by Paul for Glidos (http://www.glidos.net)
//**************************************************************
#ifdef HAVE_CONFIG_H
#include "config.h"
#endif

#if !defined C_USE_SDL && !defined WIN32

#import <Cocoa/Cocoa.h>
#import <QuartzCore/QuartzCore.h>
#import <OpenGL/OpenGL.h>
#import <OpenGL/gl.h>
#import <OpenGL/glu.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

#include "GlOgl.h"
#include "platform/openglext.h"
#include "platform/window.h"

static NSWindow        *s_window   = nil;
static NSOpenGLContext *s_context  = nil;
static NSView          *s_ogl_view = nil;   // plain NSView, NOT NSOpenGLView

static int s_width  = 0;
static int s_height = 0;

static FILE *s_log = NULL;
static void ogllog(const char *fmt, ...) __attribute__((format(printf,1,2)));
static void ogllog(const char *fmt, ...)
{
    if (!s_log) {
        s_log = fopen("/tmp/openglide.log", "a");
        if (!s_log) return;
        setbuf(s_log, NULL);
    }
    va_list ap;
    va_start(ap, fmt);
    vfprintf(s_log, fmt, ap);
    va_end(ap);
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

bool InitialiseOpenGLWindow(FxU wnd, int x, int y, int width, int height)
{
    __block bool success = false;
    s_width  = width;
    s_height = height;

    void (^createUI)(void) = ^{
        @autoreleasepool {
            if (!NSApp) {
                [NSApplication sharedApplication];
                [NSApp setActivationPolicy:NSApplicationActivationPolicyAccessory];
            }

            NSOpenGLPixelFormatAttribute attrs[] = {
                NSOpenGLPFADoubleBuffer,
                NSOpenGLPFAColorSize,   (NSOpenGLPixelFormatAttribute)24,
                NSOpenGLPFAAlphaSize,   (NSOpenGLPixelFormatAttribute)8,
                NSOpenGLPFADepthSize,   (NSOpenGLPixelFormatAttribute)24,
                NSOpenGLPFAOpenGLProfile, NSOpenGLProfileVersionLegacy,
                (NSOpenGLPixelFormatAttribute)0
            };

            NSOpenGLPixelFormat *pf =
                [[NSOpenGLPixelFormat alloc] initWithAttributes:attrs];
            if (!pf) {
                ogllog("OpenGLide: failed to create OpenGL pixel format\n");
                return;
            }

            NSRect frame = NSMakeRect(x, y, width, height);

            // Use a plain NSView (not NSOpenGLView) so we can set
            // wantsBestResolutionOpenGLSurface BEFORE the context attaches.
            // NSOpenGLView creates and associates the context in initWithFrame:,
            // making it too late to set that property afterwards.
            s_ogl_view = [[NSView alloc] initWithFrame:frame];
            if (!s_ogl_view) {
                ogllog("OpenGLide: failed to create NSView\n");
                [pf release];
                return;
            }
            // Opt out of Retina: keep GL framebuffer at logical pixel size
            // (640×480) so glViewport(0,0,640,480) fills the whole surface.
            // Must be set BEFORE [s_context setView:] below.
            [s_ogl_view setWantsBestResolutionOpenGLSurface:NO];

            NSWindowStyleMask style =
                NSWindowStyleMaskTitled      |
                NSWindowStyleMaskClosable    |
                NSWindowStyleMaskMiniaturizable;

            s_window = [[NSWindow alloc]
                            initWithContentRect:frame
                                      styleMask:style
                                        backing:NSBackingStoreBuffered
                                          defer:NO];
            if (!s_window) {
                ogllog("OpenGLide: failed to create NSWindow\n");
                [s_ogl_view release]; s_ogl_view = nil;
                [pf release];
                return;
            }

            [s_window setTitle:@"OpenGLide"];
            [s_window setContentView:s_ogl_view];
            // Keep above DOSBox-X's SDL window.
            [s_window setLevel:NSFloatingWindowLevel];

            // Show window before attaching the context (Mojave+ requirement).
            // Use orderFront, NOT makeKeyAndOrderFront — stealing keyboard focus
            // from DOSBox-X's SDL window causes Win98 to receive WM_KILLFOCUS
            // and the guest app exits immediately.
            [s_window orderFront:nil];

            NSRect wf = [s_window frame];
            ogllog("OpenGLide: window frame = {%.0f, %.0f} %.0fx%.0f\n",
                   wf.origin.x, wf.origin.y, wf.size.width, wf.size.height);

            // Create the GL context explicitly and attach to the view.
            s_context = [[NSOpenGLContext alloc] initWithFormat:pf shareContext:nil];
            [pf release];
            if (!s_context) {
                ogllog("OpenGLide: failed to create NSOpenGLContext\n");
                [s_window orderOut:nil];
                [s_window   release]; s_window   = nil;
                [s_ogl_view release]; s_ogl_view = nil;
                return;
            }
            // Attach context to view AFTER wantsBestResolutionOpenGLSurface is set.
            [s_context setView:s_ogl_view];
            [s_context update];
            success = true;
        }
    };

    ogllog("OpenGLide: InitialiseOpenGLWindow %dx%d (main=%s)\n",
            width, height, [NSThread isMainThread] ? "yes" : "no");

    if ([NSThread isMainThread]) {
        createUI();
    } else {
        dispatch_sync(dispatch_get_main_queue(), createUI);
    }

    if (success) {
        [s_context makeCurrentContext];
        ogllog("OpenGLide: OpenGL context ready, renderer=%s\n",
                (const char*)glGetString(GL_RENDERER));
        // Diagnostic: flash green to verify swap chain works
        glClearColor(0.0f, 1.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glFinish();
        [s_context flushBuffer];
        ogllog("OpenGLide: diagnostic green flash done\n");
    } else {
        ogllog("OpenGLide: InitialiseOpenGLWindow FAILED\n");
    }

    UserConfig.PrecisionFix = false;
    return success;
}

void FinaliseOpenGLWindow( void )
{
    // Do NOT call [NSOpenGLContext clearCurrentContext] — that wipes the current
    // context globally on this thread, including DOSBox-X's own GL context, which
    // causes a crash in GFX_ResetScreen when Glide mode exits.
    // Releasing s_context below is sufficient; it will be cleared automatically.

    void (^destroyUI)(void) = ^{
        @autoreleasepool {
            if (s_context) {
                [s_context release];
                s_context = nil;
            }
            if (s_window) {
                [s_window orderOut:nil];
                [s_window release];
                s_window = nil;
            }
            if (s_ogl_view) {
                [s_ogl_view release];
                s_ogl_view = nil;
            }
        }
    };

    if ([NSThread isMainThread]) {
        destroyUI();
    } else {
        dispatch_sync(dispatch_get_main_queue(), destroyUI);
    }
}

void SetGamma(float value)   { (void)value; }
void RestoreGamma()           {}
bool SetScreenMode(int &width, int &height) { (void)width; (void)height; return true; }
void ResetScreenMode()        {}

void PresentFrame()
{
    // glFinish ensures all GL commands are complete before SwapBuffers is called.
    // Do NOT call [s_context flushBuffer] here — that causes a double-flush per
    // frame (grBufferSwap calls PresentFrame then SwapBuffers). SwapBuffers does
    // the actual present.
    if (!s_context) return;
    glFinish();
}

void HoldFrameVisible( double seconds )
{
    sleep((unsigned int)seconds);
}

void SwapBuffers()
{
    if (!s_context) return;
    [s_context flushBuffer];
}

#endif // !C_USE_SDL && !WIN32
