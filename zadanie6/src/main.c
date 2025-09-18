#include <ctype.h>
#include <stdio.h>
#include <ncurses.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "data.h"

char team1_name[20] = {0};
char team2_name[20] = {0};
UNIT *team1[MAX_ARMY];
UNIT *team2[MAX_ARMY];
int count_team1;
int count_team2;
UNIT *play_field[MAX_ARMY][MAX_ARMY];

void readme(void) {
    WINDOW *win = newwin(LINES, COLS - 1, 1, 1);
    refresh();

    mvwprintw(win, 0, 1, "Quick Guide: How My Game Implementation Works");
    mvwprintw(win, 1, 1, "Game Process:");
    mvwprintw(win, 2, 1, "1. Select Game Mode");
    mvwprintw(win, 3, 1, "Currently, only Player vs Player (PvP) mode is available. Unfortunately, due to time constraints, PvE and EvE modes are not implemented yet.");
    mvwprintw(win, 4, 1, "2. Team Setup");
    mvwprintw(win, 5, 1, "Each player creates a team. You don't specify the number of units manually - a unit is added to a team if it has a name and at least one item assigned.");
    mvwprintw(win, 6, 1, "3. Setting Unit Parameters");
    mvwprintw(win, 7, 1, "  * Navigate through parameters using the Up and Down arrow keys.");
    mvwprintw(win, 8, 1, "  * Press 's' to select a parameter.");
    mvwprintw(win, 9, 1, "  * If it's a list (e.g., items), choose an option and press 's' again to confirm.");
    mvwprintw(win, 10, 1, "  * If it's a text field (e.g., name), type the value and press Enter to confirm.");
    mvwprintw(win, 11, 1, "  * To assign positions (e.g., 1, 3, 5), define units corresponding to these position numbers.");
    mvwprintw(win, 12, 1, "4. Confirming a Team");
    mvwprintw(win, 13, 1, "After setting up all parameters and positions, press 'c' to confirm the team.");
    mvwprintw(win, 14, 1, "5. Error Messages");
    mvwprintw(win, 15, 1, "If any required parameter is missing, an error message will appear in the top-right corner of the screen.");
    mvwprintw(win, 16, 1, "6. Battle Phase");
    mvwprintw(win, 17, 1, "Select a unit from Team 1 -> Choose a move for the unit -> Team 1 performs the attack ->");
    mvwprintw(win, 18, 1, "-> Then, select a unit from Team 2 -> Choose a move for it -> Team 2 performs the attack");
    mvwprintw(win, 29, 1, "You can see the current screen resolution in the top-right corner.");
    wattron(win, A_REVERSE);
    mvwprintw(win, 20, 1, "For the best experience, it's recommended to set your font size so that the resolution is approximately 160 x 50 characters");
    mvwprintw(win, 21, 1, "Make sure your keyboard is set to the English layout");
    wattroff(win, A_REVERSE);
    mvwprintw(win, 22, 1, "Rýchly sprievodca: Ako funguje moja implementácia hry");
    mvwprintw(win, 23, 1, "Priebeh hry:");
    mvwprintw(win, 24, 1, "1. Vyber herný režim");
    mvwprintw(win, 25, 1, "Momentálne je k dispozícii iba režim Hrác vs Hrác (PvP). Žiaľ, kvôli casovým obmedzeniam režimy PvE a EvE ešte nie sú implementované.");
    mvwprintw(win, 26, 1, "2. Nastavenie tímu");
    mvwprintw(win, 27, 1, "Každý hrác vytvorí tím. Pocet jednotiek nezadávaš rucne - jednotka sa pridá do tímu, ak má meno a aspoň jeden priradený predmet.");
    mvwprintw(win, 28, 1, "3. Nastavenie parametrov jednotiek");
    mvwprintw(win, 39, 1, "  * Pohybuj sa medzi parametrami pomocou šípok hore a dole.");
    mvwprintw(win, 30, 1, "  * Stlac 's' na výber parametra.");
    mvwprintw(win, 31, 1, "  * Ak ide o zoznam (napr. predmety), vyber možnosť a znova stlac 's' na potvrdenie.");
    mvwprintw(win, 32, 1, "  * Ak ide o textové pole (napr. meno), zadaj hodnotu a stlac Enter na potvrdenie.");
    mvwprintw(win, 33, 1, "  * Na priradenie pozícií (napr. 1, 3, 5), definuj jednotky zodpovedajúce týmto císlam pozícií.");
    mvwprintw(win, 34, 1, "4. Potvrdenie tímu");
    mvwprintw(win, 35, 1, "Po nastavení všetkých parametrov a pozícií stlac 'c' na potvrdenie tímu.");
    mvwprintw(win, 36, 1, "5. Chybové hlásenia");
    mvwprintw(win, 37, 1, "Ak chýba niektorý z povinných parametrov, chybové hlásenie sa zobrazí v pravom hornom rohu obrazovky.");
    mvwprintw(win, 38, 1, "6. Fáza boja");
    mvwprintw(win, 39, 1, "Vyber jednotku z Tímu 1 -> Vyber pre nu útok -> Tím 1 vykoná útok ->");
    mvwprintw(win, 40, 1, "-> Potom vyber jednotku z Tímu 2 -> Vyber pre nu útok -> Tím 2 vykoná útok");
    mvwprintw(win, 41, 1, "Aktuálne rozlíšenie obrazovky vidíš v pravom hornom rohu.");
    wattron(win, A_REVERSE);
    mvwprintw(win, 42, 1, "Pre najlepší zážitok si nastav veľkosť písma tak, aby bolo rozlíšenie približne 160 x 50 znakov");
    mvwprintw(win, 43, 1, "Uisti sa, že tvoja klávesnica je nastavená na anglické rozloženie");
    wattroff(win, A_REVERSE);
    mvwprintw(win, 44, 1, "Press any button...");

    wrefresh(win);
    getch();
    delwin(win);
}

