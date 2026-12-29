/* games/gta6/game_003.c - game profile: Grand Theft Auto VI (PPSA01547 01.003.001).
 * SPDX-License-Identifier: GPL-3.0-or-later
 *
 * RVAs verified against HSgod/ViceTuner (src/core/build_profile.c, Profile 1),
 * Bryce4643/Malice-Menu-and-QoL-Enhancements (MaliceLoader/source/main.c), and
 * live read-only mdbg inspection on firmware 14.23.
 *
 * `unlock`, `budget_use`, and `live` proofs are left unset until checked against
 * a stock (unpatched) 01.003.001 launch; loader refuses unverified writes.
 */
#include "../../common/ng_game.h"

const struct ng_game ng_game_gta6_003 = {
    .name = "Grand Theft Auto VI",
    .title_id = "PPSA01547",
    .version = "01.003.001",

    .flip_stub = 0x08ec7960,
    .flip_slot = 0x0a346b68,
    .image_end = 0x0e6e4000,

    /* libScePad scePadReadState (NID YndgXqQVV7c), verified via MaliceLoader + mdbg */
    .pad_stub = 0x08ec7380,
    .pad_slot = 0x0a346878,

    /* sceVideoOutRegisterBuffers2, verified via ViceTuner + mdbg */
    .register_stub = 0x08ec78d0,
    .register_slot = 0x0a346b20,
    .display_bytes = 33423360, /* 3840 x 2176 x 4 */
    .pro_check = 0x08ec7530,

    /* Upscalers: verified via ViceTuner Profile 1 + live mdbg scan (delta -0xa3420 from 01.002.001) */
    .upscaler_active = 0x0b32ed18,
    .upscaler_slot = 13,
    .upscaler = {
        { "PSSR",     0x0b32f750, 0x0a2a8530, 0x061f5780, 0 },
        { "fallback", 0x0b32f990, 0x0a2a85d0, 0x061f9980, 0xa0 },
    },

    /* 10 main pool 0x185c00000 sites (ViceTuner Profile 1, verified live) */
    .budget_at = {
        0x00806e3b, 0x00c41dd8, 0x00c42009, 0x063b8558, 0x066c1db2,
        0x083f7794, 0x083f7b84, 0x084b84b4, 0x08a6d8cc, 0x08a6df48,
    },
    .budget_value = 0x185c00000ull,
    .budget_lowered = 0x145c00000ull,

    .step_count = { 0x0e68bc40, 0x8, 0x808 + 0x614 },
    .flip_interval = 0x0e2db954,

    .pad_lo = 0x08ec9300,
    .pad_hi = 0x08ecc000,
    .pad_known = {
        { 0x08ecb400, 160 }, /* ViceTuner: timecycle cave */
        { 0x08ecb4b0, 45 },  /* ViceTuner: camera FOV cave */
        { 0x08ecb4e0, 28 },  /* ViceTuner / NG 01.003.001: ultrawide aspect cave */
    },

    .shared_at = 0x0dba2000,
    .shared_bytes = 0x1000,
    .other_fg_at = 0x0dba3000,
    .other_fg_bytes = 0x1000,

    /* 4K RGBA8 UI layer descriptor signature (same format as 01.002.001) */
    .ui_mask = { 0, 0xffffff00u, ~0u, ~0u, ~0u, ~0u, ~0u, 0 },
    .ui_value = { 0, 0xc3800000u, 0x021bc3bfu, 0x91b00facu, 0, 0x00700000u, 0x006b0000u, 0 },
    .ui_meta = 0x1fe0000u,
    .ui_bytes = 0x1fe0000u,
};
