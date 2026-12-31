// Deterministic matched camera comparisons, real GPU readback, material and light tests.
void art50Checks(bool save){
 woodland=false;arena=directMarket=directRPG=Road::shortcut=false;reset();decide(0);
 menu=page=journal=help=book=examine=false;showHUD=false;prologue=0;redHit=0;distortion=false;
 elapsed=16;Road::pact.seconds=10;story.path=0;story.stage=3;Kit::draw=0;Kit::run=0;speedMix=gaitPhase=0;
 Weather30::preset=0;
 Art50::enabled=true;Art50::forced=0;Art50::sample(1,10);float day=Art50::daylight;V a=Art50::direction;
 Art50::forced=2;Art50::sample(1,10);expect(day>.95f&&Art50::daylight<.02f&&len(a-Art50::direction)>.1f,"V50 dynamic lighting");
 Art50::forced=-1;Art50::sample(3,360);expect(Art50::hour==19&&Art50::hour==int(Society::hour(360)),"V50 living clock sync");
 expect(Style31::district(1)==Style31::Market&&Style31::district(8)==Style31::Discipline&&Style31::district(11)==Style31::Pure&&Style31::district(13)==Style31::Cogs,"V50 district profiles");
 long length=0;u8* atlas=(u8*)readfile("data/pbr19.rgb",&length);expect(length==53L*512*512*3,"V50 albedo atlas size");free(atlas);atlas=(u8*)readfile("data/pbr19-nr.rgb",&length);expect(length==53L*512*512*3,"V50 normal roughness atlas size");free(atlas);
 std::vector<u8>before(W*H*3),after(W*H*3);
 auto read=[&](std::vector<u8>&b){glPixelStorei(0x0d05,1);glReadPixels(0,0,W,H,RGB,UB,b.data());};
 auto delta=[&](){int changed=0;for(size_t i=0;i<before.size();i+=3)changed+=abs(int(before[i])-int(after[i]))+abs(int(before[i+1])-int(after[i+1]))+abs(int(before[i+2])-int(after[i+2]))>12;return changed;};
 auto shot=[&](const char*name,V from,V target,float f){eye=hero+from;V d=norm(hero+target-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=f;shadowDirty=true;screen(name,save);};
 arrive(1);positionAt({0,0,7.7f});bodyAngle=PI*.5f;
 Weather30::advance(zone,10,0,true);cameraMode=0;Kit::bag.wear[1]=0;Implant30::reset();charge=80;Sculpt::previewFace={0,0,0};
 Art50::enabled=false;loadedZone=-1;shot("v50-01-v49-yuz.ppm",{1.12f,1.66f,-.40f},{0,1.48f,0},30);read(before);
 Art50::enabled=true;Art50::forced=0;loadedZone=-1;shot("v50-02-yuz.ppm",{1.12f,1.66f,-.40f},{0,1.48f,0},30);read(after);int face=delta();
 expect(face>100,"V50 face material visible");
 const V from={.45f,2.15f,3.25f},focus={0,1.25f,-6.5f};
 Art50::enabled=false;loadedZone=-1;shot("v50-03-v49-pazar.ppm",from,focus,58);read(before);
 Art50::enabled=true;loadedZone=-1;shot("v50-04-pazar-gunduz.ppm",from,focus,58);read(after);int city=delta();
 Art50::forced=2;read(before);shot("v50-05-pazar-gece.ppm",from,focus,58);read(after);int night=delta();
 expect(city>1000&&night>1000,"V50 district and night visible");
 Art50::forced=1;Weather30::preset=2;Weather30::advance(zone,10,0,true);
 shot("v50-06-pazar-yagmur.ppm",{.45f,2.15f,3.25f},focus,58);
 Weather30::preset=0;Art50::forced=0;Weather30::advance(zone,10,0,true);
 cameraMode=1;shot("v50-07-yuksek-aci.ppm",{0,7.5f,5.2f},{0,0,-2.1f},55);
 cameraMode=0;arrive(8);positionAt({0,0,9.f});Weather30::advance(zone,10,0,true);
 shot("v50-08-primus.ppm",{0,2.35f,3.1f},{0,1.8f,-8.f},63);
 arrive(0);positionAt({0,0,8.f});Weather30::advance(zone,10,0,true);
 shot("v50-09-oba.ppm",{0,2.2f,3.f},{0,1.5f,-6.f},59);
 showHUD=true;shot("v50-10-hud.ppm",{0,2.2f,3.f},{0,1.5f,-6.f},59);
 printf("PASS | V50 district profiles, day/night direction, changed pixels: face=%d, district=%d, night=%d; two camera perspectives / rain / HUD\n",face,city,night);
}