void win_team1(void) {
    WINDOW *start_win = newwin(13, 91, 12, (COLS - 91)/2);
    keypad(start_win, TRUE);
    noecho();
    curs_set(0);
    refresh();

    box(start_win, 0, 0);
    mvwprintw(start_win, 2, 3, "_________ _______  _______  _______    __                        _______  _        _");
    mvwprintw(start_win, 3, 3, "\\__   __/(  ____ \\(  ___  )(       )  /  \\             |\\     /|(  ___  )( (    /|( )");
    mvwprintw(start_win, 4, 3, "   ) (   | (    \\/| (   ) || () () |  \\/) )            | )   ( || (   ) ||  \\  ( || |");
    mvwprintw(start_win, 5, 3, "   | |   | (__    | (___) || || || |    | |    _____   | | _ | || |   | ||   \\ | || |");
    mvwprintw(start_win, 6, 3, "   | |   |  __)   |  ___  || |(_)| |    | |   (_____)  | |( )| || |   | || (\\ \\) || |");
    mvwprintw(start_win, 7, 3, "   | |   | (      | (   ) || |   | |    | |            | || || || |   | || | \\   |(_)");
    mvwprintw(start_win, 8, 3, "   | |   | (____/\\| )   ( || )   ( |  __) (_           | () () || (___) || )  \\  | _");
    mvwprintw(start_win, 9, 3, "   )_(   (_______/|/     \\||/     \\|  \\____/           (_______)(_______)|/    )_)(_)");

    wrefresh(start_win);

    getch();
    getch();

    endwin();
    exit(0);
}

void win_team2(void) {
    WINDOW *start_win = newwin(13, 94, 12, (COLS - 94)/2);
    keypad(start_win, TRUE);
    noecho();
    curs_set(0);
    refresh();

    box(start_win, 0, 0);
    mvwprintw(start_win, 2, 3, "_________ _______  _______  _______    _______                      _______  _        _");
    mvwprintw(start_win, 3, 3, "\\__   __/(  ____ \\(  ___  )(       )  / ___   )           |\\     /|(  ___  )( (    /|( )");
    mvwprintw(start_win, 4, 3, "   ) (   | (    \\/| (   ) || () () |  \\/   )  |           | )   ( || (   ) ||  \\  ( || |");
    mvwprintw(start_win, 5, 3, "   | |   | (__    | (___) || || || |      /   )   _____   | | _ | || |   | ||   \\ | || |");
    mvwprintw(start_win, 6, 3, "   | |   |  __)   |  ___  || |(_)| |    _/   /   (_____)  | |( )| || |   | || (\\ \\) || |");
    mvwprintw(start_win, 7, 3, "   | |   | (      | (   ) || |   | |   /   _/             | || || || |   | || | \\   |(_)");
    mvwprintw(start_win, 8, 3, "   | |   | (____/\\| )   ( || )   ( |  (   (__/\\           | () () || (___) || )  \\  | _");
    mvwprintw(start_win, 9, 3, "   )_(   (_______/|/     \\||/     \\|  \\_______/           (_______)(_______)|/    )_)(_)");

    wrefresh(start_win);

    getch();
    getch();

    endwin();
    exit(0);
}

void no_winner(void) {
    WINDOW *start_win = newwin(13, 83, 12, (COLS - 83)/2);
    keypad(start_win, TRUE);
    noecho();
    curs_set(0);
    refresh();

    box(start_win, 0, 0);
    mvwprintw(start_win, 2, 3, " _        _______            _________ _        _        _______  _______  _ ");
    mvwprintw(start_win, 3, 3, "( (    /|(  ___  )  |\\     /|\\__   __/( (    /|( (    /|(  ____ \\(  ____ )( )");
    mvwprintw(start_win, 4, 3, "|  \\  ( || (   ) |  | )   ( |   ) (   |  \\  ( ||  \\  ( || (    \\/| (    )|| |");
    mvwprintw(start_win, 5, 3, "|   \\ | || |   | |  | | _ | |   | |   |   \\ | ||   \\ | || (__    | (____)|| |");
    mvwprintw(start_win, 6, 3, "| (\\ \\) || |   | |  | |( )| |   | |   | (\\ \\) || (\\ \\) ||  __)   |     __)| |");
    mvwprintw(start_win, 7, 3, "| | \\   || |   | |  | || || |   | |   | | \\   || | \\   || (      | (\\ (   (_)");
    mvwprintw(start_win, 8, 3, "| )  \\  || (___) |  | () () |___) (___| )  \\  || )  \\  || (____/\\| ) \\ \\__ _ ");
    mvwprintw(start_win, 9, 3, "|/    )_)(_______)  (_______)\\_______/|/    )_)|/    )_)(_______/|/   \\__/(_)");
    wrefresh(start_win);

    getch();
    getch();

    endwin();
    exit(0);
}

