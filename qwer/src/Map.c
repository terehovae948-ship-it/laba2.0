#include "Map.h"
#include <stdio.h>
#include <stdlib.h>
#include "Utils.h"
#include "Entity.h"

void free_(map* m) {
	if (m->maap != NULL) {
		for (int i = 0; i < m->height; i++) {
			free(m->maap[i]);
		}
		free(m->maap);
		printf("Память структуры по адресу %p освобождена\n", (void*)m);
	}
}

void create(map* m, User* u) {
	free_(m);

	if (m->location == 1) {
		m->height = (rand() % (30 - 5 + 1) + 5);
		m->width = (rand() % (30 - 5 + 1) + 5);
	}
	else {
		m->height = (rand() % (8 - 5 + 1) + 5);
		m->width = (rand() % (8 - 5 + 1) + 5);
	}

	m->maap = (char**)malloc(m->height * sizeof(char*));
	for (int i = 0; i < m->height; i++) {
		m->maap[i] = (char*)malloc(m->width * sizeof(char));
	}

	for (int h = 0; h < m->height; h++) {
		for (int w = 0; w < m->width; w++) {
			if (h == 0 || h == m->height - 1 || w == 0 || w == m->width - 1) {
				m->maap[h][w] = wall;
			}
			else {
				m->maap[h][w] = empty;
				}
			}
		}

	u->userH = 1;
	u->userW = 1;
	m->maap[u->userH][u->userW] = empty;

	int exitH = rand() % (m->height - 3) + 1;
	int exitW = rand() % (m->width - 3) + 1;
	if (exitH == 1 && exitW == 1) {
		exitH++;
		exitW++;
	}
	m->maap[exitH][exitW] = Exit;

	int fireH = rand() % (m->height - 4) + 1;
	int fireW = rand() % (m->width - 4) + 1;
	if ((fireH == 1 && fireW == 1) || (fireH == exitH && fireW == exitW)) {
		fireH = fireH + 2;
		fireW = fireW + 2;
	}
	m->maap[fireH][fireW] = fier;
}

void draw(const map* m, User* u, int distance, int* current_hour, Entity* entity, int ent_count) {
	system("cls");
	if (m->location == 1) {
		printf("Ты забрёл в лес %d * %d метров. Ты уже в %d км от дома! Ходить на wasd. Для выхода встань на 'K' и нажми Q\n", m->height, m->width, distance);
	}
	else {
		printf("Ты забрёл в пещеру %d * %d метров. Ты уже в %d км от дома! Ходить на wasd. Для выхода встань на 'K' и нажми Q\n", m->height, m->width, distance);
	}

	for (int h = 0; h < m->height; h++) {
		for (int w = 0; w < m->width; w++) {
			Entity* ent = ent_at(entity, ent_count, h, w);
			if (h == u->userH && w == u->userW) {
				printf("%c", user);
			}
			else if (ent != NULL) {
				printf("%c", ent->symbol);
			}
			else {
				printf("%c", m->maap[h][w]);
			}
		}
		printf("\n");
	}
	printf("HP: %d | Stamina: %d | Gold: %d | Hour: %d\n", u->hp, u->stamina, u->gold, *current_hour);
}

