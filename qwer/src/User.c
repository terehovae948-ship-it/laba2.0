#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "User.h"
#include "Utils.h"
#pragma warning(disable : 4996)

void case_3(const User* u) {
	if (u == NULL) {
		printf("А какой может быть инвентарь фермера, если фермера не существует?\n");
		return;
	}
	printf("Вот ваш инвентарь: \n");
	for (int num = 0; num < 10; num++)
	{
		if (num >= 0 && num < 12) {
			printf("%d слот -- %s \n", num + 1, item_names[u->inventory[num]]);
		}
	}
}

void case_4(User* u) {
	if (u == NULL) {
		printf("А какой может быть инвентарь фермера, если фермера не существует?\n");
		return;
	}
	int num;
	int item;
	while (1) {
		printf("В какой слот вы хотите положить предмет? \n");
		if (scanf("%d", &num) != 1) {
			scanf("%*s");
			printf("Дурак. Введи номер слота, в который хочешь положить предмет. Целым числом. \n");
			continue;
		}
		if (num < 1 || num > 10) {
			printf("У тебя 10 слотов в инвентаре, от 1 до 10. Какой %d слот? \n", num);
		}
		else {
			break;
		}
	}
	printf("Напоминаю, что: 0 - ничего, 1 - дерево, 2 - камень, 3 - семена, 4 - мотыга, 5 - лейка "
		"6 - топор, 7 - корзина, 8 - сено, 9 - лопата \n");
	while (1) {
		printf("Что вы хотите положить в этот слот? \n");
		if (scanf("%d", &item) != 1) {
			scanf("%*s");
			printf("Дурак. номер желаемого предмета. Целым числом. \n");
			continue;
		}
		if (item < 0 || item > 9) {
			printf("Я кому напоминала, что ID предметов от 0 до 9? Какой %d? \n", item);
		}
		else {
			break;
		}
	}
	u->inventory[num - 1] = item;
	printf("Круто! Теперь у тебя в %d слоте есть что-то!(или нет) \n", num);
}

void case_5(User* u) {
	if (u == NULL) {
		printf("А какой может быть инвентарь фермера, если фермера не существует?\n");
		return;
	}
	int num;
	while (1) {
		printf("Из какого слота вы хотите выбросить предмет? \n");
		if (scanf("%d", &num) != 1) {
			scanf("%*s");
			printf("Дурак. Введи номер слота, из которого хочешь убрать предмет. Целым числом. \n");
			continue;
		}
		if (num < 1 || num > 10) {
			printf("Какой %d слот? Их всего 10, от 1 до 10. \n", num);
		}
		else {
			break;
		}

	}
	u->inventory[num - 1] = 0;
	printf("Вау! Теперь у тебя в %d слоте ничего нет! \n", num);
}

void case_6(const User* u) {
	if (u == NULL) {
		printf("А какой может быть инвентарь фермера, если фермера не существует?\n");
		return;
	}
	for (int id = 1; id < 10; id++)
	{
		int count = 0;
		for (int i = 0; i < 10; i++) {
			if (u->inventory[i] != 0) {
				if (u->inventory[i] == id) {
					count++;
				}
			}
		}
		if (count != 0) {
			printf("%s встречается %d раз \n", item_names[id], count);
		}
	}
}

void find_item(const User* u) {
	if (u == NULL) {
		printf("А какой может быть инвентарь фермера, если фермера не существует?\n");
		return;
	}
	char search_item[15];
	int id = -1;
	printf("Введите название искомого предмета: ");
	while (getchar() != '\n' && getchar() != EOF);
	if (fgets(search_item, sizeof(search_item), stdin) == NULL) {
		return;
	}
	search_item[strcspn(search_item, "\n")] = '\0';
	for (int i = 0; i < 10; i++) {
		if (strcmp(item_names[i], search_item) == 0) {
			id = i;
			break;
		}
	}
	if (id == -1) {
		printf("А предмета с названием %s не существует в этой реальности!\n", search_item);
		return;
	}
	int count = 0;
	printf("Ищем %s у тебя в сумке...\n", search_item);
	for (int slot = 0; slot < 10; slot++) {
		if (u->inventory[slot] == id) {
			printf("Предмет найден в слоте %d\n,", slot + 1);
			count++;
		}
	}
	if (count == 0) {
		printf("У тебя в инвентаре нет этого предмета.\n");
	}
}

