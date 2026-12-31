void checks111(bool save){
 namespace T=Drill111;namespace D=Defense22;
 Slice58::active=false;arena=true;woodland=directMarket=directRPG=Road::shortcut=false;
 reset();menu=false;
 expect(page==28&&options()==4,"V109 arena entry");
 decide(3);expect(T::active()&&T::run.step==1&&!foes[1].hp,"V109 one opponent");
 testing=false;bool wrote=writeGame();testing=true;
 expect(!wrote,"V109 no story writes");
 u8 keys[512]={};
 auto frame=[&](){update(1.f/60,keys);};
 auto waitFor=[&](auto ready,const char* reason){
  for(int i=0;i<480&&!ready();i++)frame();
  expect(ready(),reason);
 };
 waitFor([]{return T::run.hitsTaken>0;},"V109 unguarded attack");
 expect(T::run.step==1,"V109 no free advance");
 keys[224]=1;
 waitFor([]{return T::run.blocks==1;},"V109 hold guard");
 expect(T::run.step==2,"V110 counter lesson");
 keys[224]=0;
 waitFor([]{return foes[0].wind>0&&foes[0].wind<.13f;},"V110 telegraph");
 screen("v111-timing.ppm",save);
 keys[224]=1;
 waitFor([]{return D::canRiposte(0);},"V110 parry");
 keys[224]=0;frame();keyDown(12);
 waitFor([]{return T::run.step==3;},"V110 counter connected");
 expect(!Chain105::best,"V110 fresh combo");
 for(int i=0;i<3;i++){
  waitFor([]{return attackCD<=0&&evade<=0;},"V111 recovery");
  keyDown(12);
  waitFor([i]{return Chain105::best==i+1||page==T::summary;},"V111 chain");
 }
 expect(page==T::summary&&T::run.parries==1&&!T::active(),"V111 summary");
 screen("v111-result.ppm",save);
 decide(0);expect(T::active()&&!T::run.parries&&!T::run.seconds,"V111 retry");
 hp=1;iFrames=guardBuff=0;hurt(500,true);
 expect(T::active()&&hp==hpMax()&&!page,"V111 nonlethal retry");
 foes[0].hp=0;combat(.02f);
 expect(T::active()&&foes[0].hp>0&&!story.phase,"V111 no boss transition");
 keyDown(42);expect(page==28&&!T::active(),"V111 return");
 decide(2);expect(route()==2&&foes[1].hp>0&&!T::active(),"V111 original paths");
 puts("PASS V109-V111: guided arena, hit, guard, timed parry, counter, triple contact, summary, retry and save isolation.");
}
