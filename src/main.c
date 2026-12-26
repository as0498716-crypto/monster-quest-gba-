#include <tonc.h>

typedef struct {
    const char* name;
    int hp;
    int max_hp;
    int atk;
} Monster;

void start_battle(Monster* player, Monster* wild) {
    tte_erase_screen();
    tte_printf("#{P:10,10}Wild %s appeared!", wild->name);
    tte_printf("#{P:10,30}%s HP: %d/%d", player->name, player->hp, player->max_hp);
    tte_printf("#{P:10,45}%s HP: %d/%d", wild->name, wild->hp, wild->max_hp);
    tte_printf("#{P:10,70}Press A to Attack!");

    while (player->hp > 0 && wild->hp > 0) {
        vid_vsync();
        key_poll();

        if (key_hit(KEY_A)) {
            wild->hp -= player->atk;
            if (wild->hp < 0) wild->hp = 0;

            tte_erase_screen();
            tte_printf("#{P:10,10}%s used Tackle!", player->name);
            tte_printf("#{P:10,30}%s HP: %d/%d", player->name, player->hp, player->max_hp);
            tte_printf("#{P:10,45}%s HP: %d/%d", wild->name, wild->hp, wild->max_hp);

            if (wild->hp == 0) {
                tte_printf("#{P:10,75}Wild %s fainted! You Win!", wild->name);
                tte_printf("#{P:10,95}Press B to return...");
                while (!key_hit(KEY_B)) {
                    vid_vsync();
                    key_poll();
                }
                break;
            }
            tte_printf("#{P:10,75}Press A to Attack again!");
        }
    }
}

int main(void) {
    REG_DISPCNT = DCNT_MODE0 | DCNT_BG0;
    tte_init_se_default(0, BG_CBB(0) | BG_SBB(31));

    Monster starter = {"Flameling", 30, 30, 8};
    int steps = 0;

    tte_printf("#{P:10,10}Monster Quest GBA");
    tte_printf("#{P:10,30}Use D-Pad to walk in tall grass!");

    while (1) {
        vid_vsync();
        key_poll();

        if (key_hit(KEY_UP | KEY_DOWN | KEY_LEFT | KEY_RIGHT)) {
            steps++;
            tte_erase_screen();
            tte_printf("#{P:10,10}Walking... Steps: %d", steps);
            tte_printf("#{P:10,30}Keep walking to find monsters!");

            if (steps % 5 == 0) {
                Monster wild = {"Leafpup", 20, 20, 4};
                start_battle(&starter, &wild);
                tte_erase_screen();
                tte_printf("#{P:10,10}Back on route! Steps: %d", steps);
            }
        }
    }
    return 0;
}