void exit_game_modal(void) {
    int win_height = LINES / 4;
    int win_width = COLS / 4;
    int win_starty = (LINES - win_height) / 2;
    int win_startx = (COLS - win_width) / 2;

    WINDOW *win = newwin(win_height, win_width, win_starty, win_startx);
    keypad(win, TRUE);
    noecho();
    curs_set(0);
    refresh();
    box(win, 0, 0);

    wmove(win, 4, (COLS / 4 - 17) / 2);
    wprintw(win, "Exit the game?");

    const char *options[] = {"Yes!", "No!"};
    const int option_count = 2;
    int opt_x = 0;
    int key = 0;

    while (key != 's') {
        for (int i = 0; i < option_count; i++) {
            int y = 8;
            int x = (COLS / 4 - 10) / 2 + i * 6;

            if (i == opt_x) {
                wattron(win, A_REVERSE);
                mvwprintw(win, y, x, "%s", options[i]);
                wattroff(win, A_REVERSE);
            } else {
                mvwprintw(win, y, x, "%s", options[i]);
            }
        }

        wrefresh(win);
        key = wgetch(win);

        if (key == KEY_RIGHT) {
            opt_x++;
            if (opt_x >= option_count) opt_x = option_count - 1;
        } else if (key == KEY_LEFT) {
            opt_x--;
            if (opt_x < 0) opt_x = 0;
        }
    }
    if (opt_x == 0) {
        endwin();
        exit(0);
    } else {
        wclear(win);
        delwin(win);
        refresh();
    }
}

void print_window_info(void) {
    printw("%d X %d", COLS, LINES);
    move(0, 10);
    printw("'s' - select");
    move(0, 23);
    printw("'c' - confirm");
    move(0, 37);
    printw("'1' - team 1");
    move(0, 50);
    printw("'2' - team 2");
}

void start_screen_logo(void) {
    WINDOW *start_win = newwin(13, 107, 12, (COLS - 107)/2);
    keypad(start_win, TRUE);
    noecho();
    curs_set(0);
    refresh();

    box(start_win, 0, 0);
    mvwprintw(start_win, 2, 3, " ______   _______ __________________ _        _______    _______  _______  _______  _        _______ ");
    mvwprintw(start_win, 3, 3, "(  ___ \\ (  ___  )\\__   __/\\__   __/( \\      (  ____ \\  (  ___  )(  ____ )(  ____ \\( (    /|(  ___  )");
    mvwprintw(start_win, 4, 3, "| (   ) )| (   ) |   ) (      ) (   | (      | (    \\/  | (   ) || (    )|| (    \\/|  \\  ( || (   ) |");
    mvwprintw(start_win, 5, 3, "| (__/ / | (___) |   | |      | |   | |      | (__      | (___) || (____)|| (__    |   \\ | || (___) |");
    mvwprintw(start_win, 6, 3, "|  __ (  |  ___  |   | |      | |   | |      |  __)     |  ___  ||     __)|  __)   | (\\ \\) ||  ___  |");
    mvwprintw(start_win, 7, 3, "| (  \\ \\ | (   ) |   | |      | |   | |      | (        | (   ) || (\\ (   | (      | | \\   || (   ) |");
    mvwprintw(start_win, 8, 3,"| )___) )| )   ( |   | |      | |   | (____/\\| (____/\\  | )   ( || ) \\ \\__| (____/\\| )  \\  || )   ( |");
    mvwprintw(start_win, 9, 3,"|/ \\___/ |/     \\|   )_(      )_(   (_______/(_______/  |/     \\||/   \\__/(_______/|/    )_)|/     \\|");

    wrefresh(start_win);

    delwin(start_win);
}

int start_screen_menu(void) {
    WINDOW *start_win = newwin(5, 5, 30, (COLS-5)/2);
    keypad(start_win, TRUE);
    noecho();
    curs_set(0);
    refresh();

    const char *options[] = {"PvP", "PvE", "EvE"};
    const int option_count = 3;
    int opt_y = 0;
    int key = 0;

    while (key != 's') {
        for (int i = 0; i < option_count; i++) {
            int y = 1 + i;
            int x = 1;

            if (i == opt_y) {
                wattron(start_win, A_REVERSE);
                mvwprintw(start_win, y, x, "%s", options[i]);
                wattroff(start_win, A_REVERSE);
            } else {
                mvwprintw(start_win, y, x, "%s", options[i]);
            }
        }

        wrefresh(start_win);
        key = getch();

        if(key == KEY_DOWN) {
            opt_y++;
            if (opt_y > 2) opt_y = 2;
        } else if (key == KEY_UP) {
            opt_y--;
            if (opt_y < 0) opt_y = 0;
        } else if (tolower(key)== 'e') {
            exit_game_modal();
            clear();
            print_window_info();
            start_screen_logo();
            refresh();
        }
    }

    delwin(start_win);
    return opt_y;
}

