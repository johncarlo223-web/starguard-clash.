#ifndef GAME_H
#define GAME_H
typedef struct { const char *name; unsigned int body, trim; int kaiju; float speed; int power; } Hero;
typedef struct { const char *name; unsigned int sky, floor, prop; } Stage;
typedef struct { const Hero *h; float x, walk; int dir, hp, energy, atk, t, block, hurt; } Fighter;
#define ROSTER 4
#define STAGES 3
extern const Hero roster[ROSTER];
extern const Stage stages[STAGES];
void fighter_init(Fighter *f, const Hero *h, float x, int dir);
void fighter_attack(Fighter *f, int kind);          /* 1 punch, 2 kick, 3 beam */
void fighter_move(Fighter *f, int dir);
void fight_step(Fighter *a, Fighter *b);
void cpu_think(Fighter *me, const Fighter *foe, int frame);
#endif
