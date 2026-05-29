#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

int
parse_input(char* line, char **args)
{
    int i = 0;
    char* token = strtok(line, " \t\r\n");
        while (token != NULL && i < (MAX_ARGS-1)) {
            args[i] = token;
            i++;

            token = strtok(NULL, " \t\r\n");
        }
        args[i] = NULL;
        return i;
}

int
main()
{
    char line[MAX_LINE];
    char* args[MAX_ARGS];

    while (1) {
        printf("microshell> ");
        fflush(stdout);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            printf("\n");
            break;
        }

        int arg_count = parse_input(line, args);
        if (arg_count == 0) {
            continue;
        }

        printf("succesful parsed %d arguments!\n", arg_count);
        for (int i = 0; args[i] != NULL; i++) {
            printf("  args[%d] = %s\n", i, args[i]);
        }

        if (strcmp(args[0], "exit") == 0) {
            break;
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("error! fork failed!");
        }
        else if (pid == 0) {
            if (execvp(args[0], args) < 0) {
                perror("error! exec failed!");
                exit(1);
            }
        }
        else {
            int status;
            waitpid(pid, &status, 0);
        }
    }
    return 0;
}