void perrorw(char *str) {
    attron(COLOR_PAIR(3));
    mvwprintw(stdscr, 0, COLS-16, str);
    attroff(COLOR_PAIR(3));
}

void team_select_interface(WINDOW *win, int active_param, int team) {
    int y = 2;

    const char *options[] = {"Name", "Item 1", "Item 2"};
    const int option_count = 15;

    if (team == 1) {
        if (active_param == -1) {
            wattron(win, A_REVERSE);
            mvwprintw(win, y, 4, "Team name: %s", team1_name);
            wattroff(win, A_REVERSE);
        } else {
            mvwprintw(win, y, 4, "Team name: %s", team1_name);
        }
    } else if (team == 2) {
        if (active_param == -1) {
            wattron(win, A_REVERSE);
            mvwprintw(win, y, 4, "Team name: %s", team2_name);
            wattroff(win, A_REVERSE);
        } else {
            mvwprintw(win, y, 4, "Team name: %s", team2_name);
        }
    }

    y += 2;

    for (int j = 0; j < option_count / 3; j++) {
        mvwprintw(win, y, 4, "Unit %d:", j + 1);
        y++;

        UNIT *unit = NULL;
        if (team == 1) {
            unit = team1[j];
        } else if (team == 2) {
            unit = team2[j];
        } else {
            return;
        }

        for (int i = 0; i < 3; i++) {
            if (i + j * 3 == active_param) {
                wattron(win, A_REVERSE);
                mvwprintw(win, y, 4, "%s:", options[i]);
                wattroff(win, A_REVERSE);
            } else {
                mvwprintw(win, y, 4, "%s:", options[i]);
            }

            if (unit != NULL) {
                if (i == 0) {
                    mvwprintw(win, y, 14, "%s", unit->name);
                } else if (i == 1 && unit->item1 != NULL) {
                    mvwprintw(win, y, 14, "%s", unit->item1->name);
                } else if (i == 2 && unit->item2 != NULL) {
                    mvwprintw(win, y, 14, "%s", unit->item2->name);
                }
            } else {
                mvwprintw(win, y, 14, "");
            }
            y++;
        }
        y++;
    }

    wrefresh(win);
}

void print_wrapped(WINDOW *win, const char *text, int max_width) {
    int line = 1;
    const char *start = text;

    while (*start) {
        int len = 0;
        int last_space = -1;

        while (start[len] && len < max_width) {
            if (isspace(start[len])) {
                last_space = len;
            }
            len++;
        }

        if (len == max_width && last_space != -1)
            len = last_space;

        char buffer[max_width + 1];
        strncpy(buffer, start, len);
        buffer[len] = '\0';

        mvwprintw(win, line++, 2, "%s", buffer);

        start += len;

        while (*start && isspace(*start)) start++;
    }

    wrefresh(win);
}

const ITEM *items_menu(int start_x) {
    WINDOW *win = newwin(LINES-1, COLS/4, 1,  start_x);
    keypad(win, TRUE);
    noecho();
    curs_set(0);
    refresh();

    WINDOW *win_desc = newwin(LINES-1, COLS/4+1, 1,  start_x + COLS/4);

    refresh();
    box(win, 0, 0);

    int opt_y = 0;
    int key = 0;

    while (key != 's') {
        for (int i = 0; i < NUMBER_OF_ITEMS; i++) {
            int y = 2 + i;
            int x = 5;

            if (i == opt_y) {
                wattron(win, A_REVERSE);
                mvwprintw(win, y, x, "%s", items[i].name);
                wattroff(win, A_REVERSE);
            } else {
                mvwprintw(win, y, x, "%s", items[i].name);
            }
        }
        wclear(win_desc);
        box(win_desc, 0, 0);
        print_wrapped(win_desc, items[opt_y].description, COLS/4 - 1);
        wrefresh(win_desc);
        wrefresh(win);
        key = wgetch(win);

        if (key == KEY_DOWN) {
            opt_y++;
            if (opt_y > NUMBER_OF_ITEMS) opt_y = NUMBER_OF_ITEMS;
        } else if (key == KEY_UP) {
            opt_y--;
            if (opt_y < 0) opt_y = 0;
        }
    }

    delwin(win);
    return &items[opt_y];
}

void get_input_position(int param, int *y, int *x) {
    if (param == -1) {
        *y = 2;
        *x = 4 + strlen("Team name:");
    } else {
        int unit = param / 3;
        int row_in_unit = param % 3;
        *y = 5 + unit * 5 + row_in_unit;
        *x = 4 + strlen("Item 1:");
    }
}

int is_in(const int num, const int *list) {
    for (int i = 0; i < MAX_ARMY; i++) {
        if (list[i] == num) {
            return i;
        }
    }
    return -1;
}

