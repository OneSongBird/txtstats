CFLAGS = -ansi -pedantic -Wall -Wextra
if COND_GCOV
CFLAGS += -O0 -g -fprofile-arcs -ftest-coverage
else
CFLAGS += -O3 -g3
endif

include_HEADERS = libtxtstats.h
lib_LTLIBRARIES = libtxtstats.la
libtxtstats_la_LDFLAGS = -version-info 0:0:0
bin_PROGRAMS = txtstats

txtstats_LDADD = libtxtstats.la

gcov:
	gcov -o .libs libtxtstats -t -k -b | egrep -v '[[:digit:]]:[ /][*]'