void show_stats(User* u) {
	if (u == NULL) {
		printf("Ты чьи статы собрался смотреть? Фермера-то не существует!\n");
		return;
	}
	printf("\n========================================\n");
	printf("ИТОГОВАЯ СТАТИСТИКА ФЕРМЕРА: %s\n", u->name);
	printf("========================================\n");
	printf("Убито чудовищ: %d\n", u->stats.kils);
	printf("Убито боссов: %d\n", u->stats.kilsB);
	printf("Добыто ресурсов: %d\n", u->stats.res);
	printf("Найдено аптечек: %d\n", u->stats.heal);
	printf("Max км от дома: %d\n", u->stats.max_flor);
	printf("Пройдено шагов: %d\n", u->stats.step);
	printf("Max нанесённый урон: %d\n", u->stats.max_damag_to_m);
	printf("Max полученный урон: %d\n", u->stats.max_damag_to_u);
	printf("Max время на этаже: %d сек.\n", u->stats.max_sec_flor);
	printf("Общее время в игре: %d сек.\n", u->stats.max_sec_game);
	printf("========================================\n");
}

void free_u(User* u) {
	if (u != NULL) {
		show_stats(u);
		free(u);
		printf("Память структуры по адресу %p освобождена\n", (void*)u);
	}
}

User* create_user(User* curr_u) {
	if (curr_u != 0) {
		char choice;
		while (1) {
			printf("Но юнный фермер уже существует. Ты хочешь его променять на другого? Y/N\n");
			scanf(" %c", &choice);
			while (getchar() != '\n');
			if ( choice == 'N' || choice == 'n') {
				printf("Правильно, старых фермеров на новых не меняют\n");
				return curr_u;
			}
			else if (choice == 'Y' || choice == 'y') {
				printf("Эх ты, такого фермера теряешь. Ну ладно, дело твоё\n");
				free_u(curr_u);
				break;
			}
			else {
				printf("ес ор но?\n");
			}
		}
	}
	else {
		while (getchar() != '\n');
	}
	User* u = (User*)calloc(1, sizeof(User));

	printf("Назови своё имя, юнный фермер.\n");
	fgets(u->name, sizeof(u->name), stdin);
	u->name[strcspn(u->name, "\n")] = '\0';

	u->max_hp = 100;
	u->hp = u->max_hp;
	u->max_stamina = 100;
	u->stamina = u->max_stamina;
	u->gold = 50;
	u->userH = 1;
	u->userW = 1;
	u->relic = No_relic;
	u->attack = 100;
	u->defense = 2;

	return u;
}

void user_card(const User* u, int day, int hour) {
	if (u == NULL) {
		printf("А какая может быть карточка фермера, если фермера не существует?\n");
		return;
	}

	printf("-----------------------------\n");
	printf("Юнный фермер именуемый %s\n", u->name);
	printf("Здоровье в своём лучшем состоянии: %d\n", u->max_hp);
	printf("Здоровье в данный момент: %d\n", u->hp);
	printf("Выносливость в своём лучшем состоянии: %d\n", u->max_stamina);
	printf("Выносливость в данный момент: %d\n", u->stamina);
	printf("Богатство: %d\n", u->gold);
	printf("Сейчас %d день, %d час\n", day, hour);
	case_3(u);
	printf("-----------------------------\n");
}

void add_item_to_inventory(User* u, int item_id) {
	if (item_id <= 0) return;
	for (int i = 0; i < 10; i++) {
		if (u->inventory[i] == 0) {
			u->inventory[i] = item_id;
			printf("Ты получил: %s!\n", item_names[item_id]);
			return;
		}
	}
	printf("Инвентарь полон! Предмет безвести потерян...\n");
}

