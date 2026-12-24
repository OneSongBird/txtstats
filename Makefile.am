SUBDIRS = src tests po
ACLOCAL_AMFLAGS = -I m4

@DX_RULES@

all-local:	doxygen-doc
	@if [ -f doxygen-doc/man/man1/txtstats.c.1 ]; then \
		mv -f doxygen-doc/man/man1/txtstats.c.1 doxygen-doc/man/man1/txtstats.1; \
	elif [ ! -f doxygen-doc/man/man1/txtstats.1 ]; then \
		echo "ERROR: man page not found!" >&2; exit 1; \
	fi

doxygen-doc/man/man1/txtstats.1:	doxygen-doc

man1_MANS = doxygen-doc/man/man1/txtstats.1

install-data-local:
	mkdir -p $(DESTDIR)/$(docdir)
	cp -a doxygen-doc/html $(DESTDIR)/$(docdir)

checklog:	check
	cat tests/*.log

gcov:	check
	$(MAKE) $(MAKEFLAGS) -C src gcov

http:	doxygen-doc
	python3 -m http.server --directory $</html 5000