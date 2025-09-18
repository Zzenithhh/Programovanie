#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "data.h" // NEMENIT, inak vas kod neprejde testom !!!

// chybove hlasenia
#define ERR_UNIT_COUNT "ERR_UNIT_COUNT"
#define ERR_ITEM_COUNT "ERR_ITEM_COUNT"
#define ERR_WRONG_ITEM "ERR_WRONG_ITEM"
#define ERR_SLOTS "ERR_SLOTS"

void echo(const char *str) {
    while (*str != 0) {
        putchar(*str);
        str++;
    }
    printf("\n");
    exit(0);
}

const char *readline(void) {
    static char buffer[1000] = {0};
    fgets(buffer, sizeof(buffer), stdin);
    buffer[strcspn(buffer, "\n")] = '\0';
    return buffer;
}

int search_item(char name[]) {
    for (int i = 0; i < NUMBER_OF_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return i;
        }
    }
    echo(ERR_WRONG_ITEM);
    return 0;
}

int set_units_count(void) {
    int c = 0;

    if (scanf("%i", &c) == 0 || c > 5 || c < 1) {
        echo(ERR_UNIT_COUNT);
    }
    getchar();

    return c;
}

void define_army(int unit_count, struct unit *army) {
    for (int i = 0; i < unit_count; i++) {
        char line[1000];
        strcpy(line, readline());

        char *params[4] = { NULL };
        int count = 0;

        char *token = strtok(line, " ");
        while (token != NULL && count < 4) {
            params[count++] = token;
            token = strtok(NULL, " ");
        }

        if (count < 2 || count > 3) {
            echo(ERR_ITEM_COUNT);
        }

        strncpy(army[i].name, params[0], MAX_NAME);
        army[i].hp = 100;
        army[i].item1 = NULL;
        army[i].item2 = NULL;

        int used_slots = 0;

        int item1_id = search_item(params[1]);
        army[i].item1 = &items[item1_id];
        used_slots += army[i].item1->slots;

        if (count == 3) {
            int item2_id = search_item(params[2]);
            army[i].item2 = &items[item2_id];
            used_slots += army[i].item2->slots;
        }

        if (used_slots > 2) {
            echo(ERR_SLOTS);
        }
    }
}

void print_army(int unit_count, struct unit *army) {
    for (int i = 0; i < unit_count; i++) {
        printf("    Unit: %d\n", i);
        printf("    Name: %s\n", army[i].name);
        printf("    HP: %d\n", army[i].hp);
        printf("    Item 1: %s,%d,%d,%d,%d,%d\n", army[i].item1->name, army[i].item1->att, army[i].item1->def, army[i].item1->slots, army[i].item1->range, army[i].item1->radius);
        if (army[i].item2 != NULL) {
            printf("    Item 2: %s,%d,%d,%d,%d,%d\n", army[i].item2->name, army[i].item2->att, army[i].item2->def, army[i].item2->slots, army[i].item2->range, army[i].item2->radius);
        }
        printf("\n");
    }
}

void put_on_battlefield(struct unit *battlefield[], struct unit *army1, int army1_size, struct unit *army2, int army2_size) {
    for (int i = 0; i < army1_size; i++) {
        battlefield[i] = &army1[army1_size - 1 - i];
    }

    for (int i = 0; i < army2_size; i++) {
        battlefield[army1_size + i] = &army2[i];
    }
}

bool is_game_over(struct unit *battlefield[], int army1_size, int army2_size) {
    // Army 1
    int army1_au = 0;
    for (int i = 0; i < army1_size; i++) {
        if (battlefield[i]->hp > 0) {
            army1_au++;
        }
    }
    //Army 2
    int army2_au = 0;
    for (int i = army1_size; i < army1_size + army2_size; i++) {
        if (battlefield[i]->hp > 0) {
            army2_au++;
        }
    }
    if (army1_au == 0 && army2_au == 0) {
        echo("NO WINNER");
        return true;
    }
    if (army1_au == 0) {
        echo("WINNER: 2");
        return true;
    }
    if (army2_au == 0) {
        echo("WINNER: 1");
        return true;
    }

    return false;
}

void print_units(struct unit *battlefield[], int army1_size, int army2_size) {
        printf("1: ");
        for (int i = army1_size - 1; i >= 0; i--) {
            printf("%s,%d ", battlefield[i]->name, battlefield[i]->hp);
        }
        printf("\n2: ");
        int end = army1_size + army2_size;
        for (int i = army1_size; i < end; i++) {
            printf("%s,%d ", battlefield[i]->name, battlefield[i]->hp);
        }
    printf("\n");
}

void attack_unit_item1(struct unit *battlefield[], int pos, int i) {
    int defence = battlefield[i]->item1->def;
    if (battlefield[i]->item2 !=  NULL) {
        defence += battlefield[i]->item2->def;
    }
    // Calculate HP
    int attack1 = battlefield[pos]->item1->att - defence;
    if (attack1 < 1) {
        attack1 = 1;
    }
    battlefield[i]->hp -= attack1;
    printf("[%s,%d] ", battlefield[i]->name, attack1);
}

void attack_unit_item2(struct unit *battlefield[], int pos, int i) {
    int defence = battlefield[i]->item1->def;
    if (battlefield[i]->item2 !=  NULL) {
        defence += battlefield[i]->item2->def;
    }
    // Calculate HP
    int attack1 = battlefield[pos]->item2->att - defence;
    if (attack1 < 1) {
        attack1 = 1;
    }
    battlefield[i]->hp -= attack1;
    printf("[%s,%d] ", battlefield[i]->name, attack1);
}

