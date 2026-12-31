void art31Checks(bool save){
 woodland=false;arena=directMarket=directRPG=Road::shortcut=false;reset();decide(0);
 menu=page=journal=help=book=examine=false;showHUD=false;prologue=0;redHit=0;distortion=false;cameraMode=0;
 elapsed=16;Road::pact.seconds=10;story.path=0;story.stage=3;Kit::draw=0;Kit::run=0;speedMix=gaitPhase=0;
 auto shot=[&](const char*name,V from,V focus,float f){eye=hero+from;V d=norm(hero+focus-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=f;shadowDirty=true;screen(name,save);};
 arrive(1);positionAt({0,0,7.7f});bodyAngle=PI*.5f;
 Weather30::preset=2;Weather30::advance(zone,10,0,true);
 int id=73;Artisan::s.inventory[id][2]=1;Artisan::s.condition[id][2]=100;Artisan::s.worn[11]=Artisan::code(id,2);Implant30::reset();charge=80;expect(Implant30::activate(),"V31 comparable implant pose");
 shot("v31-01-portre.ppm",{.45f,1.72f,-1.62f},{0,1.42f,0},40);
 Weather30::preset=0;Weather30::advance(zone,10,0,true);
 shot("v31-02-tam-vucut.ppm",{3.05f,1.49f,-.9f},{0,.94f,0},43);
 shot("v31-07-yuz.ppm",{1.12f,1.66f,-.40f},{0,1.48f,0},30);
 shot("v31-08-vapora.ppm",{-4.56f,2.65f,5.1f},{0,1.46f,-3.7f},55);
 std::vector<u8>a(W*H*3),b(W*H*3);glPixelStorei(0x0d05,1);glReadPixels(0,0,W,H,RGB,UB,a.data());
 auto delta=[&](){int n=0;for(size_t i=0;i<a.size();i+=3)n+=abs(int(a[i])-int(b[i]))+abs(int(a[i+1])-int(b[i+1]))+abs(int(a[i+2])-int(b[i+2]))>9;return n;};
 showColor=false;render();checkGL();glReadPixels(0,0,W,H,RGB,UB,b.data());int colors=delta();showColor=true;
 showMap=false;render();checkGL();glReadPixels(0,0,W,H,RGB,UB,b.data());int normals=delta();showMap=true;
 expect(colors>1000&&normals>100,"V31 live color/normal maps");
 int zoneIDs[]={0,1,8,11},suits[]={0,2,4,3};
 const char* names[]={"v31-03-kirik-hat.ppm","v31-04-pazar-isigi.ppm","v31-05-veri-disiplini.ppm","v31-06-saf-kun.ppm"};
 for(int k=0;k<4;k++){
  arrive(zoneIDs[k]);positionAt({0,0,7.7f});bodyAngle=PI*.5f;Weather30::advance(zone,10,0,true);
  Kit::bag.wear[1]=suits[k];Kit::bag.own[1]|=(1<<suits[k]);
  expect(Style31::actor(6,suits[k],zone,-1)==k&&Style31::district(zone)==k,"V31 actual equipment and regional profile");
  shot(names[k],{3.0f,1.48f,-.92f},{0,.97f,0},43);
  if(k==2)shot("v31-09-primus.ppm",{-3.85f,2.55f,4.8f},{0,1.9f,-4.1f},56);
  if(k==3)shot("v31-10-luxora.ppm",{-3.85f,2.55f,4.8f},{0,1.9f,-4.1f},56);
 }
 // Four different material assignments actually in generated skinned geometry;
 // check pose geometry finite and in human envelope, normal consistency.
 int poses=0;
 for(int k=0;k<4;k++)for(float motion:{0.f,.45f,1.f})for(float draw:{0.f,1.f}){
  Kit::bag.wear[1]=suits[k];Kit::draw=draw;Kit::run=motion;Rig::Pose p;p.build(hero,bodyAngle,6,motion*3.7f,motion,0,.96f);
  verts=castData;nv=0;
  Style31::garment(p,6,suits[k],k,pathGlow(),true);
  int shell=0;
  for(int i=0;i<nv;i++){auto &v=verts[i];if(!(fabsf(len(v.n)-1)<.07f))fprintf(stderr,"bad normal %d: %.6f mat %.0f\n",i,len(v.n),v.mat);expect(std::isfinite(v.p.x)&&std::isfinite(v.p.y)&&std::isfinite(v.p.z)&&len(v.p-hero)<3.f&&fabsf(len(v.n)-1)<.07f,"V31 curved geometry normal and bound");shell+=int(v.mat)==Style31::get(k).hard;}
  expect(shell>100,"V31 material profile on curved wearable");poses++;
 }
 verts=nullptr;Kit::draw=0;
 printf("PASS | V31 %d live outfit poses, four profiles, color %d pixels, normal %d pixels; %d/%d/%d body LOD triangles\n",poses,colors,normals,Skin20::triCount[0],Skin20::triCount[1],Skin20::triCount[2]);
}
