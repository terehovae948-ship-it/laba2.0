#ifndef map_h
#define map_h
#define wall '#'
#define user '@'
#define empty '.'
#define Exit '0'
#define fier 'K'
#define coefficient_gold 5

#include "User.h"
#include "Entity.h"

typedef struct {
	int height, width;
	char** maap;
	int location;
}map;
void create(map* m, User* u);
void draw(const map* m, User* u, int distance, int* current_hour, Entity* entity, int ent_count);
void free_(map* m);
void adventure(User* u, int* current_day, int* current_hour);
#endif