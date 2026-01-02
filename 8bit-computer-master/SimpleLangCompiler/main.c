// #include <stdio.h>

// int main(int argc, char *argv[]) {
//     if (argc < 2) {
//         printf("Usage: simplelang <input_file>\n");
//         return 1;
//     }

//     printf("SimpleLang Compiler Started\n");
//     printf("Input file: %s\n", argv[1]);

//     return 0;
// }
#include <stdio.h>
#include "lexer.c"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: simplelang <input_file>\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("File open failed");
        return 1;
    }

    initLexer(file);

    Token token;
    do {
        getNextToken(&token);
        printf("Token: %d  Text: %s\n", token.type, token.text);
    } while (token.type != TOKEN_EOF);

    fclose(file);
    return 0;
}
