void art32Checks(bool save){
 woodland=false;arena=directMarket=directRPG=Road::shortcut=false;reset();decide(0);
 menu=page=journal=help=book=examine=false;showHUD=false;prologue=0;redHit=0;distortion=false;cameraMode=0;
 elapsed=16;Road::pact.seconds=10;story.path=0;story.stage=3;Kit::draw=0;Kit::run=0;speedMix=gaitPhase=0;
 auto shot=[&](const char*name,V from,V focus,float f){eye=hero+from;V d=norm(hero+focus-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=f;shadowDirty=true;screen(name,save);};
 auto read=[&](std::vector<u8>&b){glPixelStorei(0x0d05,1);glReadPixels(0,0,W,H,RGB,UB,b.data());};
 std::vector<u8>a(W*H*3),b(W*H*3);
 auto delta=[&](){int n=0;for(size_t i=0;i<a.size();i+=3)n+=abs(int(a[i])-int(b[i]))+abs(int(a[i+1])-int(b[i+1]))+abs(int(a[i+2])-int(b[i+2]))>9;return n;};
 arrive(1);positionAt({0,0,7.7f});bodyAngle=PI*.5f;
 Weather30::preset=0;Weather30::advance(zone,10,0,true);
 Kit::bag.wear[1]=0;Implant30::reset();charge=80;
 Sculpt::previewFace={0,0,0};
 V from={1.12f,1.66f,-.40f},focus={0,1.48f,0};
 shot("v32-01-yuz.ppm",from,focus,30);read(a);
 Sculpt::previewFace={.8f,0,.5f};shot("v32-02-konusma.ppm",from,focus,30);read(b);int jaw=delta();
 Sculpt::previewFace={0,1,0};shot("v32-03-goz-kirpma.ppm",from,focus,30);read(b);int blink=delta();
 Sculpt::previewFace={0,0,0};showMap=false;shot("v32-04-normal-kapali.ppm",from,focus,30);read(b);int normals=delta();showMap=true;
 showColor=false;shot("v32-05-renk-kapali.ppm",from,focus,30);read(b);int colors=delta();showColor=true;
 expect(jaw>25&&blink>25,"V32 visible facial deformation");
 expect(normals>80&&colors>1000,"V32 normal and color material passes");
 Sculpt::previewFace={-1,-1,-1};
 shot("v32-06-tam-vucut.ppm",{3.05f,1.49f,-.9f},{0,.94f,0},43);
 Weather30::preset=2;Weather30::advance(zone,10,0,true);
 shot("v32-07-yagmur.ppm",{.45f,1.72f,-1.62f},{0,1.42f,0},40);
 Weather30::preset=0;Weather30::advance(zone,10,0,true);
 Kit::run=.8f;speedMix=.85f;gaitPhase=1.1f;
 shot("v32-08-kosu.ppm",{3.05f,1.49f,-.9f},{0,.94f,0},43);
 Kit::run=speedMix=gaitPhase=0;
 // Check continuous travel derivatives on both ends of swing, all speed blends.
 for(float run:{0.f,.5f,1.f}){
  float d=Gait19::duty(run)*TAU,eps=.002f;
  auto g=[&](float x){return Gait19::sample(x,run).travel;};
  expect(fabsf((g(d)-g(d-eps))/eps-(g(d+eps)-g(d))/eps)<.055f,"V32 foot takeoff velocity continuity");
  expect(fabsf((g(TAU)-g(TAU-eps))/eps-(g(eps)-g(0))/eps)<.055f,"V32 foot landing velocity continuity");
 }
 printf("PASS | V32 face jaw %d pixels, blink %d pixels, normal %d pixels, color %d pixels; 3 gait blends C1 contact\n",jaw,blink,normals,colors);
}
