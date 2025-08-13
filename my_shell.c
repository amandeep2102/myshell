#include <stdio.h>
#include <sys/types.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <signal.h>
#include <stdbool.h>
#include <errno.h>

#define MAX_INPUT_SIZE 1024
#define MAX_TOKEN_SIZE 64
#define MAX_NUM_TOKENS 64
int tokenNo;

/* Splits the string by space and returns the array of tokens
 *
 */
char **tokenize(char *line)
{
	char **tokens = (char **)malloc(MAX_NUM_TOKENS * sizeof(char *));
	char *token = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));
	int i, tokenIndex = 0;
	tokenNo = 0;

	for (i = 0; i < strlen(line); i++)
	{

		char readChar = line[i];

		if (readChar == ' ' || readChar == '\n' || readChar == '\t')
		{
			token[tokenIndex] = '\0';
			if (tokenIndex != 0)
			{
				tokens[tokenNo] = (char *)malloc(MAX_TOKEN_SIZE * sizeof(char));
				strcpy(tokens[tokenNo++], token);
				tokenIndex = 0;
			}
		}
		else
		{
			token[tokenIndex++] = readChar;
		}
	}

	free(token);
	tokens[tokenNo] = NULL;
	return tokens;
}

void sigchld_handler(int signum)
{
	int status;
	pid_t pid;

	while ((pid = waitpid(-1, &status, WNOHANG)) > 0)
	{
		if (WIFEXITED(status))
		{
			printf("Handler function reaped the child with pid: %d and exit code: %d \n", pid, WEXITSTATUS(status));
		}
	}

	// char *cwd = getcwd(NULL, 0); // get current working directory
	// if (cwd != NULL)
	// {
	// 	printf("%s$ ", cwd);
	// }
	// else
	// {
	// 	printf("{cwdnotavailable}$");
	// }
	// fflush(stdout);
}

int main(int argc, char *argv[])
{
	char line[MAX_INPUT_SIZE];
	char **tokens;
	int i;

	pid_t grpid, mypid;
	mypid = getpid();

	// process group id setup
	if (setpgid(0, 0) < 0)
	{
		perror("setpgid failed:");
		exit(EXIT_FAILURE);
	}
	else
	{
		grpid = getpgrp();
		printf("pgid - %d \nmy id - %d \n", grpid, mypid);
	}

	// registering handler for signals
	signal(SIGCHLD, sigchld_handler);
	signal(SIGINT, SIG_IGN);
	signal(SIGTTOU, SIG_IGN);
	tcsetpgrp(STDIN_FILENO, grpid); // this is to get the control back on terminal 
	

	while (1)
	{
		/* BEGIN: TAKING INPUT */
		bzero(line, sizeof(line));
		char *cwd;
		cwd = getcwd(NULL, 0); // get current working directory
		bool isbackground = false;

		if (cwd != NULL)
		{
			printf("%s$ ", cwd);
		}
		else
		{
			printf("{cwdnotavailable}$");
		}
		fflush(stdout);
		scanf("%[^\n]", line);
		getchar();

		// printf("Command entered: %s \n", line);
		/* END: TAKING INPUT */

		line[strlen(line)] = '\n'; // terminate with new line
		tokens = tokenize(line);

		// do whatever you want with the commands, here we just print them

		// for (i = 0; tokens[i] != NULL; i++)
		// {
		// 	printf("found token '%s' '%i'\n", tokens[i], i);
		// }

		if (tokenNo == 0)
		{
			continue;
		}

		if (!strcmp(tokens[0], "exit"))
		{
			// free dynamically allocated memory before exit
			for (i = 0; tokens[i] != NULL; i++)
			{
				free(tokens[i]);
			}
			free(tokens);
			free(cwd);
			fflush(stdout);
			printf("SIGTERM sent!\n");

			if (!kill(-grpid, SIGTERM)) // SIGTERM signal 15 is used for polite behaviour unlike SIGKILL signal 9 which does not let the process to save or clean data
			{
				perror("KILL failed:");
			}
		}

		if (!strcmp(tokens[0], "cd"))
		{
			if (chdir(tokens[1]) == 0)
			{
				printf("DONE!\n");
				char *cwd = getcwd(NULL, 0);
				printf("current working dir: %s\n", cwd);
			}
			else
			{
				printf("cannot change directory, maybe the path is wrong! \n");
			}
			continue;
		}

		if (!strcmp(tokens[tokenNo - 1], "&"))
		{
			printf("BACKGROUND PROCESS!\n");
			tokens[tokenNo - 1] = NULL;
			isbackground = true;
		}

		pid_t pid = fork();
		if (pid == 0)
		{
			// printf("this is child!\n");
			signal(SIGINT, SIG_DFL); // this is to revert to default settings (because child inherit parent properties)
			execvp(tokens[0], tokens);
			perror("Child: execvp failed");
			exit(EXIT_FAILURE); // this will run if execvp did not run
		}
		else
		{
			// printf("this is parent waiting for child!\n");
			if (!isbackground)
			{
				
				if (setpgid(pid,pid) < 0)
				{
					perror("Parent: setpgid failed");
				}
				
				if (tcsetpgrp(STDIN_FILENO, pid) < 0)
				{
					perror("Parent: tcsetpgrp failed");
				}
				
				int status;
				waitpid(pid, &status, 0);
				
				if (tcsetpgrp(STDIN_FILENO, mypid) < 0)
				{
					perror("Parent: tcsetpgrp failed (taking back terminal)");
				}
				
				if (WIFEXITED(status))
				{
					printf("child process exited with status %d \n", WEXITSTATUS(status));
				}
				else
				{
					printf("child exited abnormally!\n");
				}
			}
		}

		// Freeing the allocated memory
		for (i = 0; tokens[i] != NULL; i++)
		{
			free(tokens[i]);
		}
		free(tokens);
		free(cwd);
	}
	return 0;
}
