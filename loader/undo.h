/* undo.h - what a write into the game that failed leaves there, and how NG's pieces come out of it.
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Every write into the game is read back (loader/access.h). A write whose read-back failed may have gone in all the
 * same: "not written" and "not read back" give the same answer. For a slot the game jumps through (the flip import,
 * the upscaler's entry, the controller read, the register import) that difference is a crash: a blob of NG's whose
 * slot still points at it must never be cleared. So the state of a slot is decided by what it holds, read again
 * (NG_SLOT_READS times), not by the answer of the write: one that holds the game's own value is the game's, one that
 * holds NG's blob is NG's, and one that cannot be read, or holds anything else, is taken as NG's. Its blob then stays
 * for the game's life.
 *
 * The same rule for the writes that come in pairs: the launch's memory budget and frame limit (all or none), the
 * settings the core reads (written again until one went in), the core's stop request (asked again until it went
 * in) and the stub told to pass flips on (the same). Host test: tests/host/undo_test.c.
 */
#ifndef NG_LOADER_UNDO_H
#define NG_LOADER_UNDO_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <sys/types.h>

#include "../common/ng_game.h"
#include "../common/ng_inject.h"

typedef int (*ng_undo_rd)(pid_t pid, uint64_t at, void *buf, size_t n);
typedef int (*ng_undo_wr)(pid_t pid, uint64_t at, const void *buf, size_t n);

#define NG_SLOT_READS 3

enum ng_slot_state {
    NG_SLOT_GAME,    /* the slot holds the game's own value */
    NG_SLOT_UNKNOWN, /* it cannot be read, or holds neither value: taken as NG's (its blob stays) */
    NG_SLOT_OURS,    /* it holds NG's blob */
};

/* what the slot holds now; a failed read is asked again. 0 = read */
static inline int ng_slot_read(ng_undo_rd rd, pid_t pid, uint64_t slot, uint64_t *now)
{
    for (int i = 0; i < NG_SLOT_READS; i++)
        if (rd(pid, slot, now, 8) == 0)
            return 0;
    return -1;
}

static inline enum ng_slot_state ng_slot_state(ng_undo_rd rd, pid_t pid, uint64_t slot, uint64_t blob, uint64_t original)
{
    uint64_t now = 0;
    if (ng_slot_read(rd, pid, slot, &now) != 0)
        return NG_SLOT_UNKNOWN;
    return now == original ? NG_SLOT_GAME : now == blob ? NG_SLOT_OURS : NG_SLOT_UNKNOWN;
}

/* the slot that held `original` pointed at NG's blob. The write's answer decides only when it went in; else what the
 * slot holds */
static inline enum ng_slot_state ng_slot_hook(ng_undo_rd rd, ng_undo_wr wr, pid_t pid, uint64_t slot, uint64_t blob,
                                              uint64_t original)
{
    if (wr(pid, slot, &blob, 8) == 0)
        return NG_SLOT_OURS;
    return ng_slot_state(rd, pid, slot, blob, original);
}

/* the slot given its `original` back. NG_SLOT_GAME: it holds it now (put back, or it never changed); else the blob
 * must stay: the slot still points at it, cannot be read, or holds another value (a later hook over NG's that may
 * call it). Only a slot that holds NG's blob is written */
static inline enum ng_slot_state ng_slot_unhook(ng_undo_rd rd, ng_undo_wr wr, pid_t pid, uint64_t slot, uint64_t blob,
                                                uint64_t original)
{
    const enum ng_slot_state was = ng_slot_state(rd, pid, slot, blob, original);
    if (was != NG_SLOT_OURS)
        return was;
    if (wr(pid, slot, &original, 8) == 0)
        return NG_SLOT_GAME;
    return ng_slot_state(rd, pid, slot, blob, original);
}

/* the slot given its `original` back right after ng_slot_hook left it NG_SLOT_UNKNOWN, with the game held stopped
 * since `original` was read there: nothing else can have written it, so `original` goes in whatever a read says, and
 * what the slot holds then decides */