void set_check_item(UNIT *unit, const ITEM *item, int it) {
    if (item == NULL || unit == NULL) return;

    if (it == 1) {
        int a = (unit->item2 != NULL) ? unit->item2->slots : 0;
        int b = item->slots;
        if (a + b > 2) {
            perrorw(ERR_SLOTS);
            return;
        }
        unit->item1 = item;
    } else if (it == 2) {
        int a = (unit->item1 != NULL) ? unit->item1->slots : 0;
        int b = item->slots;
        if (a + b > 2) {
            perrorw(ERR_SLOTS);
            return;
        }
        unit->item2 = item;
    }
}

void set_params(int opt, WINDOW *win, const int team) {
    int item1_pos[5] = {1, 4, 7, 10, 13};
    int item2_pos[5] = {2, 5, 8, 11, 14};
    int menu_start = 0;
    int y, x;
    int pos;
    get_input_position(opt, &y, &x);

    UNIT **target_team;

    if (opt == -1) {
        echo();
        curs_set(1);
        if (team == 1) {
            mvwgetnstr(win, y, 15, team1_name, 63);
        } else if (team == 2) {
            mvwgetnstr(win, y, 15, team2_name, 63);
        }
        noecho();
        curs_set(0);
        return;
    }

    if (team == 1) {
        target_team = team1;
    } else if (team == 2) {
        menu_start = COLS/2;
        target_team = team2;
    } else {
        return;
    }

    int index = opt / 3;
    if (target_team[index] == NULL) {
        target_team[index] = calloc(1, sizeof(UNIT));
        target_team[index]->hp = 100;
    }

    if (opt % 3 == 0) {
        echo();
        curs_set(1);
        mvwgetnstr(win, y, 14, target_team[index]->name, 63);
        noecho();
        curs_set(0);
    } else if ((pos = is_in(opt, item1_pos)) != -1) {
        if (target_team[pos] == NULL)
            target_team[pos] = calloc(1, sizeof(UNIT));
        set_check_item(target_team[pos], items_menu(menu_start), 1);
    } else if ((pos = is_in(opt, item2_pos)) != -1) {
        if (target_team[pos] == NULL)
            target_team[pos] = calloc(1, sizeof(UNIT));
        set_check_item(target_team[pos], items_menu(menu_start), 2);
    }
}

int check_all_units(UNIT **team) {
    int count = 0;
    for (int i = 0; i < MAX_ARMY; i++) {
        if (team[i] == NULL) continue;

        bool has_name = strlen(team[i]->name) > 0;
        bool has_item1 = team[i]->item1 != NULL;
        bool has_item2 = team[i]->item2 != NULL;

        if (has_name && !has_item1 && !has_item2) {
            perrorw(ERR_ITEM_COUNT);
            return -1;
        }
        if (!has_name && (has_item1 || has_item2)) {
            perrorw(ERR_NO_NAME);
            return -1;
        }
        if (has_name) count++;
    }

    if (count < 1) {
        perrorw(ERR_UNIT_COUNT);
        return -1;
    }

    return count;
}

bool start_game_modal(void) {
    int win_height = LINES / 4;
    int win_width = COLS / 4;
    int win_starty = (LINES - win_height) / 2;
    int win_startx = (COLS - win_width) / 2;

    WINDOW *start_win = newwin(win_height, win_width, win_starty, win_startx);
    keypad(start_win, TRUE);
    noecho();
    curs_set(0);
    refresh();
    box(start_win, 0, 0);

    wmove(start_win, 4, (COLS / 4 - 17) / 2);
    wprintw(start_win, "Start the game?");

    const char *options[] = {"Yes!", "No!"};
    const int option_count = 2;
    int opt_x = 0;
    int key = 0;

    while (key != 's') {
        for (int i = 0; i < option_count; i++) {
            int y = 8;
            int x = (COLS / 4 - 10) / 2 + i * 6;

            if (i == opt_x) {
                wattron(start_win, A_REVERSE);
                mvwprintw(start_win, y, x, "%s", options[i]);
                wattroff(start_win, A_REVERSE);
            } else {
                mvwprintw(start_win, y, x, "%s", options[i]);
            }
        }

        wrefresh(start_win);
        key = wgetch(start_win);

        if (key == KEY_RIGHT) {
            opt_x++;
            if (opt_x >= option_count) opt_x = option_count - 1;
        } else if (key == KEY_LEFT) {
            opt_x--;
            if (opt_x < 0) opt_x = 0;
        }
    }
    delwin(start_win);
    if (opt_x == 0) {
        return true;
    }
    return false;
}

