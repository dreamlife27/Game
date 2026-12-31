// V26: one locomotion controller for grounded movement, attacks and the rig.
namespace Motion26 {
struct Plant {V anchor{};bool stance=false;float blend=0;};
Plant feet[2];
V velocity{},travel{},lastPos{};
float turnRate=0,turnBlend=0,turnLean=0,accelLean=0,moveBlend=0;
bool valid=false,wasDodge=false,manualDraw=false,preview=false;
float angleDelta(float to,float from){return atan2f(sinf(to-from),cosf(to-from));}
float damp(float dt,float response){return 1-expf(-dt*response);}
void reset(){
 velocity=travel={};lastPos=hero;turnRate=turnBlend=turnLean=accelLean=moveBlend=0;valid=wasDodge=manualDraw=false;
 for(auto &f:feet)f=Plant{};
}
void release(){for(auto &f:feet){f.stance=false;f.blend=0;}valid=false;}
V request(V direction,float speed,float dt,bool dodge){
 if(dodge){wasDodge=true;velocity=direction*speed;release();return velocity*dt;}
 if(wasDodge){velocity={};wasDodge=false;}
 V wanted=direction*speed,old=velocity;
 float gain=len(wanted)>.01f?15.f:21.f;
 // Quicker braking when reversing, with no residual drift into a new direction.
 if(dot(wanted,velocity)<0)gain=23;
 velocity=mix(velocity,wanted,damp(dt,gain));
 if(len(wanted)<.01f&&len(velocity)<.07f)velocity={};
 accelLean=lerp(accelLean,lim((len(velocity)-len(old))/mx(.001f,dt)*.025f,-.10f,.16f),damp(dt,12));
 return velocity*dt;
}
void turn(float target,float dt,bool locked,bool moving){
 float err=angleDelta(target,bodyAngle);
 float desired=lim(err*(locked?19.f:moving?12.f:7.f),locked?-19.f:-12.f,locked?19.f:12.f);
 turnRate=lerp(turnRate,desired,damp(dt,locked?27.f:17.f));
 float step=turnRate*dt;
 if(step*err<0)step=err*damp(dt,locked?19.f:9.f);
 if(fabsf(step)>fabsf(err))step=err;
 bodyAngle+=step;
 bodyAngle=atan2f(sinf(bodyAngle),cosf(bodyAngle));
 turnBlend=lerp(turnBlend,lim(fabsf(turnRate)/5.5f)*(moving?.25f:1.f),damp(dt,11));
 turnLean=lerp(turnLean,lim(turnRate*.011f,-.12f,.12f),damp(dt,9));
 if(fabsf(err)<.005f){bodyAngle=target;turnRate*=expf(-dt*18);}
}
void moved(V old,float dt){
 travel=planar(hero-old);
 float d=len(travel);
 // Resolve acceleration against actual travel, rather than animating into a wall.
 if(d<.001f&&len(velocity)>.35f)velocity=velocity*.4f;
 if(d>.001f)velocity=mix(velocity,travel/mx(.001f,dt),damp(dt,10));
}
void updateFeet(float dt){
 if(Raid24::active||Evac25::carrying()||evade>0||examine||page){release();return;}
 if(dxz(hero,lastPos)>1.4f)release();
 lastPos=hero;
 bool moving=speedMix>.14f||turnBlend>.13f;
 if(!moving){release();return;}
 if(!valid){for(auto &f:feet)f=Plant{};valid=true;}
 float weight=lim(speedMix+turnBlend*.65f);
 V right=flat(bodyAngle),front=cross(Y,right);
 V dir=len(travel)>.006f?norm(travel):front;
 for(int i=0;i<2;i++){
  float side=i==0?-1.f:1.f;
  auto g=Gait19::sample(gaitPhase+(i==0?PI:0),Kit::run);
  V target=hero+right*(side*(.108f+.029f*(1-weight)))+mix(front,dir,.65f)*g.travel*weight;
  auto &f=feet[i];
  if(g.planted&&(!f.stance||f.blend<.01f)){f.anchor=target;}
  // Keep a planted sole stationary during stance; on sharp pivots, smoothly
  // release rather than overstretching the leg or dragging the root.
  bool contact=g.planted&&dxz(f.anchor,target)<.29f;
  f.blend=lerp(f.blend,contact?1.f:0.f,damp(dt,contact?22.f:13.f));
  if(!contact&&g.planted&&f.blend<.12f)f.anchor=target;
  f.stance=g.planted;
 }
}
V plant(int side,V pos,V nominal,float weight){
 if(!valid||dxz(pos,hero)>.02f)return nominal;
 auto &p=feet[side];V off=planar(p.anchor-nominal);
 float n=len(off);if(n>.20f)off=off*(.20f/n);
 return nominal+off*(p.blend*weight*(p.stance?1.f:.6f));
}
}
