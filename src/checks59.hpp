void checks59(bool save){
 using namespace City59;
 Slice58::active=false;Scenes48::testMode=true;Evac25::liveTest=false;woodland=arena=directMarket=directRPG=Road::shortcut=false;
 reset();menu=false;openPage(0);story.stage=3;arrive(1);g.receipt=1;Scenes48::s=Scenes48::State{};Evac25::s.enabled=0;
 for(int i=0;i<count;i++){
  int phases=0;float distance=0;V prev=sample(i,0).p;
  for(int t=0;t<=680;t++){auto a=sample(i,t*.1f);expect(legal(a.p),"V59 resident legal route");phases|=1<<a.phase;distance+=dxz(prev,a.p);prev=a.p;}
  expect(phases==15&&distance>3&&dxz(sample(i,0).p,sample(i,68).p)<.01,"V59 resident complete task loop");
 }
 // Actual game interaction entry and dialogue, not just a direct transaction.
 Grove::w.seconds=0;g.vk=150;auto &t=Society::s.town[town];auto &cash=Relic::s.town[town].treasury;
 positionAt(sample(Smith,0).p);expect(nearObject()==first,"V59 smith interaction");activate();expect(page==homePage&&options()==4,"V59 smith dialogue");decide(0);expect(page==armsPage,"V59 weapon listing");
 int funds=g.vk,stock=t.arms[0],price=Society::armPrice(town,Kit::arms[4].price,0),oldCash=cash;
 if(save)screen("v59-silah-tuccari.ppm",true);
 decide(0);expect((Kit::bag.own[0]&16)&&g.vk==funds-price&&t.arms[0]==stock-1&&cash==std::min(240,oldCash+price),"V59 weapons ledger");
 funds=g.vk;decide(0);expect(g.vk==funds&&t.arms[0]==stock-1,"V59 reject duplicate");decide(3);
 positionAt(sample(Merchant,0).p);expect(nearObject()==first+1,"V59 material merchant nearby");activate();decide(0);expect(page==stockPage,"V59 material list");decide(1);
 funds=g.vk;stock=t.stock[1];int q=rpg.material[1];price=Society::price(town,1,false);
 if(save)screen("v59-malzeme.ppm",true);
 decide(0);expect(g.vk==funds-price&&t.stock[1]==stock-1&&rpg.material[1]==q+1,"V59 buy transfer");
 price=Society::price(town,1,true);funds=g.vk;decide(1);expect(g.vk==funds+price&&t.stock[1]==stock&&rpg.material[1]==q,"V59 sell transfer");
 auto oldRep=Polity23::s.rep[Polity23::Vapora];Polity23::s.rep[Polity23::Vapora]=-100;
 funds=g.vk;expect(!material(1,false)&&!weapon(1)&&g.vk==funds,"V59 embargo no transfer");Polity23::s.rep[Polity23::Vapora]=oldRep;
 decide(3);positionAt(residents[Smith].work);keyDown(17);expect(Artisan::open&&Artisan::station()==town,"V59 early crafting access");if(save)screen("v59-atolye.ppm",true);Artisan::close();
 int tick=Society::s.tick;Polity23::tick(31);expect(Society::s.tick>tick,"V59 early market economy ticks");
 expect(Society::s.valid()&&Artisan::s.valid()&&Relic::s.valid(Artisan::s)&&Kit::bag.valid(),"V59 persistent state valid");
 showHUD=false;noticeTime=sceneTitle=0;Art50::enabled=true;Art50::forced=1;Weather30::preset=0;positionAt({0,0,8.f});eye=hero+V{.2f,2.4f,3.f};V v=norm(hero+V{0,1.4f,-9.f}-eye);yaw=turnTo(v);pitch=asinf(v.y);fov=65;shadowDirty=true;
 if(save)screen("v59-pazar.ppm",true);
 printf("PASS V59 / six full routes, actual interactions, weapon ownership, inventory and treasury, embargo, early workshop, economic clock, save validation\n");
}
