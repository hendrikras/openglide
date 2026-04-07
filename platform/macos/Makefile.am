AUTOMAKE_OPTIONS = foreign
AM_CPPFLAGS = -I$(top_srcdir)

# Objective-C++ compiler — on macOS clang++ handles both C++ and ObjC++
OBJCXX = $(CXX)
AM_OBJCXXFLAGS = $(CXXFLAGS)

noinst_LTLIBRARIES = libmacos.la

libmacos_la_SOURCES = \
clock.cpp \
error.cpp \
openglext.cpp \
library.cpp \
window.mm \
\
platform/clock.h \
platform/error.h \
platform/openglext.h \
platform/window.h \
platform/macos/platform.h