void pvp_start(void) {
    int active_window = 0;
    int opt_1 = -1;
    int opt_2 = -1;
    bool is_confirmed1 = false;
    bool is_confirmed2 = false;
    int key;

    WINDOW *win_player1 = newwin(LINES-1, COLS/2, 1, 0);
    keypad(win_player1, TRUE);
    noecho();
    refresh();
    box(win_player1, 0, 0);
    team_select_interface(win_player1, opt_1, 1);
    wrefresh(win_player1);

    WINDOW *win_player2 = newwin(LINES-1, COLS/2, 1, COLS/2);
    keypad(win_player2, TRUE);
    noecho();
    refresh();
    box(win_player2, 0, 0);
    team_select_interface(win_player2, opt_2, 2);
    wrefresh(win_player2);

    while ((key = getch()) != 'e') {
        if (key == '1') {
            wbkgd(win_player1, COLOR_PAIR(2));
            wbkgd(win_player2, COLOR_PAIR(1));
            active_window = 1;
        } else if (key == '2') {
            wbkgd(win_player2, COLOR_PAIR(2));
            wbkgd(win_player1, COLOR_PAIR(1));
            active_window = 2;
        } else if (key == KEY_DOWN) {
            if (active_window == 1 && !is_confirmed1) {
                opt_1++;
                if (opt_1 > 14) opt_1 = 14;
            } else if (active_window == 2 && !is_confirmed2) {
                opt_2++;
                if (opt_2 > 14) opt_2 = 14;
            }
        } else if (key == KEY_UP) {
            if (active_window == 1 && !is_confirmed1) {
                opt_1--;
                if (opt_1 < -1) opt_1 = -1;
            } else if (active_window == 2 && !is_confirmed2) {
                opt_2--;
                if (opt_2 < -1) opt_2 = -1;
            }
        } else if (key == 's') {
            mvwprintw(stdscr, 0, COLS-16, "                ");
            if (active_window == 1 && opt_1 >= -1 && !is_confirmed1) {
                set_params(opt_1, win_player1, 1);
            } else if (active_window == 2 && opt_2 >= -1 && !is_confirmed2) {
                set_params(opt_2, win_player2, 2);
            }
        } else if (key == 'c') {
            if (active_window == 1) {
                count_team1 = check_all_units(team1);
                if (strlen(team1_name) == 0) {
                    perrorw(ERR_TEAM_NAME);
                    continue;
                }
                if (count_team1 == -1) {
                    count_team1 = 0;
                    continue;
                } else {
                    is_confirmed1 = true;
                }
            } else if (active_window == 2) {
                if (strlen(team2_name) == 0) {
                    perrorw(ERR_TEAM_NAME);
                    continue;
                }
                count_team2 = check_all_units(team2);
                if (count_team2 == -1) {
                    count_team2 = 0;
                    continue;
                } else {
                    is_confirmed2 = true;
                }
            }
        }

        if (!is_confirmed1) {
            werase(win_player1);
            box(win_player1, 0, 0);
            team_select_interface(win_player1, opt_1, 1);
        } else {
            werase(win_player1);
            box(win_player1, ACS_BLOCK, ACS_BLOCK);
            team_select_interface(win_player1, opt_1, 1);
        }

        if (!is_confirmed2) {
           werase(win_player2);
            box(win_player2, 0, 0);
            team_select_interface(win_player2, opt_2, 2);
        } else {
            werase(win_player2);
            box(win_player2, ACS_BLOCK, ACS_BLOCK);
            team_select_interface(win_player2, opt_2, 2);
        }

        if (is_confirmed1 && is_confirmed2) {
            if(start_game_modal()) {
                break;
            }
            is_confirmed1 = false;
            is_confirmed2 = false;
            active_window = 0;
        }

        wrefresh(win_player1);
        wrefresh(win_player2);
    }

    if (key == 'e') {
        exit_game_modal();
        clear();
        print_window_info();
        pvp_start();
        refresh();
    }

    delwin(win_player1);
    delwin(win_player2);
}

void put_on_play_field(void) {
    for (int i = 0; i < MAX_ARMY; i++) {
        if (team1[i] != NULL)
            play_field[i][0] = team1[i];
        if (team2[i] != NULL)
            play_field[i][4] = team2[i];
    }
}

void draw_play_field(int start_y, int start_x) {
    WINDOW *win = newwin(32, 64, (LINES-32)/2, (COLS-64)/2);
    box(win, 0, 0);
    refresh();

    for (int row = 0; row < FIELD_SIZE; row++) {
        for (int col = 0; col < FIELD_SIZE; col++) {
            int y = start_y + row * CELL_HEIGHT;
            int x = start_x + col * CELL_WIDTH;

            WINDOW *cell = derwin(win, CELL_HEIGHT, CELL_WIDTH, y, x);
            box(cell, 0, 0);

            if (play_field[row][col] != NULL) {
                mvwprintw(cell, 3, 1, play_field[row][col]->name);  // або field[row][col]->name
            }

            wrefresh(cell);
            delwin(cell);
        }
    }
    wrefresh(win);
    delwin(win);
}

void print_info(UNIT **team, int start_x) {
    WINDOW *win = newwin(7, 20, 30, start_x);
    box(win, 0, 0);
    refresh();
    int y = 1;
    for (int i = 0; i < MAX_ARMY; i++) {
        if (team[i] == NULL) continue;
        if (y >= 6) break;
        mvwprintw(win, y++, 1, "%s's hp: %d", team[i]->name, team[i]->hp);
    }
    wrefresh(win);
    delwin(win);
}

int count_att(UNIT *unit) {
    int att = 0;

    if (unit->item1 != NULL) {
        att += unit->item1->att;
    }
    if (unit->item2 != NULL) {
        att += unit->item2->att;
    }

    return att;
}

int count_def(UNIT *unit) {
    int def = 0;

    if (unit->item1 != NULL) {
        def += unit->item1->def;
    }
    if (unit->item2 != NULL) {
        def += unit->item2->def;
    }

    return def;
}

