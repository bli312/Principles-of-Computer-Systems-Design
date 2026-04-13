#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <ctype.h>
#include <regex.h>

void trimWhitespace(char *str) {
    char *start = str;
    char *end;

    // remove the leading whitespace
    while (isspace((unsigned char) *start)) {
        start++;
    }
    // If the string is all whitespace or empty
    if (*start == '\0') {
        *str = '\0';
        return;
    }
    // Find the end of the non-whitespace characters
    end = start + strlen(start) - 1;
    while (end > start && isspace((unsigned char) *end)) {
        end--;
    }
    // Null-terminate the trimmed string
    *(end + 1) = '\0';
    // Shirt the trimmed content to the beginning if necessary
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

void chomp(char *s) {
    while (*s) {
        if (*s == '\n' || *s == '\r') {
            *s = '\0';
        }
        s++;
    }
    return;
}

bool command_check(char *s) {
    trimWhitespace(s);
    int len = strlen(s);
    if (s[0] == '|' || s[len - 1] == '|') {
        return false;
    }

    if (strlen(s) == 0) {
        return false;
    }

    return true;
}

bool is_simple_cmd(char *s) {
    if (s == NULL)
        return false;
    char *copy = strdup(s);
    // const char *delimiters = " ";
    trimWhitespace(copy);

    if (strlen(copy) == 0) {
        free(copy);
        return false;
    }

    if (strchr(copy, '|')) {
        free(copy);
        return false;
    }

    // char *token;
    // token = strtok(copy, delimiters);

    // while (token != NULL) {
    //     for (unsigned long i = 0; i < strlen(token); i++) {
    //         // if (!isalnum(token[i]) && token[i] != '/' && token[i] != '.' && token[i] != '_') {
    //         //     free(copy);
    //         //     return false;
    //         // }

    //         if (strchr(token, '|')) {
    //             free(copy);
    //             return false;
    //         }
    //     }
    //     token = strtok(NULL, delimiters);
    // }

    free(copy);
    return true;
}

// First method
// bool is_cmd(char *s) {
//     if (is_simple_cmd(s)) {
//         return true;
//     }
//     char *copy = strdup(s);
//     char *token;
//     char *cmd;
//     char *simple_cmd;
//     const char *delimiters = "|";
//     // First call
//     token = strtok(s, delimiters);
//     if (token == NULL) {
//         return false;
//     }
//     cmd = strdup(token);
//     token = strtok(NULL, delimiters);
//     if (token == NULL) {
//         free(cmd);
//         return false;
//     }
//     simple_cmd = strdup(token);
//     trimWhitespace(cmd);
//     trimWhitespace(simple_cmd);
//     printf("here is the cmd: %s\n", cmd);
//     printf("here is the simple_cmd: %s\n", simple_cmd);
//     if (!is_simple_cmd(simple_cmd)) {
//         free(cmd);
//         free(simple_cmd);
//         return false;
//     }
//     for (int i = 0; cmd[i] != '\0'; i++) {
//         if (isspace((unsigned char) cmd[i])) {
//             free(cmd);
//             free(simple_cmd);
//             return false;
//         }
//     }
//     free(cmd);
//     free(simple_cmd);
//     return true;
// }

// second method
bool is_cmd(char *s) {
    if (s == NULL)
        return false;

    char *copy = strdup(s);
    trimWhitespace(copy);

    if (strlen(copy) == 0) {
        free(copy);
        return false;
    }

    if (copy[0] == '|' || copy[strlen(copy) - 1] == '|') {
        free(copy);
        return false;
    }

    if (strstr(copy, "||") != NULL) {
        free(copy);
        return false;
    }

    // char *saveptr;
    // char *token = strtok_r(copy, "|", &saveptr);
    char *token = strtok(copy, "|");
    int num = 0;

    while (token != NULL) {
        trimWhitespace(token);
        if (!is_simple_cmd(token)) {
            free(copy);
            // printf("here the tokenized stuff is not the thing\n");
            return false;
        }
        num++;
        // token = strtok_r(NULL, "|", &saveptr);
        token = strtok(NULL, "|");
    }
    free(copy);
    return num > 0;
}

void print_arrays(char **arr) {
    int i = 0;
    while (arr[i]) {
        printf("%s\n", arr[i]);
        i++;
    }
}

int run_simple_cmd(char *simple_cmd) {
    // printf("%s\n", simple_cmd);
    char *copy = strdup(simple_cmd);
    trimWhitespace(copy);

    char *copy2 = strdup(simple_cmd);
    trimWhitespace(copy2);

    char *token = strtok(copy, " ");
    int argc = 0;

    if (!token) {
        free(copy);
        free(copy2);
        return 1;
    }

    while (token) {
        argc++;
        token = strtok(NULL, " ");
    }

    // printf("here is the num of argc: %d\n", argc);
    // printf("here is the program: %s\n", program);

    char **argv = calloc(argc + 1, sizeof(char *));
    // Program + args + NULL

    char *token2 = strtok(copy2, " ");
    // argv[0] = strdup(token2);
    // int i = 0;
    for (int i = 0; i < argc; i++) {
        // while (token2 != NULL) {
        argv[i] = strdup(token2);
        token2 = strtok(NULL, " ");
    }
    argv[argc] = NULL;

    // printf("here is the args\n");
    // print_arrays(argv);
    // printf("here i finished grabbing everything, going to fork\n");

    pid_t pid = fork();

    if (pid == 0) {
        extern char **environ;
        // execve(argv[0], argv, __environ);
        execve(argv[0], argv, environ);
        // execve(argv[0], argv, NULL);
        // perror("execve");
        perror(argv[0]);
        // _exit(1);
        _exit(1);
        // return 1;
    } else if (pid < 0) {
        perror("fork");
        for (int i = 0; i < argc; i++) {
            free(argv[i]);
        }
        free(argv);
        free(copy);
        free(copy2);
        return 1;
    }

    // printf("now finished the fork\n");

    int status;
    waitpid(pid, &status, 0);

    for (int i = 0; argv[i] != NULL; i++) {
        free(argv[i]);
    }
    free(argv);
    free(copy);
    free(copy2);

    // printf("going to return\n");

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    return 1;
}

int run_cmd(char *cmd) {
    // printf("%s\n", cmd);
    char *copy = strdup(cmd);
    char *cmd_array[16];
    int cmd_count = 0;

    char *token = strtok(copy, "|");
    while (token && cmd_count < 16) {
        trimWhitespace(token);
        cmd_array[cmd_count] = strdup(token);
        cmd_count++;
        token = strtok(NULL, "|");
    }
    free(copy);

    // printf("the num of cmds: %d\n", cmd_count);

    // for (int i = 0; i < cmd_count; i++){
    //     printf("%s\n", cmd_array[i]);
    // }

    int pipe_arr[15][2];

    // pipe_arr[i][0] read
    // pipe_arr[i][1] write
    // I need n-1 pipes
    for (int i = 0; i < cmd_count - 1; i++) {
        if (pipe(pipe_arr[i]) < 0) {
            perror("pipe");

            for (int j = 0; j < i; j++) {
                close(pipe_arr[j][0]);
                close(pipe_arr[j][1]);
            }

            for (int j = 0; j < cmd_count; j++) {
                free(cmd_array[j]);
            }
            return 1;
        }
    }

    // cmd1 | cmd2 | cmd3
    // pipe i connects (cmd i+1 and cmd i+2)

    pid_t pid_arr[16];
    // I have "count-1" pipes
    for (int i = 0; i < cmd_count; i++) {
        pid_arr[i] = fork();

        if (pid_arr[i] < 0) {
            perror("fork");

            for (int j = 0; j < cmd_count - 1; j++) {
                close(pipe_arr[j][0]);
                close(pipe_arr[j][1]);
            }

            for (int j = 0; j < cmd_count; j++) {
                free(cmd_array[j]);
            }

            return 1;
        }

        if (pid_arr[i] == 0) {
            if (i > 0) {
                // continue;

                // Redirect stdin from previous pipe (if not first command)
                dup2(pipe_arr[i - 1][0], STDIN_FILENO);
                // dup2(pipe_arr[i-1][1], pipe_arr[i][0])
            }

            if (i < cmd_count - 1) {

                // Redirect stdout to next pipe (if not last command)
                dup2(pipe_arr[i][1], STDOUT_FILENO);
                // continue;
                // dup2(pipe_arr[i][1], pipe_arr[i+1][0])
            }

            for (int j = 0; j < cmd_count - 1; j++) {
                close(pipe_arr[j][0]);
                close(pipe_arr[j][1]);
            }

            char *argv[64];
            int argc = 0;
            char *cmd_copy = strdup(cmd_array[i]);
            char *arg = strtok(cmd_copy, " ");

            // char *arg = strtok(cmd_array[i], " ");
            while (arg && argc < 63) {
                argv[argc] = arg;
                argc++;
                arg = strtok(NULL, " ");
            }
            // last needs to be NULL
            argv[argc] = NULL;

            extern char **environ;
            execve(argv[0], argv, environ);
            // execve(argv[0], argv, NULL);
            // perror("execve");
            perror(argv[0]);
            free(cmd_copy);
            _exit(1);
        }
    }

    // parent closes all pipe fds
    for (int i = 0; i < cmd_count - 1; i++) {
        close(pipe_arr[i][0]);
        close(pipe_arr[i][1]);
    }

    int status;
    for (int i = 0; i < cmd_count; i++) {
        int temp;
        waitpid(pid_arr[i], &temp, 0);
        if (i == cmd_count - 1) {
            status = temp;
        }
    }

    for (int i = 0; i < cmd_count; i++) {
        free(cmd_array[i]);
    }

    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    }
    return 1;
    // return 0;
}

int main(void) {

    const int BUFSIZE = 4096;
    char buf[BUFSIZE];
    char *result;
    int errcode = 0;

    while (true) {
        printf("slugterm> ");
        fflush(stdout);
        result = fgets(buf, BUFSIZE, stdin);

        if (!result) {
            break;
        }

        chomp(result);
        trimWhitespace(result);
        // reduceMultipleSpaces(result);
        // printf("here is the result: %s\n", result);

        if (!command_check(result)) {
            fprintf(stderr, "command malformed\n");
            errcode = 1;
            continue;
        }

        if (!strcmp(result, "errcode")) {
            // printf("this is a command\n");
            // printf("I should also do sth else here\n");
            // TODO
            printf("%d\n", errcode);
            errcode = 0;
            continue;
        }

        if (is_simple_cmd(result)) {
            // printf("this is a simple command\n");
            errcode = run_simple_cmd(result);
            // TODO
            // continue;
        } else if (is_cmd(result)) {
            // printf("this is a command\n");
            errcode = run_cmd(result);
            // TODO
            // continue;
        } else {
            fprintf(stderr, "command malformed\n");
            errcode = 1;
            // exit(1);
            // continue;
        }
    }

    // printf("I finished, was not interrupted\n");

    return 0;
}
