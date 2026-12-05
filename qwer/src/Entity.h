#ifndef entity_h
#define entity_h

#define coef_anger 3

enum EntityType {
	Ent_tree = 1,
	Ent_rook,
	Ent_heal,
	Ent_monstr,
	Ent_boss
};

typedef struct  {

	enum EntityType type;
	char symbol;
	int h, w;
	int hp, max_hp;
	int attack;
	int drop_item_id;
	int is_alive;
	int defense;

} Entity;

Entity* create_ent(int h, int w, int location, int* count, int distance);
Entity* ent_at(Entity* entity, int count, int h, int w);
void free_ent(Entity* entity);

#endif