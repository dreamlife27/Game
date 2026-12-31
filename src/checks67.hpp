void checks67(bool save){
 Slice58::active=false;woodland=arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;Scenes48::testMode=false;Chronicle49::testMode=false;
 reset();menu=false;openPage(0);story.origin=0;story.stage=3;arrive(1);g.receipt=1;
 namespace M=District58::Market67;

 for(int i=0;i<City59::count;i++)for(int t=0;t<680;t++){
  auto a=City59::sample(i,t*.1f);expect(legal(a.p),"V67 resident route stays accessible");
 }
 Art50::enabled=true;Art50::forced=1;Weather30::preset=0;Weather30::advance(zone,12,0,true);
 positionAt({0,0,7.6f});showHUD=false;noticeTime=sceneTitle=0;
 auto shot=[&](const char* n,V from,V to,float field=58.f){eye=from;V d=norm(to-from);yaw=turnTo(d);pitch=asinf(d.y);fov=field;shadowDirty=true;screen(n,save);expect(nv<cap,"V67 dynamic geometry budget");};
 shot("v67-pazar.ppm",hero+V{.4f,2.1f,3.1f},hero+V{0,1.3f,-8.f});
 expect(M::windows==80&&M::shelves==24&&M::goods>=200,"V67 physical modules generated");
 shot("v67-vitrin.ppm",{2.15f,1.9f,1.f},{4.85f,1.77f,-.15f});
 shot("v67-cephe.ppm",{.20f,2.35f,8.6f},{-5.5f,7.3f,.15f});
 Grove::w.seconds=5;positionAt({0,0,-5.6f});shot("v67-demir.ppm",{-1.8f,1.67f,-6.1f},{-3.57f,1.37f,-6.8f},48);
 Grove::w.seconds=62;positionAt({0,0,7.6f});shot("v67-togan.ppm",{1.73f,1.7f,6.7f},{3.45f,1.4f,7.2f},49);
 printf("PASS V67: %d physical window bays, %d shelf units, %d display meshes, 4080 route samples, render budget\n",M::windows,M::shelves,M::goods);
}
