#include "Entity.h"
#include "Map.h"
#include <stdio.h>
#include <stdlib.h>

Entity* create_ent(int h, int w, int location, int* count, int distance) {
	int need_boss = 1;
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
		} while (ent[i].h == 1 && ent[i].w == 1 || ent[i].h && ent[i].w == Exit || ent[i].h && ent[i].w == fier);

		int chance = rand() % 100;
		if (location == 1) {
			if (chance < 45) {
				ent[i].type = Ent_tree;
				ent[i].symbol = 'T';
				ent[i].max_hp = 10 + distance * coef_anger;
				ent[i].drop_item_id = 1;
			}
			else if (chance < 85) {
				ent[i].type = Ent_heal;
				ent[i].symbol = '+';
				ent[i].max_hp = 0;
			}
			else {
				ent[i].type = Ent_monstr;
				ent[i].symbol = 'M';
				ent[i].max_hp = 20 + distance * coef_anger;
				ent[i].attack = 10 + distance * coef_anger;
				ent[i].defense = 4 + distance * coef_anger;
			}
		}
		else {
			if (chance < 60) {
				ent[i].type = Ent_rook;
				ent[i].symbol = 'R';
				ent[i].max_hp = 30 + distance * coef_anger;
				ent[i].drop_item_id = 2;
			}
			else {
				ent[i].type = Ent_monstr;
				ent[i].symbol = 'M';
				ent[i].max_hp = 20 + distance * coef_anger;
				ent[i].attack = 10 + distance * coef_anger;
				ent[i].defense = 4 + distance * coef_anger;
			}
		}
		if (distance % 3 == 0 && need_boss == 1) {
			ent[i].type = Ent_boss;
			ent[i].symbol = 'B';
			ent[i].max_hp = (20 + distance * coef_anger) * 3;
			ent[i].attack = (10 + distance * coef_anger) * 3;
			ent[i].defense = (4 + distance * coef_anger) * 3;
			ent[i].drop_item_id = 11;
			need_boss = 0;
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
	return NULL;
}

void free_ent(Entity* entity) {
	if (entity != NULL) {
		free(entity);
		printf("Память сущностей по адресу %p освобождена\n", (void*)entity);
	}
}