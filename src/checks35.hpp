struct MotionResult35{double drift=0;float maximum=0;int samples=0;float distance=0,minGround=1e6f;};
void fixture35(){
 woodland=true;arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;
 reset();decide(0);Grove::w.seconds=18;Grove::clean();
 positionAt(Grove::camps[2]+Z*8.0f);yaw=bodyAngle=0;page=0;
 menu=journal=help=book=examine=false;cameraMode=0;distortion=false;prologue=0;
 Kit::bag.wear[0]=0;stamina=100;charge=100;hp=hpMax();swing=faceLock=attackCD=0;connecting=false;
}
void animateTick35(const u8*k){Anim35::beforeTick();update(1.f/60,k);Anim35::afterTick();}
void limbCheck35(const Rig::Pose&pose){
 for(int j=0;j<Rig::Count;j++){
  V p=pose.pt(j);expect(std::isfinite(p.x+p.y+p.z),"V35 finite rig");
  auto a=pose.j[j].world;if(!(fabsf(len(a.x)-1)<.01f&&fabsf(len(a.y)-1)<.01f&&fabsf(len(a.z)-1)<.01f))fprintf(stderr,"V35 rig joint %d axes %.5f %.5f %.5f weapon %d draw %.3f\n",j,len(a.x),len(a.y),len(a.z),Kit::weapon(),Kit::draw);expect(fabsf(len(a.x)-1)<.01f&&fabsf(len(a.y)-1)<.01f&&fabsf(len(a.z)-1)<.01f,"V35 orthonormal frames");
 }
 for(int h:{Rig::LHip,Rig::RHip})expect(fabsf(len(pose.pt(h)-pose.pt(h+1))-.427f)<.001f&&fabsf(len(pose.pt(h+1)-pose.pt(h+2))-.433f)<.001f,"V35 constant leg lengths");
 for(int h:{Rig::LShoulder,Rig::RShoulder})expect(fabsf(len(pose.pt(h)-pose.pt(h+1))-.312f)<.001f&&fabsf(len(pose.pt(h+1)-pose.pt(h+2))-.302f)<.001f,"V35 constant arm lengths");
 if(Kit::draw>.95f)expect(len(pose.pt(Rig::Grip)-pose.pt(Rig::RHand))<.001f,"V35 weapon in hand");
}
MotionResult35 contacts35(bool modern){
 Anim35::enabled=modern;fixture35();u8 keys[512]={};keys[26]=1;V start=hero;
 MotionResult35 r;V last[2],anchor[2];bool locked[2]={};float runMax=0;
 for(int i=0;i<150;i++){
  if(i==72)keys[225]=1;
  if(i==116)keys[225]=0;
  animateTick35(keys);Rig::Pose p{};p.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f);limbCheck35(p);
  runMax=mx(runMax,Kit::run);
  for(int j=0;j<2;j++){
   int h=j?Rig::RHip:Rig::LHip,heel=j?Rig::RHeel:Rig::LHeel;auto&f=Motion26::feet[j];
   bool stable=f.stance&&f.blend>.92f&&speedMix>.76f;
   V ankle=p.pt(h+2);
   if(stable){
    float clearance=mn(p.pt(h+3).y-floorY(p.pt(h+3)),p.pt(heel).y-floorY(p.pt(heel)));
    r.minGround=mn(r.minGround,clearance);
    if(locked[j]&&dxz(anchor[j],f.anchor)<.001f){float d=dxz(ankle,last[j]);r.drift+=d;r.maximum=mx(r.maximum,d);r.samples++;}
   }
   locked[j]=stable;last[j]=ankle;anchor[j]=f.anchor;
  }
  if(i==149)r.distance=dxz(start,hero);
 }
 expect(runMax>.80f&&r.samples>45&&r.distance>2,"V35 real walk/run/plant samples");
 keys[26]=0;for(int i=0;i<40;i++)animateTick35(keys);
 expect(len(Motion26::velocity)<.09f&&speedMix<.09f&&Kit::run<.05f,"V35 smooth settle");
 printf("V35 contact | %s | %d planted pairs | mean %.4f mm/tick | max %.3f mm | min heel/toe joint clearance %.3f mm | distance %.4f m\n",modern?"modern":"legacy",r.samples,r.drift/r.samples*1000,r.maximum*1000,r.minGround*1000,r.distance);fflush(stdout);
 return r;
}
float gripError35(const Rig::Pose&p,int weapon){
 V hand=p.pt(Rig::RHand),dir=norm(p.pt(Rig::Blade)-hand),left=p.pt(Rig::LHand);
 float along=lim(dot(left-hand,dir),weapon==5?.24f:.12f,weapon==5?.43f:.44f);
 return len(left-(hand+dir*along));
}
void graph35Checks(bool photo=false){
 using namespace Anim35;
 // Real graph blend invariants and response to a blocked sprint.
 Graph g;float maxDelta=0;
 for(int i=0;i<300;i++){
  bool run=i>=50&&i<160,duck=i>=210&&i<240,dodge=i>=240&&i<255;
  float speed=i<20||i>=255?0:i<50?1.98f:i<110?4.18f:i<160?0:i<210?1.98f:i<240?.94f:7.0f;
  float old=g.run;g.advance(speed,1.f/60,run,duck,dodge,i>=160&&i<178?.9f:0);
  float sum=0;for(float w:g.weight){expect(w>=0&&w<=1.001f,"V35 convex blend");sum+=w;}
  expect(fabsf(sum-1)<.0001f,"V35 normalized blend tree");maxDelta=mx(maxDelta,fabsf(old-g.run));
  if(i==100)expect(g.run>.95f&&g.state==Run,"V35 run state");
  if(i==155)expect(g.run<.02f&&g.state==Idle,"V35 no run while blocked");
  if(i==239)expect(g.state==Crouch,"V35 crouch state");
  if(i==254)expect(g.state==Dodge,"V35 dodge state");
 }
 expect(maxDelta<.19f,"V35 bounded run transition");
 auto legacy=contacts35(false),modern=contacts35(true);
 expect(fabsf(legacy.distance-modern.distance)<.04f,"V35 unchanged travel distance");
 expect(modern.drift/modern.samples<legacy.drift/legacy.samples,"V35 lower planted foot drift");
 expect(modern.minGround>-.05f,"V35 terrain joint clearance");
 // Test actual soft transition and weapon support across static and walking poses.
 fixture35();float errors[2]={},peak[2]={};
 for(int mode=0;mode<2;mode++){
  enabled=mode;int n=0;
  for(int w:{3,5,6}){
   Kit::bag.wear[0]=w;Kit::draw=1;
   for(float run:{0.f,.5f,1.f})for(int j=0;j<12;j++){
    Kit::run=run;
    Rig::Pose p;p.build(hero,.8f,6,j*TAU/12,run?1.f:0.f,0,.96f);
    limbCheck35(p);float d=gripError35(p,w);errors[mode]+=d;peak[mode]=mx(peak[mode],d);n++;
   }
  }
  printf("V35 support | %s | %d poses | mean %.2f mm max %.2f mm\n",mode?"modern":"legacy",n,errors[mode]/n*1000,peak[mode]*1000);fflush(stdout);
 }
 expect(errors[1]<errors[0]&&peak[1]<.13f,"V35 improved two handed grip");
 enabled=true;fixture35();u8 keys[512]={};keys[26]=1;
 for(int i=0;i<25;i++)animateTick35(keys);
 expect(Anim35::pair,"V35 two live snapshots");
 Sample end=capture();stage(.5f);expect(staged&&len(visual.pos-mix(previous.pos,current.pos,.5f))<.00001f,"V35 stage midpoint");
 V actual=hero;float phase=gaitPhase;
 {PoseScope sc;expect(sc.active&&len(hero-visual.pos)<.00001f,"V35 render-only scope");Rig::Pose p;p.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f);limbCheck35(p);}
 expect(hero.x==actual.x&&hero.y==actual.y&&hero.z==actual.z&&gaitPhase==phase,"V35 gameplay pose restored");
 auto a=previous,b=current;a.phase=TAU-.05f;b.phase=.05f;a.angle=PI-.04f;b.angle=-PI+.04f;
 auto middle=blend(a,b,.5f);expect(fabsf(Motion26::angleDelta(middle.phase,0))<.001f&&fabsf(fabsf(middle.angle)-PI)<.001f,"V35 circular interpolation");
 stage(.5f);render();checkGL();expect(len(hero-end.pos)<.00001f&&gaitPhase==end.phase,"V35 real GPU frame state restored");staged=false;
 positionAt(Grove::camps[1]+Z*8);stage(.5f);expect(!staged,"V35 no interpolation across teleport");
 // Deterministic NPC route sample: same schedules and path endpoints,
 // acceleration ramp at leg start/end, smoothed task yaw.
 Living::ensure();int n=0;
 for(int i=0;i<int(Living::people.size());i++){
  float period=Living::period(Living::people[i]);
  for(float t=0;t<period;t+=.53f){
   auto p=Living::sample(i,t);expect(Grove::pass(p.p)&&std::isfinite(p.yaw)&&p.motion>=0&&p.motion<=1.001f&&p.taskWeight>=0&&p.taskWeight<=1,"V35 NPC walkable blend");n++;
  }
 }
 printf("PASS | V35 NPC %d deterministic route samples, convex graph, support and live render interpolation\n",n);
 puts("PASS | V35 animation integration");
}
void film35(){
 Anim35::enabled=true;fixture35();showHUD=false;showBones=false;positionAt({154,0,2.7f});
 u8 keys[512]={};Tech33::Clock sim;
 for(int n=0;n<100;n++){
  memset(keys,0,sizeof(keys));
  if(n<21)keys[26]=1;
  else if(n<39){keys[26]=1;keys[225]=1;}
  else if(n<49){}
  else if(n<65){if(n==49)keyDown(15);yaw=PI*.5f;}
  else if(n<83){keys[26]=1;}
  else if(n<94){if(n==83)act(0);keys[4]=1;}
  sim.advance(1./20.,[&]{animateTick35(keys);return true;});
  Anim35::stage(float(sim.carry/Tech33::step));
  V old=eye;float y=yaw,p=pitch,f=fov;
  // Keep the camera on the same side while actual gameplay inputs steer.
  eye=hero+V{3.9f,1.56f,-2.15f};V dir=norm(hero+Y*.94f-eye);yaw=turnTo(dir);pitch=asinf(dir.y);fov=42;
  shadowDirty=true;char name[96];snprintf(name,sizeof(name),"v35-film-%03d.ppm",n);screen(name,true);
  Anim35::staged=false;eye=old;yaw=y;pitch=p;fov=f;expect(Grove::pass(hero),"V35 film navigation");
 }
 puts("PASS | V35 100 real gameplay frames at 20 FPS");
}
