void evacChecks(bool save){
 woodland=arena=directRPG=directMarket=Road::shortcut=false;Road::jump=0;
 Raid24::preview=Polity23::preview=false;menu=Hub::open=false;
 reset();Evac25::liveTest=true;
 auto shot=[&](const char*p){if(save)screen(p,true);};
 u8 keys[512]={};
 int baseSupply=Polity23::s.supply[Polity23::Outnodes];
 Raid24::begin();keyDown(44);expect(Evac25::s.enabled&&Polity23::s.supply[Polity23::Outnodes]==baseSupply-17,"V25 raid political-economic shock");
 positionAt(eren+Z*1.4f);activate();expect(page==1,"V25 Eren intro");decide(2);expect(page==2,"V25 Eren origin");decide(1);expect(page==15,"V25 ritual optional");decide(0);expect(Evac25::task(),"V25 three routes active");
 positionAt(exitPoint+Z*.76f);activate();expect(story.stage==1&&!page,"V25 exit gated");
 positionAt({0,.32f,6.90f});camera();shot("v25-01-kuller.ppm");journal=true;shot("v25-02-gunluk.ppm");journal=false;
 // A patrol discovers a visible player, then cools down.
 {auto before=Evac25::s;int qty=rpg.material[1];Evac25::selected=1;Evac25::apply(Evac25::pRoute,0);expect(rpg.material[1]==qty-1&&Evac25::s.method[1]==1,"V25 counterweight consumes scrap");Evac25::s=before;rpg.material[1]=qty;}
 int initialAlarm=Evac25::s.alarm;
 for(int i=0;i<16;i++){hero=Evac25::guardAt()+X*.55f;update(.1f,keys);}
 expect(Evac25::s.alarm>=initialAlarm+15,"V25 live guard detection");
 // Real route access, prep wait and per-route follower positions.
 for(int i=0;i<3;i++){
  expect(!legal(Evac25::debris[i]),"V25 physical obstruction");
  positionAt(Evac25::control[i]);activate();expect(page==Evac25::pRoute,"V25 route interaction");
  if(i==0)shot("v25-03-su-yolu.ppm");
  int alarm=Evac25::s.alarm;decide(i==1?1:0);expect(Evac25::s.route[i]==1,"V25 route requested");
  if(i==1)expect(Evac25::s.alarm==alarm+15||Evac25::s.alarm==100,"V25 noisy path cost");
  float prep=Evac25::s.prep;positionAt({0,.32f,12.2f});for(int j=0;j<10;j++)update(.1f,keys);expect(fabsf(Evac25::s.prep-prep)<.01f,"V25 prep waits for player");
  positionAt(Evac25::control[i]);
  if(i==0){for(int j=0;j<8;j++)update(.1f,keys);expect(fabsf(Evac25::s.prep-prep)<.01f,"V25 crouch required to open water");keys[226]=1;}
  for(int j=0;j<70&&Evac25::s.route[i]==1;j++)update(.1f,keys);
  keys[226]=0;expect(Evac25::s.route[i]==2&&legal(Evac25::debris[i]),"V25 barrier physically opened");
  for(int j=0;j<5;j++)expect(legal(Evac25::path[i][j]),"V25 escort path reachable");
  float old=Evac25::s.progress[i];positionAt({0,.32f,12.2f});for(int j=0;j<12;j++)update(.10f,keys);expect(fabsf(Evac25::s.progress[i]-old)<.01f,"V25 escort waits if far");
  int oldXP=g.gxp;
  for(int j=0;j<220&&Evac25::s.route[i]==2;j++){
   V p=Evac25::routeAt(i);V d=Evac25::routeDir(i);
   hero=p-d*1.5f;hero.y=.32f;yaw=bodyAngle=turnTo(d);camera();
   if(j==20){yaw+=i==0?-.61f:i==1?.48f:-.61f;camera();shot(i==0?"v25-04-escorta.ppm":i==1?"v25-05-escorta.ppm":"v25-06-sedye.ppm");}
   update(.10f,keys);
  }
  expect(Evac25::s.route[i]==3&&Evac25::s.active==-1&&g.gxp>=oldXP+7,"V25 named survivor rescued");
  expect(Evac25::s.valid(),"V25 route state valid");
 }
 expect(Evac25::rescued()==3,"V25 all groups survive");
 // A single salvage can grant material at most once.
 positionAt(Evac25::salvageAt[0]);int scrap=rpg.material[1];activate();expect(rpg.material[1]==scrap+2,"V25 physical salvage");
 Evac25::interact(Evac25::cacheCode); // internal calls should be guarded, same cache cannot be used twice
 expect(rpg.material[1]==scrap+2,"V25 cache duplicate denied");
 positionAt(Raid24::evidence);activate();expect(page==Evac25::pEvidence,"V25 Yalin evidence");shot("v25-07-yalin.ppm");
 int primus=Polity23::reputation(Polity23::Primus),relation=Polity23::s.diplomacy[Polity23::Outnodes][Polity23::Primus];
 decide(0);expect(Evac25::s.choice==1&&Polity23::reputation(Polity23::Primus)<primus&&Polity23::s.diplomacy[Polity23::Outnodes][Polity23::Primus]==relation-12,"V25 evidence actual faction consequence");
 positionAt(exitPoint+Z*1.4f);activate();expect(page==Evac25::pConvoy,"V25 convoy evidence gated");shot("v25-08-konvoy.ppm");decide(2);expect(Evac25::s.convoy==3&&Evac25::drive>0&&!Evac25::ready(),"V25 convoy mark");
 for(int i=0;i<45;i++)update(.1f,keys);
 positionAt(Evac25::clue);activate();expect(Evac25::ready(),"V25 durable departure condition");
 positionAt(Evac25::reliefOba);activate();expect(page==Evac25::pRelief,"V25 local relief");
 int cell=rpg.material[2];scrap=rpg.material[1];decide(0);expect(Evac25::s.project[0]==1&&rpg.material[1]==scrap-3&&rpg.material[2]==cell-2,"V25 actual material debit");
 decide(0);expect(rpg.material[1]==scrap-3,"V25 no duplicate construction debit");keyDown(41);
 for(int i=0;i<190;i++)update(.1f,keys);expect(Evac25::s.project[0]==2&&Evac25::fireScale()==0,"V25 construction extinguishes fire");
 positionAt({-.35f,.32f,8.60f});yaw=bodyAngle=-PI*.5f;camera();shot("v25-09-pompa.ppm");
 positionAt(exitPoint+Z*.80f);activate();expect(zone==1&&story.stage==2&&Evac25::s.departed,"V25 mission continues to Vapora");
 positionAt(Evac25::reliefMarket);activate();expect(page==Evac25::pRelief,"V25 remote relief");
 decide(3);expect(page==Evac25::pAid,"V25 policy aid choice");shot("v25-10-yardim.ppm");
 int funds=g.vk;g.vk=std::max(8,g.vk);funds=g.vk;int cash=Polity23::s.cash[Polity23::Vapora];decide(1);expect(Evac25::s.aid==2&&g.vk==funds-8&&Polity23::s.cash[Polity23::Vapora]==cash+8,"V25 paid political shipment");
 int stash=rpg.material[0];decide(3);decide(1);expect(rpg.material[0]==stash,"V25 aid cannot duplicate");
 decide(1);expect(Evac25::s.project[1]==1,"V25 clinic project");decide(2);expect(Evac25::s.project[2]==1,"V25 shelter project");keyDown(41);
 for(int i=0;i<310;i++)update(.1f,keys);expect(Evac25::restored()==3&&Evac25::s.valid(),"V25 global recovery");
 positionAt(Evac25::returnMarket);activate();expect(page==Evac25::pTravel,"V25 return travel action");decide(0);expect(zone==0&&Evac25::visiting()&&story.stage==2,"V25 return original oba without story rewind");
 positionAt({0,.32f,6.80f});yaw=bodyAngle=PI;fov=67;pitch=-.15f;camera();shot("v25-11-yeniden-insa.ppm");
 journal=true;shot("v25-12-sonuc.ppm");journal=false;
 expect(!legal(Evac25::projectAt(1)),"V25 built structure has collision");
 positionAt(exitPoint+Z*.80f);activate();expect(page==Evac25::pTravel,"V25 return to market");decide(0);expect(zone==1&&!Evac25::visiting()&&story.stage==2,"V25 market resumes");
 // Persistent new state, original V24 block and economy survive CRC round trip.
 char original[4096];snprintf(original,sizeof(original),"%s",saveFile);
 snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v25-check-%ld.dat",long(getpid()));
 Evac25::State snapshot=Evac25::s;bool oldTesting=testing;testing=false;saveHealth=0;
 bool wrote=writeGame(false);testing=oldTesting;expect(wrote,"V25 save write");
 Evac25::s=Evac25::State{};expect(readGame(saveFile,false)&&Evac25::s.departed&&Evac25::s.choice==snapshot.choice&&Evac25::restored()==3&&Evac25::s.aid==2&&Evac25::rescued()==3,"V25 save restore");
 unlink(saveFile);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 printf("PASS | V25 three routes, physical passage, escort wait, sedye, cache, Yalin, convoy, exit, rebuild, economy, save / rescued %d, buildings %d, alarm %d\n",Evac25::rescued(),Evac25::restored(),Evac25::s.alarm);
 Evac25::liveTest=false;reset();checkGL();
}
