#include "common.h"

/* Updates each active vehicle and applies wheel and contact forces. */
#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))
#define M2C_ERROR(desc) (0)
#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 angle_atan2_thunk(s32, s32);
s32 applyDeadZoneScale(s32, s32, s32, s32, s32);
s32 cos_q12(s32);
void cross_product(s32 *, s32 *, s32 *);
void draw_line_group(void *);
void carResetState(void *);
void objAccumulateStep(void *, void *, s32 *);
void vec3LinearBlend(void *, void *, s32, s32, void *);
void vec3Cross(void *, s32 *, s32 *);
s32 getCounterValue(void *);
void *mat3_copy_transposed(void *, void *);
s32 *mat3_mul_vec3_q12(void *, s32 *, s32 *);
s16 *mat3x3FromEuler(s16 *, void *);
s32 vec3_normalize_fixed(s32 *, s32 *);
extern u8 D_8009D6D0[];
extern u8 D_8009DC80[];
extern s32 gWeatherParam;
extern s32 gPadFlags;
extern s32 gSnapIndex;
extern u8 gStreamState[];

static inline s32 wheel_bound(s32 value, s32 bound)
{
    if (bound < value) return bound;
    if (value < -bound) return -bound;
    return value;
}

static inline s32 force_under_limit(s32 low, s32 high)
{
    return low < high;
}

typedef struct RallyVec3 { s32 x, y, z; } RallyVec3;

typedef struct RallyRoadMaterial {
    s32 normal_stiffness;
    s32 damping;
    s32 lateral_force;
    s32 friction;
    s32 steering_limit;
    s32 dead_zone;
    s32 field18;
} RallyRoadMaterial;

static inline void scale_floor_q12(s32 *dest, const s32 *vec, s32 factor)
{
    s32 x = factor * vec[0];
    s32 y = factor * vec[1];
    s32 z = factor * vec[2];
    dest[0] = x >> 12;
    dest[1] = y >> 12;
    dest[2] = z >> 12;
}

static inline s32 limit_exceeded(s32 a, s32 b)
{
    return a < b;
}

static inline u8 lookup(const u8 *base, s32 y, s32 x) { return (base + y * 0x81)[x]; }

static inline s32 wheel_diff(s32 value) { return value >> 4; }

static inline s32 weighted_history(s32 weight, const s32 *record) { return weight * ((s32) ((u32) record[2] << 4)); }

#define WHEEL_ADDRESS(base, offset) ((void *) ((AddrWord) (offset) + (AddrWord) (base)))

static inline void *offset_pointer(s32 offset, void *base) { return (void *) ((AddrWord) offset + (AddrWord) base); }

static inline s16 normalize_halfword(s32 value)
{
    value = (u32)value << 16;
    value = (s32)value >> 16;
    return value;
}

static inline s32 spring_force(s32 k, s32 force) { return (s32) -(force * k) >> 6; }


