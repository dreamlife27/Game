// Integration checks exercise the live timing path (including actual hitstop).
void feelChecks(bool save){
 using namespace Feel21;
 bool oldReduced=reduced,oldAudio=audioOn;
 u8 keys[512]={};
 std::vector<int16_t> pcm;
 auto audioFrame=[&](){
  if(!save)return;float data[1600];Audio::fill(nullptr,(u8*)data,sizeof(data));
  for(float x:data)pcm.push_back(int16_t(lim(x,-1.f,1.f)*32760));
 };
 auto tick=[&](int n){for(int j=0;j<n;j++){update(1.f/60,keys);audioFrame();}};
 auto setup=[&](int path,int arm,float dist){
  story=Memory{};story.path=path;story.origin=0;story.clue=1;story.stage=6;
  zone=2;arena=true;fight=Trial{};skill=Effects{};freshPlus();openPage(0);menu=tree.open=book=help=journal=examine=false;
  positionAt({0,0,8.3f});hp=hpMax();charge=100;stamina=100;attackCD=swing=castTimer=comboTime=evade=faceLock=0;combo=0;connecting=false;
  Kit::bag.own[0]|=127;Kit::bag.wear[0]=arm;Kit::draw=1;
  foes[0]={hero-Z*dist,{},750,750,100,0,10,0,0,0,PI,0};
  foes[1]={hero+X*1.6f-Z*(dist+.8f),{},750,750,100,0,10,0,0,0,PI,0};
  foes[0].pos.y=floorY(foes[0].pos);foes[1].pos.y=floorY(foes[1].pos);
  cameraMode=0;bodyAngle=yaw=0;pitch=-.18f;fov=64;camera();liveTest=true;audioOn=true;
  for(auto &l:Audio::layers)l={};
 };
 auto captureFrame=[&](const char*name){if(save)screen(name,true);};
 auto awaitHit=[&](int old){for(int i=0;i<65&&hits==old;i++)tick(1);expect(hits>old,"V21 real contact");};
 expect(fabsf(pauseFor(Melee,true,false)-.092f)<.001f&&pauseFor(Melee,false,true)>pauseFor(Melee,false,false),"V21 hitstop tiers");
 setup(0,0,1.65f);int before=hits;float oldHP=foes[0].hp;act(1);expect(foes[0].hp==oldHP&&swing>0,"V21 anticipation before contact");
 tick(8);captureFrame("v21-anticipation.ppm");awaitHit(before);
 expect(foes[0].hp<oldHP&&hitPause>.07f&&lastAttack==Melee&&lastSurface==Armor&&reactions[0].life>0,"V21 heavy blade impact");
 expect(Audio::layerCount()>=2&&shake>0,"V21 layered sound and camera");captureFrame("v21-melee.ppm");
 float clockBefore=elapsed,remain=swing;tick(2);expect(elapsed==clockBefore&&swing==remain,"V21 hitstop actually freezes simulation");
 tick(9);expect(swing<remain,"V21 recovery resumes");tick(30);expect(hitPause<=0&&swing<=0,"V21 recovery finishes");
 setup(0,0,2);V end;int surface;expect(!traceSurface({0,1,8},{7.2f,1,8},end,surface)&&surface==Stone,"V21 stone collision");
 expect(!traceSurface({0,1,8},{0,-.6f,9},end,surface)&&surface==Earth,"V21 earth collision");
 hero={5.6f,floorY({5.6f,0,8}),8};bodyAngle=yaw=PI*.5f;strikeDir=X;camera();attackType=1;int b=blocks;practiceStrike();expect(blocks>b&&guardRecoil>.5f,"V21 wall rebounds");
 captureFrame("v21-wall.ppm");tick(35);
 guardBuff=0;iFrames=0;float playerHP=hp;hurt(12,true);expect(hp<playerHP&&Audio::layerCount()>0,"V21 exposed-body contact sound");
 setup(0,5,5.2f);before=hits;int fired=shots;oldHP=foes[0].hp;act(1);awaitHit(before);
 expect(shots==fired+1&&foes[0].hp<oldHP&&lastAttack==Ranged&&marker>0&&kick>.5f,"V21 rifle hit, impulse and marker");
 bool shell=false,smoke=false,tracer=false;for(auto&p:CombatFX::p)if(p.life>0){shell|=p.kind==5;smoke|=p.kind==3;}
 for(auto&q:CombatFX::b)tracer|=q.life>0;
 expect(shell&&smoke&&tracer,"V21 ejection, smoke, live tracer");captureFrame("v21-rifle.ppm");
 V oldEye=eye;float oldYaw=yaw,oldPitch=pitch,oldFov=fov;closeUp=false;feelCamera();float fullDelta=fabsf(pitch-oldPitch);
 eye=oldEye;yaw=oldYaw;pitch=oldPitch;fov=oldFov;reduced=true;feelCamera();expect(fabsf(pitch-oldPitch)<fullDelta*.25f,"V21 reduced movement");
 eye=oldEye;yaw=oldYaw;pitch=oldPitch;fov=oldFov;reduced=false;tick(40);
 for(int path=0;path<3;path++){
  setup(path,0,4.f);int c=casts;float energyBefore=charge,life=foes[0].hp;int ticks=chargeTicks;
  int k=path==0?3:path==1?3:1;usePower(k,0);
  expect(pending==k&&wind>0&&charge==energyBefore&&foes[0].hp==life,"V21 charge before cast, no early debit or damage");
  tick(8);expect(chargeTicks>ticks&&pending==k,"V21 charge particles");
  if(path==0)captureFrame("v21-charge.ppm");
  for(int j=0;j<50&&casts==c;j++)tick(1);
  expect(casts==c+1&&pending<0&&foes[0].hp<life&&charge<energyBefore,"V21 cast real damage and cost");
  if(path==1||path==2)expect(reactions[path==1?1:0].drag>0,"V21 magic slow");
  captureFrame(path==0?"v21-norm.ppm":path==1?"v21-kunbit.ppm":"v21-omnis.ppm");tick(45);
 }
 setup(0,0,3.9f);int c=casts;usePower(3,0);expect(pending>=0,"V21 cast cancellation setup");act(2);tick(32);expect(pending<0&&casts==c,"V21 evasive cancellation");
 // Audio mixer test offline: independent stereo layers must have real signal.
 float out[4096]={};Audio::combat(4,Air,1,0,0);Audio::combat(1,Metal,.9f,.6f,0);Audio::combat(8,Armor,.5f,0,0);
 expect(Audio::layerCount()>=5,"V21 polyphonic layers coexist");Audio::fill(nullptr,(u8*)out,sizeof(out));float rms=0,stereo=0;
 for(int i=0;i<4096;i+=2){rms+=sq(out[i])+sq(out[i+1]);stereo+=sq(out[i]-out[i+1]);}
 expect(rms>5&&stereo>.05f,"V21 PCM audio and stereo signal");
 if(save&&!pcm.empty()){
  FILE*f=fopen("v21-combat-audio.wav","wb");expect(f!=nullptr,"V21 wav output");
  uint32_t bytes=uint32_t(pcm.size()*2),riff=36+bytes,fmt=16,rate=48000,byteRate=192000;uint16_t format=1,ch=2,block=4,bits=16;
  fwrite("RIFF",1,4,f);fwrite(&riff,4,1,f);fwrite("WAVEfmt ",1,8,f);fwrite(&fmt,4,1,f);fwrite(&format,2,1,f);fwrite(&ch,2,1,f);fwrite(&rate,4,1,f);fwrite(&byteRate,4,1,f);fwrite(&block,2,1,f);fwrite(&bits,2,1,f);fwrite("data",1,4,f);fwrite(&bytes,4,1,f);fwrite(pcm.data(),2,pcm.size(),f);fclose(f);
 }
 liveTest=false;reduced=oldReduced;audioOn=oldAudio;arena=false;reset();
 printf("PASS | V21 anticipation, live freeze, recovery, surface collision, rifle ejection/tracer/marker, charge/3 paths/cancel, polyphonic stereo (RMS %.3f)\n",sqrtf(rms/4096));
}
