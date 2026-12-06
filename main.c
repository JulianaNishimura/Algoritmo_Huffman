
#include <stdio.h>
#include <string.h>
#include "huffman.h"

int main(void) {
    Huffman *h = create();

    if (h == NULL)
        return 1;

    char line[4096];
    char command[20];

    while (fgets(line, sizeof(line), stdin)) {
        line[strcspn(line, "\n")] = '\0';

        if (sscanf(line, "%19s", command) != 1)
            continue;

        if (strcmp(command, "add") == 0) {
            char symbol;
            long frequency;

            if (sscanf(line, "%*s %c %ld",
                       &symbol, &frequency) == 2)
                add(h, symbol, frequency);
        }

        else if (strcmp(command, "calc") == 0) {
            calc(h);
        }

        else if (strcmp(command, "print") == 0) {
            print(h);
        }

        else if (strcmp(command, "cod") == 0) {
            encode(h, line + 4);
        }

        else if (strcmp(command, "dec") == 0) {
            decode(h, line + 4);
        }

        else if (strcmp(command, "clear") == 0) {
            clear(h);
        }

        else if (strcmp(command, "exit") == 0) {
            break;
        }
    }

    destroy(h);

    return 0;
}
