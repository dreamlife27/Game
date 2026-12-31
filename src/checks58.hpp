void checks58(bool save){
 Slice58::active=true;Scenes48::testMode=true;Evac25::liveTest=true;
 woodland=arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;
 menu=Hub::open=false;Polity23::preview=Motion26::preview=Raid24::preview=false;
 Art50::enabled=true;Art50::forced=-1;Weather30::preset=0;reset();Slice58::launch();
 if(save){camera();screen("v58-00-demo.ppm",true);}
 expect(page==158&&options()==2,"V58 demo entrance");decide(1);expect(Scenes48::morning()&&Scenes48::s.intro==0,"V58 calm entry");
 reset();Slice58::launch();decide(0);expect(Raid24::active&&Scenes48::s.valid(),"V58 raid entry");
 auto look=[](V p,V to,float f){eye=p;V d=norm(to-p);yaw=turnTo(d);pitch=asinf(lim(d.y,-1,1));fov=f;};
 auto shot=[&](const char*name){shadowDirty=true;screen(name,save);};
 auto seek=[](float t){while(Raid24::t<t-.0001f){float dt=mn(1.f/60.f,t-Raid24::t);elapsed+=dt;Raid24::advance(dt);}Raid24::cameraShot();};
 seek(2.1f);shot("v58-01-baskin.ppm");seek(6.68f);shot("v58-02-rahip.ppm");
 seek(11.26f);shot("v58-03-yangin.ppm");seek(14.52f);shot("v58-04-uyanis.ppm");
 seek(18.67f);shot("v58-05-ayaga.ppm");seek(25.f);shot("v58-06-donus.ppm");
 keyDown(44);expect(!Raid24::active&&Raid24::s.seen&&Evac25::s.enabled&&Slice58::chapter()==1,"V58 playable handoff");
 noticeTime=sceneTitle=0;shot("v58-07-rehber.ppm");
 showHUD=false;menu=false;openPage(0);examine=journal=book=help=false;
 redHit=0;distortion=false;elapsed=16;prologue=0;Road::pact.seconds=10;Kit::draw=Kit::run=0;speedMix=gaitPhase=0;
 Art50::forced=0;positionAt({0,0,8.f});bodyAngle=0;look(hero+V{0,2.2f,3.f},hero+V{0,1.5f,-6.f},59);shot("v58-08-oba.ppm");
 story.stage=3;story.origin=2;arrive(1);positionAt({0,0,7.7f});bodyAngle=PI*.5f;
 cameraMode=0;Kit::bag.wear[1]=0;Implant30::reset();charge=80;Weather30::advance(zone,10,0,true);
 look(hero+V{1.08f,1.71f,-.48f},hero+V{0,1.62f,0},32);shot("v58-09-yuz.ppm");
 look(hero+V{.45f,2.15f,3.25f},hero+V{0,1.25f,-6.5f},58);shot("v58-10-pazar.ppm");
 int batches58=0;for(int i=0;i<nb;i++)if(batches[i].maxDistance>0)batches58++;
 expect(batches58>=10&&nv<cap,"V58 bounded props and static LOD");
 Art50::forced=2;shot("v58-11-gece.ppm");Art50::forced=1;Weather30::preset=2;Weather30::advance(zone,10,0,true);shot("v58-12-yagmur.ppm");
 bodyAngle=0;cameraMode=1;look(hero+V{0,7.5f,5.2f},hero+V{0,0,-2.1f},55);shot("v58-13-yuksek.ppm");
 cameraMode=0;look({1.82f,1.86f,9.17f},{-4.19f,2.49f,4.71f},65);shot("v58-14-vitrin.ppm");
 Weather30::preset=0;Art50::forced=0;Weather30::advance(zone,10,0,true);
 for(int k:{8,11,13,2}){
  arrive(k);positionAt({0,0,9});look(hero+V{0,2.35f,3.1f},hero+V{0,1.8f,-8.f},63);
  shot(k==8?"v58-15-primus.ppm":k==11?"v58-16-luxora.ppm":k==13?"v58-17-ferrum.ppm":"v58-18-esik.ppm");
 }
 story.stage=7;story.path=1;showHUD=true;openPage(12);decide(0);
 expect(story.stage==8&&page==159&&options()==1,"V58 victory gate");
 shot("v58-19-sonuc.ppm");decide(0);expect(page==160&&options()==2,"V58 coda");decide(0);
 expect(!page&&running&&story.stage==8,"V58 continuing original game");
 printf("PASS V58 / 2 demo entries, 6 shots, handoff, prop culling, 2 cameras, 6 maps, ending, continue\n");
}
