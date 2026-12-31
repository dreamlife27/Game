void checks75(bool save){
 namespace L=Life75;
 Slice58::active=false;Scenes48::testMode=true;Evac25::liveTest=false;woodland=arena=directMarket=directRPG=Road::shortcut=false;
 reset();menu=false;openPage(0);story.stage=3;arrive(1);g.receipt=1;Scenes48::s=Scenes48::State{};Evac25::s.enabled=0;Grove::w.seconds=0;
 for(int i=0;i<L::count;i++)for(int j=0;j<i;j++){expect(strcmp(L::title(i),L::title(j))!=0,"V75 unique mission title");expect(strcmp(L::bio(i),L::bio(j))!=0,"V75 unique biography");}
 int kinds[4]={},completed=0;
 auto run=[&](int id){
  auto& d=L::stories[id];expect(L::accessible(id),"V75 registered NPC exists");positionAt(L::actor(id));
  if(id==102){activate();expect(page==City59::homePage,"V75 smith interaction");decide(2);}else L::open(id);
  expect(page==L::profile&&L::s.stage[id]==1,"V75 first encounter");
  if(id==102)screen("v75-demir.ppm",save);if(id==0)screen("v75-vardun.ppm",save);
  decide(0);expect(L::s.stage[id]==2&&L::s.track==id,"V75 accept");
  int t=L::town(id),f=Polity23::townFaction(t);rpg.material[d.item]=10;Society::s.town[t].stock[d.item]=10;Relic::s.town[t].treasury=90;
  int stock=Society::s.town[t].stock[d.item], supply=Polity23::s.supply[f],pTrust=d.kind==1?L::trust(L::peer(id)):0;
  if(d.kind==2){
   L::open(id);rpg.material[d.item]=0;decide(0);expect(L::s.stage[id]==2,"V75 no free delivery");
   rpg.material[d.item]=10;Society::s.town[t].stock[d.item]=30;L::open(id);decide(0);expect(L::s.stage[id]==2&&rpg.material[d.item]==10,"V75 full stock atomic");
   Society::s.town[t].stock[d.item]=stock;L::open(id);decide(0);expect(rpg.material[d.item]==10-d.qty&&Society::s.town[t].stock[d.item]==stock+d.qty,"V75 goods delivered");
   openPage(0);
  }else{
   positionAt(L::objectAt(id));expect(L::near()==L::object,"V75 objective reachable");
   if(id==102){activate();expect(page==L::fieldPage,"V75 actual objective interaction");screen("v75-onarim.ppm",save);}else L::interact();
   expect(page==L::fieldPage,"V75 objective dialogue");
   if(d.kind==3){rpg.material[d.item]=0;decide(0);expect(L::s.stage[id]==2,"V75 no free repair");rpg.material[d.item]=10;L::interact();}
   decide(0);
   if(d.kind==3)expect(rpg.material[d.item]==10-d.qty&&Polity23::s.supply[f]==std::min(100,supply+1),"V75 repair inventory and supply");
   if(d.kind==1)expect(L::trust(L::peer(id))==std::min(10,pTrust+1),"V75 witness trust");
  }
  expect(L::s.stage[id]==3,"V75 objective completed");positionAt(L::actor(id));L::open(id);int cash=g.vk,treasury=Relic::s.town[t].treasury,tr=L::trust(id);bool publicChoice=id%2;
  decide(publicChoice?1:0);expect(L::s.stage[id]==(publicChoice?5:4)&&g.vk==cash+(publicChoice?5:9)&&Relic::s.town[t].treasury==treasury-(publicChoice?5:9)&&L::trust(id)==std::min(10,tr+(publicChoice?1:3)),"V75 resolution ledger");
  cash=g.vk;L::open(id);decide(0);expect(g.vk==cash,"V75 duplicate reward denied");kinds[d.kind]++;completed++;
 };
 for(int id=102;id<108;id++)run(id);
 woodland=true;reset();decide(0);menu=false;Grove::layout();Living::ensure();
 printf("V75 Vardun residents %zu\n",Living::people.size());expect(Living::people.size()==42,"V75 Vardun record count");
 for(int id=0;id<42;id++)run(id);
 printf("V75 Vardun completed %d\n",completed);
 // switch geography without resetting NPC data
 Grove::ex.fields=1;loadedZone=-1;Grove::layout();Living::ensure();positionAt(Grove::port[0]+Z*2.5f);
 printf("V75 field flag %d residents %zu\n",Grove::field(),Living::people.size());
 if(!Grove::field()){puts("V75 field switching failed");expect(false,"V75 field switching");}
 expect(Living::people.size()==60,"V75 fields record count");
 for(int id=42;id<102;id++)run(id);
 expect(completed==108&&L::s.valid(),"V75 all quests completed");
 L::s.stage[42]=2;L::s.track=42;L::openJournal();expect(page==L::journalPage&&L::bookID==42,"V75 journal tracks active record");screen("v75-gunluk.ppm",save);openPage(0);
 char original[4096];snprintf(original,sizeof(original),"%s",saveFile);snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v75-check-%ld.dat",long(getpid()));
 bool old=testing;testing=false;saveHealth=0;expect(writeGame(false),"V75 save");testing=old;L::s=L::State{};
 expect(readGame(saveFile,false)&&L::s.stage[42]==2&&L::s.track==42&&L::s.stage[43]>=4,"V75 CRC read personal state");
 unlink(saveFile);char lock[4150];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 printf("PASS V75: %d unique lives completed, types recover=%d witness=%d aid=%d repair=%d; no free repair/delivery, no duplicate rewards, journal and CRC.\n",completed,kinds[0],kinds[1],kinds[2],kinds[3]);
}
