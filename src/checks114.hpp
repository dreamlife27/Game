void checks114(bool save){
 namespace T=Drill111;namespace D=Defense22;
 checks111(false);
 expect(T::best[0].rounds==1&&!T::best[1].rounds,"V114 unassisted baseline");
 practice();decide(3);keyDown(61);
 expect(T::pace()==.5f&&T::run.assisted,"V112 slow mode");
 u8 keys[512]={};
 auto frame=[&](){update(1.f/60,keys);};
 auto waitFor=[&](auto ready,const char* reason){
  for(int i=0;i<900&&!ready();i++)frame();
  expect(ready(),reason);
 };
 for(int i=0;i<30;i++)frame();
 expect(fabsf(T::run.seconds-.25f)<.001f,"V112 half speed simulation");
 keys[224]=1;waitFor([]{return T::run.step==2;},"V113 initial guard");
 keys[224]=0;frame();
 waitFor([]{return foes[0].wind>.45f;},"V113 early warning");
 keys[224]=1;frame();expect(T::run.leadMs>190,"V113 lead estimate");
 waitFor([]{return T::run.blocks==2;},"V113 early guard");
 expect(strstr(notice,"ms erken")&&T::run.step==2,"V113 early feedback");
 keys[224]=0;frame();
 waitFor([]{return foes[0].wind>0&&foes[0].wind<.14f;},"V113 timing band");
 screen("v114-window.ppm",save);
 keys[224]=1;waitFor([]{return D::canRiposte(0);},"V113 timely guard");
 expect(strstr(notice,"ms kala"),"V113 parry feedback");
 keys[224]=0;frame();keyDown(12);
 waitFor([]{return T::run.step==3;},"V113 counter");
 keyDown(61);expect(T::pace()==1&&T::run.assisted,"V114 assisted flag sticks");
 for(int i=0;i<3;i++){
  waitFor([]{return attackCD<=0&&evade<=0;},"V114 recovery");
  keyDown(12);
  waitFor([i]{return Chain105::best==i+1||page==T::summary;},"V114 chain");
 }
 expect(page==T::summary&&T::best[0].rounds==1&&T::best[1].rounds==1,"V114 separate records");
 screen("v114-record.ppm",save);
 float best=T::best[1].seconds;
 decide(2);expect(T::pace()==.5f&&T::run.seconds==0,"V114 slow retry");
 T::run.step=3;T::run.hitsTaken=T::best[1].hits+1;T::run.seconds=best/2;T::finish();
 expect(!T::run.record&&T::best[1].seconds==best,"V114 fewer hits first");
 decide(0);expect(!T::run.assisted&&T::pace()==1,"V114 clean retry");
 keyDown(42);decide(0);keyDown(61);expect(T::pace()==1&&!T::active(),"V112 arena isolation");
 puts("PASS V112-V114: half speed, timing feedback, assisted record, ranking and retries.");
}
