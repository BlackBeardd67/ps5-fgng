/* undo_test.c - loader/undo.h against a stand-in game whose writes can go in and still fail their read-back: a slot
 * NG may have pointed at its blob is never taken as the game's, the launch's changes come out all together, the
 * settings and the core's stop request are written again until one went in.
 * SPDX-License-Identifier: GPL-3.0-or-later
 */
#include <stdio.h>
#include <string.h>

#include "../../loader/undo.h"

extern const struct ng_game ng_game_gta6, ng_game_gta6_01_003_001;

static int fails;
#define EXPECT(c) \
    do { \
        if (!(c)) { \
            printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); \
            fails++; \
        } \
    } while (0)

/* the stand-in game: 64 KiB at address 0 */
static uint8_t mem[0x10000];
static int rd_fails;     /* reads that fail from now on (-1: all) */
static int wr_lands;     /* 1: a write goes in even when it is said to fail */
static int wr_fails;     /* writes that fail from now on (-1: all) */
static unsigned reads, writes;

static int rd(pid_t pid, uint64_t at, void *buf, size_t n)
{
    (void)pid;
    reads++;
    if (rd_fails) {
        if (rd_fails > 0)
            rd_fails--;
        return -1;
    }
    if (at + n > sizeof mem)
        return -1;
    memcpy(buf, mem + at, n);
    return 0;
}

static int wr(pid_t pid, uint64_t at, const void *buf, size_t n)
{
    (void)pid;
    writes++;
    if (at + n > sizeof mem)
        return -1;
    if (wr_fails) {
        if (wr_fails > 0)
            wr_fails--;
        if (wr_lands)
            memcpy(mem + at, buf, n); /* in, and its read-back failed */
        return -1;
    }
    memcpy(mem + at, buf, n);
    return 0;
}

static uint64_t u64(uint64_t at)
{
    uint64_t v;
    memcpy(&v, mem + at, 8);
    return v;
}

static void set64(uint64_t at, uint64_t v)
{
    memcpy(mem + at, &v, 8);
}

static void reset(void)
{
    memset(mem, 0, sizeof mem);
    rd_fails = wr_lands = wr_fails = 0;
    reads = writes = 0;
}

#define SLOT 0x100u
#define GAME 0x7000123400ull
#define BLOB 0x7000ab0000ull

