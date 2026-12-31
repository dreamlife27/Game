// Deterministic shots through the actual game renderer, not external concept art.
// The same executable can render against V26 data/shaders for a controlled comparison.
void cyberChecks(bool save){
 bool oldWood=woodland,oldDist=distortion,oldHud=showHUD;
 distortion=false;arena=directMarket=directRPG=Road::shortcut=false;
 woodland=false;reset();decide(0);
 menu=page=journal=help=book=examine=false;showHUD=false;
 cameraMode=0;redHit=0;noticeTime=0;elapsed=12;Kit::run=Kit::draw=speedMix=0;gaitPhase=0;prologue=0;
 auto shot=[&](const char*name,V from,V focus,float f){
  eye=hero+from;V aim=norm(hero+focus-eye);yaw=turnTo(aim);pitch=asinf(aim.y);fov=f;
  shadowDirty=true;screen(name,save);
 };
 positionAt({0,0,8.9f});bodyAngle=0;shot("v28-01-oba.ppm",{3.3f,2.2f,4.7f},{0,1.2f,-3.0f},55);
 shot("v28-02-portre.ppm",{.46f,1.72f,-1.43f},{0,1.62f,0},35);
 arrive(1);positionAt({0,0,7.7f});bodyAngle=PI*.5f;shot("v28-03-pazar.ppm",{-4.56f,2.65f,5.1f},{0,1.46f,-3.7f},55);
 shot("v28-06-terminal.ppm",{2.85f,1.55f,-.46f},{5.10f,1.33f,-.46f},54);
 arrive(8);positionAt({0,0,7.7f});bodyAngle=PI*.5f;shot("v28-07-luxora.ppm",{-3.85f,2.55f,4.8f},{0,1.9f,-4.1f},56);
 woodland=true;reset();decide(0);Grove::w.seconds=18;Grove::clean();
 menu=page=journal=help=book=examine=false;showHUD=false;redHit=0;noticeTime=0;elapsed=12;Kit::run=Kit::draw=speedMix=0;gaitPhase=0;prologue=0;
 positionAt({154,0,2.7f});bodyAngle=PI*.5f;
 Kit::draw=1;shot("v28-04-orman.ppm",{3.75f,1.34f,-.52f},{0,.94f,0},37);
 positionAt({188,0,-24});bodyAngle=PI*.5f;shot("v28-05-duvar.ppm",{-4.5f,2.5f,2.0f},{6,1.6f,0},51);
 // Actual color and normal toggles must change the rendered forest frame.
 std::vector<u8> a(W*H*3),b(W*H*3);glPixelStorei(0x0d05,1);
 auto pixels=[&](std::vector<u8>&v){shadowDirty=true;render();glReadPixels(0,0,W,H,RGB,UB,v.data());checkGL();};
 pixels(a);auto delta=[&](){int n=0;for(size_t i=0;i<a.size();i+=3)if(abs(int(a[i])-int(b[i]))+abs(int(a[i+1])-int(b[i+1]))+abs(int(a[i+2])-int(b[i+2]))>9)n++;return n;};
 showColor=false;pixels(b);int colors=delta();showColor=true;
 showMap=false;pixels(b);int normals=delta();showMap=true;
 expect(colors>100&&normals>30,"V28 real material maps visible");
 printf("PASS | V28 7 repeatable live views, color changed %d pixels, normal changed %d pixels\n",colors,normals);
 woodland=oldWood;distortion=oldDist;showHUD=oldHud;reset();
}
