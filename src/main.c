#include <stdint.h>

#define REG_DISPCNT   (*(volatile uint16_t*)0x04000000)
#define REG_KEYINPUT  (*(volatile uint16_t*)0x04000130)
#define VRAM_MODE3    ((volatile uint16_t*)0x06000000)

#define DCNT_MODE3    0x0003
#define DCNT_BG2      0x0400

#define KEY_A         0x0001
#define KEY_B         0x0002
#define KEY_UP        0x0040
#define KEY_DOWN      0x0080
#define KEY_LEFT      0x0020
#define KEY_RIGHT     0x0010

#define RGB15(r, g, b) ((r) | ((g) << 5) | ((b) << 10))

static uint16_t prev_keys = 0xFFFF;

static int key_pressed(uint16_t mask) {
    uint16_t now = REG_KEYINPUT;
    int hit = ((prev_keys & mask) == mask) && ((now & mask) != mask);
    return hit;
}

static void wait_key_release_update(void) {
    prev_keys = REG_KEYINPUT;
}

static void fill_screen(uint16_t color) {
    for (int i = 0; i < 240 * 160; i++) {
        VRAM_MODE3[i] = color;
    }
}

static void draw_rect(int x, int y, int w, int h, uint16_t color) {
    for (int dy = 0; dy < h; dy++) {
        int py = y + dy;
        if (py < 0 || py >= 160) continue;
        for (int dx = 0; dx < w; dx++) {
            int px = x + dx;
            if (px < 0 || px >= 240) continue;
            VRAM_MODE3[py * 240 + px] = color;
        }
    }
}

static const uint8_t* glyph_5x7(char c) {
    static const uint8_t space[7] = {0,0,0,0,0,0,0};
    static const uint8_t A[7] = {0x0E,0x11,0x11,0x1F,0x11,0x11,0x11};
    static const uint8_t B[7] = {0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E};
    static const uint8_t C[7] = {0x0E,0x11,0x10,0x10,0x10,0x11,0x0E};
    static const uint8_t D[7] = {0x1E,0x11,0x11,0x11,0x11,0x11,0x1E};
    static const uint8_t E[7] = {0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F};
    static const uint8_t F[7] = {0x1F,0x10,0x10,0x1E,0x10,0x10,0x10};
    static const uint8_t G[7] = {0x0E,0x11,0x10,0x17,0x11,0x11,0x0F};
    static const uint8_t H[7] = {0x11,0x11,0x11,0x1F,0x11,0x11,0x11};
    static const uint8_t I[7] = {0x0E,0x04,0x04,0x04,0x04,0x04,0x0E};
    static const uint8_t K[7] = {0x11,0x12,0x14,0x18,0x14,0x12,0x11};
    static const uint8_t L[7] = {0x10,0x10,0x10,0x10,0x10,0x10,0x1F};
    static const uint8_t M[7] = {0x11,0x1B,0x15,0x15,0x11,0x11,0x11};
    static const uint8_t N[7] = {0x11,0x19,0x15,0x13,0x11,0x11,0x11};
    static const uint8_t O[7] = {0x0E,0x11,0x11,0x11,0x11,0x11,0x0E};
    static const uint8_t P[7] = {0x1E,0x11,0x11,0x1E,0x10,0x10,0x10};
    static const uint8_t Q[7] = {0x0E,0x11,0x11,0x11,0x15,0x12,0x0D};
    static const uint8_t R[7] = {0x1E,0x11,0x11,0x1E,0x14,0x12,0x11};
    static const uint8_t S[7] = {0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E};
    static const uint8_t T[7] = {0x1F,0x04,0x04,0x04,0x04,0x04,0x04};
    static const uint8_t U[7] = {0x11,0x11,0x11,0x11,0x11,0x11,0x0E};
    static const uint8_t V[7] = {0x11,0x11,0x11,0x11,0x11,0x0A,0x04};
    static const uint8_t W[7] = {0x11,0x11,0x11,0x15,0x15,0x1B,0x11};
    static const uint8_t X[7] = {0x11,0x11,0x0A,0x04,0x0A,0x11,0x11};
    static const uint8_t Y[7] = {0x11,0x11,0x0A,0x04,0x04,0x04,0x04};
    static const uint8_t Z[7] = {0x1F,0x01,0x02,0x04,0x08,0x10,0x1F};
    static const uint8_t n0[7] = {0x0E,0x13,0x15,0x15,0x19,0x11,0x0E};
    static const uint8_t n1[7] = {0x04,0x0C,0x04,0x04,0x04,0x04,0x0E};
    static const uint8_t n2[7] = {0x0E,0x11,0x01,0x06,0x08,0x10,0x1F};
    static const uint8_t n3[7] = {0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E};
    static const uint8_t n4[7] = {0x02,0x06,0x0A,0x12,0x1F,0x02,0x02};
    static const uint8_t n5[7] = {0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E};
    static const uint8_t n6[7] = {0x06,0x08,0x10,0x1E,0x11,0x11,0x0E};
    static const uint8_t n7[7] = {0x1F,0x01,0x02,0x04,0x08,0x08,0x08};
    static const uint8_t n8[7] = {0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E};
    static const uint8_t n9[7] = {0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C};
    static const uint8_t col[7] = {0x00,0x04,0x04,0x00,0x04,0x04,0x00};
    static const uint8_t sls[7] = {0x01,0x02,0x02,0x04,0x08,0x08,0x10};
    static const uint8_t dsh[7] = {0x00,0x00,0x00,0x0E,0x00,0x00,0x00};
    static const uint8_t exc[7] = {0x04,0x04,0x04,0x04,0x04,0x00,0x04};

    if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
    switch (c) {
        case 'A': return A; case 'B': return B; case 'C': return C; case 'D': return D;
        case 'E': return E; case 'F': return F; case 'G': return G; case 'H': return H;
        case 'I': return I; case 'K': return K; case 'L': return L; case 'M': return M;
        case 'N': return N; case 'O': return O; case 'P': return P; case 'Q': return Q;
        case 'R': return R; case 'S': return S; case 'T': return T; case 'U': return U;
        case 'V': return V; case 'W': return W; case 'X': return X; case 'Y': return Y;
        case 'Z': return Z;
        case '0': return n0; case '1': return n1; case '2': return n2; case '3': return n3;
        case '4': return n4; case '5': return n5; case '6': return n6; case '7': return n7;
        case '8': return n8; case '9': return n9;
        case ':': return col; case '/': return sls; case '-': return dsh; case '!': return exc;
        default: return space;
    }
}

