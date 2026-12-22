INCLUDES=-I. -I../library
LIBRARY=-L. -lkew
CFLAGS=${INCLUDES} -g
DESTDIR=/usr/local
WRAPMAKE=$${PWD}/wrapmake
MAKE=${WRAPMAKE}

HEADER_FILES=herror.h kewstr.h stdlib.h unistd.h strdup.c

.c.o: ; cc -c ${CFLAGS} -o $@ $*.c

all: libkew.a wrapmake wrapsudo
	
test:	wrapmake wrapmake.txt
	ls -l wrapmake.*
	${WRAPMAKE} innertest xxx=yyy

innertest:
	echo $#
	echo xxx="${xxx}" MFLAGSs="${MFLAGS}" __DATE__="${__DATE__}" __TIME__="${__TIME__}"

# Rebuild of live wrapmake will be forced at next build because
# first line removes its prerequisite object file
clean:
	rm -f *.o *.a *.bak wrapmake wrapsudo core
	ln -s wrapmake.sh wrapmake

libkew.a:	herror.o strcasecmp.o strerror.o strstr.o strdup.o strftime.o
	ar cr $@ $?
	ranlib $@

wrapsudo: wrapsudo.o libkew.a Makefile
	rm -f wrapsudo
	cc ${CFLAGS} -o $@ wrapsudo.o ${LIBRARY} -L/usr/bin

wrapmake: wrapmake.o libkew.a Makefile
	rm -f wrapmake
	cc ${CFLAGS} -o $@ wrapmake.o ${LIBRARY} -L/usr/bin


install:	${DESTDIR}/include ${DESTDIR}/lib ${DESTDIR}/bin/wrapmake ${DESTDIR}/bin/wrapsudo 

${DESTDIR}/lib: libkew.a
	[ -d $@ ] || mkdir $@
	cp $? $@

${DESTDIR}/include: ${HEADER_FILES}
	[ -d $@ ] || mkdir $@
	cp $? $@

${DESTDIR}/bin/wrapmake: wrapmake  
	install -c -s $? ${DESTDIR}/bin
	: install -c -m 444 ${MAN} ${DESTDIR}/man/man1

${DESTDIR}/bin/wrapsudo: wrapsudo  
	install -c -s $? ${DESTDIR}/bin
	: install -c -m 444 ${MAN} ${DESTDIR}/man/man1

