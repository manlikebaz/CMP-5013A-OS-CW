#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

void printBanner() {
        printf("\n****************************************************************\n\n");
        printf("        ***** Operating Systems Coursework: Part A *****\n\n");
        printf("                By Harry Gunthorpe + Ray Martin\n\n");
        printf("\n****************************************************************\n\n");
}


void receiveInput(char *input) { 
        printf("\n->");

        if (fgets(input, 512, stdin) == NULL) { 
                exit(0);
        }

        input[strcspn(input, "\n")] = 0;
}

int stockCommands(char **args) {
        if (args[0] == NULL) return 1; 

        if(strcmp(args[0], "exit") == 0) {
                printf("Exiting\n");
                exit(0);
        }

        if (strcmp(args[0], "cd") == 0) { 
                if (args[1] == NULL) { 
                        printf("Expected a target directory\n");
                } else {
                        if (chdir(args[1]) != 0) {
                                perror("cd failure");
                        }
                }
                return 1;
        }
        return 0; 
}

void printCurrentDirectory() {
        char currentDir[512]; 

        if (getcwd(currentDir, sizeof(currentDir)) == NULL) { 
        perror("failed to get current directory");
        return;
        }

        printf("\nDirectory: %s", currentDir); 

}

void checkInput(char *input, char **args) {
        int i = 0;

        args[i] = strtok(input, " "); 

        while (args[i] != NULL && i < 64 - 1) { 
                i++;
                args[i] = strtok(NULL, " "); 
        }
}

int checkForPipes(char *input, char *part1, char *part2) {
        char *pipe = strchr(input, '|'); 

        if (pipe != NULL) { 
                strncpy(part1, input, pipe - input); 
                part1[pipe - input] = '\0'; 

                strcpy(part2, pipe + 1); 
                return 1;
        }

        else { 
                return 0;
        }
}

void execute(char **args) {
        pid_t child = fork(); 

        if (child == 0) {

                if (execvp(args[0], args) < 0) { 
                        perror("Couldn't execute"); 
                }
                exit(1);
        } else {
                wait(NULL); 
        }
}

void executeTogether(char **args1, char **args2) {
        int piped[2];
        pipe(piped);

        pid_t pipeChild1 = fork(); 
        if (pipeChild1 == 0) {
                dup2(piped[1], STDOUT_FILENO);
				
                close(piped[0]);
                close(piped[1]);
				execvp(args1[0], args1);
                perror("Couldn't pipe part 1");
				exit(1);
        }

        pid_t pipeChild2 = fork(); 
        if (pipeChild2 == 0) {
                dup2(piped[0], STDOUT_FILENO);
                close(piped[1]);
                close(piped[0]);
                execvp(args2[0], args2);
                perror("Couldn't pipe part 2");
                exit(1);
        }

        close(piped[0]);
        close(piped[1]);

        wait(NULL); 
        wait(NULL);
}

int main() {
        char input[512];
        char *args1[512], *args2[512];

        printBanner();

        while (1) {
                printCurrentDirectory();
                receiveInput(input);

                if (strlen(input) == 0) continue;

                char part1[512], part2[512];

                if (checkForPipes(input, part1, part2)) {
                        checkInput(part1, args1);
                        checkInput(part2, args2);

                        executeTogether(args1, args2);
                } else {
                        checkInput(input, args1);

                        if (stockCommands(args1)) continue;

                        execute(args1);
                }
        }

        return 0;
}