void weatherChecks(bool save){
 woodland=false;arena=directMarket=directRPG=Road::shortcut=false;reset();decide(0);
 menu=page=journal=help=book=examine=false;showHUD=false;prologue=0;redHit=0;distortion=false;
 cameraMode=0;elapsed=16;Road::pact.seconds=10;
 auto shot=[&](const char*name,V from,V focus,float f){
  eye=hero+from;V aim=norm(hero+focus-eye);yaw=turnTo(aim);pitch=asinf(aim.y);fov=f;shadowDirty=true;screen(name,save);
 };
 arrive(1);positionAt({0,0,7.7f});bodyAngle=PI*.5f;
 Weather30::preset=0;Weather30::advance(zone,10,0,true);
 shot("v30-01-vapora-kuru.ppm",{-4.56f,2.65f,5.1f},{0,1.46f,-3.7f},55);
 std::vector<u8>a(W*H*3),b(W*H*3),c(W*H*3);glPixelStorei(0x0d05,1);
 glReadPixels(0,0,W,H,RGB,UB,a.data());
 Weather30::preset=2;Weather30::advance(zone,10,0,true);
 shot("v30-02-vapora-firtina.ppm",{-4.56f,2.65f,5.1f},{0,1.46f,-3.7f},55);
 glReadPixels(0,0,W,H,RGB,UB,b.data());
 int drops=Weather30::drops,splashes=Weather30::splashes;
 showMirror=false;render();checkGL();glReadPixels(0,0,W,H,RGB,UB,c.data());showMirror=true;
 int reflections=0;for(size_t j=0;j<b.size();j+=3)reflections+=abs(int(b[j])-int(c[j]))+abs(int(b[j+1])-int(c[j+1]))+abs(int(b[j+2])-int(c[j+2]))>9;
 expect(reflections>100,"V30 wet floor reflection render toggle");
 int delta=0;for(size_t j=0;j<a.size();j+=3)delta+=abs(int(a[j])-int(b[j]))+abs(int(a[j+1])-int(b[j+1]))+abs(int(a[j+2])-int(b[j+2]))>15;
 expect(delta>W*H/15&&drops>20&&splashes>0,"V30 visible rain and wet storm frame");
 Weather30::preset=0;Weather30::advance(zone,10,.1f);expect(Weather30::wetness>Weather30::rain,"V30 drying lags rainfall");
 Weather30::preset=-1;expect(Weather30::target(1,10)>.4f&&Weather30::target(4,10)==0&&Weather30::target(1,245)==0,"V30 regional climate");
 expect(Transit30::route(0,0)==Transit30::route(3,0)&&Transit30::route(17,0)==Transit30::route(19,0)&&Transit30::route(10,0)>-13&&Transit30::route(10,0)<14,"V30 stop-travel timing");
 Weather30::preset=2;Weather30::advance(zone,10,0,true);
 shot("v30-03-vapora-tren.ppm",{-1.3f,1.65f,1.5f},{0,5.9f,-6.4f},67);
 arrive(8);positionAt({0,0,7.7f});bodyAngle=PI*.5f;Weather30::preset=0;Weather30::advance(zone,10,0,true);
 shot("v30-04-primus-kuru.ppm",{-3.85f,2.55f,4.8f},{0,1.9f,-4.1f},56);
 Weather30::preset=2;Weather30::advance(zone,10,0,true);
 shot("v30-05-primus-firtina.ppm",{-3.85f,2.55f,4.8f},{0,1.9f,-4.1f},56);
 // Equip real inventory codes, exercise costs, cooldown, condition and active effect.
 story.path=0;story.stage=6;page=0;arrive(2);positionAt({0,0,11.4f});
 foes[0]={{0,.32f,9.8f},{},100,100,0,0,0,0,0,0,0,0};foes[1]=Foe{};
 hp=hpMax();connecting=tact=false;evade=hitPause=0;Defense22::guard=false;
 for(int i=0;i<5;i++){
  int id=69+i;Artisan::s.inventory[id][2]=1;Artisan::s.condition[id][2]=100;
  Artisan::s.worn[11]=Artisan::code(id,2);Implant30::reset();
  charge=i==0?20:80;stamina=100;guardBuff=0;dashCD=1;
  expect(Implant30::kind()==i&&Implant30::activate(),"V30 implant activation");
  expect(Artisan::s.condition[id][2]==98&&!Implant30::activate(),"V30 implant durability and cooldown");
  if(i==0)expect(stamina==80&&charge>60,"V30 relay resources");
  if(i==1)expect(Implant30::tempo()<1&&Implant30::regen()>1&&charge==62,"V30 nerve network");
  if(i==2)expect(Implant30::multiplier(foes[0])>1&&Implant30::multiplier(foes[1])==1&&charge==58,"V30 target scan");
  if(i==3)expect(guardBuff==42&&charge==54,"V30 anchor shield");
  if(i==4)expect(Implant30::speed()>1&&dashCD<.2f&&charge==62,"V30 reflex");
  Implant30::tick(6.1f);expect(Implant30::duration==0,"V30 active expiry");
 }
 story.stage=3;arrive(1);positionAt({0,0,7.7f});Implant30::reset();charge=80;expect(Implant30::activate(),"V30 implant preview");
 shot("v30-06-implant.ppm",{.45f,1.72f,-1.62f},{0,1.42f,0},40);
 woodland=true;reset();decide(0);Grove::w.seconds=18;Grove::clean();
 menu=page=journal=help=book=examine=false;showHUD=false;prologue=0;positionAt({154,0,2.7f});bodyAngle=PI*.5f;
 Weather30::preset=1;Weather30::advance(zone,18,0,true);
 shot("v30-07-orman-yagmur.ppm",{3.75f,1.34f,-.52f},{0,.94f,0},37);
 printf("PASS | V30 storm %d changed pixels; %d rain streaks; %d splash rings; %d reflection changed pixels; transit stops; five implant activations/cooldowns/condition and effects\n",delta,drops,splashes,reflections);
}
