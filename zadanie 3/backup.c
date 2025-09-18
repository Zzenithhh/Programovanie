#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MMAX 1000

const char *readline() {
    static char buffer[MMAX + 1] = {0};
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    return buffer;
}

const char *detect_comm(const char *str) {
    static char com[16];
    char *com_p = com;
    while (*str != ' ') {
        *com_p = *str;
        str++;
        com_p++;
    }
    return com;
}

void cut(char *str) {
    char *sp = str;
    while (*str != ' ') {
        str++;
    }
    str++;
    while (*str != 0) {
        *sp = *str;
        str++;
        sp++;
    }
    *sp = 0;
}

void echo(const char *str) {
    while (*str != 0) {
        putchar(*str);
        str++;
    }
    printf("\n");
}

int main(void) {
    char op[101] = {0};
    char mem[101] = {0};
    char current_comm[16];

    const char *move[] = {
        "move",
        "start",
        "end"
    };

    char *sp = op;
    char *ep = op;

    do {
        strcpy(mem, readline());
        strcpy(current_comm, detect_comm(mem));

        if (strcmp(current_comm, "out") == 0) {
            cut(mem);
            strcat(current_comm, " ");
            strncat(current_comm, detect_comm(mem), 6);
        }

        if (strcmp(current_comm, "in") == 0) {
            cut(mem);
            strcpy(op, mem);
            sp = op;
            while (*ep != 0) {
                ep++;
            }
            mem[0] = 0;
        } else if (strcmp(current_comm, "out op") == 0) {
            echo(op);
        } else if (strcmp(current_comm, "out range") == 0) {
            echo("test");
        } else if (strcmp(current_comm, "out mem") == 0) {
            echo(mem);
        }
    } while (strcmp(current_comm, "quit") != 0);

    return 0;
}

