#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <time.h>
#include <direct.h>
#include "Utils.h"
#pragma warning(disable : 4996)

int current_day = 1;
int current_hour = 8;
char item_names[10][17];

void load_item_names(void) {
	int count = 0;
	int id;
	char name[17];
	FILE* file = fopen("items.txt", "r");
	if (file == NULL) {
		printf("А такого файлика-то нет. Ну ладно, так уж и быть, по стандарту тебе что-нибудь оформим.\n");
		char default_item[10][15] = {
			"Ничего", "Дерево", "Камень", "Семена", "Мотыга", "Лейка", "Топор", "Корзина", "Сено", "Лопата"
		};
		for (int i = 0; i < 10; i++) {
			strncpy(item_names[i], default_item[i], 14);
		}
		printf("Оформленно.\n");
		return;
	}
	while (count < 12 && fscanf(file, "%d %[^\n]", &id, name) == 2) {
		if (id >= 0 && id < 12) {
			strncpy(item_names[id], name, 17);
			count++;
		}
	}
	fclose(file);
	printf("Загружено.\n");
}

void case_2(int* day_ptr, int* hour_ptr) {
	int work_hours;
	printf("щас поработаем... \n");
	printf("сколько изволите работать? \n");

	while (1) {
		if (scanf("%d", &work_hours) != 1) {
			scanf("%*s");
			printf("Дурак. Введи кол-во часов, которое хочешь работать. Целыми числами. \n");
		}
		else {
			break;
		}
	}
	*hour_ptr += work_hours;

	if (*hour_ptr >= 24) {
		*day_ptr += *hour_ptr / 24;
		*hour_ptr = *hour_ptr % 24;
	}
	printf("Вы успешно поработали %d часов! Сейчас %d день, %d часов. \n ", work_hours, *day_ptr, *hour_ptr);
}

void save_diary(const User* u) {
	if (u == NULL) {
		printf("А какой может быть дневник фермера, если фермера не существует?\n");
		return;
	}
	FILE* diary = fopen("diary.txt", "a");
	if (diary == NULL) {
		printf("Ошибочка, ни создать, ни открыть файл не получилось");
		return;
	}
	printf("Записываем в дневничочек...\n");
	printf("Имя -- %s\n", u->name);
	printf("День -- %d Время -- %d:00\n", current_day, current_hour);
	case_3(u);
	fprintf(diary, "Записываем в дневничочек...\n");
	fprintf(diary, "Имя -- %s\n", u->name);
	fprintf(diary, "День -- %d Время -- %d:00\n", current_day, current_hour);
	fprintf(diary, "Вот ваш инвентарь: \n");
	for (int num = 0; num < 10; num++)
	{
		if (num >= 0 && num < 10) {
			fprintf(diary, "%d слот -- %s \n", num + 1, item_names[u->inventory[num]]);
		}
	}
	fprintf(diary, "\n");
	fclose(diary);
}

void where_NPC(int hour) {
	FILE* input = fopen("input.txt", "r");
	if (input == NULL) {
		printf("Не могу открыть input.txt\n");
		return;
	}
	char line[120];
	char npc_name[100];
	char locate[100];
	int time1;
	int time2;
	int npc_count = 0;
	struct NPS_Status nps_list[10];
	while (fgets(line, sizeof(line), input) != NULL) {
		int res = sscanf(line, "%99[^;];%d;%d;%99[^;\n\r]", npc_name, &time1, &time2, locate);
		if (res == 4) {
			int index = -1;
			for (int i = 0; i < npc_count; i++) {
				if (strcmp(nps_list[i].name, npc_name) == 0) {
					index = i;
					break;
				}
			}
			if (index == -1 && npc_count < 10) {
				index = npc_count;
				strncpy(nps_list[index].name, npc_name, 39);
				nps_list[index].name[39] = '\0';

				strncpy(nps_list[index].locate, "Спит дома", 39);
				nps_list[index].locate[39] = '\0';

				npc_count++;
			}

			if (index != -1 && hour >= time1 && hour < time2) {
				strncpy(nps_list[index].locate, locate, 39);
				nps_list[index].locate[39] = '\0';
			}
		}
	}
	fclose(input);
	printf("Сейчас %d час, где же наши нпс?\n", hour);

	FILE* output = fopen("output.txt", "a");
	if (output == NULL) {
		printf("Не могу открыть файл output.txt для записи\n");
		return;
	}

	for (int i = 0; i < npc_count; i++) {
		printf("%s сейчас тусит тут: %s\n", nps_list[i].name, nps_list[i].locate);
		fprintf(output, "%s сейчас тусит тут: %s\n", nps_list[i].name, nps_list[i].locate);
	}

	fclose(output);

}

