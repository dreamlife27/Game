void finaleChecks(bool save){
 using namespace Road;
 Hub::open=true;menu=true;Hub::set(Hub::HOME);screen("title11.ppm",save);
 Hub::set(Hub::SLOTS,7);screen("slots11.ppm",save);Hub::set(Hub::PREFERENCES,0);screen("prefs11.ppm",save);
 Hub::open=menu=false;
 jump=3;shortcut=true;
 auto visit=[](int a){
  approach(focus());keyDown(8);expect(page==71,"final target");expect(a<options(),"final option");keyDown(30+a);
 };
 for(int path=0;path<3;path++)for(int ending=0;ending<3;ending++){
  reset();expect(page==75,"final shortcut");decide(path);expect(s.step==LETTERS,"letters");
  if(!path&&!ending){flash=noticeTime=0;screen("letters11.ppm",save);}
  int region=(path+ending)%3;
  visit(region);expect(s.step==WING+region,"start choice");visit(region==2?1:0);
  expect(voted()==1&&s.step==LETTERS,"vote");visit(0);visit(0);
  expect(voted()==2&&s.step==SORTIE&&routePass(),"permits");
  if(!path&&!ending){
   visit(0);expect(zone==3&&s.forest&&pact.battle==1,"dispatch");
   positionAt(Grove::lair[2]);Grove::pulse(.8);expect(inFight()&&Grove::encounter==2,"dispatch fight");
   impact(foes[0],2000);impact(foes[1],2000);combat(.013);
   expect(pact.battle==2&&Grove::w.kills==2,"battle outcome");
  }else visit(1);
  expect(s.step==TRIAL1,"road trial");visit(ending?1:0);visit(!path?int(ending==2):path==1?int(ending!=1):int(ending==1));
  if(path==1&&ending==2){visit(0);expect(s.step==TRIAL2,"second chance");visit(1);}
  visit(path==2?int(ending==0):int(ending!=1));
  expect(s.step==Road::VOICE&&unlocked(ending),"route unlocks");
  visit(0);expect(s.step==GRID&&zone==19,"archive");
  if(path==0&&ending==0){
   flash=noticeTime=0;screen("vault11.ppm",save);keyDown(13);screen("ledger11.ppm",save);keyDown(13);
   positionAt({-7,.323,8});siegeTick(.016);expect(pact.attempts==1&&hero.z>10,"detection");
  }
  for(int j=0;j<3;j++){
   float before=width();keyDown(21);expect(pact.power>0&&(!path||path!=1||width()>before),"power");
   approach(focus());keyDown(8);expect(!page&&pact.picks==j+1,"relay");
  }
  expect(s.step==FILEZERO&&unlocked(ending),"archive unlocked");
  visit(0);expect(s.sub==1,"open file");
  if(!path&&!ending)screen("file11.ppm",save);
  decide(ending);expect(s.sub==ending+2,"confirm");decide(1);expect(s.sub==1,"undo");decide(ending);decide(0);
  expect(pact.ending==ending+1&&journal&&s.step==CODA,"epilogue");
  if(!path&&!ending)screen("ending11.ppm",save);
  keyDown(9);expect(zone==3&&s.forest,"epilogue forest");if(!path&&!ending){
   int cash=g.vk;
   for(int j=0;j<3;j++){Grove::use(j*2);expect(page==68,"regional testimony");decide(0);}
   expect(pact.returning==7&&g.vk==cash+40,"postgame award");
   Grove::use(0);expect(page==61,"no double award");openPage(0);
  }
  keyDown(13);keyDown(9);expect(s.step==CODA&&zone==19,"return after epilogue");
 }
 reset();decide(0);enter(DONE,true);visit(0);expect(page==71&&s.step==LETTERS,"V10 bridge");decide(1);
 shortcut=false;jump=0;reset();puts("PASS | V11 bridge, 3 regions, battle, permits, archive, 9 endings, free roam");
}
