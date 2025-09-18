#include <stdio.h>
#include <string.h>

typedef struct dwarf {
    char name[32];
} Dwarf;

int read_names(Dwarf ds[], int max_count, FILE *f) {
    int count = 0;
    char name[30] = {0};
    while (count < max_count && fscanf(f, "%s", name) == 1) {
        strcpy(ds[count].name, name);
        count++;
    }
    return count;
}



int main(void) {
    // Dwarf ds[4];
    // FILE *f = fopen("/Users/arikmirnij/Documents/Programovanie/untitled/dw", "r");
    //
    // printf("%d\n", read_names(ds, 4, f));
    //
    // for (int i = 0; i < 4; i++) {
    //         printf("%s\n", ds[i].name);
    // }

    FILE *f = fopen("/Users/arikmirnij/Documents/Programovanie/untitled/dw", "r");

    char name[4];

    fscanf(f, "%s", &name);

    printf("%s\n", name);
    printf("%lu\n", strlen(name));



    return 0;
}