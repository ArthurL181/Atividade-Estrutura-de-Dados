#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "parser.h"

TokenList parse_line(const char *line) {
    TokenList list;
    list.count = 0;

    int i = 0;

    while (line[i] != '\0') {

        // 🔐 Percent encoding (%xx)
        if (line[i] == '%' && isxdigit(line[i+1]) && isxdigit(line[i+2])) {
            Token t;
            t.type = TOKEN_PERCENT;

            strncpy(t.value, &line[i], 3);
            t.value[3] = '\0';

            list.tokens[list.count++] = t;
            i += 3;
        }

        // 🌐 HTML entity (&#...;)
        else if (line[i] == '&' && line[i+1] == '#') {
            Token t;
            t.type = TOKEN_HTML;

            int j = 0;
            while (line[i] != ';' && line[i] != '\0') {
                t.value[j++] = line[i++];
            }
            if (line[i] == ';') {
                t.value[j++] = line[i++];
            }
            t.value[j] = '\0';

            list.tokens[list.count++] = t;
        }

        // 🔢 char(N)
        else if (strncmp(&line[i], "char(", 5) == 0) {
            Token t;
            t.type = TOKEN_CHAR;

            int j = 0;
            while (line[i] != ')' && line[i] != '\0') {
                t.value[j++] = line[i++];
            }
            if (line[i] == ')') {
                t.value[j++] = line[i++];
            }
            t.value[j] = '\0';

            list.tokens[list.count++] = t;
        }

        // 📝 String normal
        else {
            Token t;
            t.type = TOKEN_STRING;

            int j = 0;
            while (line[i] != '\0' &&
                   !(line[i] == '%' && isxdigit(line[i+1]) && isxdigit(line[i+2])) &&
                   !(line[i] == '&' && line[i+1] == '#') &&
                   strncmp(&line[i], "char(", 5) != 0) {

                t.value[j++] = line[i++];
            }

            t.value[j] = '\0';

            if (j > 0) {
                list.tokens[list.count++] = t;
            }
        }
    }

    return list;
}