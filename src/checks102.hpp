void checks102(bool save){
 // 1. Verify all 7 CC0 Mesh2Motion clips are finite, clamped, and distinct.
 expect(M2MActions::Clips==7,"V102 7 baked CC0 clips");
 for(int c=0;c<M2MActions::Clips;c++){
  for(int f=0;f<M2MActions::Frames;f++){
   auto p=M2MActions::sample(c,float(f)/(M2MActions::Frames-1));
   for(float x:p.v)expect(std::isfinite(x)&&fabsf(x)<1.5f,"V102 finite M2M features");
   for(int si=0;si<2;si++){
    expect(len(p.wrist(si))<=.585f,"V102 M2M wrist within reach");
    expect(len(p.elbow(si))>.95f,"V102 M2M unit elbow pole");
   }
  }
 }
 float diff12=len(M2MActions::sample(M2MActions::Slash,.5f).wrist(1)-M2MActions::sample(M2MActions::SlashB,.5f).wrist(1));
 float diff23=len(M2MActions::sample(M2MActions::SlashB,.5f).wrist(1)-M2MActions::sample(M2MActions::SlashC,.5f).wrist(1));
 expect(diff12>.1f&&diff23>.1f,"V102 distinct combo 1/2/3 clips");

 // 2. Verify 110 ms combat input buffer fires on first legal frame and expires cleanly.
 reset();decide(0);zone=2;story.stage=6;
 foes[0].hp=120;foes[0].maxHP=120;foes[0].pos=hero-Z*1.9f;foes[0].hit=foes[0].wind=foes[0].slash=0;
 foes[1].hp=0;
 u8 keys[512]={};
 InputBuf102::clear();
 attackCD=.06f;evade=0;swing=0;connecting=false;stamina=100;charge=100;hp=hpMax();
 act(0);
 expect(InputBuf102::kind==0&&InputBuf102::timer>.05f,"V102 early attack buffered");
 for(int i=0;i<6;i++)update(1.f/60,keys);
 expect(swing>0||connecting||attackCD>.1f,"V102 buffered attack executes automatically");
 expect(InputBuf102::kind==-1,"V102 buffer cleared after consume");

 InputBuf102::clear();
 attackCD=.25f;evade=0;swing=0;connecting=false;
 act(1);
 expect(InputBuf102::kind==1,"V102 heavy buffered");
 for(int i=0;i<9;i++)update(1.f/60,keys);
 expect(InputBuf102::kind==-1&&swing<=0.001f,"V102 stale buffer expires cleanly");

 // 3. Verify player Combo 2, HeavySlam, and enemy HitChest + HeavySlam poses and limb integrity.
 auto poseDelta=[&](bool enemyTest,int mode,const char* name){
  fixture35();menu=false;page=0;showHUD=false;Kit::open=false;
  story.stage=6;zone=3;positionAt({154,0,2.7f});
  Kit::draw=1.f;practiceTime=1.5f;
  Rig::Pose offP,onP;
  if(!enemyTest){
   attackType=mode==1?1:0;combo=mode==1?1:2;swing=.26f;swingTime=.45f;
   M2MActions::enabled=false;offP.build(hero,bodyAngle,6,0,0,0,.96f,.45f);
   M2MActions::enabled=true;onP.build(hero,bodyAngle,6,0,0,0,.96f,.45f);
   limbCheck35(onP);
   if(name){
    V oldE=eye;float oy=yaw,op=pitch,of=fov;
    V fwd=cross(Y,flat(bodyAngle)),rt=flat(bodyAngle);
    eye=hero+fwd*2.15f+rt*1.65f+Y*1.45f;V d=norm(hero+Y*.98f-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=44;
    shadowDirty=true;screen(name,save);eye=oldE;yaw=oy;pitch=op;fov=of;
   }
   return len(onP.pt(Rig::RHand)-offP.pt(Rig::RHand))+len(onP.j[Rig::Chest].world.z-offP.j[Rig::Chest].world.z);
  }
  arrive(2);story.stage=6;zone=2;menu=false;page=0;showHUD=false;
  foes[0].hp=100;foes[0].pos=hero+Z*1.8f;foes[0].yaw=PI;foes[0].hit=mode==0?.24f:0.f;foes[0].wind=mode==1?.85f:0.f;foes[0].slash=0;
  foes[1].hp=0;foes[1].death=0;
  M2MActions::enabled=false;offP.build(foes[0].pos,PI,5,0,0,0,.96f);
  M2MActions::enabled=true;onP.build(foes[0].pos,PI,5,0,0,0,.96f);
  limbCheck35(onP);
  if(name){
   V oldE=eye;float oy=yaw,op=pitch,of=fov;
   eye=foes[0].pos+V{1.9f,1.45f,-1.8f};V d=norm(foes[0].pos+Y*1.0f-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=44;
   shadowDirty=true;screen(name,save);eye=oldE;yaw=oy;pitch=op;fov=of;
  }
  return len(onP.pt(Rig::RHand)-offP.pt(Rig::RHand))+len(onP.j[Rig::Chest].world.z-offP.j[Rig::Chest].world.z);
 };
 float dC2=poseDelta(false,0,"v102-combo2.ppm");
 float dHv=poseDelta(false,1,"v102-heavy.ppm");
 float dEHit=poseDelta(true,0,"v102-enemy-hit.ppm");
 float dESlam=poseDelta(true,1,nullptr);
 expect(dC2>.05f&&dHv>.05f&&dEHit>.03f&&dESlam>.05f,"V102 combo/heavy/enemy M2M pose deltas");
 M2MActions::enabled=true;InputBuf102::clear();
 printf("PASS V102: 7 CC0 clips, 110ms input buffer, Combo2 (%.3f) / Heavy (%.3f) / EnemyHit (%.3f) / EnemySlam (%.3f).\n",dC2,dHv,dEHit,dESlam);
}
