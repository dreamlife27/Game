void relicChecks(bool save){
 namespace A=Artisan;namespace R=Relic;
 woodland=true;arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;reset();decide(1);cameraMode=0;
 bool oldDist=distortion;distortion=false;auto bench=[&](){positionAt(Grove::floor(Living::bench(2)+Z*1.2f));expect(A::station()==2,"V18 workshop");};
 bench();for(int m=0;m<A::materialCount;m++)A::quantity(m)=100;g.vk=2000;for(int p=0;p<A::professions;p++)A::s.xp[p]=18;
 A::show(0);A::category=1;A::row=A::scroll=0;A::qualityChoice=0;int mat=A::quantity(1),vk=g.vk;keyDown(40);expect(R::work.mode==1&&!A::open,"Enter starts work");u8 keys[512]={};
 for(int k=0;k<10;k++)update(.1f,keys);expect(R::work.time>.8f&&A::quantity(1)==mat&&g.vk==vk,"No debit before finish");if(save)screen("forge18.ppm",true);keyDown(41);expect(!R::work.mode&&A::open&&A::quantity(1)==mat,"Cancel atomic");keyDown(40);for(int k=0;k<32;k++)update(.1f,keys);expect(!R::work.mode&&A::open&&A::s.inventory[10][0]==1&&A::quantity(1)==mat-A::units(10,0,1),"Completion exact");
 A::tab=3;keyDown(43);expect(A::tab==4,"Fifth tab");keyDown(30);if(save)screen("locked18.ppm",true);A::close();bench();
 for(int k=0;k<R::relics;k++){
  auto&r=R::legacy[k];int i=r.recipe;if(!A::s.known[i])expect(A::research(i),"Research base pattern");expect(A::produce(i,2),"Master precursor");expect(!R::bindLegacy(k),"Site gate");
  Grove::encounter=r.site;story.stage=6;Grove::leave(1);bench();expect(Grove::clearCount(r.site)>0,"Victory path proof");A::s.condition[i][2]=90;expect(!R::bindLegacy(k),"Condition gate");expect(A::repair(i,2),"Repair");
  int cash=g.vk,core=A::quantity(19),mhr=A::quantity(17),crystal=A::quantity(9);
  if(k==0){A::show(4);R::sub=0;A::row=A::scroll=0;keyDown(40);expect(R::work.mode==2,"Relic ritual");for(int j=0;j<19;j++)update(.1f,keys);if(save)screen("ritual18.ppm",true);for(int j=0;j<25;j++)update(.1f,keys);A::close();}
  else expect(R::bindLegacy(k),"Relic conversion");
  expect(R::legendary(i,2)&&A::s.inventory[i][2]==1&&g.vk==cash-24&&A::quantity(19)==core-1&&A::quantity(17)==mhr-2&&A::quantity(9)==crystal-2,"All eight exact");expect(!R::bindLegacy(k)&&!A::recycle(i,2,true),"Unique bound");
 }
 int weapon=R::legacy[2].recipe;expect(A::equip(weapon,2),"Equip rifle");expect(A::produce(18,0)&&A::equip(18,0)&&!R::bindSigil(0,0),"Sade no socket");expect(A::equip(weapon,2),"Master rifle");
 for(int k=0;k<R::seals;k++){int slot=k%2,m=R::sigil[k].material,prior=A::quantity(m),cash=g.vk;expect(R::bindSigil(k,slot),"Every seal binds");expect(R::activeWeapon(slot)==k&&A::quantity(m)==prior-R::sigil[k].amount&&g.vk==cash-R::sigil[k].cost,"Exact seal cost");expect(!R::bindSigil(k,1-slot),"Duplicate denied");}
 expect(R::bindSigil(0,0)&&R::bindSigil(3,1),"Fire and energy");A::show(4);R::sub=0;A::row=2;A::scroll=0;if(save)screen("legacy18.ppm",true);R::sub=1;A::row=0;R::socketChoice=0;if(save)screen("sigils18.ppm",true);A::close();
 positionAt({182,0,-80});Grove::encounter=2;story.stage=6;story.path=1;V target=Grove::floor(hero+X*10);
 auto fire=[&](){foes[0]={target,{},500,500,10,0,0,0,0,0,0,0};foes[1]=Foe{};attackCD=swing=evade=comboTime=0;skill=Effects{};fight=Trial{};charge=20;stamina=100;connecting=false;R::resetRuntime();act(1);combat(.7f);return 500-foes[0].hp;};
 float boosted=fire(),boostEnergy=charge;auto snapshot=R::s;R::s.earned[2]=0;R::s.socket[weapon][2][0]=R::s.socket[weapon][2][1]=0;float base=fire(),baseEnergy=charge;expect(boosted>base+15&&boostEnergy>baseEnergy+8,"Actual combat relic+seals");R::s=snapshot;
 A::s.condition[weapon][2]=0;expect(R::activeWeapon(0)<0&&!R::equippedRelic(2),"Broken effects off");A::s.condition[weapon][2]=100;if(save){fire();noticeTime=0;camera();screen("battle18.ppm",true);}
 Grove::clean();bench();int oldHP=hpMax();expect(A::equip(R::legacy[4].recipe,2)&&hpMax()>oldHP+18,"Relic HP");expect(A::equip(R::legacy[7].recipe,2)&&A::equip(R::legacy[5].recipe,2)&&A::equip(R::legacy[6].recipe,2),"Other relics equipped");expect(R::passive(A::CAN)==33&&R::passive(A::GUC)==12&&R::passive(A::ZIRH)==6,"Passives");
 hp=hpMax();charge=0;guardBuff=0;skill=Effects{};iFrames=0;R::resetRuntime();hurt(20,true);expect(guardBuff>=12&&charge>=10,"Actual hurt procs");redHit=0;
 auto&stock=A::s.stock[2];for(int&x:stock)x=5;Society::s.town[2].stock[0]=10;int raw=stock[0],out=stock[8],fiber=Society::s.town[2].stock[0];expect(R::refine(2,0)&&stock[0]==raw-1&&stock[8]==out+2&&Society::s.town[2].stock[0]==fiber-3,"NPC refinement conserved");
 auto&from=A::s.stock[3];auto&to=A::s.stock[4];for(int&x:from)x=0;for(int&x:to)x=0;from[6]=16;R::s.town[3].cargo=R::Cargo{};int recv=R::s.town[4].received;R::economyTick(1);expect(R::s.town[3].cargo.item==6&&R::s.town[3].cargo.n==4&&from[6]==12,"Actual shipment debit");R::economyTick(2);expect(R::s.town[4].received==recv,"Transit");R::economyTick(3);expect(R::s.town[4].received>=recv+4,"Arrival");
 int prev=R::s.town[2].gathered+R::s.town[2].refined+R::s.town[2].consumed;for(int k=4;k<18;k++)R::economyTick(k);A::s.stockTick=17;Grove::w.seconds=510;
 expect(R::s.town[2].gathered+R::s.town[2].refined+R::s.town[2].consumed>prev,"Real local resident tasks drive economy");
 auto&t=R::s.town[2];t.demand=2;t.amount=3;t.treasury=100;stock[2]=0;int pre=A::quantity(6),cash=g.vk,pay=R::pay(2);A::show(4);R::sub=2;A::row=2;A::scroll=0;if(save)screen("economy18.ppm",true);keyDown(40);expect(stock[2]==3&&A::quantity(6)==pre-3&&g.vk==cash+pay&&t.treasury==100-pay,"Demand exact");A::close();
 int i=10;A::s.condition[i][0]=74;int value=A::resale(i,0),treasury=t.treasury;cash=g.vk;expect(A::recycle(i,0,true)&&!A::s.inventory[i][0]&&t.treasury==treasury-value,"Sale enters market");int lot=-1;for(int k=0;k<R::lots;k++)if(t.used[k].code==A::code(i,0))lot=k;expect(lot>=0&&t.used[lot].condition==74,"Used condition");A::show(4);R::sub=3;A::row=A::scroll=0;if(save)screen("used18.ppm",true);int ask=t.used[lot].ask;expect(R::buyUsed(lot)&&A::s.inventory[i][0]&&A::s.condition[i][0]==74&&g.vk==cash+value-ask,"Rebuy");A::close();
 expect(R::s.valid(A::s)&&A::s.valid(),"Persistent state valid");
 if(save){positionAt(Grove::camps[2]+Z*8.0f);yaw=bodyAngle=turnTo(Grove::camps[2]-hero);pitch=-.13f;camera();Kit::open=examine=true;Kit::tab=0;Kit::row=5;orbit=.55f;noticeTime=redHit=0;screen("gear18.ppm",true);Kit::open=examine=false;}
 puts("PASS | V18 8 relics, 6 seals, timed/cancelled work, actual combat, local jobs, shipment, demand, secondhand, validation");distortion=oldDist;woodland=false;reset();
}