void adventure(User* u, int* current_day, int* current_hour) {
	if (u == NULL) {
		printf("А какое может быть путешествие фермера, если фермера не существует?\n");
		return;
	}
	if (u->stamina <= 0) {
		printf("Какое тебе приключение? Иди спать, не позорься.");
		return;
	}
	if (*current_hour == 2) {
		printf("Ты время видел? Спать.");
		return;
	}

	map m;
	m.maap = NULL;
	m.location = 1;

	Entity* entity = NULL;
	int ent_count = 0;

	int needNewMap = 1;
	int game = 1;
	int distanse = 1;
	int lose = 0;
	int found = 0;
	int found_relic;
	char relic_name[3][50] = { "Кольцо Жадности", "Сапоги-Скороходы", "Браслет Восстановления" };
	char explain[3][60] = { "Золото Х2, но за шаг -2 стамины", "Смена этажа: -1 стамина", "При смене этажа +10 стамины" };
	int gold = 0;
	int rook = 0;
	int tree = 0;
	int reward = 0;
	int s_reward = 0;
	int kill = 0;

	time_t floor_start = time(NULL);
	FILE* floor_log = NULL;

	while (game == 1) {
		if (needNewMap == 1) {
			free_ent(entity);
			close_floor_log(floor_log);
			create(&m, u);
			if (distanse % 3 == 0) {
				for (int h = 0; h < m.height; h++) {
					for (int w = 0; w < m.width; w++) {
						if (m.maap[h][w] == Exit) {
							m.maap[h][w] = 'X';
						}
					}
				}
			}
			entity = create_ent(m.height, m.width, m.location, &ent_count, distanse);
			floor_start = time(NULL);
			floor_log = start_floor_log(u->name, distanse, &floor_start);
			write_floor_log(floor_log, floor_start, "Появились на клетке (%d, %d)", u->userH, u->userW);
			needNewMap = 0;
		}

		draw(&m, u, distanse, current_hour, entity, ent_count);
		if (found == 1) {
			found = 0;
			found_relic = rand() % 3;
			printf("Вау! Исследуя местность ты нашёл %s! Хочешь надеть (Уже надетая реликвия пропадёт) или предпочтёшь продать за 25 золота?\n", relic_name[found_relic]);
			printf("%s\n", explain[found_relic]);
			while (1) {
				printf("K - оставить, S - продать.\n");
				char coice = _getch();
				if (coice == 'K' || coice == 'k') {
					u->relic = found_relic;
					break;
				}
				else if (coice == 'S' || coice == 's') {
					u->gold += 25;
					break;
				}
				else {
					printf("Не поняла твоего ответа. S или K\n");
				}
			}
		}

		char way = _getch();
		int nextH = u->userH;
		int nextW = u->userW;

		const char* dir_name = NULL;
		if (way == 'w' || way == 'W') {
			nextH--;
			dir_name = "север";
		}
		if (way == 'a' || way == 'A') {
			nextW--;
			dir_name = "запад";
		}
		if (way == 's' || way == 'S') {
			nextH++;
			dir_name = "юг";
		}
		if (way == 'd' || way == 'D') {
			nextW++;
			dir_name = "восток";
		}

		if ((way == 'q' || way == 'Q') && m.maap[u->userH][u->userW] == fier) {
			write_floor_log(floor_log, floor_start, "Завершили поход у костра и вернулись домой");
			game = 0;
			break;
		}

		Entity* target = ent_at(entity, ent_count, nextH, nextW);
		if (target != NULL) {
			if (target->type == Ent_heal) {
				u->hp += 20;
				u->stamina += 20;
				write_floor_log(floor_log, floor_start, "Подобрана целебная трава");
				if (u->hp > u->max_hp) {
					u->hp = u->max_hp;
				}
				if (u->stamina > u->max_stamina) {
					u->stamina = u->max_stamina;
				}

				target->is_alive = 0;
				u->stats.heal += 1;
				printf("Ты съел целебную траву! +20 HP.\n");

			}
			else {
				u->stamina -= 2;
				int hurt;
				if (target->type == Ent_rook || target->type == Ent_tree) {
					target->hp -= u->attack;
					printf("Ты нанёс камню %d урона\n", u->attack);
					if (target->hp <= 0) {
						target->is_alive = 0;
						printf("Ура, объект сломлен!\n");
						add_item_to_inventory(u, target->drop_item_id);
						u->stats.res += 1;
						write_floor_log(floor_log, floor_start, "Добыт ресурс: %s", item_names[target->drop_item_id]);
						if (target->type == 1) {
							tree += 1;
						}
						else {
							rook += 1;
						}
					}

				}
				else {
					hurt = u->attack - (target->defense / 2);
					if (hurt < 1) {
						hurt = 1;
					}
					if (u->stats.max_damag_to_m < hurt) {
						u->stats.max_damag_to_m = hurt;
					}
					target->hp -= hurt;
					printf("Ты нанёс монстру %d урона!\n", hurt);

					hurt = target->attack - (u->defense / 2);
					if (hurt < 1) {
						hurt = 1;
					}
					if (u->stats.max_damag_to_u < hurt) {
						u->stats.max_damag_to_u = hurt;
					}
					u->hp -= hurt;
					printf("Но и он нанёс тебе %d урона...\n", hurt);

					if (target->hp <= 0) {
						target->is_alive = 0;
						if (target->type == Ent_boss) {
							printf("АФИГЕЕЕТЬ!!! Ты завалил босса этажа! Эта битва была легендарной.\n");
							printf("А ещё в его трупе ты нашёл древний свиток и мнооооого золота. Всё в дом, всё в дом.\n");
							u->gold += 100 * distanse;
							add_item_to_inventory(u, target->drop_item_id);
							s_reward += 1;
							kill += 1;
							u->stats.kilsB += 1;
							write_floor_log(floor_log, floor_start, "Побеждён Босс этажа! Получено %d золота и %s", 100 * distanse, item_names[target->drop_item_id]);
							for (int h = 0; h < m.height; h++) {
								for (int w = 0; w < m.width; w++) {
									if (m.maap[h][w] == 'X') {
										m.maap[h][w] = Exit;
									}
								}
							}
						}
						else {
							printf("Ура, монстр побеждён!\n");
							u->gold += 20;
							kill += 1;
							u->stats.kils += 1;
							write_floor_log(floor_log, floor_start, "Побеждён монстр, получено 20 золота");
							if (rand() % 100 < 10) {
								printf("АФИГЕТЬ! Ты нашёл в шкуре этого монстра неведомой красоты кристал! Повезло.\n");
								add_item_to_inventory(u, 10);
								reward += 1;
							}
						}
					}
				}
			}
			if (u->stamina <= 0 || u->hp <= 0) {
				game = 0;
				lose = 1;
				u->gold = u->gold / 2;
				u->hp = 10;
				write_floor_log(floor_log, floor_start, "Персонаж потерял сознание и был эвакуирован домой");
				continue;
			}
			_getch();
		}

		else if (m.maap[nextH][nextW] != wall && m.maap[nextH][nextW] != 'X') {
				u->userH = nextH;
				u->userW = nextW;
				u->stats.step += 1;
				write_floor_log(floor_log, floor_start, "Шаг на %s (клетка %d, %d)", dir_name, u->userH, u->userW);
				if (u->relic == Ring_of_stingy) {
					u->stamina -= 2;
				}
				else {
					u->stamina -= 1;
				}
				if (u->stamina <= 0 || u->hp <= 0) {
					game = 0;
					lose = 1;
					u->gold = u->gold / 2;
					u->hp = 10;
					write_floor_log(floor_log, floor_start, "Персонаж потерял сознание и был эвакуирован домой");
					continue;
				}
		}

		if (m.maap[u->userH][u->userW] == Exit) {
			int spent = (int)(time(NULL) - floor_start);
			if (spent > u->stats.max_sec_flor) {
				u->stats.max_sec_flor = spent;
			}
				if (u->relic == Fast_boots) {
					u->stamina -= 1;
				}
				else if (u->relic == Recover_Armlet) {
					u->stamina += 10;
				}
				else {
					u->stamina -= 5;
				}
				*current_hour += 1;
				if (*current_hour >= 24) {
					*current_day += *current_hour / 24;
					*current_hour = *current_hour % 24;
				}
				if (u->stamina <= 0 || *current_hour == 2) {
					game = 0;
					lose = 1;
					u->gold = u->gold / 2;
					write_floor_log(floor_log, floor_start, "Персонаж потерял сознание и был эвакуирован домой");
					continue;
				}
				if (m.location == 1) {
					m.location = 0;
				}
				else {
					m.location = 1;
				}
				if (u->relic == Ring_of_stingy) {
					u->gold += coefficient_gold * distanse * 2;
				}
				else {
					u->gold += coefficient_gold * distanse;
				}
				write_floor_log(floor_log, floor_start, "Переход на следующий уровень (этаж %d)", distanse + 1);
				distanse++;
				needNewMap = 1;
				if (rand() % 100 < 100) {
					found = 1;
				}
		}
	}
	if (lose == 1) {
		printf("О нет, ты свалился в обморок! Благо, добрые люди дотащили тебя домой, но половину твоего золота, увы, нет\n");
	}
	int last_spent = (int)(time(NULL) - floor_start);
	if (last_spent > u->stats.max_sec_flor) {
		u->stats.max_sec_flor = last_spent;
	}
	u->stats.max_flor = distanse;
	free_(&m);
	free_ent(entity);
	save_adventure(u, *current_day, distanse, gold, rook, tree, reward, s_reward, kill);
}
