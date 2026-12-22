INCLUDES=-I../library
MAKE=${MAKE}
CFLAGS=${CFLAGS} $(INCLUDES)
bin_PROGRAMS = ls


ls_SOURCES = ls.c 
MAN = ls.1

CFLAGS= -g ${INCLUDES} -L../library
DESTDIR=/usr/local

.c.o: ; cc  -c ${CFLAGS} -o $@ $*.c

all: ls  $(MAN)

e: everything

everything: clean all

ls: ls.o 
	cc ${CFLAGS} -o $@ ls.o -L../library -lkew 

install: all 
	install -c -s ls ${DESTDIR}/bin
	install -c -m 444 ${MAN} ${DESTDIR}/man/man1

clean:
	rm -f *.o *.bak ls core
