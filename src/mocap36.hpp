// Phase-aligned retarget samples from captured human motion.
#include "mocap36_data.hpp"
namespace Mocap36 {
bool enabled=true,secondary=true;
struct Features36{
 float v[Features]{};
 V wrist(int side)const{int i=6+side*10;return {v[i],v[i+1],v[i+2]};}
 V elbow(int side)const{int i=9+side*10;return {v[i],v[i+1],v[i+2]};}
};
Features36 sample(int clip,float phase){
 Features36 out;float f=(phase-floorf(phase))*Frames;int a=int(f)%Frames,b=(a+1)%Frames;float t=f-floorf(f);
 for(int j=0;j<Features;j++)out.v[j]=lerp(samples[clip][a][j],samples[clip][b][j],t);
 return out;
}
Features36 mixPose(Features36 a,Features36 b,float t){for(int j=0;j<Features;j++)a.v[j]=lerp(a.v[j],b.v[j],t);return a;}
struct Spring{
 float value=0,vel=0;
 void tick(float target,float dt,float stiffness=84.f,float drag=14.f){vel+=(stiffness*(target-value)-drag*vel)*dt;value+=vel*dt;value=lim(value,-.55f,.55f);}
};
struct Selection{
 float walk=.5f,run=.5f,timer=0,pace=0;
 int walkTarget=0,runTarget=0;
 Spring clothPitch,clothRoll,strap;
 int changes=0;
 float score(int c,int first,float mix,float phase,float speed,float bend)const{
  auto prev=mixPose(sample(first,phase),sample(first+1,phase),mix),cand=sample(c,phase);
  float desired=sourceSpeed[c]*(first==0?1.55f:1.30f);
  float d=sq((desired-speed)*.28f)+.5f*sq(cand.v[3]-bend);
  for(int i=0;i<6;i++)d+=sq(cand.v[i]-prev.v[i])*.65f;
  for(int side=0;side<2;side++)d+=sq(len(cand.wrist(side)-prev.wrist(side)))*.55f;
  return d;
 }
 void advance(float speed,float phase,float turn,float accel,float dt){
  pace=lerp(pace,speed,1-expf(-dt*10));timer-=dt;
  if(timer<=0){
   timer=.15f;
   auto pick=[&](int first,float blend,int&target,float velocity){
    float a=score(first,first,blend,phase,velocity,turn),b=score(first+1,first,blend,phase,velocity,turn);
    int next=b+(target==0?.0012f:0)<a+(target==1?.0012f:0)?1:0;
    if(next!=target){target=next;++changes;}
   };
   pick(0,walk,walkTarget,lim(pace,.8f,2.45f));pick(2,run,runTarget,lim(pace,2.65f,4.5f));
  }
  walk=lerp(walk,float(walkTarget),1-expf(-dt*6.2f));run=lerp(run,float(runTarget),1-expf(-dt*6.2f));
  clothPitch.tick(lim(.055f*pace+accel*.85f,-.25f,.38f),dt);clothRoll.tick(lim(turn*1.3f,-.38f,.38f),dt);strap.tick(lim(accel*1.2f-.025f*pace,-.24f,.22f),dt,104,16);
 }
};
Selection selection;
struct Visual {float walk=.5f,run=.5f,pitch=0,roll=0,strap=0;};
Visual capture(){return {selection.walk,selection.run,selection.clothPitch.value,selection.clothRoll.value,selection.strap.value};}
Visual visual=Visual{};
void reset(){selection=Selection{};visual=capture();}
Visual blend(Visual a,Visual b,float t){return {lerp(a.walk,b.walk,t),lerp(a.run,b.run,t),lerp(a.pitch,b.pitch,t),lerp(a.roll,b.roll,t),lerp(a.strap,b.strap,t)};}
void tick(float speed,float phase,float dt){if(!enabled)return;selection.advance(speed,phase/TAU,Motion26::turnLean,Motion26::accelLean,dt);visual=capture();}
float npcVariant(int id){return float((uint32_t(id+41)*2654435761u)>>24)/255.f;}
Features36 locomotion(float phase,float motion,float run,float crouch,float turn,float time,int id,bool player){
 float p=phase/TAU,w=player?visual.walk:npcVariant(id),r=player?visual.run:1-w;
 auto walkPose=mixPose(sample(0,p),sample(1,p),w),runPose=mixPose(sample(2,p),sample(3,p),r);
 auto gait=mixPose(walkPose,runPose,run);gait=mixPose(gait,mixPose(sample(4,p),sample(5,p),player?.30f:w),crouch);
 auto idle=sample(6,time/lengthSeconds[6]+(player?0:w));auto still=mixPose(idle,sample(7,p),lim(turn));return mixPose(still,gait,lim(motion));
}
struct FootSample {float lateral,residual,lift,roll;};
FootSample footClip(int clip,int side,float phase,float run){
 float t=phase/TAU;if(side==0)t+=.5f;t-=floorf(t);
 float duty=Gait19::duty(run),authored=clip==2||clip==3?.43f:.62f;
 float mapped=t<duty?t/duty*authored:authored+(t-duty)/(1-duty)*(1-authored);
 auto f=sample(clip,mapped-(side==0?.5f:0.f));int i=12+side*10;return {f.v[i],f.v[i+1],f.v[i+2],f.v[i+3]};
}
FootSample blendFoot(FootSample a,FootSample b,float t){return {lerp(a.lateral,b.lateral,t),lerp(a.residual,b.residual,t),lerp(a.lift,b.lift,t),lerp(a.roll,b.roll,t)};}
FootSample foot(int side,float phase,float run,float crouch,bool player,int id=0){
 float w=player?visual.walk:npcVariant(id),r=player?visual.run:1-w;
 auto a=blendFoot(footClip(0,side,phase,run),footClip(1,side,phase,run),w);
 auto b=blendFoot(footClip(2,side,phase,run),footClip(3,side,phase,run),r);
 auto c=blendFoot(footClip(4,side,phase,run),footClip(5,side,phase,run),player?.3f:w);
 return blendFoot(blendFoot(a,b,run),c,crouch);
}
Gait19::Foot gait(int side,float phase,float run,float crouch,bool player,int id=0){
 auto g=Gait19::sample(phase+(side==0?PI:0),run);if(!enabled)return g;auto f=foot(side,phase,run,crouch,player,id);
 if(!g.planted){g.travel+=f.residual*(Gait19::cycle(run)*Gait19::duty(run))*.68f;g.lift=lerp(g.lift,f.lift,.74f);}
 g.roll=lerp(g.roll,f.roll,.62f);return g;
}
struct Fall{
 bool active=false;V dir{};float angle=0,omega=0;
 void start(V d){active=true;dir=norm(planar(d));if(len(dir)<.1f)dir=Z;angle=0;omega=1.65f;}
 void tick(float dt){if(!active)return;omega+=(13.4f*sinf(angle+.21f)-3.1f*omega)*dt;angle+=omega*dt;if(angle>1.53f){angle=1.53f;omega=-fabsf(omega)*.16f;}angle=mx(0,angle);}
};
Fall falls[2];
void beginFall(int i,V dir){if(i>=0&&i<2)falls[i].start(dir);}
void updateFall(int i,float dt,bool alive){if(i<0||i>=2)return;if(alive){falls[i]=Fall{};return;}if(enabled)falls[i].tick(dt);}
}