void skip_time(int* day, int* hour) {
	int skip;
	int after_skip;
	printf("сколько вы хотите пропустить?\n");
	while (1) {
		if (scanf("%d", &skip) != 1) {
			scanf("%*s");
			printf("Дурак. Введи кол-во часов, которое хочешь пропустить. Целыми числами. \n");
		}
		else {
			break;
		}
	}
	if (*hour == 0 || *hour == 1) {
		if (*hour + skip > 2) {
			printf("Куда ты так разогнался? А спать когда?\n");
			return;
		}
	}
	after_skip = *hour + skip;
	if (after_skip >= 24) {
		after_skip = after_skip % 24;
		if (after_skip > 2) {
			printf("Куда ты так разогнался? А спать когда? Было бы %d часов\n", after_skip);
			return;
		}
		*day = after_skip / 24;
		*hour = after_skip;
		printf("Сейчас %d часов\n", *hour);
	}
	*hour = after_skip;
	printf("Сейчас %d часов\n", *hour);

}

void slepp(User* u, int* day, int* hour) {
	if (u == NULL) {
		printf("А как фермер может спать, если фермера не существует?\n");
		return;
	}
	printf("Всё, отбой, восстанавливаем силы\n");
	u->stamina = u->max_stamina;
	u->hp = u->max_hp;
	*day += 1;
	*hour = 8;
	printf("Ты проспал всю ночь. Сейчас %d день %d часов\n", *day, *hour);
}

void save_adventure(const User* u, int day, int floor, int gold, int rook, int tree, int reward, int s_reward, int kill) {
	FILE* diary = fopen("diary.txt", "a");
	if (diary == NULL) {
		printf("Не удалось открыть diary.txt для записи отчёта.\n");
		return;
	}

	fprintf(diary, "=== Отчёт о вылазке ===\n");
	fprintf(diary, "Фермер: %s | День: %d\n", u->name, day);
	fprintf(diary, "Достигнутый этаж (км от дома): %d\n", floor);
	fprintf(diary, "Победил монстров: %d\n", kill);
	fprintf(diary, "Добыто золота: %d \n", gold);
	fprintf(diary, "Добыто камня: %d \n", rook);
	fprintf(diary, "Добыто дерева: %d \n", tree);
	fprintf(diary, "Добыто трофеев: %d \n", reward);
	fprintf(diary, "Добыто особых трофеев: %d \n", s_reward);
	fprintf(diary, "=== Конец отчёта ===\n");


	fclose(diary);
}

FILE* start_floor_log(const char* hero_name, int floor_num, time_t* floor_start_time) {
	_mkdir("logs");

	*floor_start_time = time(NULL);
	struct tm* tm_info = localtime(floor_start_time);

	char time_str[32];

	strftime(time_str, sizeof(time_str), "%Y-%m-%d_%H-%M-%S", tm_info);

	char safe_name[32];
	strncpy(safe_name, hero_name, sizeof(safe_name) - 1);
	safe_name[sizeof(safe_name) - 1] = '\0';
	for (int i = 0; safe_name[i] != '\0'; i++) {
		if (safe_name[i] == ' ') safe_name[i] = '_';
	}

	char file_path[150];
	snprintf(file_path, sizeof(file_path), "logs/%s_%s_Floor%d.txt", time_str, safe_name, floor_num);

	FILE* file = fopen(file_path, "w");
	if (file == NULL) {
		printf("Не удалось создать файл лога %s\n", file_path);
	}
	return file;
}

void write_floor_log(FILE* log_file, time_t floor_start_time, const char* format, ...) {
	if (log_file == NULL) return;

	int elapsed = (int)(time(NULL) - floor_start_time);
	int minutes = elapsed / 60;
	int seconds = elapsed % 60;
	fprintf(log_file, "%02d:%02d ", minutes, seconds);
	va_list args;
	va_start(args, format);
	vfprintf(log_file, format, args);
	va_end(args);

	fprintf(log_file, "\n");
	fflush(log_file);
}

void close_floor_log(FILE* log_file) {
	if (log_file != NULL) {
		fclose(log_file);
	}
}