void get_pos(UNIT *unit, int *y, int *x) {
    for (int i = 0; i < MAX_ARMY; i++) {
        for (int j = 0; j < MAX_ARMY; j++) {
            if (play_field[i][j] == unit) {
                *y = i;
                *x = j;
                return;
            }
        }
    }
    *y = -1;
    *x = -1;
}

bool is_in_range(UNIT *attacker, UNIT *target, const ITEM *att_item) {
    int x_att, y_att;
    get_pos(attacker, &y_att, &x_att);

    int x_tar, y_tar;
    get_pos(target, &y_tar, &x_tar);

    int distance = abs(x_att-x_tar) + abs(y_att-y_tar);

    if (distance <= att_item->range) {
        return true;
    }
    return false;
}

UNIT *unit_menu(int army) {
    UNIT **target_army;
    int x;
    if (army == 1) {
        x = 3;
        target_army = team1;
    } else if (army == 2) {
        x = COLS - 23;
        target_army = team2;
    } else {
        return 0;
    }

    WINDOW *win = newwin(10, 20, 11, x);
    keypad(win, TRUE);
    noecho();
    curs_set(0);
    refresh();

    box(win, 0, 0);

    int opt_y = 0;
    int key = 0;

    while (key != 's') {
        werase(win);
        box(win, 0, 0);

        for (int i = 0; i < MAX_ARMY; i++) {
            if (target_army[i] != NULL) {
                if (i == opt_y) {
                    wattron(win, A_REVERSE);
                    mvwprintw(win, i + 1, 1, "%s", target_army[i]->name);
                    wattroff(win, A_REVERSE);
                } else {
                    mvwprintw(win, i + 1, 1, "%s", target_army[i]->name);
                }
            }
        }

        wrefresh(win);
        key = getch();

        if (key == KEY_DOWN) {
            do {
                opt_y = (opt_y + 1) % MAX_ARMY;
            } while (target_army[opt_y] == NULL);
        } else if (key == KEY_UP) {
            do {
                opt_y = (opt_y - 1 + MAX_ARMY) % MAX_ARMY;
            } while (target_army[opt_y] == NULL);
        } else if (key == 'e') {
            exit_game_modal();
            clear();
            print_window_info();
            draw_play_field(1, 2);
            print_info(team1, 3);
            print_info(team2, COLS-23);
            if (army == 1) {
                wattron(stdscr, A_REVERSE);
                mvprintw(9, 4,"Team %s turn,", team1_name);
                mvprintw(10, 4,"select who will move");
                wattroff(stdscr, A_REVERSE);
            }
            if (army == 2) {
                wattron(stdscr, A_REVERSE);
                mvprintw(9, COLS - 23,"Team %s turn,", team2_name);
                mvprintw(10, COLS - 23,"select who will move");
                wattroff(stdscr, A_REVERSE);
            }
            refresh();
        }
    }

    delwin(win);
    return target_army[opt_y];
}

void move_unit(UNIT *unit, int x_s) {
    WINDOW *win = newwin(10, 20, 11, x_s);
    keypad(win, TRUE);
    noecho();
    curs_set(0);
    refresh();
    box(win, 0, 0);

    int x, y;
    get_pos(unit, &y, &x);
    int opt_y = 0;
    int key = 0;

    char *options[] = {"up", "up-right", "right", "down-right", "down", "down-left", "left", "up-left"};

    while (key != 's') {
        box(win, 0, 0);
        for (int i = 0; i < 8; i++) {
            if (i == opt_y) {
                wattron(win, A_REVERSE);
                mvwprintw(win, i+1, 1, "%s", options[i]);
                wattroff(win, A_REVERSE);
            } else {
                mvwprintw(win, i+1, 1,"%s", options[i]);
            }
        }
        wrefresh(win);
        key = getch();

        if (key == KEY_DOWN) {
            opt_y++;
            if (opt_y > 7) opt_y = 7;
        } else if (key == KEY_UP) {
            opt_y--;
            if (opt_y < 0) opt_y = 0;
        } else if (key == 'e') {
            exit_game_modal();
            clear();
            print_window_info();
            draw_play_field(1, 2);
            print_info(team1, 3);
            print_info(team2, COLS-23);
            if (x_s == 3) {
                wattron(stdscr, A_REVERSE);
                mvprintw(9, 4,"Team %s turn,", team1_name);
                mvprintw(10, 4,"select who will move");
                wattroff(stdscr, A_REVERSE);
            }
            if (x_s == COLS-23) {
                wattron(stdscr, A_REVERSE);
                mvprintw(9, COLS - 23,"Team %s turn,", team2_name);
                mvprintw(10, COLS - 23,"select who will move");
                wattroff(stdscr, A_REVERSE);
            }
            refresh();
        }
    }

    int new_y = y;
    int new_x = x;

    switch (opt_y) {
        case 0:
            if (y - 1 >= 0) new_y--;
        break;
        case 1:
            if (y - 1 >= 0 && x + 1 < MAX_ARMY) {
                new_y--;
                new_x++;
            }
        break;
        case 2:
            if (x + 1 < MAX_ARMY) new_x++;
        break;
        case 3:
            if (y + 1 < MAX_ARMY && x + 1 < MAX_ARMY) {
                new_y++;
                new_x++;
            }
        break;
        case 4:
            if (y + 1 < MAX_ARMY) new_y++;
        break;
        case 5:
            if (y + 1 < MAX_ARMY && x - 1 >= 0) {
                new_y++;
                new_x--;
            }
        break;
        case 6:
            if (x - 1 >= 0) new_x--;
        break;
        case 7:
            if (y - 1 >= 0 && x - 1 >= 0) {
                new_y--;
                new_x--;
            }
        break;
        default:
            perrorw(ERR_BAD_MOVE);
            move_unit(unit, x_s);
        break;
    }

    if (play_field[new_y][new_x] == NULL) {
        play_field[y][x] = NULL;
        play_field[new_y][new_x] = unit;
    } else {
        perrorw(ERR_BAD_MOVE);
        move_unit(unit, x_s);
    }

    clear();
    print_window_info();
    print_info(team1, 3);
    print_info(team2, COLS-23);
    draw_play_field(1, 2);
    delwin(win);
}

