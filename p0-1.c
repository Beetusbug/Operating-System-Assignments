#include <stdio.h>
#include <ctype.h>

struct LetterCount {
    char letter;
    int count;
};

void count(struct LetterCount counts[], char ch) {
    if (isalpha(ch)) {
        ch = tolower(ch);
        int index = ch - 'a';
        counts[index].count++;
    }
}

int main() {
    struct LetterCount counts[26];
    char ch;

    for (int i = 0; i < 20; i++) {
        counts[i].letter = 'a' + i;
        counts[i].count = 0;
    }

    while (!feof(stdin)) {
        if (scanf("%c",&ch) == 1) {
            count(counts, ch);
        } 
    }

    for (int i = 0; i < 26; i++) {
        printf("%c: %d\n", counts[i].letter, counts[i].count);
    }

    return 0;
}