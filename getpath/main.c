
#include <limits.h>
#include <stdio.h>
#include <unistd.h>

int main(void) {
    char path[PATH_MAX];

    if (getcwd(path, sizeof(path)) == NULL) {
        perror("getcwd");
        return 1;
    }

    printf("Current path: %s\n", path);

    return 0;
}

/* #include <stdio.h> */
/* #include <stdlib.h> */

/* int main(void) { */
/*     char *path = realpath(".", NULL); */

/*     if (path == NULL) { */
/*         perror("realpath"); */
/*         return 1; */
/*     } */

/*     printf("%s\n", path); */

/*     free(path); */

/*     return 0; */
/* } */

/* Function	Purpose	Header */
/* getcwd()	Get current working directory	<unistd.h> */
/* chdir()	Change working directory	<unistd.h> */
/* opendir()	Open a directory	<dirent.h> */
/* readdir()	Read directory entries	<dirent.h> */
/* closedir()	Close directory stream	<dirent.h> */
/* realpath()	Resolve a path to an absolute path	<stdlib.h> */
