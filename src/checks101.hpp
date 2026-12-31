void checks101(bool save){
 // 1. Validate baked CC0 Mesh2Motion combat/action data bounds.
 for(int c=0;c<M2MActions::Clips;c++){
  for(int f=0;f<M2MActions::Frames;f++){
   auto p=M2MActions::sample(c,float(f)/(M2MActions::Frames-1));
   for(float x:p.v)expect(std::isfinite(x)&&fabsf(x)<1.5f,"V101 finite M2M action features");
   for(int si=0;si<2;si++){
    expect(len(p.wrist(si))<=.585f,"V101 M2M wrist within reach");
    expect(len(p.elbow(si))>.95f,"V101 M2M unit elbow pole");
   }
  }
 }
 // 2. Verify Slash, Block, and Roll visibly drive Rig::Pose and preserve limb lengths.
 auto deltaFor=[&](int mode,bool captureIt,const char* name){
  fixture35();menu=false;page=0;showHUD=false;Kit::open=false;
  story.stage=6;zone=3;positionAt({154,0,2.7f});
  Kit::draw=1.f;practiceTime=1.5f;
  swing=0;swingTime=0;Defense22::pose=0;Defense22::guard=false;evade=0;attackType=0;combo=1;
  float sampleU=-1;
  if(mode==0){swing=.26f;swingTime=.45f;sampleU=.42f;}
  else if(mode==1){Defense22::pose=1.f;Defense22::guard=true;}
  else {evade=.13f;}
  Rig::Pose offPose,onPose;
  M2MActions::enabled=false;offPose.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f,sampleU);
  M2MActions::enabled=true;onPose.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f,sampleU);
  limbCheck35(onPose);
  float dHand=len(onPose.pt(Rig::RHand)-offPose.pt(Rig::RHand));
  float dChest=len(onPose.j[Rig::Chest].world.z-offPose.j[Rig::Chest].world.z);
  float dPelvis=fabsf(onPose.pt(Rig::Pelvis).y-offPose.pt(Rig::Pelvis).y);
  if(captureIt){
   V oldEye=eye;float oldYaw=yaw,oldPitch=pitch,oldFov=fov;
   V fwd=cross(Y,flat(bodyAngle)),rt=flat(bodyAngle);
   eye=hero+fwd*2.15f+rt*1.65f+Y*1.45f;V d=norm(hero+Y*.98f-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=44;
   shadowDirty=true;screen(name,save);
   eye=oldEye;yaw=oldYaw;pitch=oldPitch;fov=oldFov;
  }
  return dHand+dChest+dPelvis;
 };
 float slashD=deltaFor(0,true,"v101-slash.ppm");
 float blockD=deltaFor(1,true,"v101-block.ppm");
 float rollD=deltaFor(2,true,"v101-roll.ppm");
 expect(slashD>.03f,"V101 M2M Slash drives combat pose");
 expect(blockD>.03f,"V101 M2M Block drives guard pose");
 expect(rollD>.03f,"V101 M2M Roll drives dodge pose");
 M2MActions::enabled=true;
 printf("PASS V101: M2M CC0 Slash (%.3f) / Block (%.3f) / Roll (%.3f) pose deltas + limb integrity.\n",slashD,blockD,rollD);
}
