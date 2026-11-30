#include "Entity.h"
#include <stdio.h>
#include <stdlib.h>

Entity* create_ent(int h, int w, int location, int* count) {
	int area = (h - 2) * (w - 2);
	*count = area / 10;
	if (*count < 2) {
		*count = 2;
	}

	Entity* ent = (Entity*)calloc(*count, sizeof(Entity));
	if (ent == NULL) {
		*count = 0;
		return NULL;
	}

	for (int i = 0; i < *count; i++) {
		ent[i].is_alive = 1;

		do {
			ent[i].h = rand() % (h - 2) + 1;
			ent[i].w = rand() % (w - 2) + 1;
		} while (ent[i].h == 1 && ent[i].w == 1);

		int chance = rand() % 100;
		if (location == 1) {
			if (chance < 45) {
				ent[i].type = Ent_tree;
				ent[i].symbol = 'T';
				ent[i].max_hp = 10;
				ent[i].drop_item_id = 1;
			}
			else if (chance < 70) {
				ent[i].type = Ent_seed;
				ent[i].symbol = '*';
				ent[i].max_hp = 1;
				ent[i].drop_item_id = 3;
			}
			else if (chance < 85) {
				ent[i].type = Ent_heal;
				ent[i].symbol = '+';
				ent[i].max_hp = 0;
			}
			else {
				ent[i].type = Ent_monstr;
				ent[i].symbol = 'M';
				ent[i].max_hp = 20;
				ent[i].attack = 10;
				ent[i].drop_item_id = 8;
			}
		}
		else {
			if (chance < 60) {
				ent[i].type = Ent_rook;
				ent[i].symbol = 'R';
				ent[i].max_hp = 30;
				ent[i].drop_item_id = 2;
			}
			else {
				ent[i].type = Ent_monstr;
				ent[i].symbol = 'M';
				ent[i].max_hp = 20;
				ent[i].attack = 10;
			}
		}
		ent[i].hp = ent[i].max_hp;
	}
	return ent;
}

Entity* ent_at(Entity* entity, int count, int h, int w) {
	if (entity == NULL) {
		return NULL;
	}

	for (int i = 0; i < count; i++) {
		if (entity[i].is_alive == 1 && entity[i].h == h && entity[i].w == w) {
			return &entity[i];
		}
	}
}

void free_entities(Entity* entity) {
	if (entity != NULL) {
		printf("Память сущностей по адресу %p освобождена\n", (void*)entity);
		free(entity);
	}
}