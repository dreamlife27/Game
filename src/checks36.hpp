void motion36Checks(){
 using namespace Mocap36;
 for(int c=0;c<Clips;c++){
  for(int n=0;n<Frames;n++){
   auto f=sample(c,n/float(Frames));
   for(float x:f.v)expect(std::isfinite(x)&&fabsf(x)<2,"V36 finite captured features");
   for(int j=0;j<2;j++)expect(len(f.wrist(j))<.64f&&len(f.elbow(j))>.95f,"V36 retarget bounds");
  }
  auto a=sample(c,.99999f),b=sample(c,.00001f);float error=0;
  for(int i=0;i<Features;i++)error=mx(error,fabsf(a.v[i]-b.v[i]));
  expect(error<.002f,"V36 loop seam");
 }
 float distinct=0;
 for(int n=0;n<Frames;n++){auto a=sample(0,n/float(Frames)),b=sample(1,n/float(Frames));distinct+=len(a.wrist(0)-b.wrist(0));}
 expect(distinct/Frames>.01f,"V36 independent capture styles");
 enabled=false;auto old=contacts35(true);enabled=true;auto now=contacts35(true);
 expect(fabsf(old.distance-now.distance)<.00001f&&now.samples>45&&now.minGround>-.05f,"V36 collision distance and contacts");
 printf("V36 V35 -> V36 | planted mean %.4f -> %.4f mm | peak %.3f -> %.3f mm | paired samples %d -> %d\n",old.drift/old.samples*1000,now.drift/now.samples*1000,old.maximum*1000,now.maximum*1000,old.samples,now.samples);
 fixture35();u8 k[512]={};k[26]=1;V oldWrist{};double diff=0,hipDiff=0;int frames=0;float maxSpring=0,maxStep=0;
 for(int i=0;i<200;i++){
  if(i==70)k[225]=1;
  if(i==125){k[225]=0;k[26]=0;k[4]=1;yaw+=PI*.5f;}
  if(i==160)k[4]=0;
  animateTick35(k);
  Rig::Pose a,b;enabled=false;a.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f);enabled=true;b.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f);
  limbCheck35(b);diff+=len(a.pt(Rig::LWrist)-b.pt(Rig::LWrist));hipDiff+=len(a.pt(Rig::Pelvis)-b.pt(Rig::Pelvis));frames++;
  if(i>0)maxStep=mx(maxStep,len(b.pt(Rig::LWrist)-oldWrist));
  oldWrist=b.pt(Rig::LWrist);maxSpring=mx(maxSpring,fabsf(visual.pitch)+fabsf(visual.roll));
  expect(visual.walk>=0&&visual.walk<=1&&visual.run>=0&&visual.run<=1&&maxSpring<1.12f,"V36 bounded physical response + crossfade");
 }
 expect(diff/frames>.018&&hipDiff/frames>.002,"V36 visible capture contributions");
 printf("V36 pose | %d tick pairs | mean left wrist delta %.2f mm, pelvis delta %.2f mm | max tick wrist displacement %.2f mm | selected variant changes %d | spring max %.4f\n",frames,diff/frames*1000,hipDiff/frames*1000,maxStep*1000,selection.changes,maxSpring);
 Selection match;int targetMask=0;
 for(int n=0;n<480;n++){float bend=sinf(n*.029f)*.3f;match.advance(n<240?1.4f:3.8f,n*.015f,bend,bend*.4f,1.f/60);targetMask|=1<<match.walkTarget;expect(match.walk>=0&&match.walk<=1&&match.run>=0&&match.run<=1,"V36 matching blend range");}
 printf("V36 matcher | synthetic query changes %d, observed walk variants bitmask %d\n",match.changes,targetMask);expect(targetMask==3,"V36 matcher selects both variants");
 int groups=0;for(int i=0;i<20;i++){auto f=locomotion(.9f,.83f,0,0,0,10,i,false);auto g=locomotion(.9f,.83f,0,0,0,10,i+1,false);if(len(f.wrist(0)-g.wrist(0))>.0001f)groups++;}
 expect(groups>10,"V36 NPC captured style variation");
 fixture35();foes[0].pos=hero+Z*2;foes[0].hp=0;foes[0].death=1;foes[0].yaw=0;beginFall(0,Z);float minGround=1e6f;
 for(int n=0;n<58;n++){updateFall(0,1.f/60,false);Rig::Pose p;p.build(foes[0].pos,0,5,0,0,0,.96f);limbCheck35(p);
  for(int id:{Rig::Head,Rig::Chest,Rig::Pelvis,Rig::LAnkle,Rig::RAnkle,Rig::LHand,Rig::RHand})minGround=mn(minGround,p.pt(id).y-floorY(p.pt(id)));}
 expect(falls[0].angle>1.15f&&minGround>.035f,"V36 damped ground-constrained fall");
 printf("V36 fall | final angle %.2f rad, min landmark height %.2f mm\n",falls[0].angle,minGround*1000);
 fixture35();memset(k,0,sizeof(k));k[26]=1;for(int i=0;i<32;i++)animateTick35(k);Visual before=visual;
 Anim35::stage(.4f);expect(Anim35::staged,"V36 render sample");render();checkGL();
 expect(fabsf(visual.walk-before.walk)<.00001f&&fabsf(visual.pitch-before.pitch)<.00001f,"V36 render has no matcher/spring mutation");Anim35::staged=false;
 puts("PASS | V36 captured locomotion, phase loops, retarget, NPC variance, physics fall, render-state restoration");
}
void film36(){
 fixture35();showHUD=false;showBones=false;positionAt({154,0,2.7f});
 u8 keys[512]={};Tech33::Clock sim;
 for(int n=0;n<100;n++){
  memset(keys,0,sizeof(keys));
  if(n<19)keys[26]=1;
  else if(n<38){keys[26]=1;keys[225]=1;}
  else if(n<46){}
  else if(n<58){if(n==46)keyDown(15);yaw=PI*.5f;}
  else if(n<75){keys[26]=1;}
  else if(n<84){keys[4]=1;}
  else{keys[26]=1;keys[226]=1;}
  sim.advance(1./20.,[&]{animateTick35(keys);return true;});
  Anim35::stage(float(sim.carry/Tech33::step));
  V old=eye;float y=yaw,p=pitch,f=fov;
  eye=hero+V{3.15f,1.50f,-2.2f};V dir=norm(hero+Y*.94f-eye);yaw=turnTo(dir);pitch=asinf(dir.y);fov=40;
  shadowDirty=true;char name[96];snprintf(name,sizeof(name),"v36-film-%03d.ppm",n);screen(name,true);
  Anim35::staged=false;eye=old;yaw=y;pitch=p;fov=f;expect(Grove::pass(hero),"V36 film navigation");
 }
 puts("PASS | V36 100 live gameplay frames");
}
