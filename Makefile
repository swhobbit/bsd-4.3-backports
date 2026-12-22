SUBDIRS=library	\
	bin	\
	date	\
	df	\
	host	\
	id	\
	less	\
	ls	\
	ntp	\
	resize	\
	sudo.v1.3	\
	tcsh	\
	top	\
	vim-3.7	\
	xtitle

ARCHIVE_ROOT=/export/tardis/ahd
BACKUP_DIRECTORY=${ARCHIVE_ROOT}/backup
TAR_DIRECTORY=${ARCHIVE_ROOT}/tar

ROOT_FILES= LICENSE Makefile README.md 
FULL_TAR=${BACKUP_DIRECTORY}/43bsd_full_backport.tar
Z_FULL_TAR=${FULL_TAR}.Z
WRAPMAKE=$${PWD}/library/wrapmake $${PWD}/library/wrapmake.txt
MAKE=${WRAPMAKE}

build: all

clean install all: ${SUBDIRS} clean_root 
	cd library ; make wrapmake
	for i in ${SUBDIRS} ;	\
		do (cd $$i ;	\
		 echo ;	\
		 echo ">>> $@ in $$i" ;	\
		 ${WRAPMAKE} ${MFLAGS} $@ );	\
	   done

clean_root : 
	rm  -f *.bak

backup: backup_tar

tar:  clean full_tar baby_tars FRC

full_tar:	clean ${Z_FULL_TAR} FRC

backup_tar: clean ${Z_FULL_TAR} FRC
	[ -d ${BACKUP_DIRECTORY} ] || mkdir ${BACKUP_DIRECTORY}
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.8 ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.9
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.7 ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.8
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.6 ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.7
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.5 ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.6
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.4 ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.5
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.3 ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.4
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.2 ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.3
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.1 ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.2
	- mv ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`   ${BACKUP_DIRECTORY}/`basename ${Z_FULL_TAR}`.1

${Z_FULL_TAR}:	${FULL_TAR}
	compress -f ${FULL_TAR}

fat_tar ${FULL_TAR}:	${SUBDIRS} ${ROOT_FILES} 
	tar cf ${FULL_TAR}  $? 

baby_tars: clean ${SUBDIRS} ${TAR_DIRECTORY}/43bsd_root.tar.Z
	for i in ${SUBDIRS}; do tar cvf ${TAR_DIRECTORY}/43bsd_$${i}.tar $${i} ; done

${TAR_DIRECTORY}/43bsd_root.tar: ${ROOT_FILES}
	tar cf $@ ${ROOT_FILES}

${TAR_DIRECTORY}/43bsd_root.tar.Z: ${TAR_DIRECTORY}/43bsd_root.tar
	compress -f $?

FRC:
	# Forced recompilation (make)