void func_80024D60(void *arg0) {
    struct {
        s16 sp18[16];
        s16 sp38[16];
        s16 sp58[16];
        s16 sp78[16];
        s16 stack_angles[3];
        u16 angles_padding;
        s32 stack_A0[4];
        s32 stack_B0[4];
        s32 stack_C0[4];
        s32 stack_D0[4];
        s32 stack_E0[4];
        s32 stack_F0[4];
        s32 stack_100[4];
        s32 stack_110[4];
        s32 wheel_weights[4];
    } stack;
    s32 sp134;
    s32 sp13C;
    s32 sp144;
    s32 sp14C;
    s32 sp154;
    s32 sp15C;
    s32 sp164;
    u8 *late_points;
    s32 contact_count;
    s32 sp16C;
    s32 sp174;
    s32 sp17C;
    s32 sp184;
    s32 sp18C;
    s32 sp194;
    s32 *sp19C;
    s32 *sp1A4;
    void *sp1AC;
    s32 *sp1B4;
    s32 *sp1BC;
    s32 *sp1C4;
    s32 *sp1CC;
    u8 *sp1D4;
    u8 *var_a0_2;
    u8 *var_v1;
    u8 *var_v1_2;
    u8 *var_v1_3;
    s16 temp_v0_19;
    s16 temp_v0_20;
    s16 temp_v0_21;
    s32 *temp_v1_21;
    s32 *var_a2_3;
    s32 *var_a2_5;
    s32 temp_a0_12;
    s32 temp_a0_16;
    s32 temp_a0_17;
    s32 temp_a0_18;
    s32 temp_a0_2;
    s32 temp_a0_3;
    s32 temp_a0_5;
    s32 temp_a0_6;
    s32 temp_a1;
    s32 temp_a1_3;
    s32 temp_a1_5;
    s32 temp_a1_6;
    s32 temp_a2_2;
    s32 temp_a2_3;
    s32 temp_a2_5;
    s32 temp_a3_2;
    s32 temp_a3_5;
    s32 scaled_wheel_force;
    s32 temp_a3_6;
    s32 temp_lo;
    s32 temp_s0_3;
    s32 temp_s2_2;
    s32 temp_s3_3;
    s32 temp_s7;
    s32 temp_t0;
    s32 temp_t1_2;
    s32 temp_v0;
    s32 temp_v0_11;
    s32 temp_v0_13;
    s32 temp_v0_14;
    s32 temp_v0_15;
    void *late_material_state;
    s32 temp_v0_17;
    s32 temp_v0_4;
    s32 temp_v0_5;
    s32 temp_v0_6;
    s32 temp_v0_7;
    s32 temp_v0_8;
    s32 temp_v0_9;
    s32 temp_v1;
    s32 temp_v1_11;
    s32 temp_v1_16;
    s32 temp_v1_20;
    s32 temp_v1_24;
    s32 temp_v1_25;
    s32 temp_v1_26;
    s32 temp_v1_27;
    s32 temp_v1_2;
    s32 temp_v1_5;
    s32 temp_v1_6;
    s32 temp_v1_7;
    s32 temp_v1_9;
    s32 var_a0_10;
    s32 var_a0_11;
    s32 var_a0_3;
    s32 var_a0_5;
    s32 var_a0_7;
    s32 var_a0_8;
    s32 var_a0_9;
    s32 var_a1_3;
    s32 var_a1_7;
    union { s32 sum; void *profile; } var_a2;
    s32 var_a2_4;
    s32 var_a3;
    s32 var_s0;
    s32 var_s2;
    s32 var_s2_2;
    s32 var_s2_4;
    s32 var_s3;
    s32 var_s4;
    s32 var_s5;
    s32 var_s5_2;
    s32 var_s7;
    s32 var_t0;
    s32 var_t4;
    s32 var_v0_2;
    s32 var_v0_3;
    s32 var_v0_4;
    s32 var_v0_5;
    s32 velocity_x;
    s32 var_v0_6;
    s32 var_v0_7;
    s32 var_v0_8;
    s32 var_v0_9;
    u32 temp_s0;
    u8 temp_a1_2;
    void *temp_a0;
    void *temp_a0_10;
    void *temp_a0_11;
    void *temp_a0_13;
    union { void *traction; s32 correction; } wheel_secondary;
    void *temp_a0_15;
    void *temp_a0_19;
    void *temp_a0_20;
    void *temp_a0_4;
    void *temp_a0_7;
    void *temp_a0_8;
    void *temp_a0_9;
    void *temp_a1_4;
    void *temp_s0_5;
    union { s32 difference; void *ptr; } temp_s2;
    union { u8 *record; s32 offset; } wheel_context;
    void *temp_s6;
    void *temp_s6_2;
    void *temp_t1;
    void *temp_t2;
    void *temp_v0_10;
    void *temp_v0_12;
    void *temp_v0_16;
    void *temp_v0_18;
    void *temp_v0_2;
    void *temp_v0_3;
    void *temp_v1_10;
    void *temp_v1_12;
    void *temp_v1_14;
    void *temp_v1_15;
    void *temp_v1_17;
    void *temp_v1_18;
    void *temp_v1_19;
    void *temp_v1_22;
    void *temp_v1_23;
    void *temp_v1_28;
    void *temp_v1_3;
    void *temp_v1_4;
    void *temp_v1_8;
    void *var_a0;
    u8 *var_a1;
    void *var_s1;


    sp174 = 0;
    sp17C = 0;
    var_s1 = *(void **)arg0;
    sp184 = 0;
    sp18C = 0;
    if (var_s1 != NULL) {
        do {
            sp1D4 = (u8 *)&stack;
            sp19C = stack.stack_D0;
            sp1A4 = stack.stack_C0;
            sp1AC = stack.sp78;
            sp1B4 = stack.stack_F0;
            sp1C4 = stack.stack_B0;
            sp1BC = stack.stack_E0;
        } while (0);
        var_a2.sum = 0;
        do {
            var_s7 = 0;
            var_a1 = M2C_FIELD(var_s1, void **, 0x80);
            var_a0 = M2C_FIELD(var_s1, void **, 0x8C);
            do {
                temp_v1 = M2C_FIELD(var_a1, s32 *, 0x1F4);
                var_a1 += 0x14;
                temp_v0 = M2C_FIELD(var_a0, s32 *, 0xB4);
                var_a0 += 0x14;
                var_s7 += 1;
                temp_s2.difference = temp_v0 - temp_v1;
                var_a2.sum += temp_s2.difference;
            } while (var_s7 < 4);
            {
                do { var_a2.sum /= 4; } while (0);
                if (var_a2.sum >= 0x3E9) {
                    carResetState(var_s1);
                }
            }
            if (M2C_FIELD(gStreamState, s32 *, 0x8112) != 0) {
                draw_line_group(var_s1);
            }
            temp_v0_2 = M2C_FIELD(var_s1, void **, 0x58);
            M2C_FIELD(temp_v0_2, s32 *, 0x5C) = 0;
            M2C_FIELD(temp_v0_2, s32 *, 0x60) = 0;
            M2C_FIELD(temp_v0_2, s32 *, 0x64) = 0;
            temp_v0_3 = M2C_FIELD(var_s1, void **, 0x58);
            M2C_FIELD(temp_v0_3, s32 *, 0x70) = 0;
            M2C_FIELD(temp_v0_3, s32 *, 0x74) = 0;
            M2C_FIELD(temp_v0_3, s32 *, 0x78) = 0;
            stack.stack_B0[0] = 0;
            stack.stack_B0[1] = 0;
            stack.stack_B0[2] = 0;
            mat3_copy_transposed(M2C_FIELD(var_s1, void **, 0x5C) + 0x40, stack.sp18);
            temp_t2 = M2C_FIELD(var_s1, void **, 0x7C);
            temp_t1 = M2C_FIELD(var_s1, void **, 0x4C);
            temp_s2.ptr = M2C_FIELD(var_s1, void **, 0x48);
            var_t0 = M2C_FIELD(temp_t1, s32 *, 4);
            if ((M2C_FIELD(temp_t2, s32 *, 0x2C) == 0) &&
                (M2C_FIELD(temp_s2.ptr, s32 *, 0x10) == 0) &&
                (temp_a0 = M2C_FIELD(var_s1, void **, 0x54),
                 temp_a1 = M2C_FIELD(temp_a0, s32 *, 0),
                 temp_a1 >= 0)) {
                temp_v1_2 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x80), s32 *, 0x350);
                switch (temp_v1_2) {                /* irregular */
                case 0:
                    temp_a2_2 = (s32) (M2C_FIELD(temp_a0, s32 *, 4) - temp_a1) >> 4;
                    {
                        s32 needs_high_clip = limit_exceeded(0x64, temp_a2_2);
                        if (needs_high_clip != 0) {
                            sp174 = 0x64;
                        } else {
                            sp174 = temp_a2_2;
                            if (temp_a2_2 < -0x64) {
                                sp174 = -0x64;
                            }
                        }
                    }
                    sp184 = 0x40;
                    sp18C = 1;
                    break;
                case 1:
                    temp_a0_2 = (s32) (M2C_FIELD(temp_a0, s32 *, 0xC) - M2C_FIELD(temp_a0, s32 *, 8)) >> 4;
                    {
                        s32 needs_high_clip = limit_exceeded(0x64, temp_a0_2);
                        if (needs_high_clip != 0) {
                            sp17C = 0x64;
                        } else {
                            sp17C = temp_a0_2;
                            if (temp_a0_2 < -0x64) {
                                sp17C = -0x64;
                            }
                        }
                    }
                    sp184 = -0x40;
                    sp18C = 1;
                    break;
                case 2:
                    temp_a2_3 = (s32) (M2C_FIELD(temp_a0, s32 *, 4) - temp_a1) >> 4;
                    {
                        s32 needs_high_clip = limit_exceeded(0x32, temp_a2_3);
                        if (needs_high_clip != 0) {
                            sp174 = 0x32;
                        } else {
                            sp174 = temp_a2_3;
                            if (temp_a2_3 < -0x32) {
                                sp174 = -0x32;
                            }
                        }
                    }
                    temp_v1_3 = M2C_FIELD(var_s1, void **, 0x54);
                    temp_v0_5 = wheel_diff((s32) (M2C_FIELD(temp_v1_3, s32 *, 0xC) - M2C_FIELD(temp_v1_3, s32 *, 8)));
                    {
                        s32 needs_high_clip = limit_exceeded(0x32, temp_v0_5);
                        if (needs_high_clip != 0) {
                            sp17C = 0x32;
                        } else {
                            sp17C = temp_v0_5;
                            if (temp_v0_5 < -0x32) {
                                sp17C = -0x32;
                            }
                        }
                    }
                    temp_v1_4 = M2C_FIELD(var_s1, void **, 0x54);
                    temp_v0_6 = wheel_diff((s32) ((M2C_FIELD(temp_v1_4, s32 *, 8) + M2C_FIELD(temp_v1_4, s32 *, 0xC)) - (M2C_FIELD(temp_v1_4, s32 *, 0) + M2C_FIELD(temp_v1_4, s32 *, 4))));
                    {
                        s32 needs_high_clip = limit_exceeded(0x19, temp_v0_6);
                        if (needs_high_clip != 0) {
                            sp184 = 0x19;
                        } else {
                            sp184 = temp_v0_6;
                            if (temp_v0_6 < -0x19) {
                                sp184 = -0x19;
                            }
                        }
                    }
                    sp18C = 2;
                    break;
                }
                stack.wheel_weights[0] = (sp174 + 0x80) * (0x40 + sp184);
                stack.wheel_weights[1] = (0x80 - sp174) * (0x40 + sp184);
                stack.wheel_weights[2] = (sp17C + 0x80) * (0x40 - sp184);
                stack.wheel_weights[3] = (0x80 - sp17C) * (0x40 - sp184);
            } else {
                var_s7 = 0;
                var_a0_2 = sp1D4;
                do {
                    temp_v0_4 = M2C_FIELD(((var_s7 * 4) + M2C_FIELD(var_s1, void **, 0x80)), s32 *, 0x354);
                    var_s7 += 1;
                    M2C_FIELD(var_a0_2, s32 *, 0x108) = temp_v0_4;
                    var_a0_2 += 4;
                } while (var_s7 < 4);
                sp18C = 1;
                if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x80), s32 *, 0x350) == 2) {
                    sp18C = 2;
                }
            }
            if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x7C), s32 *, 0x2C) != 0) {
                var_s7 = 0;
                var_a3 = 0;
                if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x80), s32 *, 0x350) != 0) {
                    stack.wheel_weights[2] = 0;
                    stack.wheel_weights[3] = 0;
                    do { var_a3 = 0; } while (0);
                    goto block_59;
                }
            } else {
                var_a3 = 0;
block_59:
                var_s7 = 0;
            }
            var_a1 = sp1D4;
            do {
                temp_a0_3 = M2C_FIELD(var_a1, s32 *, 0x108);
                if (temp_a0_3 != 0) {
                    temp_v1_5 = var_s7 * 4;
                    var_a3 += *(s32 *) offset_pointer(temp_v1_5, M2C_FIELD(var_s1, void **, 0x54));
                } else {
                    temp_v1_5 = var_s7 * 4;
                }
                var_s7 += 1;
                M2C_FIELD(offset_pointer(temp_v1_5, M2C_FIELD(var_s1, void **, 0x80)), s32 *, 0x354) = temp_a0_3;
                var_a1 += 4;
            } while (var_s7 < 4);
            var_a2.profile = M2C_FIELD(var_s1, void **, 0x50);
            var_a1_3 = M2C_FIELD(var_a2.profile, s32 *, 0);
            var_s3 = (s32) (M2C_FIELD(temp_t2, s32 *, var_a1_3 * 4) * (0x84 - (M2C_FIELD(var_a2.profile, s32 *, 0xC) * 8))) >> 7;
            var_s3 = (s32) (var_s3 * 0x130) >> 8;
            var_a3 >>= sp18C;
            if ((var_a1_3 != 1) && (M2C_FIELD(var_a2.profile, s32 *, 8) < 6)) {
                var_a1_3 = M2C_FIELD(temp_s2.ptr, s32 *, 0x18);
                if (var_a1_3 == 0) {
                    var_t0 = (s32) (var_a3 * var_s3) >> 7;
                } else {
                    temp_lo = (0xFF - var_a1_3) * (var_t0 - ((s32) (var_a3 * var_s3) >> 7));
                    var_t0 += ((s32) (((weighted_history(var_a1_3, temp_t1)) - ((s32) (temp_lo & ((s32) ~temp_lo >> 0x1F)) >> 3)) - 0x32) >> 8);
                }
            } else {
                {
                    s32 raw = M2C_FIELD(temp_t1, s32 *, 8);
                    s32 adjusted = var_t0 - 0x32;
                    var_t0 = adjusted + raw * 0x10;
                }
            }
            if ((var_t0 == 0) && (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0) < 0x12C) && ((u16) M2C_FIELD(M2C_FIELD(gStreamState, void **, 0x32F2), u16 *, 0x16) >= 2U)) {
                M2C_FIELD(M2C_FIELD(var_s1, void **, 0x4C), s32 *, 0) = 0;
            }
            temp_a0_4 = M2C_FIELD(var_s1, void **, 0x78);
            temp_v1_6 = M2C_FIELD(temp_a0_4, s32 *, 4);
            if (temp_v1_6 < var_t0) {
                var_t0 = temp_v1_6;
            }
            temp_v1_7 = M2C_FIELD(temp_a0_4, s32 *, 0);
            if (var_t0 < temp_v1_7) {
                var_t0 = temp_v1_7;
            }
            temp_t1_2 = M2C_FIELD(temp_t1, s32 *, 8);
            sp134 = temp_t1_2;
            temp_v1_8 = M2C_FIELD(var_s1, void **, 0x4C);
            var_t0 &= -(M2C_FIELD(temp_v1_8, s32 *, 0) >= 2);
            M2C_FIELD(temp_v1_8, s32 *, 4) = var_t0;
            stack.stack_angles[0] = 0;
            sp134 = (s32) (temp_t1_2 * var_s3 * 0x1B) >> 0xD;
            if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x48), s32 *, 0) == 5) {
                temp_a0_5 = M2C_FIELD(temp_s2.ptr, s32 *, 0x14);
                if (temp_a0_5 > 0) {
                    stack.stack_angles[1] = (s16) ((s32) (0x1000 - cos_q12(temp_a0_5 * 8)) >> 3);
                } else {
                    var_v0_2 = (s32) (cos_q12(temp_a0_5 * 8) - 0x1000) >> 3;
                    goto block_91;
                }
            } else {
                if ((u32) ((u16)normalize_halfword(getCounterValue(var_s1))) < 0x3CU) {
                    temp_v1_9 = M2C_FIELD(temp_s2.ptr, s32 *, 0x14);
                    var_v0_3 = temp_v1_9 >= 0 ? temp_v1_9 : (s32) (0U - (u32) temp_v1_9);
                    if (var_v0_3 >= 0x7E) {
                        var_v0_2 = 0x1FC;
                        if (temp_v1_9 <= 0) {
                            var_v0_2 = -0x1FC;
                        }
                    } else {
                        goto block_88;
                    }
                } else {
block_88:
                    temp_a0_6 = M2C_FIELD(temp_s2.ptr, s32 *, 0x14);
                    temp_a1_2 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x48), u8 *, 0x33);
                    if (temp_a0_6 > 0) {
                        var_v0_2 = lookup(gStreamState + 0x5BAA, temp_a1_2, temp_a0_6) * 4;
                    } else {
                        var_v0_2 = (-(s32) lookup(gStreamState + 0x5BAA, temp_a1_2, -temp_a0_6)) * 4;
                    }
                }
