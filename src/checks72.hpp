void checks72(bool save){
 Slice58::active=false;woodland=arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;Scenes48::testMode=false;Chronicle49::testMode=false;
 reset();menu=false;openPage(0);story.origin=0;story.stage=3;arrive(1);g.receipt=1;
 Art50::enabled=true;Art50::forced=1;Weather30::preset=0;Weather30::advance(zone,12,0,true);
 showHUD=false;noticeTime=sceneTitle=0;positionAt({0,0,7.6f});
 auto shot=[&](const char*n,V from,V to,float field=58.f){eye=from;V d=norm(to-from);yaw=turnTo(d);pitch=asinf(d.y);fov=field;shadowDirty=true;screen(n,save);expect(nv<cap,"V72 dynamic geometry budget");};
 shot("v72-pazar.ppm",hero+V{.4f,2.1f,3.1f},hero+V{0,1.3f,-8.f});
 int total=staticCount/3,groups=nb;
 expect(District58::infrastructure71==10&&District58::Market67::windows==80&&nb>140&&staticCount<cap,"V71 modules and separate bounds");
 expect(Skin20::loaded&&Skin20::triCount[0]>Skin20::triCount[1]&&Skin20::triCount[1]>Skin20::triCount[2],"V68 mesh and three LODs");
 for(const char* n:{"data/pbr19.rgb","data/pbr19-nr.rgb"}){FILE*f=fopen(n,"rb");expect(f!=nullptr,"V69 atlas exists");fseek(f,0,SEEK_END);expect(ftell(f)==63L*512*512*3,"V69 exact 63 layers");fclose(f);}
 shot("v72-yuz.ppm",hero+V{.52f,1.55f,-1.30f},hero+Y*1.43f,40);
 shot("v72-vitrin.ppm",{2.15f,1.9f,1.f},{4.85f,1.77f,-.15f});
 shot("v72-cephe.ppm",{.20f,2.35f,8.6f},{-5.5f,9.3f,.15f});
 Grove::w.seconds=5;positionAt({0,0,-5.6f});shot("v72-demir.ppm",{-1.8f,1.67f,-6.1f},{-3.57f,1.37f,-6.8f},48);
 for(int i=0;i<City59::count;i++)for(int t=1;t<=680;t++){
  auto a=City59::sample(i,t*.1f),b=City59::sample(i,(t-1)*.1f);
  expect(legal(a.p)&&a.weight>=0&&a.weight<=1&&dxz(a.p,b.p)<.16f,"V70 legal blended routine");
  if(i!=City59::Carrier)expect(fabsf(a.weight-b.weight)<.30f,"V70 smooth job weight");
 }
 // Real input steps with the weapon drawn: movement, sprint, stop, rotate.
 positionAt({0,0,7.6f});Kit::draw=1;Motion26::manualDraw=true;u8 keys[512]={};keys[26]=1;
 V start=hero;
 for(int t=0;t<60;t++){if(t==30)keys[225]=1;animateTick35(keys);Rig::Pose p;p.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f);limbCheck35(p);}
 expect(dxz(start,hero)>.8f,"V70 real weapon drawn movement");
 keys[26]=keys[225]=0;for(int t=0;t<40;t++)animateTick35(keys);
 float old=bodyAngle;keys[7]=1;for(int t=0;t<30;t++)animateTick35(keys);
 expect(fabsf(Motion26::angleDelta(bodyAngle,old))>.7f,"V70 drawn character rotates");
 keys[7]=0;for(int t=0;t<30;t++)animateTick35(keys);
 showHUD=false;positionAt({0,0,7.6f});cameraMode=1;shot("v72-ust-kamera.ppm",hero+V{0,7.5f,5.2f},hero+V{0,0,-2.1f},55);
 printf("PASS V68–V72: 3 LODs, 63 PBR sets, 4080 tracked routine samples, drawn locomotion/turn, 10 utility stations, %d static triangles / %d groups, GL and cap\n",total,groups);
}
