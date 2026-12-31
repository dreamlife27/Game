// Included after hurt(), shift(), power systems, and ray tests are defined.
namespace Defense22 {
bool guardReady(){return inFight()&&!page&&!menu&&!tact&&hp>0&&evade<=0&&swing<=0&&Feel21::pending<0&&castTimer<=.06f&&breakTime<=0&&stamina>4&&Kit::draw>.60f;}
void breakGuard(){
 guard=false;window=0;requiresRelease=true;breakTime=.92f;cancelRiposte();result=Broken;feedback=.95f;breaks++;
 Feel21::cameraImpulse(.48f,1.5f);Audio::combat(3,Feel21::Metal,.82f,0,route());
 message("GARD KIRILDI / Dayanıklılık tükendi",1.25f);
}
void input(bool down,float dt){
 if(!inFight()||tact){stop();pose=mx(0,pose-dt*8);return;}
 bool pressed=down&&!held;held=down;requested=down;
 window=mx(0,window-dt);breakTime=mx(0,breakTime-dt);riposte=mx(0,riposte-dt);feedback=mx(0,feedback-dt);
 if(!canRiposte(riposteTarget))cancelRiposte();
 if(!down){guard=false;requiresRelease=false;window=0;}
 else if(guard&&stamina<=4){breakGuard();}
 else if(!requiresRelease&&guardReady()){
  if(!guard&&pressed){Drill111::guardPressed();window=.19f;Audio::combat(0,Feel21::Metal,.30f,0,route());}
  guard=true;guardDir=flat(yaw-PI*.5f);
  stamina=mx(0,stamina-dt*7.2f);
  if(stamina<=4)breakGuard();
 }else{guard=false;window=0;}
 pose=lerp(pose,guard?1.f:0.f,lim(dt*(guard?20.f:12.f)));
}
void addPoise(Foe&e,float value){
 if(boss()||e.hp<=0)return;
 int i=int(&e-foes);if(i<0||i>1)return;
 auto &b=brains[i];if(b.exposed>0)return;
 b.poise=mn(100,b.poise+value);b.poiseDelay=1.25f;
 if(b.poise>=100){b.poise=0;b.exposed=1.65f;b.recover=1.1f;e.stun=mx(e.stun,1.55f);e.wind=0;e.delay=mx(e.delay,1.15f);poiseBreaks++;
  V at=e.pos+Y*1.16f;CombatFX::wave(e.pos+Y*.09f,{3.5f,1.9f,.54f},1.6f,.55f,0);
  CombatFX::emit(at,{3.5f,1.9f,.54f},26,3.2f,.50f,0);Audio::combat(3,Feel21::Metal,.75f,Feel21::pan(at),route());
  message("DENGE KIRILDI / Açık hedef",1.0f);
 }
}
void weaponPoise(Foe&e,int kind,bool heavy,bool finisher){
 addPoise(e,kind==Feel21::Melee?(heavy?44.f:finisher?33.f:22.f):kind==Feel21::Ranged?(heavy?29.f:13.f):heavy?35.f:19.f);
}
float blockCost(int type){return (type==Heavy?31.f:type==Shot?15.f:17.f)*(1-.035f*lim(stat(BODY)-6.f,-3,4));}
constexpr float ritualRadius=2.53f,guardCone=.57f;
bool warnings=true;
bool warningAvailable(){return inFight()&&!boss()&&!Drill111::active();}
int threat(){
 if(!warnings||!warningAvailable()||plus.invisible>0)return -1;
 int next=-1;
 for(int i=0;i<2;i++){
  if(!valid(i)||foes[i].wind<=0||foes[i].stun>0)continue;
  if(next<0||foes[i].wind<foes[next].wind)next=i;
 }
 return next;
}
const char* advice(int i){
 const auto &e=foes[i];int type=brains[i].type;
 if(type==Ritual)return dxz(hero,e.aim)<ritualRadius?"Halkadan çık":"Alan dışındasın";
 if(breakTime>0||stamina<=4)return "Kaçın";
 if(dot(norm(planar(e.pos-hero)),flat(yaw-PI*.5f))<guardCone)return "Rakibe dön";
 if(guard&&window>=e.wind&&type!=Shot&&!Kit::ranged(Kit::weapon())&&stamina-7.2f*e.wind>=6)return "Gardı koru";
 if(stamina-7.2f*e.wind<blockCost(type))return "Nefes az / Kaçın";
 if(guard)return "Gardı koru";
 if(requiresRelease||held)return "Ctrl bırak";
 if(!guardReady())return "Gard hazır değil";
 if(type!=Shot&&e.wind<=.19f&&!Kit::ranged(Kit::weapon()))return "Şimdi Ctrl";
 return "Ctrl / Blok";
}
// Only real incoming direction can satisfy the guard cone; ritual AoE ignores it.
int incoming(Foe&e,float damage,int type){
 if(iFrames>0){hurt(damage,true);return Unblocked;}
 V dir=norm(planar(e.pos-hero));float dirDot=dot(dir,guardDir);
 if(!guard||type==Ritual||dirDot<guardCone){hurt(damage,type!=Ritual);return Unblocked;}
 bool melee=type==Light||type==Heavy,perfect=window>0&&melee&&!Kit::ranged(Kit::weapon());
 float cost=blockCost(type);
 if(perfect&&stamina>=6){
  stamina-=6;window=0;result=Parried;feedback=.85f;parries++;riposte=1.05f;riposteTarget=int(&e-foes);
  e.wind=0;e.stun=mx(e.stun,1.02f);e.delay=mx(e.delay,1.18f);addPoise(e,42);iFrames=.17f;
  V at=hero+dir*.71f+Y*1.18f;
  Feel21::contact(at,Feel21::Metal,Feel21::Blocked,true,false);Feel21::light(at,{2.0f,2.8f,2.2f},.22f);
  CombatFX::wave(hero+Y*.12f,{.38f,2.3f,1.52f},1.8f,.48f,1);
  if(!route())energy(9);
  message("KUSURSUZ SAVUŞTURMA / Karşı saldırı!",1.0f);return Parried;
 }
 if(stamina<cost){stamina=0;breakGuard();hurt(damage,true);return Broken;}
 stamina-=cost;window=0;result=Blocked;feedback=.62f;blocks++;iFrames=.15f;
 V at=hero+dir*.65f+Y*1.18f;
 Feel21::contact(at,Feel21::Metal,Feel21::Blocked,type==Heavy,false);
 if(type==Heavy)shift(hero,-dir*.24f);
 // Adequate stamina blocks contact fully, but sustained pressure exhausts the guard.
 message(type==Heavy?"Ağır darbe karşılandı":"Darbe bloklandı",.65f);
 return Blocked;
}
void tickPoise(Brain &b,float dt){
 b.exposed=mx(0,b.exposed-dt);
 b.recover=mx(0,b.recover-dt);
 float decay=mx(0,dt-b.poiseDelay);
 b.poiseDelay=mx(0,b.poiseDelay-dt);
 b.poise=mx(0,b.poise-decay*19);
}
bool shadeEncounter(){return Realm86::active()||zone==3&&Grove::encounter>=0&&Grove::shade(Grove::encounter);}
bool clearLine(V from,V to){V end;return shotClear(from,to,end);}
bool tryStep(Foe&e,V dir,float speed,float dt,int j){
 V old=e.pos;shift(e.pos,dir*speed*dt);
 float dist=dxz(old,e.pos);auto& b=brains[j];
 if(dist>.0001f){e.stride+=dist*TAU/1.31f;b.motion=lerp(b.motion,lim(dist/mx(.001f,dt*2.1f)),lim(dt*13));}
 return dist>.0001f;
}
void enemyTick(int j,float dt){
 Foe &e=foes[j];Brain &b=brains[j];
 e.death-=dt;e.hit-=dt;e.slash-=dt;Mocap36::updateFall(j,dt,e.hp>0);
 tickPoise(b,dt);
 b.motion=mx(0,b.motion-dt*4.6f);
 if(e.hp<=0||plus.invisible>0){b.intent=Idle;return;}
 e.stun-=dt;e.delay-=dt;
 if(Age84::confused(j)){e.wind=0;e.delay=mx(e.delay,.3f);b.intent=Flank;V side=norm(cross(planar(hero-e.pos),Y))*b.side;tryStep(e,side,.8f,dt,j);e.yaw+=dt*1.4f;return;}if(e.stun>0){b.intent=Staggered;e.wind=0;return;}
 V d=planar(hero-e.pos);float dist=len(d);V dir=norm(d);
 bool shade=shadeEncounter();
 if(e.wind>0){
  e.wind-=dt;b.intent=Aiming;
  if(e.wind>0)return;
  e.wind=0;e.slash=.295f;b.intent=Attack;
  V v=planar(e.aim-e.pos);float t=lim(dot(v,d)/mx(.0001f,dot(v,v)));
  float width=b.type==Heavy?1.24f:j?.67f:.86f;
  bool reaches=b.type==Ritual?dxz(hero,e.aim)<ritualRadius:len(d-v*t)<width;
  float damage=shade?(j?24.f:22.f):zone==3?(j?15.f:13.f):j?12.f:19.f;
  if(b.type==Heavy)damage*=1.32f;damage*=Age84::enemyScale(j);
  V p=e.pos+Y*1.25f,q=e.aim+Y*1.25f,stop;shotClear(p,q,stop);
  if(b.type==Shot){enemyShots++;CombatFX::beam(p,stop,{3.0f,.72f,.12f},.18f,.036f,0);CombatFX::emit(p,{3.4f,1.22f,.21f},12,2.2f,.24f,0);
   Feel21::light(p,{3.0f,.72f,.12f},.11f);Audio::combat(4,Feel21::Air,.48f,Feel21::pan(p),route());}
  else if(b.type==Ritual){CombatFX::wave(e.aim+Y*.10f,{1.75f,.24f,3.2f},2.53f,.48f,2);Audio::combat(6,Feel21::Spirit,.55f,Feel21::pan(e.aim),2);}
  else Audio::combat(0,Feel21::Air,.46f,Feel21::pan(e.pos),route());
  bool visible=(b.type==Ritual&&!Stealth77::tactical())||clearLine(p,hero+Y*1.12f);
  int outcome=Unblocked;
  if(reaches&&visible){outcome=incoming(e,damage,b.type);Drill111::defense(outcome);}
  else if(reaches&&!visible)intercepts++;
  b.recover=b.type==Heavy?.68f:b.type==Shot?.42f:.35f;
  e.delay=mx(e.delay,j?2.48f:b.type==Heavy?1.89f:1.36f);
  if(!j&&outcome!=Parried)shift(e.pos,norm(v)*(b.type==Heavy?.52f:.33f));
  return;
 }
 if(dist>.1f)e.yaw=turnTo(dir);
 if(b.recover>0){b.intent=Recover;return;}
 bool los=clearLine(e.pos+Y*1.25f,hero+Y*1.15f);
 V lastSeen;if(Stealth77::search(j,dt,los,lastSeen)){b.intent=Flank;V dir=norm(planar(lastSeen-e.pos));if(dxz(lastSeen,e.pos)>.65f){if(!tryStep(e,dir,1.5f,dt,j)){V side=norm(cross(dir,Y))*b.side;if(!tryStep(e,side,1.25f,dt,j))b.side=-b.side;}e.yaw=turnTo(dir);}else e.yaw+=dt*.9f;return;}
 bool otherWinding=foes[1-j].hp>0&&foes[1-j].wind>0;
 bool ranged=j!=0;
 float reach=ranged?8.25f:2.32f;
 if(e.delay<=0&&dist<reach&&(los||(shade&&j))&&!otherWinding){
  if(Drill111::active())Drill111::run.leadMs=-1;
  b.attacks++;b.type=ranged?(shade?Ritual:Shot):(b.attacks%3==0?Heavy:Light);
  b.windTotal=b.type==Ritual?1.58f:b.type==Shot?1.18f:b.type==Heavy?1.24f:.79f;
  e.wind=b.windTotal;e.aim=b.type==Ritual?hero:e.pos+dir*(ranged?10.f:b.type==Heavy?3.0f:2.58f);
  if(b.type==Shot){V end;if(!shotClear(e.pos+Y*1.25f,e.aim+Y*1.25f,end))e.aim=end-Y*1.25f;}
  b.intent=Aiming;
  return;
 }
 V step={};float speed=ranged?1.63f:2.20f;
 if(!los&&!(shade&&j)){b.intent=Flank;V side=norm(cross(dir,Y))*b.side;step=norm(dir*.40f+side*.92f);}
 else if(ranged&&dist<3.4f&&e.delay>.45f){b.intent=Retreat;step=-dir;speed=1.33f;}
 else if(dist>(ranged?5.8f:1.56f)){b.intent=Advance;step=dir;}
 else if(dist<.95f){b.intent=Retreat;step=-dir;speed=1.3f;}
 else if(ranged&&dist>3.4f&&(e.delay>.55f||otherWinding)&&foes[1-j].hp>0){b.intent=Flank;step=norm(cross(dir,Y))*b.side;speed=.81f;}
 else if(!ranged&&otherWinding&&dist>1.2f){b.intent=Flank;step=norm(cross(dir,Y)*float(b.side)+dir*.20f);speed=1.06f;}
 else b.intent=Idle;
 if(len(step)>.1f){
  V other=planar(e.pos-foes[1-j].pos);
  if(foes[1-j].hp>0&&len(other)<1.25f)step=norm(step+norm(other)*1.3f);
  float slow=Feel21::reactions[j].drag>0?.47f:1.f;
  if(!legal(e.pos+step*.25f)){b.intent=Flank;V side=norm(cross(dir,Y))*b.side;
   if(!legal(e.pos+side*.28f)){b.side=-b.side;side=-side;}step=side;}
  if(b.intent==Flank)flanks++;
  if(!tryStep(e,step,speed*slow,dt,j))b.side=-b.side;
 }
 e.pos.y=lerp(e.pos.y,floorY(e.pos),lim(dt*12));
}
}