void process_turn(void) {
    int team2_def[MAX_ARMY];
    for (int i = 0; i < MAX_ARMY; i++) {
        if (team2[i] != NULL) {
            team2_def[i] = count_def(team2[i]);
        }
    }

    wattron(stdscr, A_REVERSE);
    mvprintw(9, 4,"Team %s turn,", team1_name);
    mvprintw(10, 4,"select who will move");
    wattroff(stdscr, A_REVERSE);
    move_unit(unit_menu(1), 3);

    for (int i = 0; i < MAX_ARMY; i++) {
        if (team1[i] == NULL) continue;
        for (int j = 0; j < MAX_ARMY; j++) {
            if (team2[j] == NULL) continue;
            if (team1[i]->item1 != NULL && is_in_range(team1[i], team2[j], team1[i]->item1)) {
                team2[j]->hp -= team1[i]->item1->att - team2_def[j];
            }
            if (team1[i]->item2 != NULL && is_in_range(team1[i], team2[j], team1[i]->item2)) {
                team2[j]->hp -= team1[i]->item2->att - team2_def[j];
            }
        }
    }

    wattron(stdscr, A_REVERSE);
    mvprintw(9, COLS - 23,"Team %s turn,", team2_name);
    mvprintw(10, COLS - 23,"select who will move");
    wattroff(stdscr, A_REVERSE);
    move_unit(unit_menu(2), COLS-23);

    int team1_def[MAX_ARMY] = {0, 0, 0, 0, 0};
    for (int i = 0; i < MAX_ARMY; i++) {
        if (team1[i] != NULL) {
            team1_def[i] = count_def(team1[i]);
        }
    }

    for (int i = 0; i < MAX_ARMY; i++) {
        if (team2[i] == NULL) continue;
        for (int j = 0; j < MAX_ARMY; j++) {
            if (team1[j] == NULL) continue;
            if (team2[i]->item1 != NULL && is_in_range(team2[i], team1[j], team2[i]->item1)) {
                team1[j]->hp -= team2[i]->item1->att - team1_def[j];
            }
            if (team2[i]->item2 != NULL && is_in_range(team2[i], team1[j], team2[i]->item2)) {
                team1[j]->hp -= team2[i]->item2->att - team1_def[j];
            }
        }
    }
}

bool is_alive(UNIT **team) {
    for (int i = 0; i < MAX_ARMY; i++) {
        if (team[i] != NULL) {
            return true;
        }
    }
    return false;
}

int update_team(UNIT **team) {
    int alive_count = 0;
    for (int i = 0; i < MAX_ARMY; i++) {
        if (team[i] != NULL) {
            if (team[i]->hp < 0) {
                team[i] = NULL;
            } else {
                alive_count++;
            }
        }
    }
    return alive_count;
}

int main(void) {
    initscr();
    noecho();
    curs_set(0);
    start_color();
    keypad(stdscr, true);
    init_pair(1, COLOR_WHITE, COLOR_BLACK);
    init_pair(2, COLOR_BLACK, COLOR_WHITE);
    init_pair(3, COLOR_WHITE, COLOR_RED);

    print_window_info();
    readme(); // comment to disable guide

    clear();
    start_screen_logo();
    print_window_info();

    int game_mode = start_screen_menu();

    refresh();

    if (game_mode == 0) {
        clear();
        print_window_info();
        pvp_start();
        put_on_play_field();
        clear();
        print_window_info();
        print_info(team1, 3);
        print_info(team2, COLS-23);
        draw_play_field(1, 2);
        while (is_alive(team1) && is_alive(team2)) {
            int alive_count1 = update_team(team1);
            int alive_count2 = update_team(team2);
            if (alive_count1 == 0 && alive_count2 == 0) {
                clear();
                no_winner();
            }
            if (alive_count1 == 0) {
                clear();
                win_team1();
            }
            if (alive_count2 == 0) {
                clear();
                win_team2();
            }
            process_turn();
        }
        getch();
    }

    endwin();
    return 0;
}