block_91:
                stack.stack_angles[1] = normalize_halfword(var_v0_2);
            }
            M2C_FIELD(M2C_FIELD(var_s1, void **, 0x88), s32 *, 0x70) = (s32) stack.stack_angles[1];
            stack.stack_angles[2] = 0;
            mat3x3FromEuler(stack.stack_angles, stack.sp38);
            mat3_copy_transposed(stack.sp38, stack.sp58);
            sp16C = 0;
            if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x50), s32 *, 4) & 2) {
                sp14C = 0;
            } else if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x7C), s32 *, 0x2C) != 0) {
                sp14C = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x84), s32 *, 0x40);
            } else {
                sp14C = (s32) ((0x1000 - cos_q12(M2C_FIELD(temp_s2.ptr, s32 *, 0x10) * 4)) * M2C_FIELD(M2C_FIELD(var_s1, void **, 0x84), s32 *, 0x40)) >> 0xC;
            }
            mat3_mul_vec3_q12(stack.sp18, M2C_FIELD(var_s1, void **, 0x58) + 0x20, sp19C);
            temp_v0_9 = stack.stack_D0[2] >> 6;
            sp144 = temp_v0_9;
            temp_a0_7 = M2C_FIELD(var_s1, void **, 0x80) + 0x374;
            vec3LinearBlend(temp_a0_7, temp_a0_7, 0, (s32) (temp_v0_9 * temp_v0_9) >> 0x14, sp1A4);
            temp_v0_10 = M2C_FIELD(var_s1, void **, 0x58);
            *(RallyVec3 *) stack.stack_D0 = M2C_FIELD(temp_v0_10, RallyVec3 *, 0x48);
            stack.stack_D0[2] = 0;
            objAccumulateStep(var_s1, sp19C, sp1A4);
            {
                s32 sp1EC;
                s32 sp1F4;
                s32 sp1FC;
                var_s7 = 0;
                sp1F4 = 0;
                var_s5 = 0;
                sp1FC = 0;
                sp194 = (s32) M2C_FIELD(((M2C_FIELD(M2C_FIELD(var_s1, void **, 0x54), s32 *, 0x50) * 0x2C4) + M2C_FIELD(gStreamState, u8 **, 0x103AA)), u16 *, 0x14);
                do {
                    temp_v1_10 = M2C_FIELD(var_s1, void **, 0x80);
                    wheel_context.record = M2C_FIELD(var_s1, void **, 0x88) + (sp1F4 + 0x18);
                    temp_v1_11 = M2C_FIELD(temp_v1_10, s32 *, 4) + ((s32) M2C_FIELD(WHEEL_ADDRESS(temp_v1_10, var_s5), s32 *, 0x310) >> 4);
                    M2C_FIELD(wheel_context.record, s32 *, 4) = temp_v1_11;
                    temp_v0_11 = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x80), s32 *, 8);
                    if (temp_v1_11 < temp_v0_11) {
                        M2C_FIELD(wheel_context.record, s32 *, 4) = temp_v0_11;
                    }
                    arg0 = M2C_FIELD(var_s1, void **, 0x8C) + ((var_s7 << 5) + 0x30);
                    mat3_copy_transposed(arg0, sp1AC);
                    stack.stack_A0[0] = (s32) (M2C_FIELD(offset_pointer(sp1F4, M2C_FIELD(var_s1, void **, 0x80)), s32 *, 0x100) * 0x32) >> 0xA;
                    stack.stack_A0[1] = (s32) (M2C_FIELD(offset_pointer(sp1F4, M2C_FIELD(var_s1, void **, 0x80)), s32 *, 0x104) * 0x32) >> 0xA;
                    stack.stack_A0[2] = (s32) (M2C_FIELD(offset_pointer(sp1F4, M2C_FIELD(var_s1, void **, 0x80)), s32 *, 0x108) * 0x32) >> 0xA;
                    cross_product(M2C_FIELD(var_s1, void **, 0x58) + 0xAC, stack.stack_A0, sp1B4);
                    stack.stack_F0[0] += M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x20);
                    stack.stack_F0[1] += M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x24);
                    stack.stack_F0[2] += M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x28);
                    temp_v1_12 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), var_s5);
                    sp13C = sp134;
                    if (M2C_FIELD(temp_v1_12, s32 *, 0x310) < -0x1F4) {
                        M2C_FIELD(temp_v1_12, s32 *, 0x310) = -0x1F4;
                    }
                    temp_v0_12 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), var_s5);
                    sp154 = spring_force(M2C_FIELD(temp_v0_12, s32 *, 0x330), M2C_FIELD(temp_v0_12, s32 *, 0x310));
                    mat3_mul_vec3_q12(sp1AC, sp1B4, sp19C);
                    var_s2 = stack.stack_D0[1];
                    mat3_mul_vec3_q12(stack.sp18, sp1B4, sp19C);
                    {
                        u32 raw_flags;
                        temp_v1_10 = M2C_FIELD(var_s1, void **, 0x64);
                        raw_flags = M2C_FIELD(temp_v1_10, u32 *, 4);
                        do { do { do { do { do { do { var_s3 = M2C_FIELD(temp_v1_10, u8 *, 0xB); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                        temp_s0 = raw_flags >> 1;
                    }
                    if (var_s7 < 2) {
                        mat3_mul_vec3_q12(stack.sp58, sp19C, sp1B4);
                        stack.stack_E0[0] = -(temp_s0 & 0xFF);
                        stack.stack_E0[1] = M2C_FIELD(wheel_context.record, s32 *, 4) + (var_s3 & 0xFF);
                        stack.stack_E0[2] = 0;
                        mat3_mul_vec3_q12(stack.sp38, stack.stack_E0, M2C_FIELD(var_s1, void **, 0x64) + (sp1FC + 0x8C));
                        temp_v1_14 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC);
                        M2C_FIELD(temp_v1_14, s32 *, 0xA0) = (s32) -M2C_FIELD(temp_v1_14, s32 *, 0x8C);
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC), s32 *, 0xA4) = (s32) (M2C_FIELD(wheel_context.record, s32 *, 4) + (var_s3 & 0xFF));
                        temp_v1_15 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC);
                        M2C_FIELD(temp_v1_15, s32 *, 0xA8) = (s32) -M2C_FIELD(temp_v1_15, s32 *, 0x94);
                        temp_a0_8 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC);
                        M2C_FIELD(temp_a0_8, s32 *, 0x8C) = (s32) (M2C_FIELD(temp_a0_8, s32 *, 0x8C) + M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x10));
                        temp_a0_9 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC);
                        M2C_FIELD(temp_a0_9, s32 *, 0x94) = (s32) (M2C_FIELD(temp_a0_9, s32 *, 0x94) + M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x18));
                        temp_a0_10 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC);
                        M2C_FIELD(temp_a0_10, s32 *, 0xA0) = (s32) (M2C_FIELD(temp_a0_10, s32 *, 0xA0) + M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x10));
                        temp_a0_11 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC);
                        M2C_FIELD(temp_a0_11, s32 *, 0xA8) = (s32) (M2C_FIELD(temp_a0_11, s32 *, 0xA8) + M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x18));
                    } else {
                        *(RallyVec3 *) stack.stack_F0 = *(RallyVec3 *) stack.stack_D0;
                        temp_a1_3 = temp_s0 & 0xFF;
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC), s32 *, 0x8C) = (s32) (M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x10) - temp_a1_3);
                        temp_a0_12 = var_s3 & 0xFF;
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC), s32 *, 0x90) = (s32) (M2C_FIELD(wheel_context.record, s32 *, 4) + temp_a0_12);
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC), s32 *, 0x94) = (s32) M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x18);
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC), s32 *, 0xA0) = (s32) (M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x10) + temp_a1_3);
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC), s32 *, 0xA4) = (s32) (M2C_FIELD(wheel_context.record, s32 *, 4) + temp_a0_12);
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), sp1FC), s32 *, 0xA8) = (s32) M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x18);
                    }
                    *(RallyVec3 *) stack.stack_110 = *(RallyVec3 *) stack.stack_F0;
                    stack.stack_100[0] = 0x1000;
                    stack.stack_100[1] = 0;
                    stack.stack_100[2] = 0;
                    stack.stack_F0[0] = stack.stack_F0[0] >> 4;
                    stack.stack_F0[1] = stack.stack_F0[1] >> 4;
                    stack.stack_F0[2] = stack.stack_F0[2] >> 4;
                    if (var_s7 < 2) {
                        mat3_mul_vec3_q12(stack.sp38, stack.stack_100, stack.stack_D0);
                    } else {
                        *(RallyVec3 *) stack.stack_D0 = *(RallyVec3 *) stack.stack_100;
                    }
                    mat3_mul_vec3_q12(M2C_FIELD(var_s1, void **, 0x5C) + 0x40, sp19C, sp1BC);
                    mat3_mul_vec3_q12(stack.sp78, sp1BC, sp19C);
                    stack.stack_D0[1] = 0;
                    mat3_mul_vec3_q12(arg0, sp19C, sp1BC);
                    mat3_mul_vec3_q12(stack.sp18, sp1BC, sp19C);
                    stack.stack_D0[2] = 0;
                    vec3_normalize_fixed(sp19C, stack.stack_100);
                    if (M2C_FIELD(M2C_FIELD(gStreamState, void **, 0x32F2), u16 *, 0x50) != 0) {
                        M2C_FIELD(M2C_FIELD(var_s1, void **, 0x5C), s32 *, 0x64) = (s32) ((s32) (stack.stack_F0[2] * 0x27C) >> 0xA);
                    } else {
                        M2C_FIELD(M2C_FIELD(var_s1, void **, 0x5C), s32 *, 0x64) = stack.stack_F0[2];
                    }
                    temp_a0_13 = M2C_FIELD(var_s1, void **, 0x5C);
                    M2C_FIELD(temp_a0_13, s32 *, 0x68) = (s32) ((s32) (M2C_FIELD(temp_a0_13, s32 *, 0x64) * 0x12) >> 0xA);
                    M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0) = stack.stack_F0[2];
                    if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x7C), s32 *, 0x2C) != 0) {
                        var_s3 = (var_s7 >= 2) << 0xC;
                    } else {
                        var_s3 = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), var_s5), s32 *, 0x364);
                    }
                    temp_a1_4 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), var_s5);
                    if (M2C_FIELD(temp_a1_4, s32 *, 0x310) < 0) {
                        if (sp194 != 0) {
                            temp_s6 = ((RallyRoadMaterial *) D_8009DC80) + 2 * (M2C_FIELD(temp_a1_4, s32 *, 0x320) + gWeatherParam) + M2C_FIELD(temp_a1_4, s32 *, 0x2E0);
                        } else {
                            temp_s6 = ((RallyRoadMaterial *) D_8009D6D0) + 2 * (M2C_FIELD(temp_a1_4, s32 *, 0x320) + gWeatherParam) + M2C_FIELD(temp_a1_4, s32 *, 0x2E0);
                        }
                        stack.stack_B0[0] = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x10) << 5;
                        stack.stack_B0[2] = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), sp1F4), s32 *, 0x18) << 5;
                        if (var_s2 < 0) {
                            var_s2 = sp154 - ((s32) (var_s2 * M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), var_s5), s32 *, 0x340)) >> 0xA);
                        } else {
                            {
                                u32 gain = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), var_s5), s32 *, 0x340);
                                var_s2 = sp154 - ((s32) (var_s2 * ((gain << 1) + gain)) >> 0xC);
                            }
                        }
                        stack.stack_E0[0] = (s32) M2C_FIELD(arg0, s16 *, 2);
                        stack.stack_E0[1] = (s32) M2C_FIELD(arg0, s16 *, 8);
                        stack.stack_E0[2] = (s32) M2C_FIELD(arg0, s16 *, 0xE);
                        mat3_mul_vec3_q12(stack.sp18, stack.stack_E0, stack.stack_D0);
                        scale_floor_q12(stack.stack_C0, stack.stack_D0, var_s2);
                        var_s2 = -angle_atan2_thunk(stack.stack_D0[1], stack.stack_D0[0]);
                        if ((u32) (var_s2 - 0x300) >= 0x201U) {
                            var_s0 = 0;
                            stack.stack_B0[1] = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x4C);
                        } else {
                            temp_s0_3 = (s32) (cos_q12((var_s2 - 0x400) * 4) * (((RallyRoadMaterial *) temp_s6)->friction + M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5), s32 *, 0x30))) >> 0xC;
                            var_s2 = angle_atan2_thunk(stack.stack_110[0], stack.stack_110[2]);
                            M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5), s32 *, 0x40) = var_s2;
                            do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { do { stack.stack_B0[1] = M2C_FIELD(wheel_context.record, s32 *, 4) << 5; } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0); } while (0);
                            var_a2_4 = var_s2;
                            if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x48), s32 *, 0) == 5) {
                                var_a1_7 = ((RallyRoadMaterial *) temp_s6)->steering_limit;
                                var_a3 = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5), s32 *, 0x10);
                                temp_v1_16 = temp_s0_3;
                                if (var_s2 >= 0x401) {
                                    var_a2_4 = 0x800 - var_s2;
                                }
                                if (var_s2 < -0x400) {
                                    var_a2_4 = -0x800 - var_s2;
                                }
                                if ((var_a1_7 < var_a2_4) || (var_a1_7 = -var_a1_7, ((var_a2_4 < var_a1_7) != 0))) {
                                    var_a2_4 = var_a1_7;
                                }
                                temp_v0_13 = var_a3 >> 5;
                                if (var_a3 > 0) {
                                    var_a0_5 = temp_v1_16 + temp_v0_13;
                                } else {
                                    var_a0_5 = temp_v1_16 - temp_v0_13;
                                }
                                var_a0_5 = var_a0_5 + (sp154 >> 4);
                                if (((u32) (stack.stack_F0[2] + 0x257) < 0x4AFU) && ((u32) ((velocity_x = stack.stack_F0[0]) + 0x257) < 0x4AFU)) {
                                    goto block_149;
                                }
                                var_v0_5 = (s32) (sp154 * var_a0_5 * var_a2_4) >> 0x10;
                                goto force_blend_done;
                            }
                            var_a1_7 = ((RallyRoadMaterial *) temp_s6)->steering_limit;
                            var_a3 = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5), s32 *, 0x10) * 2;
                            temp_v1_16 = temp_s0_3;
                            if (var_s2 >= 0x401) {
                                var_a2_4 = 0x800 - var_s2;
                            }
                            if (var_s2 < -0x400) {
                                var_a2_4 = -0x800 - var_s2;
                            }
                            if ((var_a1_7 < var_a2_4) || (var_a1_7 = -var_a1_7, ((var_a2_4 < var_a1_7) != 0))) {
                                var_a2_4 = var_a1_7;
                            }
                            temp_v0_14 = var_a3 >> 5;
                            if (var_a3 > 0) {
                                var_a0_5 = temp_v1_16 + temp_v0_14;
                            } else {
                                var_a0_5 = temp_v1_16 - temp_v0_14;
                            }
                            var_a0_5 = var_a0_5 + (sp154 >> 4);
                            if (((u32) (stack.stack_F0[2] + 0x257) < 0x4AFU) && ((u32) ((velocity_x = stack.stack_F0[0]) + 0x257) < 0x4AFU)) {
        block_149:
                                var_v0_5 = (s32) (velocity_x * var_a0_5) >> 8;
                            } else {
                                var_v0_5 = (s32) (sp154 * var_a0_5 * var_a2_4) >> 0x10;
                            }
        force_blend_done:
                            var_s0 = var_v0_5;
                        }
                        objAccumulateStep(var_s1, sp1C4, sp1A4);
                        scale_floor_q12(stack.stack_D0, stack.stack_100, var_s0);
                        if (var_s7 < 2) {
                            mat3_mul_vec3_q12(stack.sp38, stack.stack_D0, sp1A4);
                            objAccumulateStep(var_s1, sp1C4, sp1A4);
                        } else {
                            objAccumulateStep(var_s1, sp1C4, stack.stack_D0);
                        }
                        if ((var_a1_7 = stack.stack_F0[2]) < 0) {
                            temp_a3_5 = *(s32 *) WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5);
                            if (temp_a3_5 > 0) {
                                wheel_secondary.correction = sp14C; } else {
                                wheel_secondary.correction = -sp14C;
                            }
                            var_a1_7 = temp_a3_5 >> 6;
                            var_a1_7 = wheel_bound(var_a1_7, 0xA);
                            var_s0 = ((s32) (sp13C * M2C_FIELD(WHEEL_ADDRESS(sp1D4, var_s5), s32 *, 0x108)) >> 0xD)
                                - ((s32) (wheel_secondary.correction * var_s3) >> 0xC) - var_a1_7;
                            if (((u32) (temp_a3_5 + 0x12B) < 0x257U) & (sp14C > 0)) {
                                void *wheel_drive = M2C_FIELD(var_s1, void **, 0x80);
                                s32 force_z = stack.stack_F0[2];
                                void *wheel_slip = M2C_FIELD(var_s1, void **, 0x54);
                                s32 divider = M2C_FIELD(wheel_drive, s32 *, 0xC);
                                M2C_FIELD(WHEEL_ADDRESS(wheel_slip, var_s5), s32 *, 0x10) = 0;
                                var_a3 = force_z / divider;
                                var_a2_4 = -force_z;
                            } else {
                                temp_v1_16 = ((s32) (temp_a3_5 * M2C_FIELD(M2C_FIELD(var_s1, void **, 0x80), s32 *, 0xC)) >> 0xC) - stack.stack_F0[2];
                                var_a2_4 = wheel_bound(temp_v1_16, 0x190);
                                scaled_wheel_force = (var_s0 - var_a2_4) * M2C_FIELD(gStreamState, s32 *, 0x80C2);
                                M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5), s32 *, 0x10) = (s32) (var_a2_4 * 2);
                                var_a3 = temp_a3_5 + (scaled_wheel_force >> 4);
                            }
                            if (force_under_limit(0x800, var_a3)) {
                                var_a0_8 = 0x800;
                            } else {
                                var_a0_8 = var_a3;
                                if (var_a0_8 < -0x800) {
                                    var_a0_8 = -0x800;
                                }
                            }
                            *(s32 *) WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5) = var_a0_8;
                        } else {
                            if (var_a1_7 >= 0x12D) {
                                AddrWord spring_offset = (AddrWord) var_s5 + 0x108;
                                var_s0 = (((s32) (sp13C * M2C_FIELD(WHEEL_ADDRESS(sp1D4, spring_offset), s32 *, 0)) >> 0xD) - ((s32) (sp14C * var_s3) >> 0xC)) - 0xA;
                                wheel_context.offset = var_s5;
                                var_s3 = 0;
                                do {
                                    var_a2_4 = applyDeadZoneScale(((RallyRoadMaterial *) temp_s6)->dead_zone, sp154, ((RallyRoadMaterial *) temp_s6)->friction * 2, var_s2, M2C_FIELD((WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), wheel_context.offset)), s32 *, 0x10)); wheel_secondary.traction = M2C_FIELD(var_s1, void **, 0x54); wheel_secondary.traction = WHEEL_ADDRESS(wheel_secondary.traction, wheel_context.offset); var_s3 += 1; M2C_FIELD(wheel_secondary.traction, s32 *, 0x10) = (s32) (M2C_FIELD(wheel_secondary.traction, s32 *, 0x10) + ((s32) ((var_s0 - var_a2_4) * M2C_FIELD(gStreamState, s32 *, 0x80C2)) >> 6));
                                } while (var_s3 < 4);
                                temp_v1_17 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5);
                                if (M2C_FIELD(temp_v1_17, s32 *, 0x10) < -0x1000) {
                                    M2C_FIELD(temp_v1_17, s32 *, 0x10) = -0x1000;
                                }
                                var_s0 = 0x1000;
                                if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x48), s32 *, 0) != 5) {
                                    var_s0 = M2C_FIELD(((gSnapIndex * 4) + M2C_FIELD(var_s1, s32 *, 0x28)), s32 *, 0xA8);
                                }
                                temp_v1_18 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5);
                                if (var_s0 < M2C_FIELD(temp_v1_18, s32 *, 0x10)) {
                                    M2C_FIELD(temp_v1_18, s32 *, 0x10) = var_s0;
                                }
                            } else {
                                s32 compression = sp14C * var_a1_7;
                                s32 spring = sp13C * M2C_FIELD(WHEEL_ADDRESS(sp1D4, var_s5), s32 *, 0x108);
                                s32 scaled = compression >> 10;
                                s32 damping = scaled * var_s3;
                                var_a1_7 >>= 2;
                                M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5), s32 *, 0x10) = 0;
                                var_a2_4 = (spring >> 13) - (damping >> 12) - var_a1_7;
                            }
                            temp_v1_19 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5);
                            M2C_FIELD(temp_v1_19, s32 *, 0) = (s32) ((s32) ((M2C_FIELD(temp_v1_19, s32 *, 0x10) + 0x1000) * stack.stack_F0[2]) >> 0xD);
                        }
                        stack.stack_C0[0] = 0;
                        stack.stack_C0[1] = 0;
                        stack.stack_C0[2] = ((s32) (sp154 * ((RallyRoadMaterial *) temp_s6)->lateral_force * stack.stack_F0[2]) >> 0x13) + var_a2_4;
                        if (((M2C_FIELD(var_s1, s32 *, 0x14) & 0x10) != 0)) {
                            *(s32 *) WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5) = 0;
                        }
                        var_v0_6 = var_s7 < 2;
                        if (var_v0_6) {
                            mat3_mul_vec3_q12(stack.sp38, stack.stack_C0, sp19C);
                            objAccumulateStep(var_s1, stack.stack_B0, sp19C);
                        } else {
                            objAccumulateStep(var_s1, stack.stack_B0, stack.stack_C0);
                        }
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), var_s5), s32 *, 0x1CC) = stack.stack_F0[0];
                        sp16C += 1;
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), var_s5), s32 *, 0x1DC) = (s32) (((s32) (*(s32 *) WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5) * M2C_FIELD(M2C_FIELD(var_s1, void **, 0x80), s32 *, 0xC)) >> 0xC) - stack.stack_F0[2]);
                    } else {
                        temp_v1_20 = *(s32 *) WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5);
                        if (temp_v1_20 < 0) {
                            var_a1_7 = -0xA;
                            if (temp_v1_20 < -0x32) {
                                wheel_secondary.correction = -sp14C;
                            } else {
                                var_v0_7 = sp14C * temp_v1_20;
                                var_a1_7 = temp_v1_20 >> 2;
                                wheel_secondary.correction = var_v0_7 >> 6;
                            }
                        } else {
                            var_a1_7 = temp_v1_20 >> 2;
                            if (temp_v1_20 >= 0x33) {
                                wheel_secondary.correction = sp14C;
                                var_a1_7 = 0xA;
                            } else {
                                var_v0_7 = sp14C * temp_v1_20;
                                wheel_secondary.correction = var_v0_7 >> 6;
                            }
                        }
                        {
                            s32 spring_rate = sp13C * M2C_FIELD(WHEEL_ADDRESS(sp1D4, var_s5), s32 *, 0x108); s32 compression = wheel_secondary.correction * var_s3;
                            s32 time_step = M2C_FIELD(gStreamState, s32 *, 0x80C2);
                            var_s0 = (spring_rate >> 13) - (compression >> 12) - var_a1_7;
                            *(s32 *) WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5) += (var_s0 * time_step) >> 6;
                        }
                        if (stack.stack_F0[2] != 0) {
                            temp_a0_15 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5);
                            M2C_FIELD(temp_a0_15, s32 *, 0x10) = (s32) (((s32) (M2C_FIELD(temp_a0_15, s32 *, 0) * M2C_FIELD(M2C_FIELD(var_s1, void **, 0x80), s32 *, 0xC)) / stack.stack_F0[2]) - 0x1000);
                        } else {
                            M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5), s32 *, 0x10) = 0;
                        }
                        temp_v1_22 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5);
                        if (M2C_FIELD(temp_v1_22, s32 *, 0x10) < -0x1000) {
                            M2C_FIELD(temp_v1_22, s32 *, 0x10) = -0x1000;
                        }
                        temp_v1_23 = WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x54), var_s5);
                        if (M2C_FIELD(temp_v1_23, s32 *, 0x10) > 0x7FFF) {
                            M2C_FIELD(temp_v1_23, s32 *, 0x10) = 0x7FFF;
                        }
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), var_s5), s32 *, 0x1CC) = 0;
                        M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x64), var_s5), s32 *, 0x1DC) = 0;
                    }
                    var_s5 += 4;
                    sp1F4 += 0x14;
                    sp1FC += 0x28;
                    var_s7 += 1;
                } while (var_s7 < 4);
                do { sp164 = 0; } while (0);
                temp_v1_10 = M2C_FIELD(var_s1, void **, 0x8C);
                var_s5_2 = 0;
                var_s7 = 0;
                sp15C = 0;
                if ((contact_count = M2C_FIELD(temp_v1_10, s32 *, 0x334)) > 0) {
                    sp1EC = 0x338;
                    do {
                        wheel_context.record = (u8 *) temp_v1_10 + sp1EC;
                        temp_s3_3 = M2C_FIELD(wheel_context.record, s32 *, 0x24);
                        arg0 = (M2C_UNK *)wheel_context.record;
                        mat3_copy_transposed(arg0, stack.sp78);
                        temp_v0_15 = temp_s3_3 * 4;
                        if (sp194 != 0) {
                            temp_s6 = D_8009DC80 + M2C_FIELD(wheel_context.record, s32 *, 0x2C) * 0x38 + (late_material_state = M2C_FIELD(var_s1, void **, 0x80), M2C_FIELD(WHEEL_ADDRESS(late_material_state, temp_v0_15), s32 *, 0x2E0)) * 0x1C;
                        } else {
                            temp_s6 = D_8009D6D0 + M2C_FIELD(wheel_context.record, s32 *, 0x2C) * 0x38 + (late_material_state = M2C_FIELD(var_s1, void **, 0x80), M2C_FIELD(WHEEL_ADDRESS(late_material_state, temp_v0_15), s32 *, 0x2E0)) * 0x1C;
                        }
                        {
                            void *late_state;
                            late_state = M2C_FIELD(var_s1, void **, 0x80);
                            temp_a0_16 = temp_s3_3 * 0x14;
                            stack.stack_A0[0] = M2C_FIELD(WHEEL_ADDRESS(late_state, temp_a0_16), s32 *, 0x100) * 0xC;
                        }
                        stack.stack_A0[1] = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), temp_a0_16), s32 *, 0x104) * 0xC;
                        stack.stack_A0[2] = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), temp_a0_16), s32 *, 0x108) * 0xC;
                        vec3Cross(M2C_FIELD(var_s1, void **, 0x58) + 0xAC, stack.stack_A0, sp1B4);
                        temp_a0_17 = stack.stack_F0[0] + ((s32) M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x20) >> 4);
                        stack.stack_F0[0] = temp_a0_17;
                        temp_a1_5 = stack.stack_F0[1] + ((s32) M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x24) >> 4);
                        stack.stack_F0[1] = temp_a1_5;
                        temp_v1_24 = stack.stack_F0[2] + ((s32) M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x28) >> 4);
                        stack.stack_F0[2] = temp_v1_24;
                        temp_v0_16 = M2C_FIELD(wheel_context.record, void **, 0x20);
                        if (temp_v0_16 != NULL) {
                            stack.stack_F0[0] = temp_a0_17 - ((s32) M2C_FIELD(M2C_FIELD(temp_v0_16, void **, 0x58), s32 *, 0x20) >> 4);
                            stack.stack_F0[1] = temp_a1_5 - ((s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(wheel_context.record, void **, 0x20), void **, 0x58), s32 *, 0x24) >> 4);
                            stack.stack_F0[2] = temp_v1_24 - ((s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(wheel_context.record, void **, 0x20), void **, 0x58), s32 *, 0x28) >> 4);
                        }
                        if (M2C_FIELD(wheel_context.record, s32 *, 0x28) < -0x1F4) {
                            M2C_FIELD(wheel_context.record, s32 *, 0x28) = -0x1F4;
                        }
                        sp154 = (s32) -(M2C_FIELD(wheel_context.record, s32 *, 0x28) * M2C_FIELD(temp_s6, s32 *, 0)) >> 6;
                        mat3_mul_vec3_q12(stack.sp78, sp1B4, stack.stack_D0);
                        if (((u32) (stack.stack_D0[2] + 0x12B) < 0x257U) && ((u32) (stack.stack_D0[0] + 0x12B) < 0x257U)) {
                            var_s0 = M2C_FIELD(temp_s6, s32 *, 0xC) << 5;
                        } else {
                            var_s0 = (s32) (sp154 * M2C_FIELD(temp_s6, s32 *, 0xC)) >> 4;
                        }
                        if (stack.stack_D0[1] < 0) {
                            var_s2 = sp154 - ((stack.stack_D0[1] >> 6) * M2C_FIELD(temp_s6, s32 *, 4));
                        } else {
                            var_s2 = sp154 - ((stack.stack_D0[1] >> 8) * M2C_FIELD(temp_s6, s32 *, 4) * 3);
                        }
                        stack.stack_E0[0] = (s32) M2C_FIELD(arg0, s16 *, 2);
                        stack.stack_E0[1] = (s32) M2C_FIELD(arg0, s16 *, 8);
                        var_s5_2 -= stack.stack_D0[1];
                        stack.stack_E0[2] = (s32) M2C_FIELD(arg0, s16 *, 0xE);
                        mat3_mul_vec3_q12(stack.sp18, sp1BC, sp1A4);
                        scale_floor_q12(stack.stack_C0, stack.stack_C0, var_s2);
                        if (M2C_FIELD(wheel_context.record, s32 *, 0x2C) == 0) {
                            stack.stack_C0[1] = 0;
                        }
                        {
                            void *late_wheel_state;
                            late_wheel_state = M2C_FIELD(var_s1, void **, 0x80);
                            temp_v1_25 = temp_s3_3 * 0x14;
                            stack.stack_B0[0] = M2C_FIELD(WHEEL_ADDRESS(late_wheel_state, temp_v1_25), s32 *, 0x10) << 5;
                        }
                        stack.stack_B0[1] = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), temp_v1_25), s32 *, 0x14) << 5;
                        stack.stack_B0[2] = M2C_FIELD(WHEEL_ADDRESS(M2C_FIELD(var_s1, void **, 0x80), temp_v1_25), s32 *, 0x18) << 5;
                        if (M2C_FIELD(wheel_context.record, s32 *, 0x2C) == 0) {
                            stack.stack_B0[1] = M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x4C);
                        }
                        objAccumulateStep(var_s1, sp1C4, sp1A4);
                        stack.stack_D0[1] = 0;
                        stack.stack_E0[1] = 0;
                        stack.stack_E0[0] = (s32) (var_s0 * stack.stack_D0[0]) >> 0xC;
                        stack.stack_E0[2] = (s32) (var_s0 * stack.stack_D0[2]) >> 0xC;
                        mat3_mul_vec3_q12(arg0, sp1BC, sp1A4);
                        mat3_mul_vec3_q12(stack.sp18, sp1A4, sp19C);
                        objAccumulateStep(var_s1, sp1C4, sp19C);
                        if (temp_s3_3 & 1) {
                            sp164 += 1;
                        } else {
                            sp15C += 1;
                        }
                        var_s7 += 1;
                        sp1EC += 0x30;
                        temp_v1_10 = M2C_FIELD(var_s1, void **, 0x8C);
                    } while (var_s7 < (contact_count = M2C_FIELD(temp_v1_10, s32 *, 0x334)));
                }
            }
            M2C_FIELD(M2C_FIELD(var_s1, void **, 0x8C), s32 *, 0x334) = 0;
            var_s7 = 0;
            late_points = M2C_FIELD(var_s1, void **, 0x8C);
            if (M2C_FIELD(late_points, s32 *, 0x100) > 0) {
                sp1CC = stack.stack_A0;
                var_s4 = 0x104;
                do {
                    temp_s0_5 = late_points + var_s4;
                    temp_s3_3 = M2C_FIELD(temp_s0_5, s32 *, 0x2C);
                    arg0 = temp_s0_5 + 8;
                    mat3_copy_transposed(arg0, stack.sp78);
                    temp_v0_15 = temp_s3_3 * 4;
                    if (sp194 != 0) {
                        temp_s6 = D_8009DC80 + M2C_FIELD(temp_s0_5, s32 *, 0x34) * 0x38 + (late_material_state = M2C_FIELD(var_s1, void **, 0x80), M2C_FIELD(WHEEL_ADDRESS(late_material_state, temp_v0_15), s32 *, 0x2E0)) * 0x1C;
                    } else {
                        temp_s6 = D_8009D6D0 + M2C_FIELD(temp_s0_5, s32 *, 0x34) * 0x38 + (late_material_state = M2C_FIELD(var_s1, void **, 0x80), M2C_FIELD(WHEEL_ADDRESS(late_material_state, temp_v0_15), s32 *, 0x2E0)) * 0x1C;
                    }
                    stack.stack_B0[0] = M2C_FIELD(temp_s0_5, s16 *, 0) * 0xC;
                    stack.stack_B0[1] = M2C_FIELD(temp_s0_5, s16 *, 2) * 0xC;
                    stack.stack_B0[2] = M2C_FIELD(temp_s0_5, s16 *, 4) * 0xC;
                    mat3_mul_vec3_q12(M2C_FIELD(var_s1, void **, 0x5C) + 0x40, stack.stack_B0, sp1CC);
                    vec3Cross(M2C_FIELD(var_s1, void **, 0x58) + 0xAC, sp1CC, sp1B4);
                    temp_a0_18 = stack.stack_F0[0] + ((s32) M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x20) >> 4);
                    stack.stack_F0[0] = temp_a0_18;
                    temp_a1_6 = stack.stack_F0[1] + ((s32) M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x24) >> 4);
                    stack.stack_F0[1] = temp_a1_6;
                    temp_v1_26 = stack.stack_F0[2] + ((s32) M2C_FIELD(M2C_FIELD(var_s1, void **, 0x58), s32 *, 0x28) >> 4);
                    stack.stack_F0[2] = temp_v1_26;
                    temp_v0_18 = M2C_FIELD(temp_s0_5, void **, 0x28);
                    if (temp_v0_18 != NULL) {
                        stack.stack_F0[0] = temp_a0_18 - ((s32) M2C_FIELD(M2C_FIELD(temp_v0_18, void **, 0x58), s32 *, 0x20) >> 4);
                        stack.stack_F0[1] = temp_a1_6 - ((s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s0_5, void **, 0x28), void **, 0x58), s32 *, 0x24) >> 4);
                        stack.stack_F0[2] = temp_v1_26 - ((s32) M2C_FIELD(M2C_FIELD(M2C_FIELD(temp_s0_5, void **, 0x28), void **, 0x58), s32 *, 0x28) >> 4);
                    }
                    mat3_mul_vec3_q12(stack.sp78, sp1B4, stack.stack_D0);
                    if (M2C_FIELD(temp_s0_5, s32 *, 0x30) < -0x1F4) {
                        M2C_FIELD(temp_s0_5, s32 *, 0x30) = -0x1F4;
                    }
                    sp154 = (s32) -(M2C_FIELD(temp_s0_5, s32 *, 0x30) * M2C_FIELD(temp_s6, s32 *, 0)) >> 6;
                    if (((u32) (stack.stack_D0[2] + 0x12B) < 0x257U) && ((u32) (stack.stack_D0[0] + 0x12B) < 0x257U)) {
                        var_s0 = M2C_FIELD(temp_s6, s32 *, 0xC) * 4;
                    } else {
                        var_s0 = (s32) (sp154 * M2C_FIELD(temp_s6, s32 *, 0xC)) >> 4;
                    }
                    if (stack.stack_D0[1] < 0) {
                        var_s2 = sp154 - ((stack.stack_D0[1] >> 6) * M2C_FIELD(temp_s6, s32 *, 4));
                    } else {
                        var_s0 = 0;
                        var_s2 = sp154 - ((stack.stack_D0[1] >> 8) * M2C_FIELD(temp_s6, s32 *, 4) * 3);
                    }
                    temp_v0_19 = M2C_FIELD(arg0, s16 *, 2);
                    stack.stack_E0[0] = (s32) temp_v0_19;
                    temp_v0_20 = M2C_FIELD(arg0, s16 *, 8);
                    stack.stack_E0[1] = (s32) temp_v0_20;
                    temp_v0_21 = M2C_FIELD(arg0, s16 *, 0xE);
                    stack.stack_E0[2] = (s32) temp_v0_21;
                    stack.stack_E0[0] = (s32) (var_s2 * temp_v0_19) >> 0xC;
                    temp_a3_6 = (s32) (var_s2 * temp_v0_20) >> 0xC;
                    stack.stack_E0[1] = temp_a3_6;
                    stack.stack_E0[2] = (s32) (var_s2 * temp_v0_21) >> 0xC;
                    mat3_mul_vec3_q12(stack.sp18, sp1BC, sp1A4);
                    objAccumulateStep(var_s1, stack.stack_B0, sp1A4);
                    stack.stack_D0[1] = 0;
                    stack.stack_E0[1] = 0;
                    stack.stack_E0[0] = (s32) (var_s0 * stack.stack_D0[0]) >> 0xC;
                    stack.stack_E0[2] = (s32) (var_s0 * stack.stack_D0[2]) >> 0xC;
                    mat3_mul_vec3_q12(arg0, sp1BC, sp1A4);
                    mat3_mul_vec3_q12(stack.sp18, sp1A4, stack.stack_D0);
                    var_s7 += 1;
                    var_s4 += 0x38;
                    late_points = M2C_FIELD(var_s1, void **, 0x8C);
                } while (var_s7 < M2C_FIELD(late_points, s32 *, 0x100));
            }
            *M2C_FIELD(var_s1, s32 **, 0x94) = 0;
            var_s7 = sp15C + sp164;
            if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x54), s32 *, 0xA0) != var_s7) {
                var_s5_2 &= (s32) ~var_s5_2 >> 31;
                var_s5_2 = (var_s5_2 * 8) + 0x3E8;
                if (var_s5_2 >= 0x4000) {
                    var_s5_2 = 0x3FFF;
                }
                *M2C_FIELD(var_s1, s32 **, 0x94) = var_s5_2;
            }
            M2C_FIELD(M2C_FIELD(var_s1, void **, 0x54), s32 *, 0xA0) = var_s7;
            M2C_FIELD(M2C_FIELD(var_s1, void **, 0x8C), s32 *, 0x100) = 0;
            if ((sp144 > 0) && !(gPadFlags & 0x800) && !(M2C_FIELD(var_s1, s32 *, 0x14) & 0x180)) {
                temp_a0_19 = M2C_FIELD(var_s1, void **, 0x6C);
                temp_v1_27 = (s32) (sp144 * M2C_FIELD(gStreamState, s32 *, 0x80C2)) >> 0xB;
                M2C_FIELD(temp_a0_19, s32 *, 0x2C) = (s32) (M2C_FIELD(temp_a0_19, s32 *, 0x2C) + temp_v1_27);
                temp_a0_20 = M2C_FIELD(var_s1, void **, 0x88);
                M2C_FIELD(temp_a0_20, s32 *, 0x84) = (s32) (M2C_FIELD(temp_a0_20, s32 *, 0x84) + temp_v1_27);
            }
            if (((sp15C + sp164) >= 2) & (sp16C < 3)) {
                temp_v1_28 = M2C_FIELD(var_s1, void **, 0x54);
                M2C_FIELD(temp_v1_28, s32 *, 0xA4) = (s32) (M2C_FIELD(temp_v1_28, s32 *, 0xA4) + 1);
                if (M2C_FIELD(M2C_FIELD(var_s1, void **, 0x54), s32 *, 0xA4) == 0x1E) {
                    carResetState(var_s1);
                }
            } else {
                M2C_FIELD(M2C_FIELD(var_s1, void **, 0x54), s32 *, 0xA4) = 0;
            }
            M2C_FIELD(M2C_FIELD(var_s1, void **, 0x80), s32 *, 0x39C) = sp16C;
            var_s1 = M2C_FIELD(var_s1, void **, 4);
            var_a2.sum = 0;
        } while (var_s1 != NULL);
    }
}
