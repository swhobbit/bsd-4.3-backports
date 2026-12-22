/*------------------------------------------------------------------- */
/*                           WRAPMAKE C                               */
/*                                                                    */
/*          Generate ANSI STD __DATE_ and __TIME__ constants          */
/*          as an include file for a pre-ANSI C (Jurassic)            */
/*          environment.                                              */
/*                                                                    */
/*                Date: 28 Oct 2026                                   */
/*              Author: ahd@kew.com (Drew Derbyshire)                 */
/*             Address: Kendra Electronic Wonderworks                 */
/*                      Kenmore, WA                                   */
/*------------------------------------------------------------------- */

#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/dir.h>
#include <time.h>
#include <unistd.h>

#include <kewstr.h>

extern int errno;

int main(argc, argv)
	int argc;
	char **argv;
{
	char *make_binary = "/bin/make";

	char *program_name;
	int arg_used;
	char *environment_filename;
	
	FILE *stream;

	char * blank = " ";
	char * line;
	char * ptr;
	char buffer[BUFSIZ];
	char quote = '"';

	char *child_argv[50];
	int  child_argc = 0;

	long clock = time(0);
	struct tm *tm_now = localtime(&clock);

	/*
		Report only program base name in messages, leaving
		original full name intact.
	 */
	program_name = strrchr(argv[0] , '/');
	program_name = (NULL == program_name) ? strdup(argv[0]) : strdup(program_name +1);
	
	/* Derive default file of standard parameters from our invocation name. */
	sprintf(buffer, "%s.txt", argv[0]);
	environment_filename = strdup(buffer);

	/* Say hello */
   strftime(buffer, sizeof buffer, "%c", tm_now);
  	printf("%s: Current time and date (%s)\n", program_name, buffer);

	/*
		If this build directory doesn't want us, invoke "make" like we don't exist
	 */

	if (stat("NO_WRAPMAKE", buffer) == 0)
	{
		/* Just invoke the original make unaltered */
		printf("%s Invoking orginal makewfile unaltered.\n", program_name);
		execv(make_binary, &argv[0]);
		perror(make_binary);
	}

	/* Add program to invoke as first arg (argv[0]) */
   child_argv[child_argc++] = strdup(make_binary);

#ifdef DEBUG
	printf("INT  >>>\t%d\t%s\n", child_argc - 1, child_argv[child_argc - 1]);
#endif

	/* Add program name parameter for any nested make.  */
   sprintf(buffer, "MAKE=%s", argv[0]);
   child_argv[child_argc++] = strdup(buffer);

#ifdef DEBUG
	printf("INT  >>>\t%d\t%s\n", child_argc - 1, child_argv[child_argc - 1]);
#endif

	/* Add DATE and TIME parameters */

	strftime(buffer, sizeof buffer, "__DATE__=%b %d %Y", tm_now);
	child_argv[child_argc++] = strdup(buffer);

#ifdef DEBUG
	printf("INT  >>>\t%d\t%s\n", child_argc - 1, child_argv[child_argc - 1]);
#endif

	strftime(buffer, sizeof buffer, "__TIME__=%X", tm_now);
	child_argv[child_argc++] = strdup(buffer);

#ifdef DEBUG
	printf("INT  >>>\t%d\t%s\n", child_argc - 1, child_argv[child_argc - 1]);
#endif

	/*
		Now add the fixed defines from our standard configuration file.
	 */

#ifdef DEBUG
	printf("\nOpening file %s with %d byte buffer after %d generated arguments\n\n",
		   environment_filename,
		   sizeof buffer,
		   child_argc - 1);
#endif

	stream = fopen(environment_filename, "r");
	if (NULL == stream) {
		perror(environment_filename);
		printf("%s: %s\n", program_name, strerror(environment_filename));
		exit(errno);
	}

	line = buffer;				/* So it's not NULL */
	while (line != NULL) {
		
		line = fgets(buffer, sizeof buffer, stream);	
		if (NULL == line) {
#ifdef DEBUG
			printf("FILE >>>\t*** EOF ***\n");
#endif
			break;
		}

		ptr = strrchr(line, '\n');
		if (ptr != NULL) {
			*ptr = '\0';
		}

		if (strlen(line) == 1 &&  *line == '\n') {
			continue; 					/* Empty (before EOF)? Skip. */
		}

		child_argv[child_argc++] = strdup(line);
		if (NULL == child_argv[child_argc - 1] ) {
			perror(strdup);
			exit(errno);
		}

		if (strlen(child_argv[child_argc - 1]) != strlen(line)) {
			abort();
		}

#ifdef DEBUG
		printf("FILE >>>\t%d\t\"%s\"\t(%d bytes)\n",
				child_argc - 1,
				child_argv[child_argc - 1],
				strlen(line));
#endif
	}

#ifdef DEBUG
	printf("\nClosing file %s after %d arguments processed\n\n", environment_filename, child_argc - 1);
#endif

	/* Add command line arguments */
	for (arg_used = 1; arg_used < argc; child_argc++, arg_used++) {
		child_argv[child_argc] = argv[arg_used];

#ifdef DEBUG
		printf("CLI  >>>\t%d\t%s\n", child_argc - 1, child_argv[child_argc - 1]);
#endif

	}
		
#ifdef DEBUG
	printf("\nDone after %d total arguments\n", child_argc - 1);
#endif

	child_argv[child_argc++] = (char *) NULL; /* Terminate arg list */
	
	fclose(stream);

	printf("%s: Generated %d arguments:\n", program_name, child_argc - 2);

	for (child_argc = 0; child_argv[child_argc] != NULL; child_argc++) {
		printf("\n\t%s", child_argv[child_argc]);
	}

	putc('\n\n\n', stdout);
	fflush(stdout);

	execv(child_argv[0], child_argv);
	perror(child_argv[0]);

	return errno;
}
