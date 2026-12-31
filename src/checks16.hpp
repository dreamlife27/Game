// V16: run the production, meeting, trade, upgrade and event systems against actual world state.
void societyChecks(bool save){
 woodland=true;arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;reset();decide(0);
 bool was=distortion;distortion=false;cameraMode=0;
 using namespace Living;
 int pairs=0;
 auto meetings=[&](){
  ensure();int n=0;
  for(int i=0;i<int(people.size());i++){int partner=people[i].partner;if(partner<=i)continue;
   expect(people[partner].partner==i,"Reciprocal meeting partner");
   int common=0;
   for(float t=0;t<190;t+=.25f){auto a=sample(i,t),b=sample(partner,t);
    if(a.task==MEET||b.task==MEET){
     expect(a.task==b.task,"Synchronized conversation");
     expect(dxz(a.p,b.p)>=1&&dxz(a.p,b.p)<=2.2f,"Meeting distance");
     expect(Grove::pass(a.p)&&Grove::pass(b.p),"Meeting positions walkable");
     expect(dot(flat(a.yaw-PI*.5f),norm(planar(b.p-a.p)))>.99,"Facing partner");common++;
    }
   }
   expect(common>=50,"Meeting lasts 13 seconds");n++;
  }
  printf("V16 | %d reciprocal NPC pairs on %s\n",n,Grove::field()?"Vapora":"Vardun");pairs+=n;
  expect(n==Living::settlements()*3,"Every settlement has three working pairs");
 };
 meetings();Grove::ex.fields=1;Grove::layout();loadedZone=-1;meetings();
 Grove::ex.fields=0;Grove::layout();loadedZone=-1;ensure();
 auto &s=Society::s;s=Society::State{};
 // Finite production and a real in-transit delivery. Force a shortage to make it deterministic.
 for(auto&t:s.town){for(auto&x:t.stock)x=7;for(auto&x:t.arms)x=3;}
 s.town[0].stock[2]=24;s.town[1].stock[2]=3;
 int price=Society::price(1,2,false);Society::advance(60);
 expect(s.tick==2&&s.cargo[0].item==2&&s.cargo[0].dest==1&&s.cargo[0].amount>0,"Shipment dispatched");
 int eta=s.cargo[0].eta,amount=s.cargo[0].amount,received=s.town[1].received;
 expect(s.town[0].stock[2]<30,"Shipment removed from storage");
 Society::advance(eta*30.f);expect(s.town[1].received==received+amount,"Shipment received");
 expect(Society::price(1,2,false)<=price,"Shortage changes price");expect(s.valid(),"Economy remains valid");
 s=Society::State{};Grove::w.seconds=0;
 int trader=-1;for(int i=0;i<int(people.size());i++)if(people[i].job==TRADE){trader=i;break;}
 bool found=false;
 for(int t=0;t<180&&!found;t++){Grove::w.seconds=t;positionAt(sample(trader,t).p);found=nearObject()==200+trader;}
 expect(found,"Peddler reachable in actual world");
 activate();expect(page==69&&mode==2,"Named resident conversation");decide(0);expect(page==69&&mode==3,"Local market");
 g.vk=120;for(auto &x:rpg.material)x=20;
 if(save){noticeTime=0;screen("market16.ppm",true);}
 int town=marketTown;decide(2);expect(page==69&&mode==4,"Material trade menu");
 int stock=s.town[town].stock[2],mat=rpg.material[2],cash=g.vk,buy=Society::price(town,2,false);
 decide(1);expect(rpg.material[2]==mat+3&&s.town[town].stock[2]==stock-3&&g.vk==cash-3*buy,"Actual purchase and stock debit");
 cash=g.vk;int sell=Society::price(town,2,true);
 expect(trade(town,2,1,true)&&g.vk==cash+sell&&s.town[town].stock[2]==stock-2,"Sale returns inventory to town");
 s.town[town].stock[2]=0;cash=g.vk;mat=rpg.material[2];
 expect(!trade(town,2,1,false)&&g.vk==cash&&rpg.material[2]==mat,"Out-of-stock atomic");
 // Personal order accessible from the same moving NPC.
 activate();expect(mode==2,"Reopen resident");decide(1);expect(mode==7&&page==69,"Order dialogue");
 int id=personID(trader),item=orderItem(people[trader].job),old=rpg.material[item];cash=g.vk;
 if(save){noticeTime=0;screen("order16.ppm",true);}
 decide(0);expect(rpg.material[item]==old-2&&s.trust[id]==2&&s.orders[id]==1&&g.vk>cash,"Order changes trust and inventory");
 expect(!helpResident(trader)&&s.orders[id]==1,"Order cooldown");
 // Real workbench interactions and finite upgrades.
 positionAt(Grove::floor(bench(2)+Z*1.2f));expect(nearObject()==302,"Workshop access");
 activate();expect(mode==1,"Workshop");decide(1);expect(Kit::weapon()==5,"Craft rifle");
 activate();decide(3);expect(page==69&&mode==5,"Upgrade dialogue");cash=g.vk;old=rpg.material[1];decide(0);
 expect(s.tier[5]==1&&g.vk==cash-8&&rpg.material[1]==old-2,"Tier consumes exact resources");
 activate();decide(3);decide(1);expect(mode==6,"Module selection");
 if(save){noticeTime=0;screen("modules16.ppm",true);}
 decide(1);expect(s.mod[5]==2&&Society::speedFactor(5)<1&&Society::staminaCost(5,true)==20,"Haste equipped");
 // Physical roadside event interaction, cooldown, path gating, actual power FX.
 int local=-1;
 for(int j=0;j<6&&local<0;j++){s.eventReady[eventIndex(j)]=0;for(int k=0;k<12&&local<0;k++){
  V p=Grove::floor(eventPos(j)+flat(k*TAU/12)*1.2f);
  if(Grove::pass(p)){positionAt(p);if(nearObject()==400+j)local=j;}
 }}
 expect(local>=0,"Physical event reachable");
 yaw=bodyAngle=turnTo(eventPos(local)-hero);camera();noticeTime=0;
 if(save)screen("event16.ppm",true);
 activate();expect(mode==9&&page==69,"Roadside event dialogue");
 int type=eventType(local),eid=eventIndex(local),repTown=nearestTown(eventPos(local)),rep=s.town[repTown].rep;
 story.path=(eventPath(type)+1)%3;charge=100;
 expect(!settleEvent(local,1)&&charge==100,"Wrong power rejected");
 story.path=eventPath(type);if(save){noticeTime=0;screen("event-menu16.ppm",true);}
 decide(1);expect(!eventActive(local)&&s.eventDone[eid]==1&&charge==65&&s.town[repTown].rep==rep+1,"Power resolves event");
 expect(!settleEvent(local,2)&&s.eventDone[eid]==1,"No repeat event collection");
 journal=true;keyDown(17);expect(!journal&&s.tracked[0]>=0,"Keyboard tracks nearby active event");
 if(save){journal=true;screen("map16.ppm",true);journal=false;}
 // Combat reflects tier and module, not just UI: same shot, identical target and stats.
 positionAt({182,0,-80});Grove::encounter=2;story.stage=6;story.path=1;Kit::bag.wear[0]=5;
 V target=Grove::floor(hero+X*10);
 auto shot=[&](int tier,int mod){
  s.tier[5]=tier;s.mod[5]=mod;foes[0]={target,{},500,500,10,0,0,0,0,0,0,0};foes[1]=Foe{};
  attackCD=swing=evade=comboTime=0;skill=Effects{};fight=Trial{};charge=45;stamina=100;connecting=false;
  act(0);float cd=attackCD;combat(.45f);return std::pair<float,float>(500-foes[0].hp,cd);
 };
 auto basic=shot(0,0),boost=shot(1,1),fast=shot(1,2);
 expect(basic.first>0&&boost.first>basic.first+5&&fast.second<basic.second,"Upgrades alter actual damage and cadence");
 shot(1,0);float normal=charge;shot(1,3);expect(charge>normal+2,"Spirit conductor restores energy on hit");
 Grove::clean();
 Grove::w.seconds=std::max(Grove::w.seconds,50.f);int targetSite=-1;
 for(int j=0;j<Grove::threatCount&&targetSite<0;j++)if(Grove::active(j)){
  for(int a=0;a<32&&targetSite<0;a++){
   V aim=Grove::patrol(j,0),p=Grove::floor(aim+flat(a*TAU/32)*12.0f),end;
   if(Grove::pass(p)&&Grove::campAt(p)<0&&dxz(p,Grove::lair[j])<15&&shotClear(p+Y*1.24f,aim+Y*1.25f,end)){
    positionAt(p);yaw=bodyAngle=turnTo(aim-p);attackCD=0;stamina=100;charge=100;act(0);
    if(inFight()){targetSite=Grove::encounter;float before=foes[0].hp+foes[1].hp;combat(.45f);expect(foes[0].hp+foes[1].hp<before,"First ranged strike hits encounter");}
   }
  }
 }
 expect(targetSite>=0,"Ranged attack engages patrol before contact");Grove::clean();
 expect(Society::night(120)<.01&&Society::night(480)>.9,"Day/night cycle");
 if(save){
  positionAt(Grove::camps[2]+Z*8.0f);yaw=bodyAngle=turnTo(Grove::camps[2]-hero);pitch=-.13f;camera();noticeTime=0;
  Grove::w.seconds=120;screen("day16.ppm",true);Grove::w.seconds=480;screen("night16.ppm",true);
  Kit::open=examine=true;Kit::row=5;Kit::tab=0;orbit=.6f;noticeTime=0;screen("gear16.ppm",true);Kit::open=examine=false;
 }
 printf("PASS | V16: %d synchronized pairs, shipments, dynamic finite market, personal orders, encounters, modules, combat and clock\n",pairs);
 distortion=was;woodland=false;reset();
}
