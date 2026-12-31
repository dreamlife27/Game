void checks117(bool save){
 namespace T=Drill111;
 checks114(false);
 practice();decide(3);keyDown(17);
 expect(T::run.mode==1&&T::run.step==2,"V115 counter start");
 u8 keys[512]={};
 auto waitFor=[&](auto ready,const char* reason){
  for(int i=0;i<600&&!ready();i++)update(1.f/60,keys);
  expect(ready(),reason);
 };
 waitFor([]{return foes[0].wind>0&&foes[0].wind<.13f;},"V115 warning");
 keys[224]=1;waitFor([]{return Defense22::canRiposte(0);},"V115 parry");
 expect(!page&&!T::best[2].rounds,"V115 parry alone insufficient");
 keys[224]=0;update(1.f/60,keys);keyDown(12);
 waitFor([]{return page==T::summary;},"V115 counter result");
 expect(T::best[2].rounds==1&&T::best[0].rounds==1,"V115 separate record");
 decide(2);expect(T::run.mode==1&&T::run.slow,"V117 retry");
 keyDown(17);
 expect(T::run.mode==2&&T::run.slow&&!Chain105::best,"V116 series start");
 for(int i=0;i<3;i++){
  waitFor([]{return attackCD<=0&&evade<=0;},"V116 recovery");
  keyDown(12);
  waitFor([i]{return Chain105::best==i+1||page==T::summary;},"V116 contact");
  if(i==1)screen("v117-series.ppm",save);
 }
 expect(page==T::summary&&T::best[5].rounds==1&&!T::best[4].rounds,"V117 assisted series");
 decide(0);keyDown(17);
 expect(T::run.mode==0&&T::run.step==1&&!T::run.assisted&&!Chain105::best,"V117 wrap");
 puts("PASS V115-V117: counter, series, independent records, retry and reset.");
}
