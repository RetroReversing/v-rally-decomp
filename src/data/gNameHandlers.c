#include "common.h"

extern void hud_spawn_sprites();
extern void func_8003946C();
extern void hud_spawn_position_icons();
extern void layout_slot_sprites();
extern void add_record_widgets();
extern void func_8003C0CC();
extern void hud_update_slots();
extern void func_8003E628();
extern void hud_build_slot_sprites();
extern void draw_race_position_sprites();
extern void func_8003F834();
extern void hud_spawn_sprite_row();
extern u8 D_800A4B50[];
extern u8 D_800A4B5C[];
extern u8 D_800A4B6C[];
extern u8 D_800A4B78[];
extern u8 D_800A4B84[];
extern u8 D_800A4B90[];
extern u8 D_800A4B9C[];
extern u8 D_800A4BA8[];
extern u8 D_800A4BB4[];
extern u8 D_800A4BC0[];
extern u8 D_800A4BCC[];
extern u8 D_800A4BD8[];
struct { void *f_000; void *f_004; s32 f_008; } gNameHandlers[13] = { { &D_800A4BD8, func_8003946C, 5 }, { &D_800A4BCC, hud_spawn_position_icons, 5 }, { &D_800A4BC0, draw_race_position_sprites, 8 }, { &D_800A4BB4, hud_update_slots, 2 }, { &D_800A4BA8, func_8003E628, 2 }, { &D_800A4B9C, func_8003C0CC, 4 }, { &D_800A4B90, func_8003F834, 15 }, { &D_800A4B84, add_record_widgets, 5 }, { &D_800A4B78, hud_spawn_sprites, 5 }, { &D_800A4B6C, layout_slot_sprites, 5 }, { &D_800A4B5C, hud_spawn_sprite_row, 5 }, { &D_800A4B50, hud_build_slot_sprites, 5 }, { 0, 0, 0 } };
