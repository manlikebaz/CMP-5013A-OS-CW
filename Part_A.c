#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

//function that prints the decorative banner
void printBanner() {
        printf("\n****************************************************************\n\n");
        printf("        ***** Operating Systems Coursework: Part A *****\n\n");
        printf("                By Harry Gunthorpe + Ray Martin\n\n");
        printf("\n****************************************************************\n\n");
}

//function that receives user input
void receiveInput(char *input) { //input is a pointer here, so *
        printf("\n->");

        if (fgets(input, 512, stdin) == NULL) { //if the input is null, exit the shell //stdin is STanDard INput stream //w>
                exit(0);
        }

        input[strcspn(input, "\n")] = 0; //remove \n from the input using STRing Calculate SPaN
}

//deal with built in commands
int stockCommands(char **args) {
        if (args[0] == NULL) return 1; //when no command, go back

        if(strcmp(args[0], "exit") == 0) { // compare arguments against command phrases using STRing CoMParison
                printf("Exiting\n");
                exit(0);
        }

        if (strcmp(args[0], "cd") == 0) { //cd is handled here
                if (args[1] == NULL) { //check if a directory is provided witht he command
                        printf("Expected a target directory\n");
                } else {
                        if (chdir(args[1]) != 0) {
                                perror("cd failure");
                        }
                }
                return 1;
        }
        return 0; //when the provided command is not built in
}

//function that prints the current directory
void printCurrentDirectory() {
        char currentDir[512]; //an array of characters that spells out the current dir.

        if (getcwd(currentDir, sizeof(currentDir)) == NULL) { //error if you can't get the current directory
        perror("failed to get current directory");
        return;
        }

        printf("\nDirectory: %s", currentDir); //print the current directory

}

//function that interprets input
void checkInput(char *input, char **args) {
        int i = 0;

        args[i] = strtok(input, " "); //STRing TOKenize - split the input at any spaces, and add each chunk to the args array e.g. "cd .." becomes args[0] = cd / args[1] = .. / args[2] = NULL

        while (args[i] != NULL && i < 64 - 1) { //
                i++;
                args[i] = strtok(NULL, " "); //continue through the string until there are no more parts left to tokenize
        }
}

//check if commands are piped together
int checkForPipes(char *input, char *part1, char *part2) {
        char *pipe = strchr(input, '|'); //search STRing for first instance of specified CHaRacter

        if (pipe != NULL) { //if a pipe is detected, do:
                strncpy(part1, input, pipe - input); //copy all before the pipe to part1
                part1[pipe - input] = '\0'; //add a null terminator in place of the pipe

                strcpy(part2, pipe + 1); //copy everything after the pipe to part2
                return 1;
        }

        else { //if no pipes are detected:
                return 0;
        }
}

//run command
void execute(char **args) {
        pid_t child = fork(); //create a child

        if (child == 0) {

                if (execvp(args[0], args) < 0) { 
                        perror("Couldn't execute"); //in event of failure
                }
                exit(1);
        } else {
                wait(NULL); //wait for child process to finish
        }
}

//run commands connected by a pipe
void executeTogether(char **args1, char **args2) {
        int piped[2];
        pipe(piped);

        pid_t pipeChild1 = fork(); //make child 1
        if (pipeChild1 == 0) {
                dup2(piped[1], STDOUT_FILENO);
				
                close(piped[0]);
                close(piped[1]);
				execvp(args1[0], args1);
                perror("Couldn't pipe part 1");
				exit(1);
        }

        pid_t pipeChild2 = fork(); //make child 2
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

        wait(NULL); //await completion for both child processes
        wait(NULL);
}

//main function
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