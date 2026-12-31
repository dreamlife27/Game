// Fixed-tick procedural animation graph, terrain IK targets and render-only
// interpolation. Gameplay movement/hit collision remains authoritative.
namespace Anim35 {
bool enabled=true,driving=false,interpolation=true;
enum State{Idle,Walk,Run,Pivot,Crouch,Dodge};
const char* names[]={"Bekle","Yürü","Koş","Dön","Çömel","Kaçın"};
struct Graph{
 float move=0,run=0,pivot=0,crouch=0,dodge=0,speed=0;
 float weight[6]={1,0,0,0,0,0};
 State state=Idle;
 void advance(float metresPerSecond,float dt,bool sprint,bool sneaking,bool dodging,float turn){
  speed=mx(0,metresPerSecond);
  float m=lim(speed/1.72f),r=sprint&&!sneaking&&!dodging?Grove::fade((speed-2.10f)/1.32f):0.f;
  move=lerp(move,m,Motion26::damp(dt,m>move?13.f:16.f));
  run=lerp(run,r,Motion26::damp(dt,r>run?11.f:9.f));
  pivot=lerp(pivot,lim(turn)*(1-m*.92f),Motion26::damp(dt,13));
  crouch=lerp(crouch,sneaking?1.f:0.f,Motion26::damp(dt,13));
  dodge=lerp(dodge,dodging?1.f:0.f,Motion26::damp(dt,dodging?24.f:13.f));
  // Convex layers; upper-body attack/cast/guard masks are evaluated separately
  // by the rig. Do not stretch legs or alter combat speed.
  float ordinary=(1-dodge)*(1-crouch),walkRun=ordinary*move;
  weight[Dodge]=dodge;
  weight[Crouch]=(1-dodge)*crouch;
  weight[Run]=walkRun*run;weight[Walk]=walkRun*(1-run);
  weight[Pivot]=ordinary*(1-move)*pivot;weight[Idle]=ordinary*(1-move)*(1-pivot);
  State best=state;
  for(int i=0;i<6;i++)if(weight[i]>weight[best]+.09f)best=State(i);
  state=best;
 }
};
Graph graph;
bool sprintInput=false,crouchInput=false,dodgeInput=false;
uint64_t contactCount=0,releases=0;
void beginMove(bool sprint,bool crouch,bool dodge){driving=true;sprintInput=sprint;crouchInput=crouch;dodgeInput=dodge;}
void advanceMove(float distance,float dt){
 graph.advance(distance/mx(dt,.00001f),dt,sprintInput,crouchInput,dodgeInput,Motion26::turnBlend);
 speedMix=graph.move;Kit::run=graph.run;Mocap36::tick(graph.speed,gaitPhase,dt);
}
bool ordinary(){
 return !Raid24::active&&!Drum24::open&&!Evac25::carrying()&&!Kit::open&&!examine&&!page&&!menu&&!lookout&&!Relic::work.mode&&prologue<=0;
}
struct Guide{V ankle,forward,tip,heel;float roll,lift;bool planted;};
float terrain(V base,V x){return base.y+lim(floorY(x)-base.y,-.22f,.28f);}
// This exact nominal horizontal guide is shared by capture and the rig.
Guide guide(int side,V pos,float angle,float phase,float motion,float run,float sneak,float drop,float cut,float guard,V travel){
 V right=flat(angle),front=cross(Y,right);
 float s=side==0?-1.f:1.f;
 auto gait=enabled&&Mocap36::enabled?Mocap36::gait(side,phase,run,sneak,true):Gait19::sample(phase+(side==0?PI:0),run);
 float leg=gait.travel*motion*(1-.42f*sneak);
 V forward=front;
 if(len(travel)>.004f)forward=norm(mix(front,norm(travel),.68f*(1-guard*.65f)));
 if(len(forward)<.1f)forward=front;
 float stance=.108f+.045f*sneak+.029f*(1-motion)+.109f*drop+.035f*cut;
 if(enabled&&Mocap36::enabled&&!gait.planted){auto f=Mocap36::foot(side,phase,run,sneak,true);stance+=s*f.lateral*.38f*motion;}
 V foot=pos+right*(s*stance)+forward*leg+front*(.16f*drop*s-.072f*s*cut);
 // A stationary pivot uses shorter arc steps instead of a forward walk.
 float pivot=lim(Motion26::turnBlend*(1-speedMix));
 if(len(travel)<.014f&&pivot>.07f&&drop<.1f&&cut<.2f){
  float hand=Motion26::turnRate<0?-1.f:1.f;
  foot=pos+right*(s*stance)+front*(leg*.54f*hand*s);
  forward=norm(front+right*(s*.16f*pivot));
 }
 return {foot,forward,{},{},gait.roll*motion,gait.lift*motion*(1-.45f*sneak),gait.planted};
}
void ground(Guide&g,V pos){
 // Tangent from toe/heel samples, limited for terrain creases.
 float a=terrain(pos,g.ankle+g.forward*.163f),b=terrain(pos,g.ankle-g.forward*.073f);
 float tilt=lim(atan2f(a-b,.236f),-.32f,.32f);
 float roll=g.roll+tilt*(g.planted?1.f:.45f);
 V out=g.forward*cosf(roll)+Y*sinf(roll),up=Y*cosf(roll)-g.forward*sinf(roll);
 g.tip=out*.163f-up*.057f;g.heel=-out*.073f-up*.057f;
 float toe=terrain(pos,g.ankle+g.tip)-g.tip.y,heel=terrain(pos,g.ankle+g.heel)-g.heel.y;
 // Heel strike and toe-off use the lower endpoint, not origin height.
 g.ankle.y=mx(toe,heel)+.048f+g.lift;
}
V attach(int side,V pos,V nominal,float influence){
 if(!Motion26::valid||dxz(pos,hero)>.025f)return nominal;
 auto&f=Motion26::feet[side];V d=planar(f.anchor-nominal);
 float distance=len(d);if(distance>.38f)d=d*(.38f/distance);
 return nominal+d*(f.blend*lim(influence/.24f));
}
void feet(float dt){
 if(!enabled){Motion26::updateFeet(dt);return;}
 using namespace Motion26;
 float u=swing>0&&swingTime>0&&(inFight()||practiceTime>0)?lim(1-swing/swingTime):0,cut=sinf(PI*u);
 bool can=ordinary()&&evade<=0&&cut<.2f;
 if(!can||dxz(hero,lastPos)>1.4f){release();lastPos=hero;return;}
 lastPos=hero;
 float pivot=turnBlend,motion=lim(mx(speedMix,pivot*.32f));
 bool walking=speedMix>.11f||turnBlend>.12f;
 if(!walking){
  bool keep=false;
  for(auto&f:Motion26::feet){f.stance=false;f.blend*=expf(-dt*15);keep|=f.blend>.015f;}
  if(!keep)release();
  return;
 }
 if(!valid){for(auto&f:Motion26::feet)f=Plant{};valid=true;}
 for(int i=0;i<2;i++){
  auto g=guide(i,hero,bodyAngle,gaitPhase,motion,Kit::run,Polity23::crouchMix,0,cut,Defense22::pose,travel);
  auto&f=Motion26::feet[i];
  if(g.planted){
   if(!f.stance||f.blend<.035f){f.anchor=g.ankle;f.blend=1.f;++contactCount;}
   // Keep an exact stationary ankle anchor through stable stance.
   // At a sharp reversal or collision, replant rather than overstretch.
   if(dxz(f.anchor,g.ankle)>.36f){
    f.anchor=mix(f.anchor,g.ankle,Motion26::damp(dt,9.f));f.blend=lerp(f.blend,.35f,Motion26::damp(dt,18.f));++releases;
   }else f.blend=lerp(f.blend,1.f,Motion26::damp(dt,24.f));
  }else{
   // Follow the previous anchor briefly at toe-off; ease into airborne swing.
   f.blend*=expf(-dt*23.f);
  }
  f.stance=g.planted;
 }
}
// Render samples of two consecutive *real simulation* ticks. The staged
// sample never feeds update(), game hitboxes, saving, AI, or audio.
struct Sample {
 V pos,travel;
 float angle,phase,motion,run,draw,gesture,turn,lean,accel,crouch,swing,cast,elapsed,bob;
 Motion26::Plant feet[2];
 bool valid;
 int zone,weapon;Mocap36::Visual mocap;
};
Sample previous{},current{},visual{};
bool pair=false,staged=false;
Sample capture(){
 return {hero,Motion26::travel,bodyAngle,gaitPhase,speedMix,Kit::run,Kit::draw,Kit::gesture,Motion26::turnBlend,Motion26::turnLean,Motion26::accelLean,Polity23::crouchMix,swing,castTimer,::elapsed,::bob,{Motion26::feet[0],Motion26::feet[1]},Motion26::valid,::zone,Kit::weapon(),Mocap36::visual};
}
void invalidate(){pair=staged=false;}
void reset(){graph=Graph{};Mocap36::reset();driving=false;invalidate();contactCount=releases=0;}
void beforeTick(){previous=capture();pair=ordinary();}
void afterTick(){
 current=capture();
 pair=pair&&ordinary()&&previous.zone==current.zone&&previous.weapon==current.weapon&&dxz(previous.pos,current.pos)<.30f&&fabsf(previous.pos.y-current.pos.y)<.24f&&current.elapsed>=previous.elapsed&&hitPause<=0;
}
Sample blend(Sample a,Sample b,float t){
 Sample v=b;
 v.pos=mix(a.pos,b.pos,t);v.travel=mix(a.travel,b.travel,t);
 v.angle=a.angle+Motion26::angleDelta(b.angle,a.angle)*t;
 v.phase=a.phase+Motion26::angleDelta(b.phase,a.phase)*t;
 v.phase=fmodf(v.phase+TAU,TAU);
 #define B35(name) v.name=lerp(a.name,b.name,t)
 B35(motion);B35(run);B35(draw);B35(gesture);B35(turn);B35(lean);B35(accel);B35(crouch);B35(swing);B35(cast);B35(elapsed);B35(bob);
 #undef B35
 for(int i=0;i<2;i++){
  v.feet[i].anchor=mix(a.feet[i].anchor,b.feet[i].anchor,t);
  v.feet[i].blend=lerp(a.feet[i].blend,b.feet[i].blend,t);
  v.feet[i].stance=t<.5f?a.feet[i].stance:b.feet[i].stance;
  if(a.feet[i].blend<.015f)v.feet[i].anchor=b.feet[i].anchor;
  if(b.feet[i].blend<.015f)v.feet[i].anchor=a.feet[i].anchor;
 }
 v.valid=a.valid||b.valid;v.mocap=Mocap36::blend(a.mocap,b.mocap,t);return v;
}
void stage(float alpha){
 staged=false;
 if(!enabled||!interpolation||!pair||!ordinary()||hitPause>0)return;
 auto now=capture();
 // Input action/teleport between ticks must immediately use current pose.
 if(now.zone!=current.zone||now.weapon!=current.weapon||len(now.pos-current.pos)>.0001f||fabsf(now.swing-current.swing)>.0001f||fabsf(now.draw-current.draw)>.0001f||fabsf(Motion26::angleDelta(now.angle,current.angle))>.0001f||fabsf(now.cast-current.cast)>.0001f)return;
 visual=blend(previous,current,lim(alpha));staged=true;
}
V viewOffset(){return staged?visual.pos-hero+Y*((visual.bob-bob)*(cameraMode==2?1.f:.24f)):V{};}
void assign(const Sample&s){
 hero=s.pos;Motion26::travel=s.travel;bodyAngle=s.angle;gaitPhase=s.phase;speedMix=s.motion;
 Kit::run=s.run;Kit::draw=s.draw;Kit::gesture=s.gesture;Motion26::turnBlend=s.turn;Motion26::turnLean=s.lean;Motion26::accelLean=s.accel;
 Polity23::crouchMix=s.crouch;swing=s.swing;castTimer=s.cast;elapsed=s.elapsed;bob=s.bob;
 Mocap36::visual=s.mocap;Motion26::feet[0]=s.feet[0];Motion26::feet[1]=s.feet[1];Motion26::valid=s.valid;
}
struct PoseScope{
 bool active=false;Sample saved{};
 PoseScope(){if(staged){saved=capture();assign(visual);active=true;}}
 ~PoseScope(){if(active)assign(saved);}
 PoseScope(const PoseScope&)=delete;PoseScope&operator=(const PoseScope&)=delete;
};
}
