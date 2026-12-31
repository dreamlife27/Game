// VERAXIS V21 - transient combat feedback, not part of the save format.
namespace Feel21 {
enum Surface{Air,Stone,Metal,Wood,Earth,Armor,Spirit,Flesh};
enum Attack{Melee,Ranged,Magic,Blocked};
struct Light{V pos,col;float life,total;};
struct Reaction{V dir;float life,strength,drag;};
Light lights[4]={};
Reaction reactions[2]={};
float shake=0,kick=0,kickSide=0,zoom=0,clock=0,marker=0,guardRecoil=0,chargeStep=0;
V markPos={};int lightHead=0,lastSurface=Air,lastAttack=Melee,hits=0,shots=0,casts=0,blocks=0,chargeTicks=0;
bool reduced=false,liveTest=false,casting=false,quietImpact=false;
int pending=-1,target=-1;float wind=0,windTotal=0;
float pauseFor(int kind,bool heavy,bool finisher){
 return kind==Melee?(heavy?.092f:finisher?.068f:.034f):kind==Ranged?(heavy?.054f:.034f):kind==Magic?(heavy?.083f:.033f):.042f;
}
void clear(){
 for(auto&l:lights)l={};
 for(auto&r:reactions)r={};
 shake=kick=kickSide=zoom=marker=guardRecoil=chargeStep=wind=windTotal=0;pending=target=-1;casting=quietImpact=false;hitPause=0;
}
void cancel(){pending=target=-1;wind=windTotal=chargeStep=0;}
void light(V at,V col,float time){lights[lightHead++%4]={at,col,time,time};}
float pan(V at){return lim(dot(planar(at-hero),flat(yaw))*.19f,-.85f,.85f);}
V color(int s){switch(s){
 case Stone:return {.78f,.65f,.48f};case Metal:return {4.8f,1.65f,.24f};case Wood:return {1.22f,.66f,.22f};
 case Earth:return {.68f,.48f,.26f};case Armor:return {4.4f,1.24f,.27f};case Spirit:return pathGlow();case Flesh:return {.86f,.19f,.12f};default:return {1.55f,.47f,.15f};}}
void cameraImpulse(float s,float f){shake=mx(shake,s);zoom=mx(zoom,f);}
void freeze(int kind,bool heavy,bool finish=false){
 if(!testing||liveTest)hitPause=mx(hitPause,pauseFor(kind,heavy,finish));
}
void contact(V at,int s,int kind,bool heavy,bool enemy,bool finish=false){
 lastSurface=s;lastAttack=kind;V col=kind==Magic?pathGlow():color(s);
 int particles=heavy?44:22;
 CombatFX::emit(at,col,particles,heavy?4.8f:3.15f,.62f,(s==Earth||s==Stone||s==Wood)?4:s==Spirit?1:0);
 if(s==Armor||s==Metal||s==Stone){CombatFX::emit(at,{4.4f,1.5f,.27f},heavy?18:9,4.8f,.34f,0);light(at,col*.62f,.16f);}
 if(s==Earth||s==Wood||s==Stone)CombatFX::emit(at,color(s)*.34f,heavy?13:7,1.0f,.67f,3);
 if(kind==Magic)light(at,col*1.4f,.35f);
 if(heavy||finish){CombatFX::wave(at-Y*.55f,col*.72f,heavy?1.35f:.85f,.33f,s==Spirit?1:0);CombatFX::emit(at,col*.6f,heavy?12:6,1.45f,.48f,3);}
 Audio::combat(kind==Blocked?3:kind==Magic?6:1,s,heavy?1.f:.72f,pan(at),route());
 cameraImpulse(kind==Blocked?.32f:heavy?.65f:finish?.46f:.21f,heavy?2.1f:finish?1.25f:.55f);
 if(enemy){hits++;marker=.23f;markPos=at;if(kind==Ranged)Audio::combat(8,s,.65f,0,route());}
 else if(kind==Blocked){blocks++;guardRecoil=.88f;}
 freeze(kind,heavy,finish);
}
void windup(bool heavy){Audio::combat(0,Air,heavy?1.f:.68f,0,route());}
void shot(V from,V to,int weapon,bool heavy,int surface,bool targetHit){
 shots++;lastAttack=Ranged;V c=CombatFX::tint(weapon);
 CombatFX::shot(from,to,weapon,heavy,false);
 CombatFX::emit(from,c,heavy?24:12,4.4f,.24f,0);
 // The energy pistol and staff have no physical cartridge; only the cell rifle ejects a spent capsule.
 if(weapon==5){CombatFX::emit(from+flat(yaw)*.16f,{.69f,.45f,.21f},1,2.6f,.58f,5);Audio::combat(5,Metal,.33f,.35f,route());}
 CombatFX::emit(from,{.21f,.22f,.21f},heavy?9:5,.68f,.68f,3);
 light(from,c*2.2f,.10f);
 kick=mx(kick,heavy?1.0f:weapon==5?.76f:.47f);kickSide=(shots%2?1:-1)*kick;
 cameraImpulse(heavy?.45f:.23f,heavy?1.5f:.70f);
 Audio::combat(4,Air,heavy?1.f:.76f,0,route());
 if(!targetHit&&surface!=Air)contact(to,surface,Ranged,heavy,false);
}
void react(Foe&e,V dir,float strength){
 int idx=int(&e-foes);if(idx>=0&&idx<2){auto&r=reactions[idx];r.dir=dir;r.life=.30f;r.strength=strength;}
}
void startCharge(int k,int id){
 pending=k;target=id;windTotal=wind=k==2?.48f:k==3?.32f:.21f;chargeStep=0;
 Audio::combat(7,Spirit,k==2?1.f:.65f,0,route());light(hero+Y*1.35f,pathGlow()*.65f,windTotal);
}
void released(int k,V to){
 casts++;V c=pathGlow();light(hero+Y*1.2f,c*(k==2?2.8f:1.55f),.45f);
 light(to+Y*1.1f,c*1.6f,.35f);
 CombatFX::wave(hero+Y*.06f,c,k==2?3.6f:1.55f,.55f,route());cameraImpulse(k==2?.60f:.28f,k==2?2.5f:1.1f);
 Audio::combat(6,Spirit,k==2?1.f:.68f,0,route());freeze(Magic,k==2);
}
void realTick(float dt){
 clock+=dt;shake=mx(0,shake-dt*2.8f);kick*=expf(-dt*11);kickSide*=expf(-dt*13);
 zoom*=expf(-dt*8);marker=mx(0,marker-dt);guardRecoil*=expf(-dt*10);
 for(auto &l:lights)l.life=mx(0,l.life-dt);
 for(auto&r:reactions)r.life=mx(0,r.life-dt);
}
}
void feelCamera(){
 if(closeUp||menu)return;
 float m=Feel21::reduced?.18f:1.f;
 float s=Feel21::shake*m;
 eye=eye+flat(yaw)*(.055f*s*sinf(Feel21::clock*97.f))+Y*(.027f*s*cosf(Feel21::clock*113.f));
 yaw+=m*(.0095f*Feel21::kickSide+.004f*s*sinf(Feel21::clock*86.f));
 pitch+=m*(.028f*Feel21::kick+.006f*s*cosf(Feel21::clock*91.f));
 fov=lim(fov-Feel21::zoom*m,31,78);
}
void feelUniforms(){
 for(int i=0;i<4;i++){char name[40];auto &l=Feel21::lights[i];
  snprintf(name,sizeof(name),"feelPos[%d]",i);uni(name,l.pos);
  snprintf(name,sizeof(name),"feelCol[%d]",i);uni(name,l.total>0?l.col*(sq(l.life/l.total)*flashScale()):V{});
 }
}
