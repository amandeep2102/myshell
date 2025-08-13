#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main()
{
    pid_t pid;
    // pid = fork();

    pid_t parentpid, childpid;

    char *cwd = getcwd(NULL, 0);
    printf("current working dir: %s\n", cwd);

    if (chdir("/home/polarbeer") == 0)
    {
        printf("changed the directory to /home/polarbeer\n");
        char *cwdi = getcwd(NULL, 0);
        printf("current working dir: %s\n", cwdi);
    }
    else{
        printf("cannot change the directory!\n");
    }
    
    return 0;
}