#include <assert.h>
#include <stdio.h>
#include "game.h"
static void run(Fighter *a, Fighter *b, int n) { while (n--) fight_step(a, b); }
int main(void) {
    Fighter a, b;
    fighter_init(&a, &roster[0], -.7f, 1); fighter_init(&b, &roster[2], .7f, -1);
    fighter_attack(&a, 1); run(&a, &b, 20);
    assert(b.hp == 94 && a.energy == 15);                 /* punch */
    b.block = 1; fighter_attack(&a, 2); run(&a, &b, 30);
    assert(b.hp == 92);                                    /* guard */
    b.block = 0; fighter_attack(&a, 3); assert(!a.t);      /* beam needs energy */
    a.energy = 100; a.x = -4; b.x = 4; fighter_attack(&a, 3); run(&a, &b, 40);
    assert(b.hp == 64);
    for (int i = 0; i < 100; i++) fighter_move(&a, 1), fight_step(&a, &b);
    assert(a.x <= b.x - .99f);                             /* body collision */
    for (int p = 0; p < ROSTER; p++) for (int q = 0; q < ROSTER; q++) {
        fighter_init(&a, &roster[p], -2, 1); fighter_init(&b, &roster[q], 2, -1);
        for (int f = 1; f < 20000 && a.hp && b.hp; f++) {
            cpu_think(&a, &b, f); cpu_think(&b, &a, f + 17); fight_step(&a, &b);
        }
        printf("%s vs %s: %d-%d\n", a.h->name, b.h->name, a.hp, b.hp);
        assert(!a.hp || !b.hp);
    }
    puts("ALL TESTS PASSED");
    return 0;
}
