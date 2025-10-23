#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int main () {
    char buffer[1024];

    while (fgets(buffer, sizeof(buffer), stdin)) {
        buffer[strcspn(buffer, "\n")] = '\0';

        int token_count;
        char **tokens;

        tokenize(buffer, &token_count, &tokens);

        for (int i = 0; i < token_count; i++) {
            printf("%s\n", tokens[i]);
            free(tokens[i]);
        }
        free(tokens);
    }
    return 0;
}