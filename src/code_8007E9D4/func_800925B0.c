#include "common.h"

#define F(p,t,o) (*(t *)((u8 *)(p)+(o)))
extern s16 D_800A38A0[];extern u8 D_800A7070[],D_800A7074[];extern void *D_800A2500;
extern void emptyAssertHook(void *,void *,s32);extern void alParamFree(void *);extern void _freePVoice(void *,void *);
extern void *_pullSubFrame(VRALEnv *,s16 *,s16 *,s32,s32,void *);extern f32 vol_scale_pow(f32,s32,s16,u16);

/* Mixes one audio frame of envelope state for `env`. Walks the env's control
 * queue (VRALParam list) up to `time`: each event either starts a new voice
 * segment (type 13), ramps volume/pan/reverb (11, 12, 16), sets pan or
 * reverb directly (14, 15), frees a voice (0), or forwards to the handler. Between
 * events the sub-frame is pulled into out-of-line buffers via _pullSubFrame.
 * Returns the updated command list pointer. */
void *alEnvmixerPull(VRALEnv *env, s16 *out,s32 count,s32 time,void *cmd){
s16 left,right;s32 last=time,delta;VRALParam *p,*voice,*done;VRALEnv *state;
right=0;left=0;
while(env->ctrl){
{s32 previous=last;last=env->ctrl->time;delta=last-previous;}if(count<delta)break;
if(delta<0)emptyAssertHook(D_800A7070,D_800A7074,104);
if(delta>160)emptyAssertHook(D_800A7070,D_800A7074,105);
switch(env->ctrl->type){
case 13:
p=env->ctrl;state=env;
if(p->reset)env->handler(env,8,0);
env->handler(env,5,p->value4);env->handler(env,9,0);
env->first=1;env->delta=0;env->segEnd=p->value3;
env->volume=(F(p,s16,16)*F(p,s16,16))>>15;env->pan=F(p,u8,18);
env->dry=D_800A38A0[F(p,u8,19)];env->wet=D_800A38A0[127-F(p,u8,19)];
if(p->value3){env->cvolL=1;env->cvolR=1;}
else {env->cvolL=(env->volume*D_800A38A0[env->pan])>>15;env->cvolR=(env->volume*D_800A38A0[127-env->pan])>>15;}
if(state->input)state->input->handler(state->input,7,p->value);
break;
case 11:case 12:case 16:
cmd=_pullSubFrame(env,&left,&right,delta,time,cmd);
if(env->delta>=env->segEnd){
env->targetL=(env->volume*D_800A38A0[env->pan])>>15;
env->targetR=(env->volume*D_800A38A0[127-env->pan])>>15;
env->delta=env->segEnd;env->cvolL=env->targetL;env->cvolR=env->targetR;
}else {
env->cvolL=vol_scale_pow(env->cvolL,env->delta,env->ratemL,env->rateL);
env->cvolR=vol_scale_pow(env->cvolR,env->delta,env->ratemR,env->rateR);
}
if(env->cvolL==0)env->cvolL=1;if(env->cvolR==0)env->cvolR=1;
if(env->ctrl->type==12)env->pan=env->ctrl->value;
if(env->ctrl->type==11){env->delta=0;env->volume=(env->ctrl->value*env->ctrl->value)>>15;env->segEnd=env->ctrl->value2;}
if(env->ctrl->type==16){env->dry=D_800A38A0[env->ctrl->value];env->wet=D_800A38A0[127-env->ctrl->value];}
env->first=1;break;
case 14:
p=env->ctrl;if(p->reset)env->handler(env,8,0);env->handler(env,5,p->value);env->handler(env,9,0);break;
case 15:cmd=_pullSubFrame(env,&left,&right,delta,time,cmd);env->handler(env,4,0);break;
case 0:{struct Voice {u8 pad[0xd8];s32 offset;};void *synth=D_800A2500;voice=env->ctrl;((struct Voice *)voice->value)->offset=0;_freePVoice(synth,(void *)voice->value);}break;
default:cmd=_pullSubFrame(env,&left,&right,delta,time,cmd);env->handler(env,env->ctrl->type,env->ctrl->value);break;
}
done=env->ctrl;count-=delta;right+=delta*2;env->ctrl=done->next;if(!env->ctrl)env->tail=0;alParamFree(done);
}
cmd=_pullSubFrame(env,&left,&right,count,time,cmd);if(env->delta>env->segEnd)env->delta=env->segEnd;return cmd;
}