static inline enum ng_slot_state ng_slot_back(ng_undo_rd rd, ng_undo_wr wr, pid_t pid, uint64_t slot, uint64_t blob,
                                              uint64_t original)
{
    if (wr(pid, slot, &original, 8) == 0)
        return NG_SLOT_GAME;
    return ng_slot_state(rd, pid, slot, blob, original);
}

/* The launch's changes put back after one of its writes failed (all or none): the frame limit's first `unlocked`
 * places and the memory budget's first `budget` places. Those are the places a write was sent to, the failed one
 * included (it may have gone in all the same; what goes back there was checked against the game before). Returns the
 * writes that failed */
static inline int ng_launch_undo(const struct ng_game *game, ng_undo_wr wr, pid_t pid, uint64_t base, int unlocked,
                                 int budget)
{
    int failed = 0;
    for (int i = unlocked; i-- > 0;)
        failed += wr(pid, base + game->unlock[i].at, game->unlock[i].was, game->unlock[i].bytes) != 0;
    for (int i = 0; i < budget; i++)
        failed += wr(pid, base + game->budget_at[i], &game->budget_value, 8) != 0;
    return failed;
}

/* --- the frame limit of a copy as it came (loader/inject.c, the launch stop) --- */

/* only no-operations in b[0 .. n): the encodings the assemblers' manuals list, 1 to 8 bytes long */
static inline int ng_only_nops(const uint8_t *b, uint32_t n)
{
    static const uint8_t nop[8][8] = {
        { 0x90 }, { 0x66, 0x90 }, { 0x0f, 0x1f, 0x00 }, { 0x0f, 0x1f, 0x40, 0x00 }, { 0x0f, 0x1f, 0x44, 0x00, 0x00 },
        { 0x66, 0x0f, 0x1f, 0x44, 0x00, 0x00 }, { 0x0f, 0x1f, 0x80 }, { 0x0f, 0x1f, 0x84 },
    };
    while (n) {
        uint32_t k = 0;
        for (uint32_t len = n < 8 ? n : 8; len && !k; len--)
            k = !memcmp(b, nop[len - 1], len) ? len : 0;
        if (!k)
            return 0;
        b += k, n -= k;
    }
    return 1;
}

/* The limiter's place p as a repack made it a constant. A load into eax: mov eax, imm32 or xor eax, eax, then nothing but
 * no-operations. The flip rate (shipped code of 12 or 13 bytes that ends in cmovb esi): mov esi, 0 .. 3, the shipped
 * code's own xor of the register the game uses as 0 after it, then nothing but no-operations */
static inline int ng_limit_constant(const struct ng_limiter *p, const uint8_t *b)
{
    const uint32_t n = p->bytes;
    if (n >= 12) {
        const uint8_t *zero = p->was + (n - 10); /* 45 31 xx: after mov esi, of 2 or 3 bytes */
        return b[0] == 0xbe && b[1] <= 3 && !b[2] && !b[3] && !b[4] && !memcmp(b + 5, zero, 3) && ng_only_nops(b + 8, n - 8);
    }
    if (n >= 5 && b[0] == 0xb8)
        return ng_only_nops(b + 5, n - 5);
    return n >= 2 && (b[0] == 0x31 || b[0] == 0x33) && b[1] == 0xc0 && ng_only_nops(b + 2, n - 2);
}

/* What place `p` of the profile's unlock[] holds in this copy: 0 the game's shipped bytes, 1 lifted, -1 neither. Lifted
 * is NG's own `now`; for a write of the frame step also any no-operations; and for the step itself (step 1) also another
 * float below the shipped one, as a repack for 60 FPS may have (1/60 s): shorter than the game's own, and not below NG's
 * own 1/3000 s (a smaller one is no frame step) */
