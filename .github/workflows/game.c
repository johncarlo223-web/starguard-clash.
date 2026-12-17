#include <stdlib.h>
#include "game.h"
/* Add characters and stages here (colors are 0xAABBGGRR), then update the counts. */
const Hero roster[ROSTER] = {
    {"VANGUARD", 0xffaa8800, 0xff2288ee, 0, .060f, 10},
    {"NOVA",     0xff772255, 0xff33ddee, 0, .075f,  8},
    {"CRAGMAW",  0xff446655, 0xff223344, 1, .040f, 13},
    {"VOLTHORN", 0xff334477, 0xff55ffcc, 1, .050f, 11},
};
const Stage stages[STAGES] = {
    {"HARBOR",   0xff603020, 0xff445544, 0xff776666},
    {"MESA",     0xff5588dd, 0xff336699, 0xff224477},
    {"MOONBASE", 0xff100808, 0xff777777, 0xffaaaaaa},
};

void fighter_init(Fighter *f, const Hero *h, float x, int dir) {
    Fighter n = {0};
    n.h = h; n.x = x; n.dir = dir; n.hp = 100;
    *f = n;
}
void fighter_attack(Fighter *f, int kind) {
    if (f->t || f->hurt || f->block || (kind == 3 && f->energy < 100)) return;
    f->atk = kind;
    f->t = kind == 1 ? 14 : kind == 2 ? 22 : 40;
    if (kind == 3) f->energy = 0;
}
void fighter_move(Fighter *f, int dir) {
    if (!dir || f->t || f->hurt || f->block) return;
    f->x += dir * f->h->speed;
    f->walk += .25f;
}
static void hit(Fighter *a, Fighter *b) {
    if (!a->t) return;
    int at = a->atk == 1 ? 8 : a->atk == 2 ? 11 : 20;
    float reach = a->atk == 1 ? 1.7f : a->atk == 2 ? 2.0f : 20.0f;
    float gap = b->x > a->x ? b->x - a->x : a->x - b->x;
    if (a->t == at && gap <= reach && b->hp > 0) {
        int dmg = a->h->power * (a->atk == 1 ? 6 : a->atk == 2 ? 10 : 28) / 10;
        if (b->block) dmg /= 4;
        else { b->hurt = 12; b->t = 0; b->atk = 0; b->x += a->dir * .25f; }
        b->hp = b->hp > dmg ? b->hp - dmg : 0;
        a->energy = a->energy > 85 ? 100 : a->energy + 15;
    }
    if (a->t && --a->t == 0) a->atk = 0;
}
void fight_step(Fighter *a, Fighter *b) {
    if (a->hurt) a->hurt--;
    if (b->hurt) b->hurt--;
    hit(a, b);
    hit(b, a);
    if (a->x < -5) a->x = -5;
    if (b->x > 5) b->x = 5;
    if (a->x > b->x - 1) a->x = b->x - 1;
    if (a->x < -5) { a->x = -5; b->x = -4; }
}
void cpu_think(Fighter *me, const Fighter *foe, int frame) {
    float gap = me->x > foe->x ? me->x - foe->x : foe->x - me->x;
    int r = rand() % 100;
    if (frame % 12 == 0 || !foe->t)                 /* react to attacks, not every frame */
        me->block = !me->t && !me->hurt && foe->t && r < 35;
    if (me->block) return;
    if (me->energy >= 100 && r < 3) fighter_attack(me, 3);
    else if (gap > 1.6f) fighter_move(me, me->dir);
    else if (r < 4) fighter_attack(me, 1);
    else if (r < 6) fighter_attack(me, 2);
}
