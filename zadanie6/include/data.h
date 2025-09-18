/*
 *  Makra, struktury, deklaracie
 */

#ifndef DATA_H
#define DATA_H

#define NUMBER_OF_ITEMS 16  // velkost databazy predmetov
#define MAX_NAME 100        // maximalna dlzka nazvu/mena
#define MAX_DESCRIPTION 500
#define MIN_ARMY 1          // minimalny pocet bojovych jednotiek v armade
#define MAX_ARMY 5          // maximalny pocet bojovych jednotiek v armade

#define CELL_WIDTH 12
#define CELL_HEIGHT 6
#define FIELD_SIZE 5

#define ERR_UNIT_COUNT "ERR_UNIT_COUNT"
#define ERR_ITEM_COUNT "ERR_ITEM_COUNT"
#define ERR_SLOTS "ERR_SLOTS"
#define ERR_NO_NAME "ERR_NO_NAME"
#define ERR_BAD_MOVE "ERR_BAD_MOVE"
#define ERR_TEAM_NAME "ERR_TEAM_NAME"

// Struktura pre predmet v inventari
typedef struct item {
    char name[MAX_NAME + 1];        // nazov predmetu
    char description[MAX_DESCRIPTION + 1];
    int att;                        // utok
    int def;                        // obrana
    int slots;                      // pocet slotov, ktore zabera predmet v inventari
    int range;                      // utocny dosah/dostrel predmetu
    int radius;                     // sirka zasahu (alebo damage radius)
} ITEM;

// Struktura pre bojovu jednotku
typedef struct unit {
    char name[MAX_NAME + 1];    // meno jednotky
    const ITEM *item1;          // prvy predmet v inventari (ukazuje do pola 'items')
    const ITEM *item2;          // druhy predmet v inventari (ukazuje do pola 'items')
    int hp;                     // zdravie (z angl. hit points)
} UNIT;

// databaza predmetov, ktore moze mat bojova jednotka v inventari
extern const ITEM items[NUMBER_OF_ITEMS];

#endif //DATA_H