static inline int ng_limit_holds(const struct ng_patch *p, int step, const uint8_t have[8])
{
    if (!memcmp(have, p->was, p->bytes))
        return 0;
    if (!memcmp(have, p->now, p->bytes) || (!step && ng_only_nops(have, p->bytes)))
        return 1;
    if (step && p->bytes == 4) {
        float now, was, least;
        memcpy(&now, have, 4);
        memcpy(&was, p->was, 4);
        memcpy(&least, p->now, 4);
        if (now > least && now < was)
            return 1;
    }
    return -1;
}

/* one place of the frame limit in the launch stop: what it held, and what goes in (send 0: nothing) */
struct ng_limit_place {
    uint32_t at, bytes;
    uint8_t had[16], put[16];
    int send;
};
#define NG_LIMIT_PLACES (4u + NG_RELIMITS)

struct ng_limit_plan {
    struct ng_limit_place place[NG_LIMIT_PLACES];
    int n;           /* places of unlock[] and relimit[] */
    int known;       /* 1 = every place of unlock[] holds bytes NG knows (shipped or lifted) */
    int came_lifted; /* places of unlock[] this copy came with lifted */
    int came_limiter; /* places of relimit[] this copy came with as a constant */
    int sends;       /* places that get a write */
    int repack;      /* of them, places a repack changed and that get the game's shipped bytes */
};

/* What the launch writes into the frame limit. lift: a mode above 30 FPS or Unlocked. A copy as shipped: lifted when
 * `lift`, else nothing is written. A repack that came lifted: with `lift` it is as NG wants it (only bytes that differ
 * from NG's own are written), without it the game's shipped bytes go back, as 30 to 60 adds its frames to a game that
 * runs at 30 FPS. All of unlock[] or none of it. relimit[]: a constant goes back to the shipped instruction in every
 * mode, as NG's modes were made with it; anything else there is left alone */
static inline void ng_limit_plan(struct ng_limit_plan *l, const struct ng_game *game, ng_undo_rd rd, pid_t pid,
                                 uint64_t base, int lift)
{
    memset(l, 0, sizeof *l);
    l->known = 1;
    int unlocks = 0;
    for (; unlocks < 4 && game->unlock[unlocks].at; unlocks++) {
        const struct ng_patch *p = &game->unlock[unlocks];
        struct ng_limit_place *q = &l->place[l->n++];
        q->at = p->at, q->bytes = p->bytes;
        const int holds = rd(pid, base + p->at, q->had, p->bytes) != 0
                              ? -1
                              : ng_limit_holds(p, game->unlock_data && p->at == game->unlock_data, q->had);
        l->known = l->known && holds >= 0;
        l->came_lifted += holds == 1;
        memcpy(q->put, lift ? p->now : p->was, p->bytes);
    }
    l->known = l->known && unlocks;
    for (int i = 0; i < unlocks; i++) {
        struct ng_limit_place *q = &l->place[i];
        q->send = l->known && (lift || l->came_lifted) && memcmp(q->had, q->put, q->bytes) != 0;
        l->sends += q->send;
        l->repack += q->send && !lift;
    }
    for (unsigned i = 0; i < NG_RELIMITS && game->relimit[i].at; i++) {
        const struct ng_limiter *p = &game->relimit[i];
        struct ng_limit_place *q = &l->place[l->n++];
        q->at = p->at, q->bytes = p->bytes;
        memcpy(q->put, p->was, p->bytes);
        q->send = rd(pid, base + p->at, q->had, p->bytes) == 0 && ng_limit_constant(p, q->had);
        l->came_limiter += q->send;
        l->sends += q->send;
        l->repack += q->send;
    }
}

/* the plan's writes, in order, up to the first that fails; *tried: the places looked at so far, the failed one included.
 * 1 = all in */
static inline int ng_limit_write(const struct ng_limit_plan *l, ng_undo_wr wr, pid_t pid, uint64_t base, int *tried)
{
    for (*tried = 0; *tried < l->n;) {
        const struct ng_limit_place *q = &l->place[(*tried)++];
        if (q->send && wr(pid, base + q->at, q->put, q->bytes) != 0)
            return 0;
    }
    return 1;
}