static void test_slots(void)
{
    /* the write goes in: NG's */
    reset();
    set64(SLOT, GAME);
    EXPECT(ng_slot_hook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_OURS && u64(SLOT) == BLOB);
    /* the write went in but said it failed (its read-back failed), the slot reads again: NG's, not the game's */
    reset();
    set64(SLOT, GAME);
    wr_fails = 1, wr_lands = 1;
    EXPECT(ng_slot_hook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_OURS && u64(SLOT) == BLOB);
    /* ... and the slot cannot be read right after it: taken as NG's (its blob must stay) */
    reset();
    set64(SLOT, GAME);
    wr_fails = 1, wr_lands = 1, rd_fails = -1;
    EXPECT(ng_slot_hook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_UNKNOWN && reads == NG_SLOT_READS);
    /* ... a read fails twice, the third goes in: decided by it */
    reset();
    set64(SLOT, GAME);
    wr_fails = 1, wr_lands = 1, rd_fails = NG_SLOT_READS - 1;
    EXPECT(ng_slot_hook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_OURS);
    /* the write did not go in: the game's */
    reset();
    set64(SLOT, GAME);
    wr_fails = 1;
    EXPECT(ng_slot_hook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_GAME && u64(SLOT) == GAME);

    /* put back right after the hook, the game held: the game's value goes in whatever a read says */
    reset();
    set64(SLOT, BLOB);
    rd_fails = -1;
    EXPECT(ng_slot_back(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_GAME && u64(SLOT) == GAME);
    reset();
    set64(SLOT, BLOB);
    wr_fails = -1, rd_fails = -1; /* nothing goes in or out: stays NG's */
    EXPECT(ng_slot_back(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_UNKNOWN && u64(SLOT) == BLOB);
    reset();
    set64(SLOT, BLOB);
    wr_fails = 1, wr_lands = 1; /* in, its read-back failed, the slot reads the game's value */
    EXPECT(ng_slot_back(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_GAME);

    /* the hook out at the end */
    reset();
    set64(SLOT, BLOB);
    EXPECT(ng_slot_unhook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_GAME && u64(SLOT) == GAME);
    reset();
    set64(SLOT, GAME); /* never changed (its write did not go in): out, nothing written */
    EXPECT(ng_slot_unhook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_GAME && writes == 0);
    reset();
    set64(SLOT, BLOB);
    wr_fails = 1, wr_lands = 1; /* in, read-back failed, read again: out */
    EXPECT(ng_slot_unhook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_GAME && u64(SLOT) == GAME);
    reset();
    set64(SLOT, BLOB);
    wr_fails = -1; /* not written: the blob stays */
    EXPECT(ng_slot_unhook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_OURS && u64(SLOT) == BLOB);
    reset();
    set64(SLOT, BLOB);
    rd_fails = -1; /* cannot be read: nothing written, the blob stays */
    EXPECT(ng_slot_unhook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_UNKNOWN && writes == 0 && u64(SLOT) == BLOB);
    reset();
    set64(SLOT, 0x7000cd0000ull); /* another mod's hook over NG's: left as it is, NG's blob stays */
    EXPECT(ng_slot_unhook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_UNKNOWN && writes == 0);

    /* the probe's whole life as inject.c runs it: the upscaler's entry went in, its read-back failed, the hook out
     * at the end. The old rule (hooked = the write's answer) took it as never hooked and cleared its blob under the
     * game's jump; now the blob stays until the slot holds the game's value */
    reset();
    set64(SLOT, GAME);
    wr_fails = 1, wr_lands = 1, rd_fails = NG_SLOT_READS; /* the read-back and the reads after it fail */
    enum ng_slot_state in = ng_slot_hook(rd, wr, 1, SLOT, BLOB, GAME);
    if (in == NG_SLOT_UNKNOWN)
        in = ng_slot_back(rd, wr, 1, SLOT, BLOB, GAME);
    EXPECT(in == NG_SLOT_GAME && u64(SLOT) == GAME); /* put back while held: the blob may be cleared */
    reset();
    set64(SLOT, GAME);
    wr_fails = 2, wr_lands = 1, rd_fails = -1; /* the put-back says it failed too, nothing can be read */
    in = ng_slot_hook(rd, wr, 1, SLOT, BLOB, GAME);
    if (in == NG_SLOT_UNKNOWN)
        in = ng_slot_back(rd, wr, 1, SLOT, BLOB, GAME);
    EXPECT(in != NG_SLOT_GAME); /* hooked: never cleared */
    rd_fails = 0;
    EXPECT(ng_slot_unhook(rd, wr, 1, SLOT, BLOB, GAME) == NG_SLOT_GAME && u64(SLOT) == GAME); /* out at the end */
}

static void test_launch(void)
{
    struct ng_game game;
    memset(&game, 0, sizeof game);
    game.budget_value = 0x185c00000ull, game.budget_lowered = 0x145c00000ull;
    game.budget_at[0] = 0x1000, game.budget_at[1] = 0x1010, game.budget_at[2] = 0x1020;
    const uint8_t was0[8] = { 0x48, 0x89, 0x07, 0x90, 0x90, 0x90, 0x90, 0x90 }, nop[8] = { 0x0f, 0x1f, 0x84, 0, 0, 0, 0, 0 };
    game.unlock[0].at = 0x2000, game.unlock[0].bytes = 8;
    memcpy(game.unlock[0].was, was0, 8), memcpy(game.unlock[0].now, nop, 8);
    game.unlock[1].at = 0x2100, game.unlock[1].bytes = 8;
    memcpy(game.unlock[1].was, was0, 8), memcpy(game.unlock[1].now, nop, 8);
    game.unlock[2].at = 0x2200, game.unlock[2].bytes = 4;
    memcpy(game.unlock[2].was, "\x11\x11\x11\x11", 4), memcpy(game.unlock[2].now, "\x22\x22\x22\x22", 4);

    /* as inject.c's launch: the budget lowered in 3 places, the frame limit's first place, then its second fails */
    reset();
    for (int i = 0; i < 3; i++)
        set64(game.budget_at[i], game.budget_value);
    for (int i = 0; i < 3; i++)
        memcpy(mem + game.unlock[i].at, game.unlock[i].was, game.unlock[i].bytes);
    static uint8_t before[sizeof mem];
    memcpy(before, mem, sizeof mem);
    int budget = 0, unlocked = 0, ok = 1;
    for (int i = 0; ok && i < 3; i++) {
        ok = wr(1, game.budget_at[i], &game.budget_lowered, 8) == 0;
        budget += ok;
    }
    for (int i = 0; ok && i < 3; i++) {
        if (i == 1)
            wr_fails = 1;
        ok = wr(1, game.unlock[i].at, game.unlock[i].now, game.unlock[i].bytes) == 0;
        unlocked += ok;
    }
    EXPECT(!ok && budget == 3 && unlocked == 1 && u64(0x1000) == game.budget_lowered && !memcmp(mem + 0x2000, nop, 8));
    EXPECT(ng_launch_undo(&game, wr, 1, 0, unlocked, budget) == 0);
    EXPECT(!memcmp(mem, before, sizeof mem)); /* the game as it was: no budget lowered, no frame limit lifted */
    /* a put-back that fails is counted */
    wr_fails = 1;
    EXPECT(ng_launch_undo(&game, wr, 1, 0, 1, 3) == 1);

    /* a write that went in but whose read-back failed (the second unlock place, then the second budget place): the
     * place it was sent to goes back too (inject.c counts the places tried). The old count (writes that went in)
     * left that place changed */
    for (int which = 0; which < 2; which++) {
        reset();
        memcpy(mem, before, sizeof mem);
        int budget_tried = 0, unlock_tried = 0;
        ok = 1;
        for (int i = 0; ok && i < 3; i++) {
            budget_tried = i + 1;
            if (which == 1 && i == 1)
                wr_fails = 1, wr_lands = 1;
            ok = wr(1, game.budget_at[i], &game.budget_lowered, 8) == 0;
        }
        for (int i = 0; ok && i < 3; i++) {
            unlock_tried = i + 1;
            if (which == 0 && i == 1)
                wr_fails = 1, wr_lands = 1;
            ok = wr(1, game.unlock[i].at, game.unlock[i].now, game.unlock[i].bytes) == 0;
        }
        EXPECT(!ok && (which ? budget_tried == 2 && unlock_tried == 0 && u64(0x1010) == game.budget_lowered
                             : budget_tried == 3 && unlock_tried == 2 && !memcmp(mem + 0x2100, nop, 8)));
        EXPECT(ng_launch_undo(&game, wr, 1, 0, unlock_tried, budget_tried) == 0);
        EXPECT(!memcmp(mem, before, sizeof mem));
    }
}

/* the frame limit of a copy as it came: both versions' own profiles against a game as shipped, against the repacks
 * seen, and against bytes NG does not know. The places are 64-bit apart in the game: here each keeps its low 16 bits */
#define LOW(at) ((at) & 0xffffu)
static int lrd(pid_t pid, uint64_t at, void *buf, size_t n)
{
    return rd(pid, LOW(at), buf, n);
}

static int lwr(pid_t pid, uint64_t at, const void *buf, size_t n)
{
    return wr(pid, LOW(at), buf, n);
}

/* a game as shipped */
static void ship(const struct ng_game *g)
{
    reset();
    memset(mem, 0xcc, sizeof mem);
    for (int i = 0; i < 4 && g->unlock[i].at; i++)
        memcpy(mem + LOW(g->unlock[i].at), g->unlock[i].was, g->unlock[i].bytes);
    for (int i = 0; i < (int)NG_RELIMITS && g->relimit[i].at; i++)
        memcpy(mem + LOW(g->relimit[i].at), g->relimit[i].was, g->relimit[i].bytes);
}

/* all of the frame limit holds what a start with (lift 1) or without (0) a mode above 30 FPS wants */
static int as_wanted(const struct ng_game *g, int lift)
{
    int ok = 1;
    for (int i = 0; i < 4 && g->unlock[i].at; i++)
        ok = ok && !memcmp(mem + LOW(g->unlock[i].at), lift ? g->unlock[i].now : g->unlock[i].was, g->unlock[i].bytes);
    for (int i = 0; i < (int)NG_RELIMITS && g->relimit[i].at; i++)
        ok = ok && !memcmp(mem + LOW(g->relimit[i].at), g->relimit[i].was, g->relimit[i].bytes);
    return ok;
}

static void test_limit(const struct ng_game *g)
{
    static uint8_t before[sizeof mem];
    static const uint8_t mov60[7] = { 0xb8, 0x3c, 0, 0, 0, 0x66, 0x90 }, xor7[7] = { 0x31, 0xc0, 0x0f, 0x1f, 0x44, 0, 0 },
                         mov60_6[6] = { 0xb8, 0x3c, 0, 0, 0, 0x90 }, xor6[6] = { 0x31, 0xc0, 0x0f, 0x1f, 0x40, 0 };
    const float step60 = 1.0f / 60, step20 = 1.0f / 20;
    struct ng_limit_plan l;
    int tried, unlocks = 0;
    while (unlocks < 4 && g->unlock[unlocks].at)
        unlocks++;
    EXPECT(unlocks == 3 && g->relimit[0].bytes == 6 && g->relimit[1].bytes == 7 && g->relimit[2].bytes == 12 &&
           g->relimit[3].bytes == 12 && g->relimit[4].bytes == 13 && !g->relimit[5].at);
    EXPECT(g->unlock_data == g->unlock[2].at && g->unlock[2].bytes == 4);

    /* as shipped: 30 to 60 writes nothing, a mode above lifts every place */
    ship(g);
    ng_limit_plan(&l, g, lrd, 1, 0, 0);
    EXPECT(l.known && !l.came_lifted && !l.came_limiter && !l.sends && !l.repack && writes == 0);
    EXPECT(ng_limit_write(&l, lwr, 1, 0, &tried) && writes == 0 && as_wanted(g, 0));
    ng_limit_plan(&l, g, lrd, 1, 0, 1);
    EXPECT(l.known && l.sends == 3 && !l.repack);
    EXPECT(ng_limit_write(&l, lwr, 1, 0, &tried) && writes == 3 && as_wanted(g, 1));

    /* the repacks: lifted by NG's bytes or by other no-operations, the step NG's or 1/60, the limiter 60 or 0, the flip
     * rate as shipped or forced ("full refresh" 0, "40 FPS" 2) */
    for (int kind = 0; kind < 24; kind++)
        for (int lift = 0; lift < 2; lift++) {
            ship(g);
            for (int i = 0; i < 3; i++)
                memcpy(mem + LOW(g->unlock[i].at), g->unlock[i].now, g->unlock[i].bytes);
            if (kind & 1)
                memcpy(mem + LOW(g->unlock[0].at), "\x0f\x1f\x84\0\0\0\0\0", 8);
            if (kind & 2)
                memcpy(mem + LOW(g->unlock[2].at), &step60, 4);
            memcpy(mem + LOW(g->relimit[0].at), kind & 4 ? xor6 : mov60_6, 6);
            memcpy(mem + LOW(g->relimit[1].at), kind & 4 ? xor7 : mov60, 7);
            for (int i = 2; kind >= 8 && i < 5; i++) {
                uint8_t *m = mem + LOW(g->relimit[i].at);
                memcpy(m, kind >= 16 ? "\xbe\x02\0\0\0" : "\xbe\0\0\0\0", 5);
                memcpy(m + 5, i == 4 ? "\x45\x31\xff" : "\x45\x31\xf6", 3);
                memset(m + 8, 0x90, g->relimit[i].bytes - 8);
            }
            const int limiter = kind >= 8 ? 5 : 2;
            memcpy(before, mem, sizeof mem);
            ng_limit_plan(&l, g, lrd, 1, 0, lift);
            EXPECT(l.known && l.came_lifted == 3 && l.came_limiter == limiter && l.repack == limiter + (lift ? 0 : 3));
            /* every write in turn fails, once without going in and once with: the copy is as it came again */
            for (int f = 0; f < 2 * l.sends; f++) {
                memcpy(mem, before, sizeof mem);
                int left = f / 2;
                wr_lands = f & 1, wr_fails = 0;
                int ok = 1;
                for (tried = 0; ok && tried < l.n;) { /* ng_limit_write, with the f-th write failing */
                    const struct ng_limit_place *q = &l.place[tried++];
                    if (q->send && !left--)
                        wr_fails = 1;
                    ok = !q->send || lwr(1, q->at, q->put, q->bytes) == 0;
                }
                EXPECT(!ok && ng_limit_undo(&l, tried, lwr, 1, 0) == 0 && !memcmp(mem, before, sizeof mem));
            }
            wr_fails = wr_lands = 0;
            memcpy(mem, before, sizeof mem);
            EXPECT(ng_limit_write(&l, lwr, 1, 0, &tried) && tried == l.n && as_wanted(g, lift));
        }

    /* one place lifted, the rest shipped (a half-made repack): all of it as the mode wants */
    ship(g);
    memcpy(mem + LOW(g->unlock[1].at), g->unlock[1].now, 8);
    ng_limit_plan(&l, g, lrd, 1, 0, 0);
    EXPECT(l.known && l.came_lifted == 1 && l.sends == 1 && l.repack == 1 && ng_limit_write(&l, lwr, 1, 0, &tried) &&
           as_wanted(g, 0));

    /* bytes NG does not know, a longer step than the game's, a place that cannot be read: nothing of unlock[] is
     * written in any mode; a limiter place that is neither shipped nor a constant is left alone */
    for (int kind = 0; kind < 7; kind++)
        for (int lift = 0; lift < 2; lift++) {
            ship(g);
            memcpy(mem + LOW(g->unlock[1].at), g->unlock[1].now, 8);
            if (kind == 4) /* a float far below any frame step */
                memcpy(mem + LOW(g->unlock[2].at), "\x01\x02\x03\x04", 4);
            if (kind == 5) /* the flip rate made another register's, or no rate at all */
                memcpy(mem + LOW(g->relimit[2].at), "\xbe\0\0\0\0\x45\x31\xff\x90\x90\x90\x90", 12);
            if (kind == 6)
                memcpy(mem + LOW(g->relimit[4].at), "\xbe\x3c\0\0\0\x45\x31\xff\x90\x90\x90\x90\x90", 13);
            if (kind == 0)
                memcpy(mem + LOW(g->unlock[0].at), "\xe9\x10\x20\x30\x40\x90\x90\x90", 8);
            if (kind == 1)
                memcpy(mem + LOW(g->unlock[2].at), &step20, 4);
            if (kind == 3)
                memcpy(mem + LOW(g->relimit[0].at), "\xe8\x01\x02\x03\x04\x90", 6);
            memcpy(before, mem, sizeof mem);
            rd_fails = kind == 2;
            ng_limit_plan(&l, g, lrd, 1, 0, lift);
            if (kind == 3 || kind > 4) {
                const struct ng_limiter *p = &g->relimit[kind == 3 ? 0 : kind == 5 ? 2 : 4];
                EXPECT(l.known && !l.came_limiter && ng_limit_write(&l, lwr, 1, 0, &tried) &&
                       !memcmp(mem + LOW(p->at), before + LOW(p->at), p->bytes));
                continue;
            }
            EXPECT(!l.known && !l.sends && ng_limit_write(&l, lwr, 1, 0, &tried) && !memcmp(mem, before, sizeof mem));
        }
}

static void test_send(void)
{
    struct ng_cfg want, sent;
    memset(&want, 0, sizeof want);
    memset(&sent, 0, sizeof sent);
    reset();
    /* nothing changed: nothing written */
    EXPECT(ng_send_changed(wr, 1, 0x3000, &want, &sent, sizeof sent) == 0 && writes == 0);
    /* a setting changed, its write refused once (the fence's word unread): asked again on the next tick. The old rule
     * compared with the settings before the tick and never wrote it again */
    want.sharpen = 40;
    wr_fails = 1;
    EXPECT(ng_send_changed(wr, 1, 0x3000, &want, &sent, sizeof sent) == 0 && sent.sharpen == 0);
    EXPECT(ng_send_changed(wr, 1, 0x3000, &want, &sent, sizeof sent) == 1 && sent.sharpen == 40);
    EXPECT(!memcmp(mem + 0x3000, &want, sizeof want));
    writes = 0;
    EXPECT(ng_send_changed(wr, 1, 0x3000, &want, &sent, sizeof sent) == 0 && writes == 0);
}

/* the stand-in core: answers STOPPED on the read after its stop word went in */
#define SHARED 0x8000u
static unsigned naps;
static void nap(unsigned ms)
{
    (void)ms;
    naps++;
    uint32_t stop;
    memcpy(&stop, mem + SHARED + offsetof(struct ng_shared, stop), 4);
    if (stop) {
        const uint32_t st = NG_ST_STOPPED;
        memcpy(mem + SHARED + offsetof(struct ng_shared, state), &st, 4);
    }
}

static void test_stop(void)
{
    static struct ng_shared end;
    int asked = 0;
    const uint32_t running = NG_ST_RUNNING, released = 0x1b;
    const uint64_t magic = NG_SHARED_MAGIC;
    _Static_assert(SHARED + sizeof(struct ng_shared) <= sizeof mem, "the stand-in's shared block fits");
    /* the first write of the request refused: asked again, the core stops */
    reset();
    memcpy(mem + SHARED, &magic, 8);
    memcpy(mem + SHARED + offsetof(struct ng_shared, state), &running, 4);
    memcpy(mem + SHARED + offsetof(struct ng_shared, released), &released, 4);
    wr_fails = 1;
    naps = 0;
    EXPECT(ng_stop_wait(rd, wr, 1, SHARED, 150, nap, &end, &asked) == 1 && asked && end.state == NG_ST_STOPPED &&
           end.released == released && naps == 1);
    /* never let in: not asked, no answer, every pass waited */
    reset();
    memcpy(mem + SHARED, &magic, 8);
    memcpy(mem + SHARED + offsetof(struct ng_shared, state), &running, 4);
    wr_fails = -1;
    naps = 0;
    EXPECT(ng_stop_wait(rd, wr, 1, SHARED, 150, nap, &end, &asked) == 0 && !asked && naps == 150 && end.magic == magic);
    /* the block cannot be read: no answer, nothing of it taken */
    reset();
    rd_fails = -1;
    naps = 0;
    EXPECT(ng_stop_wait(rd, wr, 1, SHARED, 150, nap, &end, &asked) == 0 && asked && end.magic == 0 && naps == 150);
    /* one read of the block refused (the first, which comes before the core's answer on the console): read again on the
     * next pass, the core's STOPPED is seen. Before, the wait ended there and the hook came out under a running core */
    reset();
    memcpy(mem + SHARED, &magic, 8);
    memcpy(mem + SHARED + offsetof(struct ng_shared, state), &running, 4);
    memcpy(mem + SHARED + offsetof(struct ng_shared, released), &released, 4);
    rd_fails = 1;
    naps = 0;
    EXPECT(ng_stop_wait(rd, wr, 1, SHARED, 150, nap, &end, &asked) == 1 && asked && end.state == NG_ST_STOPPED &&
           end.released == released && naps == 2 && writes == 1);
}

/* the probe's flip slot left UNKNOWN: the stub told to pass flips on before the slot is put back */
static void test_quiet(void)
{
    const uint32_t armed = NG_ST_ARMED;
    uint32_t state, stop;
    /* the state's write refused once, then in */
    reset();
    memcpy(mem + SHARED + offsetof(struct ng_shared, state), &armed, 4);
    wr_fails = 1;
    EXPECT(ng_stub_quiet(rd, wr, 1, SHARED) == 1);
    memcpy(&state, mem + SHARED + offsetof(struct ng_shared, state), 4);
    EXPECT(state == NG_ST_STOPPED);
    /* in, its read-back failed: read again, it is there */
    reset();
    memcpy(mem + SHARED + offsetof(struct ng_shared, state), &armed, 4);
    wr_fails = 1, wr_lands = 1;
    EXPECT(ng_stub_quiet(rd, wr, 1, SHARED) == 1 && writes == 1);
    /* the state never goes in (NG_SLOT_READS refusals): the stop asked in its place, which the stub honours when ARMED */
    reset();
    memcpy(mem + SHARED + offsetof(struct ng_shared, state), &armed, 4);
    wr_fails = NG_SLOT_READS;
    EXPECT(ng_stub_quiet(rd, wr, 1, SHARED) == 2);
    memcpy(&stop, mem + SHARED + offsetof(struct ng_shared, stop), 4);
    memcpy(&state, mem + SHARED + offsetof(struct ng_shared, state), 4);
    EXPECT(stop == 1 && state == NG_ST_ARMED);
    /* nothing goes in: said so (the old code wrote once and went on as if the stub were quiet) */
    reset();
    memcpy(mem + SHARED + offsetof(struct ng_shared, state), &armed, 4);
    wr_fails = -1;
    EXPECT(ng_stub_quiet(rd, wr, 1, SHARED) == 0 && writes == 2 * NG_SLOT_READS);
}

int main(void)
{
    test_slots();
    test_launch();
    test_limit(&ng_game_gta6);
    test_limit(&ng_game_gta6_01_003_001);
    test_send();
    test_stop();
    test_quiet();
    printf("%s undo_test\n", fails ? "FAILED" : "ok");
    return fails != 0;
}
