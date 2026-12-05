#include "common.h"

extern void obj_clear_sub_0x74();

/* Start-position block at PhysObject.params (0x30). */
typedef struct { u8 pad0[0x40]; s16 axis0a; s16 axis1a; u8 pad44[2]; s16 axis0b; s16 axis1b; u8 pad4A[2]; s16 axis0c; s16 axis1c; u8 pad50[4]; s32 startX; s32 startY; s32 startZ; } CarStart;

/* Resets the body's vec_b, world_pos and the two motion blocks at obj+0x2C, then copies the car's start position from obj->params into the body: positions scaled by 0x10, axis values by 4. */
void resetPhysObjectState(PhysObject *obj) {
    PhysBody *body;
    PhysBody *motion;

    obj_clear_sub_0x74();
    body = obj->body;
    body->vec_b[0] = 0;
    body->vec_b[1] = 0;
    body->vec_b[2] = 0;
    body = obj->body;
    body->world_pos[0] = 0;
    body->world_pos[1] = 0;
    body->world_pos[2] = 0;
    obj->body->pos[0] = ((CarStart *)obj->params)->startX;
    obj->body->pos[1] = ((CarStart *)obj->params)->startY;
    obj->body->pos[2] = ((CarStart *)obj->params)->startZ;
    obj->body->accum[0] = ((CarStart *)obj->params)->startX * 0x10;
    obj->body->accum[1] = ((CarStart *)obj->params)->startY * 0x10;
    obj->body->accum[2] = ((CarStart *)obj->params)->startZ * 0x10;
    obj->body->axis0[0] = ((CarStart *)obj->params)->axis0a * 4;
    obj->body->axis0[1] = ((CarStart *)obj->params)->axis0b * 4;
    obj->body->axis0[2] = ((CarStart *)obj->params)->axis0c * 4;
    obj->body->axis1[0] = ((CarStart *)obj->params)->axis1a * 4;
    obj->body->axis1[1] = ((CarStart *)obj->params)->axis1b * 4;
    obj->body->axis1[2] = ((CarStart *)obj->params)->axis1c * 4;
    motion = *(PhysBody **)((u8 *)obj + 0x2C);
    motion->vel[0] = 0;
    motion->vel[1] = 0;
    motion->vel[2] = 0;
    motion = *(PhysBody **)((u8 *)obj + 0x2C);
    motion->accel[0] = 0;
    motion->accel[1] = 0;
    motion->accel[2] = 0;
    motion = *(PhysBody **)((u8 *)obj + 0x2C);
    motion->ang_acc[0] = 0;
    motion->ang_acc[1] = 0;
    motion->ang_acc[2] = 0;
    motion = *(PhysBody **)((u8 *)obj + 0x2C);
    motion->out_vec[0] = 0;
    motion->out_vec[1] = 0;
    motion->out_vec[2] = 0;
}