void save_user(const User* u, int day, int hour) {
	if (u == NULL) {
		printf("Как ты можешь сохранить персонажа, если его не существует?\n");
		return;
	}

	char file_name[100];
	sprintf(file_name, "save_%s_d%d_h%d.txt", u->name, day, hour);

	FILE* file = fopen(file_name, "w");
	if (file == NULL) {
		printf("Не удалось открыть файл %s для записи.\n", file_name);
		return;
	}

	fprintf(file, "Name: %s\n", u->name);
	fprintf(file, "Max_HP: %d\n", u->max_hp);
	fprintf(file, "HP: %d\n", u->hp);
	fprintf(file, "Max_stamina: %d\n", u->max_stamina);
	fprintf(file, "Stamina: %d\n", u->stamina);
	fprintf(file, "Attac: %d\n", u->attack);
	fprintf(file, "Defense: %d\n", u->defense);
	fprintf(file, "Gold: %d\n", u->gold);
	fprintf(file, "Relic: %d\n", u->relic);
	fprintf(file, "День %d\n", day);
	fprintf(file, "Час %d\n", hour);
	fprintf(file, "Инвентарь:\n");
	for (int num = 0; num < 10; num++)
	{
		fprintf(file, "%d слот -- %s\n", num + 1, item_names[u->inventory[num]]);
	}
	fprintf(file, "Убито чудовищ: %d\n",u->stats.kils);
	fprintf(file, "Убито босов: %d\n", u->stats.kilsB);
	fprintf(file, "Добыто ресурсов: %d\n", u->stats.res);
	fprintf(file, "Найдено аптечек %d\n", u->stats.heal);
	fprintf(file, "Max км от дома: %d\n", u->stats.max_flor);
	fprintf(file, "Пройдено шагов: %d\n", u->stats.step);
	fprintf(file, "Max нанесённый урон: %d\n", u->stats.max_damag_to_m);
	fprintf(file, "Max полученный урон: %d\n", u->stats.max_damag_to_u);
	fprintf(file, "Max время на этаже: %d\n", u->stats.max_sec_flor);
	fprintf(file, "Общее время в игре %d\n", u->stats.max_sec_game);

	fclose(file);
	printf("Персонаж и статистика сохранены в %s!\n", file_name);
}

User* load_user_from_file(User* curr_u, const char* file_name, int* day, int* hour) {
	FILE* file = fopen(file_name, "r");
	if (file == NULL) {
		printf("Файл '%s' не найден! Загрузка отменена.\n", file_name);
		return curr_u;
	}

	if (curr_u != NULL) {
		free_u(curr_u);
	}

	User* u = (User*)calloc(1, sizeof(User));
	if (u == NULL) {
		printf("Ошибка выделения памяти!\n");
		fclose(file);
		return NULL;
	}

	fscanf(file, "Name: %31[^\n]\n", u->name);
	fscanf(file, "Max_HP: %d\n", &u->max_hp);
	fscanf(file, "HP: %d\n", &u->hp);
	fscanf(file, "Max_stamina: %d\n", &u->max_stamina);
	fscanf(file, "Stamina: %d\n", &u->stamina);
	fscanf(file, "Attac: %d\n", &u->attack);
	fscanf(file, "Defense: %d\n", &u->defense);
	fscanf(file, "Gold: %d\n", &u->gold);
	fscanf(file, "Relic: %d\n", &u->relic);
	fscanf(file, "День %d\n", day);
	fscanf(file, "Час %d\n", hour);
	fscanf(file, "Инвентарь:\n");
	for (int num = 0; num < 10; num++) {
		int slot;
		char loaded_item[30];
		fscanf(file, "%d слот -- %29[^\n]\n", &slot, loaded_item);
		u->inventory[num] = 0;
		for (int id = 0; id < 12; id++) {
			if (strcmp(loaded_item, item_names[id]) == 0) {
				u->inventory[num] = id;
				break;
			}
		}
	}
	fscanf(file, "Убито чудовищ: %d\n", &u->stats.kils);
	fscanf(file, "Убито босов: %d\n", &u->stats.kilsB);
	fscanf(file, "Добыто ресурсов: %d\n", &u->stats.res);
	fscanf(file, "Найдено аптечек %d\n", &u->stats.heal);
	fscanf(file, "Max км от дома: %d\n", &u->stats.max_flor);
	fscanf(file, "Пройдено шагов: %d\n", &u->stats.step);
	fscanf(file, "Max нанесённый урон: %d\n", &u->stats.max_damag_to_m);
	fscanf(file, "Max полученный урон: %d\n", &u->stats.max_damag_to_u);
	fscanf(file, "Max время на этаже: %d\n", &u->stats.max_sec_flor);
	fscanf(file, "Общее время в игре %d\n", &u->stats.max_sec_game);

	u->userH = 1;
	u->userW = 1;

	fclose(file);
	printf("Персонаж %s успешно загружен! (День %d, %d:00)\n", u->name, *day, *hour);
	return u;
}

User* load_user(User* curr_u, int* day, int* hour) {
	char file_name[100];
	printf("Введи имя файла сохранения (например, save_Ivan_d1_h8.txt): ");
	while (getchar() != '\n');
	fgets(file_name, sizeof(file_name), stdin);
	file_name[strcspn(file_name, "\n")] = '\0';

	return load_user_from_file(curr_u, file_name, day, hour);
}