#include <stdio.h>
#include "parser.h"

void print_tokens(TokenList list) {
    for (int i = 0; i < list.count; i++) {
        printf("Token %d: %s | Tipo: ", i + 1, list.tokens[i].value);

        switch (list.tokens[i].type) {
            case TOKEN_STRING: printf("STRING"); break;
            case TOKEN_PERCENT: printf("PERCENT"); break;
            case TOKEN_HTML: printf("HTML"); break;
            case TOKEN_CHAR: printf("CHAR"); break;
        }

        printf("\n");
    }
}

int main() {
    const char *test = "Hello%20World char(65) &#x41; test%41";

    printf("Entrada: %s\n\n", test);

    TokenList result = parse_line(test);

    print_tokens(result);

    return 0;
}