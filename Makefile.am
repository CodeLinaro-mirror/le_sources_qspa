ACLOCAL_AMFLAGS = -I m4

# Build libqspa.so
#AM_CPPFLAGS  = $(GLIB_CFLAGS) -include glib.h -Dstrlcpy=g_strlcpy
root_libdir = "/lib"

lib_LTLIBRARIES        = libqspa.la

libqspa_la_SOURCES    = src/QspaClient.cpp

libqspa_la_CPPFLAGS   = -I$(top_srcdir)/
libqspa_la_CPPFLAGS  += -std=c++11 -Wall -Wno-unused-parameter
libqspa_la_CPPFLAGS  += $(AM_CPPFLAGS) -Wno-deprecated-declarations

libqspa_la_LDFLAGS    = -ldl
#libqspa_la_LIBADD     = $(GLIB_LIBS)
libdsm_la_LDFLAGS = -shared -no-version @GLIB_LIBS@

pkgconfigdir   = $(libdir)/pkgconfig
pkgconfig_DATA = libqspaclient.pc
EXTRA_DIST     = $(pkgconfig_DATA)

# Export header
qspaheaders_includedir      = $(includedir)
qspaheaders_include_HEADERS = src/QspaClient.h
