#include <ctype.h>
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

    if (str == NULL || *str == '\0') {
        return "";
    }

    while (*str != ' ' && *str != '\0') {
        *com_p = *str;
        str++;
        com_p++;
    }

    *com_p = '\0';

    return com;
}

void cut(char *str) {
    char *sp = str;
    while (*str != ' ' && *str != '\0') {
        str++;
    }

    if (*str == '\0') {
        return;
    }
    str++;
    while (*str != '\0') {
        *sp = *str;
        str++;
        sp++;
    }
    *sp = '\0';
}

void echo(const char *str) {
    while (*str != 0) {
        putchar(*str);
        str++;
    }
    printf("\n");
}

void echo_from_to(const char *sp, const char *ep) {
    while (sp != ep) {
        putchar(*sp);
        sp++;
    }
    printf("\n");
}

int main(void) {
    char op[101] = {0};
    char mem[101] = {0};
    char current_comm[16] = {0};
    static char buffer[MMAX + 1] = {0};

    char *sp = op;
    char *ep = op;

    do {
        strcpy(buffer, readline());
        strcpy(current_comm, detect_comm(buffer));
        cut(buffer);
        if (strcmp(current_comm, "in") == 0) {
            if (strlen(buffer)>100) {
                echo("ERR_OVERFLOW");
                break;
            } else {
                strcpy(op, buffer);
                sp = op;
                while (*ep != 0) {
                    ep++;
                }
            }
        } else if (strcmp(current_comm, "out") == 0) {
            strcpy(current_comm, detect_comm(buffer));
            if (strcmp(current_comm, "op") == 0) {
                echo(op);
            } else if (strcmp(current_comm, "range") == 0) {
                if (sp > ep) {
                    echo("ERR_POSITION");
                    break;
                } else {
                    echo_from_to(sp, ep);
                }
            } else if (strcmp(current_comm, "mem") == 0) {
                echo(mem);
            }
        } else if (strcmp(current_comm, "move") == 0) {
            strcpy(current_comm, detect_comm(buffer));
            cut(buffer);
            if (strcmp(current_comm, "sp") == 0) {
                int c = atol(detect_comm(buffer));
                if ((sp + c) < op || (sp+c) > op + 100) {
                    echo("ERR_OUT_OF_RANGE");
                    break;
                } else {
                    sp += c;
                }
            } else if (strcmp(current_comm, "ep") == 0) {
                int c = atol(detect_comm(buffer));
                if ((ep + c) < op || (ep+c) > op + 100) {
                    echo("ERR_OUT_OF_RANGE");
                    break;
                } else {
                    ep += c;
                }
            } else {
                echo("error command");
            }
        } else if (strcmp(current_comm, "start") == 0) {
            strcpy(current_comm, detect_comm(buffer));
            cut(buffer);
            if (strcmp(current_comm, "sp") == 0) {
                sp = op;
            } else if (strcmp(current_comm, "ep") == 0) {
                ep = op;
            }
        } else if (strcmp(current_comm, "end") == 0) {
            strcpy(current_comm, detect_comm(buffer));
            if (strcmp(current_comm, "sp") == 0) {
                while (*sp != 0) {
                    sp++;
                }
            } else if (strcmp(current_comm, "ep") == 0) {
                while (*ep != 0) {
                    ep++;
                }
            }
        } else if (strcmp(current_comm, "first") == 0) {
            char *ptr = op;

            while (*ptr != '\0' && !isalnum(*ptr)) {
                ptr++;
            }

            if (*ptr == '\0') {
                sp = ep = op;
            } else {
                sp = ptr;
                ep = sp;
                while (isalnum(*ep)) {
                    ep++;
                }
            }

        } else if (strcmp(current_comm, "last") == 0) {
            char *end = op + strlen(op);
            char *ptr = end - 1;

            while (ptr >= op && !isalnum(*ptr)) {
                ptr--;
            }

            if (ptr < op) {
                sp = ep = end;
            } else {
                ep = ptr + 1;
                sp = ptr;
                while (sp > op && isalnum(*(sp - 1))) {
                    sp--;
                }
            }
        } else if (strcmp(current_comm, "prev") == 0) {
            char *ptr = sp - 1;

            while (ptr >= op && isalnum(*ptr)) {
                ptr--;
            }

            while (ptr >= op && !isalnum(*ptr)) {
                ptr--;
            }

            if (ptr < op) {
                sp = ep = op;
            } else {
                ep = ptr + 1;
                sp = ptr;
                while (sp > op && isalnum(*(sp - 1))) {
                    sp--;
                }
            }
        } else if (strcmp(current_comm, "next") == 0) {
            char *ptr = sp;

            while (isalnum(*ptr)) {
                ptr++;
            }

            while (*ptr != '\0' && !isalnum(*ptr)) {
                ptr++;
            }

            if (*ptr == '\0') {
                sp = ep = ptr;
            } else {
                sp = ptr;
                ep = sp;
                while (isalnum(*ep)) {
                    ep++;
                }
            }
        } else if (strcmp(current_comm, "del") == 0) {
            if (sp > ep) {
                echo("ERR_POSITION");
                break;
            } else {
                strcpy(mem, ep);
                *sp = 0;
                strcat(sp, mem);
            }
        } else if (strcmp(current_comm, "crop") == 0) {
            if (sp > ep) {
                echo("ERR_POSITION");
                break;

            } else {
                size_t len = ep - sp;
                memmove(op, sp, len);
                op[len] = '\0';
            }
        } else if (strcmp(current_comm, "copy") == 0) {
            if (sp > ep) {
                echo("ERR_POSITION");
                break;

            } else {
                size_t len = ep - sp;
                memcpy(mem, sp, len);
                mem[len] = '\0';
            }
        } else if (strcmp(current_comm, "insert") == 0) {
            if (sp > ep) {
                echo("ERR_POSITION");
                break;

            } else {
                cut(buffer);
                strcpy(current_comm, detect_comm(buffer));
                if (strcmp(current_comm, "mem") == 0) {
                    size_t len = strlen(mem);
                    if (strlen(op) + len > 100) {
                        echo("ERR_OVERFLOW");
                        break;

                    } else {
                        memmove(sp + len, sp, strlen(sp) + 1);
                        memcpy(sp, mem, len);
                    }
                } else {
                    int c = atoi(current_comm);
                    if (strlen(op) + c > 100) {
                        echo("ERR_OVERFLOW");
                        break;

                    } else {
                        memmove(sp + c, sp, strlen(sp) + 1);
                        memset(sp, ' ', c);
                    }
                }
            }
        } else if (strcmp(current_comm, "replace") == 0) {
            if (sp > ep) {
                echo("ERR_POSITION");
                break;

            } else {
                if (sp != ep && mem[0] != '\0') {
                    size_t len_range = ep - sp;
                    size_t len_mem = strlen(mem);
                    size_t to_copy = len_mem < len_range ? len_mem : len_range;

                    memcpy(sp, mem, to_copy);
                }
            }
        }

    } while (strcmp(current_comm, "quit") != 0);

    return 0;
}

