#ifndef user_h
#define user_h

typedef struct {
    int step;
    int res;
    int heal;
    int kils;
    int kilsB;
    int max_flor;
    int max_damag_to_m;
    int max_damag_to_u;
    int max_sec_flor;
    int max_sec_game;
} Stats;

typedef struct {
    char name[32];
    int hp;
    int max_hp;
    int stamina;
    int max_stamina;
    int gold;
    int userH, userW;
    int inventory[10];
    int relic;
    int attack;
    int defense;
    Stats stats;
} User;

enum Relic {
    No_relic = -1,
    Ring_of_stingy,
    Fast_boots,
    Recover_Armlet,
};

void case_3(const User* u);
void case_4(User* u);
void case_5(User* u);
void case_6(const User* u);
void find_item(const User* u);
User* create_user(User* curr_u);
void show_stats(User* u);
void free_u(User* u);
void user_card(const User* u, int day, int hour);
void add_item_to_inventory(User* u, int item_id);
void save_user(const User* u, int day, int hour);
User* load_user_from_file(User* curr_u, const char* file_name, int* day, int* hour);
User* load_user(User* curr_u, int* day, int* hour);
#endif