/* the plan's first `tried` places put back to what this copy held before (its own bytes, not the profile's: a repack's
 * stay a repack's). Returns the writes that failed */
static inline int ng_limit_undo(const struct ng_limit_plan *l, int tried, ng_undo_wr wr, pid_t pid, uint64_t base)
{
    int failed = 0;
    for (int i = tried; i-- > 0;)
        failed += l->place[i].send && wr(pid, base + l->place[i].at, l->place[i].had, l->place[i].bytes) != 0;
    return failed;
}

/* The flip slot may point at the stub, its core not wanted (loader/inject.c's probe, the game held): the stub must
 * only pass the game's flips on. The state STOPPED, written again until a write or a read says it is there; else the
 * stop request, which the stub honours in any state (core/stub.c: with nothing loaded it only says STOPPED). 1 = the
 * state is STOPPED, 2 = the stop is asked, 0 = neither went in: the core may load */
static inline int ng_stub_quiet(ng_undo_rd rd, ng_undo_wr wr, pid_t pid, uint64_t shared_at)
{
    const uint32_t stopped = NG_ST_STOPPED, one = 1;
    const uint64_t state_at = shared_at + offsetof(struct ng_shared, state), stop_at = shared_at + offsetof(struct ng_shared, stop);
    uint32_t now = 0;
    for (int i = 0; i < NG_SLOT_READS; i++)
        if (wr(pid, state_at, &stopped, sizeof stopped) == 0 || (rd(pid, state_at, &now, sizeof now) == 0 && now == stopped))
            return 1;
    for (int i = 0; i < NG_SLOT_READS; i++)
        if (wr(pid, stop_at, &one, sizeof one) == 0 || (rd(pid, stop_at, &now, sizeof now) == 0 && now == one))
            return 2;
    return 0;
}

/* `now` (n bytes) into the game at `at` when it differs from `sent`, what the game was last given. `sent` follows only
 * a write that went in: a refused one (the fence's word unread, the raw path refused for a moment) is written again
 * the next time. 1 = written */
static inline int ng_send_changed(ng_undo_wr wr, pid_t pid, uint64_t at, const void *now, void *sent, size_t n)
{
    if (!memcmp(now, sent, n) || wr(pid, at, now, n) != 0)
        return 0;
    memcpy(sent, now, n);
    return 1;
}

/* The core asked to stop (struct ng_shared stop = 1), and up to `passes` naps of 20 ms for its answer STOPPED. The
 * request is written again on each pass until it went in: one refused write would leave the core running with nobody
 * asking, its memory and its flip rate kept after the hook is out. A read of the block that fails is read again on the
 * next pass for the same reason: the core answers only some flips after the request, so the first reads come before
 * its answer, and a wait given up at one of them takes the hook out under a core that then never stops. *end: the last
 * read of the shared block that went in (zeros when none did); *asked: the request went in. 1 = the core answered
 * STOPPED */
static inline int ng_stop_wait(ng_undo_rd rd, ng_undo_wr wr, pid_t pid, uint64_t shared_at, unsigned passes,
                               void (*nap)(unsigned ms), struct ng_shared *end, int *asked)
{
    static struct ng_shared read_now;
    const uint32_t one = 1;
    memset(end, 0, sizeof *end);
    *asked = wr(pid, shared_at + offsetof(struct ng_shared, stop), &one, sizeof one) == 0;
    for (unsigned i = 0; i < passes; i++) {
        if (!*asked)
            *asked = wr(pid, shared_at + offsetof(struct ng_shared, stop), &one, sizeof one) == 0;
        nap(20);
        if (rd(pid, shared_at, &read_now, sizeof read_now) != 0)
            continue;
        memcpy(end, &read_now, sizeof read_now);
        if (read_now.state == NG_ST_STOPPED)
            return 1;
    }
    return 0;
}

#endif