static void draw_text(int x, int y, const char* s, uint16_t color) {
    int cx = x;
    while (*s) {
        const uint8_t* g = glyph_5x7(*s++);
        for (int row = 0; row < 7; row++) {
            for (int col_i = 0; col_i < 5; col_i++) {
                if (g[row] & (1 << (4 - col_i))) {
                    draw_rect(cx + col_i, y + row, 1, 1, color);
                }
            }
        }
        cx += 6;
    }
}

static void draw_int(int x, int y, int val, uint16_t color) {
    char buf[16];
    int i = 0;
    if (val == 0) buf[i++] = '0';
    else {
        if (val < 0) { buf[i++] = '-'; val = -val; }
        char tmp[16];
        int t = 0;
        while (val > 0) { tmp[t++] = (char)('0' + (val % 10)); val /= 10; }
        while (t > 0) buf[i++] = tmp[--t];
    }
    buf[i] = '\0';
    draw_text(x, y, buf, color);
}

typedef struct {
    const char* name;
    int hp;
    int max_hp;
    int atk;
} Monster;

static void render_battle(Monster* player, Monster* wild, const char* msg) {
    fill_screen(RGB15(4, 10, 6));
    draw_rect(150, 20, 60, 40, RGB15(8, 26, 10));
    draw_rect(25, 75, 60, 40, RGB15(28, 12, 8));

    draw_text(130, 8, wild->name, RGB15(31, 31, 31));
    draw_text(130, 18, "HP:", RGB15(31, 28, 8));
    draw_int(152, 18, wild->hp, RGB15(31, 28, 8));

    draw_text(15, 62, player->name, RGB15(31, 31, 31));
    draw_text(15, 72, "HP:", RGB15(10, 31, 12));
    draw_int(37, 72, player->hp, RGB15(10, 31, 12));

    draw_rect(0, 122, 240, 38, RGB15(2, 4, 8));
    draw_text(10, 130, msg, RGB15(31, 31, 31));
    draw_text(10, 145, "A:ATTACK  B:RUN", RGB15(25, 28, 31));
}

static void start_battle(Monster* player, Monster* wild) {
    render_battle(player, wild, "WILD MONSTER APPEARED!");

    while (player->hp > 0 && wild->hp > 0) {
        if (key_pressed(KEY_A)) {
            wild->hp -= player->atk;
            if (wild->hp < 0) wild->hp = 0;

            if (wild->hp == 0) {
                render_battle(player, wild, "YOU WIN! PRESS B");
                while (!key_pressed(KEY_B)) {
                    wait_key_release_update();
                }
                break;
            }

            player->hp -= wild->atk;
            if (player->hp < 0) player->hp = 0;

            if (player->hp == 0) {
                player->hp = player->max_hp;
                render_battle(player, wild, "FAINTED! HEALED B");
                while (!key_pressed(KEY_B)) {
                    wait_key_release_update();
                }
                break;
            }

            render_battle(player, wild, "TACKLE HIT!");
        } else if (key_pressed(KEY_B)) {
            break;
        }
        wait_key_release_update();
    }
}

static void render_overworld(int px, int py, int steps) {
    fill_screen(RGB15(5, 18, 7));
    for (int gy = 0; gy < 160; gy += 16) {
        for (int gx = 0; gx < 240; gx += 16) {
            if (((gx + gy) / 16) % 2 == 0) {
                draw_rect(gx, gy, 14, 14, RGB15(8, 23, 9));
            }
        }
    }
    draw_rect(px, py, 12, 12, RGB15(31, 14, 4));
    draw_rect(0, 0, 240, 18, RGB15(2, 4, 8));
    draw_text(8, 6, "MONSTER QUEST STEPS:", RGB15(31, 31, 31));
    draw_int(142, 6, steps, RGB15(31, 28, 8));
}

int main(void) {
    REG_DISPCNT = DCNT_MODE3 | DCNT_BG2;

    Monster starter = {"FLAMELING", 30, 30, 8};
    int px = 114, py = 74;
    int steps = 0;

    render_overworld(px, py, steps);

    while (1) {
        int moved = 0;
        if (key_pressed(KEY_UP) && py > 22) { py -= 8; moved = 1; }
        else if (key_pressed(KEY_DOWN) && py < 144) { py += 8; moved = 1; }
        else if (key_pressed(KEY_LEFT) && px > 4) { px -= 8; moved = 1; }
        else if (key_pressed(KEY_RIGHT) && px < 224) { px += 8; moved = 1; }

        if (moved) {
            steps++;
            render_overworld(px, py, steps);
            if (steps % 5 == 0) {
                Monster wild = {"LEAFPUP", 20, 20, 4};
                start_battle(&starter, &wild);
                render_overworld(px, py, steps);
            }
        }
        wait_key_release_update();
    }
}
