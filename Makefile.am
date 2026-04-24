AUTOMAKE_OPTIONS = foreign

#bin_PROGRAMS = test
#test_SOURCES = test12.c tlib.c linutil.c
#test_LDADD = ./libglide2x.la
#test_LDADD = -L/usr/lib -lglide2x -lm

SUBDIRS=platform
EXTRA_DIST=splash.dat banner.dat

COMMON_SOURCES = \
grguDepth.cpp \
grguMisc.cpp \
grgu3df.cpp \
grguDraw.cpp \
grguSstGlide.cpp \
grguFog.cpp \
grguTex.cpp \
grguLfb.cpp \
grguGlide3.cpp \
GLRender.cpp \
OGLFogTables.cpp \
OGLTextureTables.cpp \
OGLColorAlphaTables.cpp \
TexDB.cpp \
PGUTexture.cpp \
Glide.cpp \
GLExtensions.cpp \
PGTexture.cpp \
FormatConversion.cpp \
grguBuffer.cpp \
grguColorAlpha.cpp \
GLutil.cpp \
gsplash.cpp \
minigl_host.cpp \
\
FormatConversion.h \
glext.h \
Glextensions.h \
GlOgl.h \
GLRender.h \
OGLTables.h \
PGTexture.h \
PGUTexture.h \
TexDB.h

if IS_MACOS
COMMON_LIBADD = ./platform/macos/libmacos.la ./platform/sdl/libsdl.la ./platform/windows/libwindows.la
else
COMMON_LIBADD = ./platform/linux/libplatform.la ./platform/sdl/libsdl.la ./platform/windows/libwindows.la
endif

if ENABLE_GLIDE3
lib_LTLIBRARIES = libglide3x.la
libglide3xincludedir = $(includedir)/openglide
libglide3xinclude_HEADERS = \
sdk2_glide.h \
sdk2_3dfx.h \
sdk2_glidesys.h \
sdk2_glideutl.h \
sdk2_sst1vid.h
libglide3x_la_SOURCES = $(COMMON_SOURCES)
libglide3x_la_LDFLAGS = -no-undefined -version-info $(LIBVERSION) $(DLLFLAGS)
libglide3x_la_LIBADD = $(COMMON_LIBADD)
else
lib_LTLIBRARIES = libglide2x.la
libglide2xincludedir = $(includedir)/openglide
libglide2xinclude_HEADERS = \
sdk2_glide.h \
sdk2_3dfx.h \
sdk2_glidesys.h \
sdk2_glideutl.h \
sdk2_sst1vid.h
libglide2x_la_SOURCES = $(COMMON_SOURCES)
libglide2x_la_LDFLAGS = -no-undefined -version-info $(LIBVERSION) $(DLLFLAGS)
libglide2x_la_LIBADD = $(COMMON_LIBADD)
endif

install-data-hook:
	cd $(DESTDIR)$(includedir) && \
		$(LN_S) -f openglide/sdk2_glide.h glide.h

install-exec-hook:
if IS_MACOS
if ENABLE_GLIDE3
	cd $(DESTDIR)$(libdir) && \
		$(LN_S) -f libglide3x.dylib libglide.3.dylib
else
	cd $(DESTDIR)$(libdir) && \
		$(LN_S) -f libglide2x.dylib libglide.2.dylib
endif
else
if ENABLE_GLIDE3
	cd $(DESTDIR)$(libdir) && \
		$(LN_S) -f libglide3x.so libglide.so.3
else
	cd $(DESTDIR)$(libdir) && \
		$(LN_S) -f libglide2x.so libglide.so.2
endif
endif
