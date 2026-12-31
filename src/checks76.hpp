void checks76(bool save){
 namespace W=World76;namespace P=Polity23;
 Slice58::active=false;Scenes48::testMode=true;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();Border74::testMode=true;g.vk=80;
 // Actual shortage causes a delayed change in prices and a border-risk contribution.
 int t=3;for(int i=0;i<4;i++)Society::s.town[t].stock[i]=1;P::s.supply[P::Vapora]=20;
 int oldPrice=Society::price(t,0,false);Society::s.tick=10;W::advance();
 expect(W::s.stress[t]==80&&Society::price(t,0,false)==oldPrice+2&&W::factionRisk(P::Vapora)==1,"V76 shortage propagates");
 for(int i=0;i<4;i++)Society::s.town[t].stock[i]=16;P::s.supply[P::Vapora]=80;Society::s.tick=22;W::advance();
 expect(W::s.stress[t]==0,"V76 recovery follows stock");
 for(int i=0;i<9;i++){for(int m=0;m<4;m++)Society::s.town[i].stock[m]=12;Relic::s.town[i].treasury=90;}
 Society::s.town[0].stock[0]=24;Society::s.town[3].stock[0]=4;
 positionAt(Living::bench(0)+Z*1.1f);expect(W::desk()==0,"V76 physical source");
 keyDown(64);expect(page==W::board,"V76 F7 board");screen("v76-defter.ppm",save);
 W::selectedDest=3;decide(0);expect(page==W::detail,"V76 contract selection");screen("v76-sozlesme.ppm",save);
 auto o=W::offer(0,3);expect(o.item==0&&o.qty==4,"V76 real demand");int material=rpg.material[0];
 decide(0);expect(W::s.cargo.from==0&&W::s.cargo.to==3&&Society::s.town[0].stock[0]==20&&rpg.material[0]==material&&W::speed()<1,"V76 reserved load separate from inventory");
 expect(!W::accept(3)&&!W::deliver(),"V76 no repeat or remote delivery");openPage(0);
 // Save mid-route and restore exact cargo + strain.
 W::s.strain=42;char original[4096];snprintf(original,sizeof(original),"%s",saveFile);snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v76-check-%ld.dat",long(getpid()));
 bool old=testing;testing=false;saveHealth=0;expect(writeGame(false),"V76 save");testing=old;W::s=W::State{};
 expect(readGame(saveFile,false)&&W::s.cargo.qty==4&&W::s.strain==42&&W::s.valid(),"V76 CRC restore manifest");
 // Construct V75-compatible binary by omitting only the V76 block and recomputing CRC.
 FILE *f=fopen(saveFile,"rb");expect(f!=nullptr,"V76 migration fixture");fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);std::vector<u8> data(size);expect(fread(data.data(),1,size,f)==size_t(size),"V76 migration fixture read");fclose(f);
 long tail=sizeof(Road::data)+sizeof(Road::pact)+4+sizeof(Road::s),at=size-tail-sizeof(W::State)-sizeof(Stealth77::State)-sizeof(Age84::State)-sizeof(Spirit85::State)-sizeof(Realm86::State);
 data.erase(data.begin()+at,data.begin()+at+sizeof(W::State)+sizeof(Stealth77::State)+sizeof(Age84::State)+sizeof(Spirit85::State)+sizeof(Realm86::State));long crcAt=data.size()-4-sizeof(Road::s);u32 crc=crc32(0,data.data(),crcAt);crc=crc32(crc,data.data()+crcAt+4,sizeof(Road::s));memcpy(data.data()+crcAt,&crc,4);
 char prior[4150];snprintf(prior,sizeof(prior),"%s-v75-fixture",saveFile);f=fopen(prior,"wb");expect(f&&fwrite(data.data(),1,data.size(),f)==data.size(),"V75 migration fixture write");fclose(f);
 expect(readGame(prior,false)&&W::s.cargo.from==-1&&W::s.valid(),"V75 format migrates");unlink(prior);expect(readGame(saveFile,false)&&W::s.cargo.qty==4,"V76 restore after migration");
 unlink(saveFile);char lock[4150];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 // Full physical border route, same courier record after crossing. No teleport on booking.
 journal=true;Grove::crossBorder();expect(Border74::s.phase==1&&zone==3&&W::s.cargo.qty==4,"V76 physical departure");
 positionAt(Border74::target());activate();expect(zone==20&&Border74::s.phase==2,"V76 road entered");
 positionAt(Border74::target());activate();expect(page==Border74::pg,"V76 border dialogue");decide(0);expect(Border74::s.permit==1,"V76 normal permit");
 if(Border74::s.raid==1&&!Border74::s.settled){positionAt(Border74::target());activate();decide(3);positionAt({0,.323f,-5.1f});for(int i=0;i<130;i++)Border74::tick(.1f);}
 positionAt(Border74::target());activate();expect(zone==3&&Grove::field()&&W::s.cargo.qty==4,"V76 cargo survives physical border");
 positionAt(Living::bench(0)+Z*1.1f);expect(W::desk()==3,"V76 destination desk");
 int cash=g.vk,stock=Society::s.town[3].stock[0],treasury=Relic::s.town[3].treasury;
 P::bond(P::Outnodes,P::Vapora,-100);expect(!W::deliver()&&g.vk==cash&&W::s.cargo.qty==4,"V76 embargo atomic");
 P::bond(P::Outnodes,P::Vapora,100);Society::s.town[3].stock[0]=30;expect(!W::deliver()&&W::s.cargo.qty==4,"V76 full depot atomic");Society::s.town[3].stock[0]=stock;
 Relic::s.town[3].treasury=0;expect(!W::deliver()&&W::s.cargo.qty==4,"V76 treasury atomic");Relic::s.town[3].treasury=treasury;
 W::s.cargo.due=Society::s.tick-1;int fee=W::payout();expect(fee==o.pay-4,"V76 late penalty");
 keyDown(64);screen("v76-teslim.ppm",save);decide(0);expect(W::s.cargo.from==-1&&g.vk==cash+fee&&Society::s.town[3].stock[0]==stock+4&&Relic::s.town[3].treasury==treasury-fee&&W::speed()==1,"V76 real delivery ledger");expect(!W::deliver(),"V76 no duplicate");openPage(0);
 // Cargo cancellation returns exact stock.
 Society::s.town[3].stock[0]=25;Society::s.town[4].stock[0]=2;expect(W::accept(4),"V76 second offer");int q=W::s.cargo.qty,src=Society::s.town[3].stock[0];expect(W::returnCargo()&&Society::s.town[3].stock[0]==src+q,"V76 return cargo conservation");
 // Actual damage creates strain, shielded damage doesn't; care uses finite local inventory and money.
 W::s.strain=0;hp=hpMax();iFrames=0;guardBuff=0;skill=Effects{};hurt(30,true);expect(W::s.strain>0&&W::recoveryCap()<1,"V76 wounds from hit");
 float strain=W::s.strain;guardBuff=100;iFrames=0;hurt(5,true);expect(W::s.strain==strain,"V76 shield no wound");
 W::s.strain=60;hp=hpMax()*.5f;Society::s.town[3].stock[0]=0;cash=g.vk;expect(!W::treatment(false)&&g.vk==cash&&W::s.strain==60,"V76 no stock no care");
 Society::s.town[3].stock[0]=10;keyDown(64);decide(1);expect(page==W::care,"V76 care menu");screen("v76-sifa.ppm",save);decide(0);
 expect(g.vk==cash-4&&Society::s.town[3].stock[0]==9&&W::s.strain==15,"V76 actual treatment");openPage(0);
 // Private favor versus community trust, using existing real resident network.
 Living::ensure();int id=42;positionAt(Life75::actor(id));int peer=Life75::peer(id),trust=Life75::trust(peer);W::resolved(id,true);expect(Life75::trust(peer)==std::min(10,trust+1),"V76 social link");
 W::resolved(id,false);Life75::addTrust(id,3);t=Life75::town(id);Society::s.town[t].stock[0]=10;W::s.strain=55;cash=g.vk;
 expect(W::treatment(true)&&!W::s.favor[id]&&g.vk==cash&&Society::s.town[t].stock[0]==9,"V76 single use favor");expect(!W::treatment(true),"V76 no duplicate favor");
 W::rest();expect(W::s.strain==0&&W::s.valid(),"V76 camp rest and state validity");
 puts("PASS V76: pressure/price/recovery, real cargo reserve, physical border, embargo/depot/treasury atomicity, deadline, delivery, cancellation, damage/shield, treatment and relationship favor, CRC.");
}
