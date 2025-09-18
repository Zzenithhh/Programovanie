#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// NEMENIT, inak vas kod neprejde testom !!!
#include <complex.h>

#include "data.h"

char *file(const char* file_way) {
	FILE *file = fopen(file_way, "r");

	if (file == NULL) {
		fprintf(stderr, ERR_FILE);
		exit(0);
	}

	static char buff[2048];
	int c;
	int i = 0;

	while ((c = fgetc(file)) != EOF && i < 2047) {
		buff[i] = (char)c;
		i++;
	}

	buff[i] = '\0';

	fclose(file);
	return buff;
}

int count_objects(const char *json_buff) {
	int count = 0;
	const char *ptr = json_buff;

	while (*ptr != '\0') {
		ptr = strchr(ptr, '}');
		if (ptr == NULL) break;

		count++;
		ptr++;
	}

	return count;
}

char **sep_json_objects(char *json_buff, int count) {
	char **objects = malloc(count * sizeof(char *));

	char *temp_ptr = json_buff;
	char *ptr;

	for (int i = 0; i < count; i++) {
		ptr = strchr(temp_ptr, '}');
		*(ptr + 1) = 0;
		objects[i] = temp_ptr;
		ptr += 2;
		temp_ptr = ptr;
	}

	return objects;
}

int search_item(char name[], int items_count, ITEM items[]) {
	for (int i = 0; i < items_count; i++) {
		if (strcmp(items[i].name, name) == 0) {
			return i;
		}
	}
	fprintf(stderr, ERR_WRONG_ITEM);
	exit(0);
}

int count_units(char* army_buff) {
	char *ptr = army_buff;

	while (!isdigit(*ptr)) {
		ptr++;
	}

	int unit_count = *ptr - '0';

	if (unit_count > 5 || unit_count < 1) {
		fprintf(stderr, ERR_UNIT_COUNT);
		exit(0);
	}

	return unit_count;
}

void process_army(char* army_buff, ITEM items[], UNIT army[], int items_count, int unit_count) {
	char *ptr = army_buff;
	char *temp_ptr;

	while (*ptr != '\n') {
		ptr++;
	}

	ptr++;

	char *unit_lines[unit_count];

	for (int i = 0; i < unit_count; i++) {
		temp_ptr = ptr;
		ptr = strchr(ptr, '\n');
		*ptr = 0;
		unit_lines[i] = temp_ptr;
		ptr++;
	}

	for (int i = 0; i < unit_count; i++) {
		char *params[4] = { NULL };
		int count = 0;

		char *token = strtok(unit_lines[i], " ");
		while (token != NULL && count < 4) {
			params[count++] = token;
			token = strtok(NULL, " ");
		}

		if (count < 2 || count > 3) {
			fprintf(stderr, ERR_ITEM_COUNT);
			exit(0);
		}

		for (int j = 0; j < count; j++) {
			char *s = params[j];
			char *e;
			while (!isalpha(*s)) {
				s++;
			}
			e = s;
			while (isalpha(*s)) {
				s++;
			}
			*s = 0;
			params[j] = e;
		}

		strncpy(army[i].name, params[0], 100);
		army[i].hp = 100;
		army[i].item1 = NULL;
		army[i].item2 = NULL;

		int used_slots = 0;

		int item1_id = search_item(params[1], items_count, items);
		army[i].item1 = &items[item1_id];
		used_slots += army[i].item1->slots;

		if (count == 3) {
			int item2_id = search_item(params[2], items_count, items);
			army[i].item2 = &items[item2_id];
			used_slots += army[i].item2->slots;
		}

		if (used_slots > 2) {
			fprintf(stderr, ERR_SLOTS);
			exit(0);
		}
	}
}

void set_value(const char *atr_name, int val, ITEM *item) {
	if (strcmp(atr_name, "att") == 0) {
		item->att = val;
	} else if (strcmp(atr_name, "def") == 0) {
		item->def = val;
	} else if (strcmp(atr_name, "slots") == 0) {
		item->slots = val;
	} else if (strcmp(atr_name, "range") == 0) {
		item->range = val;
	} else if (strcmp(atr_name, "radius") == 0) {
		item->radius = val;
	}
}

void set_by_attribute(const char *obj_str, const char *atr_name, char val_type, ITEM *item) {
	char *ptr = strstr(obj_str, atr_name);

	if (ptr == NULL) {
		fprintf(stderr, ERR_MISSING_ATTRIBUTE);
		exit(0);
	}

	ptr = strchr(ptr, ':');
	char *temp_ptr;

	switch (val_type) {
		case 'n':
			while (!isdigit(*ptr)) {
				ptr++;
				if (*ptr == ',') {
					fprintf(stderr, ERR_MISSING_VALUE);
					exit(0);
				}
				if (isalpha(*ptr) || ispunct(*ptr)) {
					fprintf(stderr, ERR_BAD_VALUE);
					exit(0);
				}

			}
			temp_ptr = ptr;
			while (isdigit(*ptr)) {
				ptr++;
			}
			*ptr = 0;
			set_value(atr_name, atoi(temp_ptr), item);
			*ptr = ' ';
			break;
		case 's':
			while (*ptr != '"') {
				if (*ptr == ',') {
					fprintf(stderr, ERR_MISSING_VALUE);
					exit(0);
				}
				ptr++;
			}
			temp_ptr = (ptr + 1);
			ptr = strchr(temp_ptr, '"');
			*ptr = 0;
			strcpy(item->name, temp_ptr);
			*ptr = ' ';
			break;
		default: printf("err");
	}
}

void print_army(int unit_count, UNIT *army) {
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

void print_items(int items_count, ITEM *items) {
	for (int j = 0; j < items_count; j++) {
		printf("Name: %s\n", items[j].name);
		printf("Attack: %d\n", items[j].att);
		printf("Defense: %d\n", items[j].def);
		printf("Slots: %d\n", items[j].slots);
		printf("Range: %d\n", items[j].range);
		printf("Radius: %d\n", items[j].radius);
		printf("\n");
	}
}

int main(const int argc, char *argv[]) {
	if (argc == 2 || argc > 3) {
		fprintf(stderr, ERR_CMD);
		exit(0);
	}

	char *json_buff = file(ITEMS_FILE);
	int obj_count = count_objects(json_buff);
	char **objects = sep_json_objects(json_buff, obj_count);

	ITEM items[obj_count];

	for (int j = 0; j < obj_count; j++) {
		const char *obj_str = objects[j];
		set_by_attribute(obj_str, "name", 's', &items[j]);
		set_by_attribute(obj_str, "att", 'n', &items[j]);
		set_by_attribute(obj_str, "def", 'n', &items[j]);
		set_by_attribute(obj_str, "slots", 'n', &items[j]);
		set_by_attribute(obj_str, "range", 'n', &items[j]);
		set_by_attribute(obj_str, "radius", 'n', &items[j]);
	}

	free(objects);

	if (argc == 1) {
		print_items(obj_count, items);
	} else if (argc == 3) {
		char *army1_buff = file(argv[1]);
		int army1_uc = count_units(army1_buff);
		UNIT army1[army1_uc];
		process_army(army1_buff, items, army1, obj_count,army1_uc);

		char *army2_buff = file(argv[2]);
		int army2_uc = count_units(army2_buff);
		UNIT army2[army2_uc];
		process_army(army2_buff, items, army2, obj_count, army2_uc);

		printf("Army 1\n");
		print_army(army1_uc, army1);

		printf("Army 2\n");
		print_army(army2_uc, army2);
	}



	return 0;
}