void attack_army( struct unit *battlefield[], int army1_size, int army2_size) {
    // Army 1 turn
    int total_size = army1_size + army2_size;
    for (int pos = army1_size - 1; pos >= 0; pos--) {
        // Item 1 attack
        if (abs(pos - (army1_size - 1)) <= battlefield[pos]->item1->range) {
            printf("%d,%s,%s:", 1, battlefield[pos]->name, battlefield[pos]->item1->name);
            int b = 21 - (strlen(battlefield[pos]->name) + strlen(battlefield[pos]->item1->name) + 4);
            printf("%*c", b, ' ');
            int radius = battlefield[pos]->item1->radius;

            for (int i = army1_size; i <= army1_size + radius; i++) {
                if (i < total_size) {
                    attack_unit_item1(battlefield, pos, i);
                }
            }

            printf("\n");
        }
        // Item 2 attack (optional)
        if (battlefield[pos]->item2 !=  NULL) {
            if (abs(pos - (army1_size - 1)) <= battlefield[pos]->item2->range) {
                printf("%d,%s,%s:", 1, battlefield[pos]->name, battlefield[pos]->item2->name);
                int b = 21 - (strlen(battlefield[pos]->name) + strlen(battlefield[pos]->item2->name) + 4);
                printf("%*c", b, ' ');
                int radius = battlefield[pos]->item2->radius;
                for (int i = army1_size; i <= army1_size + radius; i++) {
                    if (i < total_size) {
                        attack_unit_item2(battlefield, pos, i);
                    }
                }
                printf("\n");
            }
        }
    }

    // Army 2 turn
    for (int pos = army1_size; pos < total_size; pos++)  {
        // Item 1 attack
        if (abs(pos - army1_size) <= battlefield[pos]->item1->range) {

            printf("%d,%s,%s:", 2, battlefield[pos]->name, battlefield[pos]->item1->name);
            int b = 21 - (strlen(battlefield[pos]->name) + strlen(battlefield[pos]->item1->name) + 4);
            printf("%*c", b, ' ');

            int radius = battlefield[pos]->item1->radius;

            for (int i = army1_size - 1; i >= army1_size - radius - 1; i--) {
                if (i >= 0) {
                    attack_unit_item1(battlefield, pos, i);
                }
            }
            printf("\n");
        }
        // Item 2 attack (optional)
        if (battlefield[pos]->item2 !=  NULL) {
            if (abs(pos - army1_size) <= battlefield[pos]->item2->range) {

                printf("%d,%s,%s:", 2, battlefield[pos]->name, battlefield[pos]->item2->name);
                int b = 21 - (strlen(battlefield[pos]->name) + strlen(battlefield[pos]->item2->name) + 4);
                printf("%*c", b, ' ');

                int radius = battlefield[pos]->item2->radius;
                for(int i = army1_size - 1;i >= army1_size - radius - 1; i--) {
                    if (i >= 0) {
                        attack_unit_item2(battlefield, pos, i);
                    }
                }
                printf("\n");
            }
        }
    }
}

void update_army(struct unit *battlefield[], int *army1_size, int *army2_size) {
    int total_size = *army1_size + *army2_size;
    int new_army1_size = 0;
    int new_army2_size = 0;
    int write_index = 0;

    for (int i = 0; i < total_size; i++) {
        if (battlefield[i] != NULL && battlefield[i]->hp > 0) {
            if (write_index != i) {
                battlefield[write_index] = battlefield[i];
            }

            if (i < *army1_size) {
                new_army1_size++;
            } else {
                new_army2_size++;
            }

            write_index++;
        }
    }

    *army1_size = new_army1_size;
    *army2_size = new_army2_size;
}

int main(int argc, char *argv[]) {
    int army1_uc = set_units_count();
    struct unit army1[army1_uc];
    define_army(army1_uc, army1);

    int army2_uc = set_units_count();
    struct unit army2[army2_uc];
    define_army(army2_uc, army2);

    printf("Army 1\n");
    print_army(army1_uc, army1);

    printf("Army 2\n");
    print_army(army2_uc, army2);

    struct unit *battlefield[army1_uc+army2_uc];

    put_on_battlefield(battlefield, army1, army1_uc, army2, army2_uc);

    int round = 1;

    int n = -1;

    if (argc > 1) {
        n = atoi(argv[1]);
    }

    if (n != 0 && n == -1) {
        while(!is_game_over(battlefield, army1_uc, army2_uc)){
            printf("Round %d\n", round);
            print_units(battlefield, army1_uc, army2_uc);
            attack_army(battlefield, army1_uc, army2_uc);
            update_army(battlefield, &army1_uc, &army2_uc);
            print_units(battlefield, army1_uc, army2_uc);
            printf("\n");
            round++;
        }
    } else {
        while(!is_game_over(battlefield, army1_uc, army2_uc) && round <= n) {
            printf("Round %d\n", round);
            print_units(battlefield, army1_uc, army2_uc);
            attack_army(battlefield, army1_uc, army2_uc);
            update_army(battlefield, &army1_uc, &army2_uc);
            print_units(battlefield, army1_uc, army2_uc);
            round++;
            printf("\n");
        }
    }

    return 0;
}
