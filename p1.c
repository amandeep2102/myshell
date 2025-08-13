#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main()
{
    pid_t pid;
    pid = fork();

    pid_t parentpid, childpid;

    if (pid < 0)
    {
        printf("fork failed \n");
        exit(EXIT_FAILURE);
    }

    if (pid == 0)
    {
        childpid = getpid();
        printf("this is child and my pid is %d \n", childpid);
        exit(3);
        // exit(EXIT_SUCCESS); 0 -> success , rest all -> error
    }
    else
    {
        int status;
        waitpid(pid, &status, 0);
        parentpid = getpid();
        if (WIFEXITED(status))
        {
            printf("child has exited with status %d \n", WEXITSTATUS(status));
        }
        else
        {
            printf("child has exited abnormally \n");
        }
        printf("this is the parent and my pid is %d and my child pid is %d \n", parentpid, pid);
    }

    return 0;
}