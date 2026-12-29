/* games/gta6/patches_003.c - patch set for Grand Theft Auto VI (PPSA01547 01.003.001).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * Ultrawide 21:9 / 32:9 hook ported from HSgod/ViceTuner (src/vt/vt_camera.c,
 * Profile 1 RVAs: site 0x0097c07c, cave 0x08ecb4e0, stack disp -0xef0).
 * Uses an immediate float multiply in the cave so no .bss SHM is required.
 */
#include <stddef.h>
#include "../../common/ng_patch.h"
#include "../../common/ng_switch.h"

/* 0x0097c07c: vmovss dword ptr [rbp - 0xef0], xmm1 (8 B) */
static const uint8_t uw_hook_was[8] = { 0xc5, 0xfa, 0x11, 0x8d, 0x10, 0xf1, 0xff, 0xff };
/* call 0x08ecb4e0 (rel32 = 0x08ecb4e0 - 0x0097c081 = 0x0854f45f); nop; nop; nop */
static const uint8_t uw_hook_now[8] = { 0xe8, 0x5f, 0xf4, 0x54, 0x08, 0x90, 0x90, 0x90 };

/* 0x08ecb4e0 (28 B): zeroed .text tail padding */
static const uint8_t uw_cave_was[28] = { 0 };
/* 0x08ecb4e0 (28 B): zeroed .text tail padding.
 * Preserves rax, xmm2, and EFLAGS:
 *   push rax; mov eax, <float>; push rax; vmulss xmm1, xmm1, [rsp];
 *   add rsp, 8; pop rax; vmovss [rbp-0xef0], xmm1; ret (26 B + 2 nop) */
static const uint8_t uw_cave_21_9[28] = {
    0x50,
    0xb8, 0xab, 0xaa, 0xaa, 0x3f,                   /* 1.3333334f (4/3) */
    0x50,
    0xc5, 0xf2, 0x59, 0x0c, 0x24,
    0x48, 0x83, 0xc4, 0x08,
    0x58,
    0xc5, 0xfa, 0x11, 0x8d, 0x10, 0xf1, 0xff, 0xff,
    0xc3,
    0x90, 0x90,
};
static const uint8_t uw_cave_32_9[28] = {
    0x50,
    0xb8, 0x00, 0x00, 0x00, 0x40,                   /* 2.0f */
    0x50,
    0xc5, 0xf2, 0x59, 0x0c, 0x24,
    0x48, 0x83, 0xc4, 0x08,
    0x58,
    0xc5, 0xfa, 0x11, 0x8d, 0x10, 0xf1, 0xff, 0xff,
    0xc3,
    0x90, 0x90,
};

static const struct ng_patch_line uw_21_9_lines[2] = {
    { 0x08ecb4e0, sizeof uw_cave_was, uw_cave_was, uw_cave_21_9 },
    { 0x0097c07c, sizeof uw_hook_was, uw_hook_was, uw_hook_now },
};
static const struct ng_patch_line uw_32_9_lines[2] = {
    { 0x08ecb4e0, sizeof uw_cave_was, uw_cave_was, uw_cave_32_9 },
    { 0x0097c07c, sizeof uw_hook_was, uw_hook_was, uw_hook_now },
};

static const struct ng_patch_def gta6_003_patches[2] = {
    { "vi-ultrawide-21-9", "Ultrawide 21:9", "HSgod (ViceTuner)", 7, 1, 2, uw_21_9_lines },
    { "vi-ultrawide-32-9", "Ultrawide 32:9", "HSgod (ViceTuner)", 7, 1, 2, uw_32_9_lines },
};

static const struct ng_patch_switch gta6_003_switches[2] = {
    { "vi_ultrawide", (uint16_t)offsetof(struct ng_cfg, vi_ultrawide), 1, "vi-ultrawide-21-9" },
    { "vi_ultrawide", (uint16_t)offsetof(struct ng_cfg, vi_ultrawide), 2, "vi-ultrawide-32-9" },
};

static void gta6_003_rules(const struct ng_patch_set *set, const struct ng_patch_env *env, struct ng_patch_plan *p)
{
    (void)set;
    if (env->cfg->vi_ultrawide == 1) p->want[0] = 1;
    else if (env->cfg->vi_ultrawide == 2) p->want[1] = 1;
}

const struct ng_patch_set ng_patch_set_gta6_003 = {
    .title_id = "PPSA01547",
    .version = "01.003.001",
    .patch = gta6_003_patches,
    .count = 2,
    .rules = gta6_003_rules,
    .sw = gta6_003_switches,
    .sw_count = 2,
    .xml_base = 0x400000,
    .xml_elf = "eboot.bin",
};
