#include <stdio.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
int main()
{
    int pid;
    pid = fork();

    pid_t parentpid, childpid;

    if (pid == 0)
    {
        childpid = getpid();
        printf("this is child and my pid is %d", childpid);
    }
    else
    {
        wait(NULL);
        parentpid = getpid();
        printf("this is the parent and my pid is %d and my child pid is %d", parentpid, pid);
    }

    return 0;
}