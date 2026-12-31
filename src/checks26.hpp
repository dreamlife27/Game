// Live input regression for turning with an unsheathed blade. Film uses the
// same game update, poses and renderer as the interactive application.
void motionChecks(bool save,bool film=false){
 bool oldWood=woodland,oldHUD=showHUD,oldDist=distortion;int oldCam=cameraMode;
 woodland=true;arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;
 reset();decide(0);Grove::w.seconds=18;
 Grove::clean();positionAt(Grove::camps[2]+Z*8.0f);yaw=bodyAngle=0;
 menu=page=journal=help=book=examine=false;cameraMode=0;distortion=false;
 Kit::bag.wear[0]=0;Kit::draw=0;stamina=100;charge=100;hp=hpMax();
 actionCount=0;tact=tracking=connecting=false;attackCD=swing=faceLock=0;
 u8 keys[512]={};
 auto tick=[&](int n){for(int i=0;i<n;i++)update(1.f/60,keys);};
 auto err=[&](float target){return fabsf(Motion26::angleDelta(target,bodyAngle));};
 auto shot=[&](const char*name){
  if(!save&&!film)return;
  V oldEye=eye;float y=yaw,p=pitch,f=fov;bool hud=showHUD;showHUD=false;
  eye=hero+(film&&zone==3?V{3.75f,1.34f,-.52f}:V{3.3f,1.45f,-3.0f});V d=norm(hero+Y*.94f-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=37;
  shadowDirty=true;screen(name,true);eye=oldEye;yaw=y;pitch=p;fov=f;showHUD=hud;
 };
 auto frameCheck=[&](){
  Rig::Pose pose{};pose.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f);
  for(int j=0;j<Rig::Count;j++)expect(std::isfinite(pose.pt(j).x)&&std::isfinite(pose.pt(j).y)&&std::isfinite(pose.pt(j).z),"V26 finite pose");
  for(int h:{Rig::LHip,Rig::RHip})expect(fabsf(len(pose.pt(h)-pose.pt(h+1))-.427f)<.001f&&fabsf(len(pose.pt(h+1)-pose.pt(h+2))-.433f)<.001f,"V26 leg lengths");
  for(int a:{Rig::LShoulder,Rig::RShoulder})expect(fabsf(len(pose.pt(a)-pose.pt(a+1))-.312f)<.001f&&fabsf(len(pose.pt(a+1)-pose.pt(a+2))-.302f)<.001f,"V26 arm lengths");
  if(Kit::draw>.95f)expect(len(pose.pt(Rig::Grip)-pose.pt(Rig::RHand))<.001f,"V26 blade in grip");
 };
 V start=hero;
 act(0);expect(faceLock>0&&practiceTime>0&&Kit::draw<1&&swing>0,"V26 actual out of battle unsheathe");
 tick(12);expect(Kit::draw>0&&Kit::draw<1,"V26 blade draw blends");shot("v26-01-cekim.ppm");
 keys[7]=1;tick(43);frameCheck();
 expect(!inFight()&&faceLock==0&&Kit::draw>.95f&&err(PI*.5f)<.12f,"V26 sword out and turn right after swing");
 expect(dxz(start,hero)>.6f,"V26 armed movement");
 shot("v26-02-saga.ppm");
 keys[7]=0;keys[22]=1;tick(28);frameCheck();
 expect(Kit::draw>.95f&&err(PI)<.23f,"V26 sword out and second turn");shot("v26-03-geri.ppm");
 keys[22]=0;tick(35);expect(Kit::draw<.95f&&faceLock==0,"V26 sheathing no lock");
 yaw=-PI*.5f;tick(45);expect(err(yaw)<.10f,"V26 stationary camera pivot");
 keyDown(15);tick(24);expect(Motion26::manualDraw&&Kit::draw>.95f,"V26 manual unsheathe");
 keys[4]=1;yaw=0;tick(50);expect(Kit::draw>.95f&&err(-PI*.5f)<.16f,"V26 persistent blade permits steering");
 keys[4]=0;keyDown(15);tick(35);expect(!Motion26::manualDraw&&Kit::draw<.02f,"V26 manual sheathe");
 float prevYaw=bodyAngle;yaw=PI*.49f;tick(1);expect(fabsf(Motion26::angleDelta(bodyAngle,prevYaw))<.36f,"V26 turn has bounded angular step");
 tick(55);expect(err(yaw)<.13f,"V26 180 degree pivot finishes");
 // Facing during failed actions must not lock movement.
 yaw=0;stamina=0;faceLock=0;act(1);expect(faceLock==0,"V26 no lock on failed attack");
 stamina=100;tick(10);
 // Walking and running are measured on a clear strip; capture live lower-body motion.
 positionAt(Grove::camps[2]+Z*8.0f);yaw=bodyAngle=0;faceLock=0;keys[26]=1;
 int planted=0;float topSpeed=0;V old=hero;
 for(int i=0;i<48;i++){tick(1);frameCheck();for(auto &p:Motion26::feet)if(p.stance&&p.blend>.7f)planted++;topSpeed=mx(topSpeed,dxz(old,hero)*60);old=hero;}
 expect(planted>18&&topSpeed>1.45f,"V26 live foot contacts and walking speed");
 shot("v26-04-yuruyus.ppm");keys[225]=1;
 for(int i=0;i<37;i++){tick(1);frameCheck();}
 expect(Kit::run>.8f,"V26 walk to run blend");shot("v26-05-kosu.ppm");
 keys[225]=keys[26]=0;tick(28);expect(len(Motion26::velocity)<.1f&&speedMix<.09f,"V26 settles after input release");
 // Actual combat: hand-held sword follows the target during contact,
 // then player controls steering before the sword is put away.
 woodland=false;arena=true;zone=2;story=Memory{};story.path=0;story.origin=0;story.stage=6;
 fight=Trial{};skill=Effects{};freshPlus();openPage(0);positionAt({0,0,8.3f});
 hp=hpMax();charge=100;stamina=100;Kit::bag.wear[0]=0;Kit::draw=1;
 attackCD=swing=castTimer=comboTime=evade=faceLock=0;connecting=false;
 foes[0]={hero-Z*1.75f,{},500,500,99,0,20,0,0,0,PI,0};foes[1]=Foe{};
 foes[0].pos.y=floorY(foes[0].pos);
 act(0);expect(connecting&&faceLock>0,"V26 contact lock during combat");
 keys[7]=1;tick(5);expect(err(0)<.20f,"V26 preserves contact orientation");tick(40);
 expect(!connecting&&faceLock==0&&Kit::draw>.95f&&err(PI*.5f)<.14f&&foes[0].hp<500,"V26 combat contact and turn while drawn");
 frameCheck();shot("v26-06-savas.ppm");keys[7]=0;
 // Record an uninterrupted gameplay demonstration, not an animation mock-up.
 if(film){
  arena=false;woodland=true;reset();decide(0);Grove::w.seconds=18;Grove::clean();positionAt({154,0,2.7f});
  menu=page=journal=help=book=examine=false;Kit::bag.wear[0]=0;stamina=100;charge=100;attackCD=swing=0;
  // Camera stays on one side; directional inputs remain independent of this recording camera.
  for(int n=0;n<116;n++){
   memset(keys,0,sizeof(keys));
   yaw=0;
   if(n<20)keys[26]=1;
   else if(n<32){keys[26]=1;keys[225]=1;}
   else if(n<45){keys[26]=1;}
   else if(n<64){if(n==45)act(1);keys[7]=1;}
   else if(n<83){if(n==66){attackCD=0;act(0);}keys[22]=1;}
   else if(n<96)keys[4]=1;
   else yaw=PI;
   tick(3);frameCheck();expect(Grove::pass(hero),"V26 film walkable");
   char filename[64];snprintf(filename,sizeof(filename),"v26-film-%03d.ppm",n);shot(filename);
  }
 }
 arena=false;woodland=oldWood;showHUD=oldHUD;distortion=oldDist;cameraMode=oldCam;reset();
 printf("PASS | V26 practice and combat turning, draw blend, continuous action timing, 100-joint poses, %d planted contacts, walk %.2f m/s, settle and pivot\n",planted,topSpeed);
}
