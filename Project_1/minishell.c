#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

void tokenize(char *input, int *token_count, char ***token_vector) {
    char *copy = strdup(input); 
    if (!copy) exit(1);

    char **tokens = malloc(64 * sizeof(char *));
    int capacity = 64;
    int count = 0;

    char *token;
    char *temp = copy;

    while ((token = strsep(&temp, " \t")) != NULL) {
        if (*token == '\0') continue;

        if (count >= capacity) {
            capacity *= 2;
            tokens = realloc(tokens, capacity * sizeof(char *));
            if (!tokens) exit(1);
        }
        tokens[count++] = strdup(token);
    }

    tokens = realloc(tokens, (count + 1) * sizeof(char *));
    tokens[count] = NULL;

    *token_count = count;
    *token_vector = tokens;

    free(copy);
}

int main() {
    char buffer[1024];

    while(1) {
        printf("> ");
        fflush(stdout);

        if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
            printf("\nExiting shell...\n");
            break;
        }

        buffer[strcspn(buffer, "\n")] = '\0';

        int token_count;
        char **tokens;
        tokenize(buffer, &token_count, &tokens);

        if (token_count == 0) {
            free(tokens);
            continue;
        }

        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pid == 0) {
            execvp (tokens[0], tokens);
            perror("Execution failed");
            exit(1);
        } else {
            int status;
            wait(&status);
        }
        for (int i = 0; i < token_count; i++) {
            free(tokens[i]);
        }
        free(tokens);
    }
    return 0;
}