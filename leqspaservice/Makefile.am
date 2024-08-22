ACLOCAL_AMFLAGS = -I m4

# Build libabctl.so
#AM_CPPFLAGS  = $(GLIB_CFLAGS) -include glib.h -Dstrlcpy=g_strlcpy
root_libdir = "/usr/lib"
lib_LTLIBRARIES        = libqspaservice.la

libqspaservice_la_SOURCES    = src/Qspa.cpp

libqspaservice_la_CPPFLAGS   = -I$(top_srcdir)/
libqspaservice_la_CPPFLAGS  += -std=c++11 -Wall -Wno-unused-parameter
libqspaservice_la_CPPFLAGS  += $(AM_CPPFLAGS) -Wno-deprecated-declarations

lib_LTLIBRARIES        += libqspainterface.la

libqspainterface_la_SOURCES    = src/QspaInterface.cpp

libqspainterface_la_CPPFLAGS   = -I$(top_srcdir)/
libqspainterface_la_CPPFLAGS  += -std=c++11 -Wall -Wno-unused-parameter
libqspainterface_la_CPPFLAGS  += $(AM_CPPFLAGS) -Wno-deprecated-declarations
libqspainterface_la_CPPFLAGS  += @QSPACLIENT_LIBS@

libqspainterface_la_LIBADD    = libqspaservice.la
libqspainterface_la_LDFLAGS  = -shared -lqspaservice
#-avoid-version
