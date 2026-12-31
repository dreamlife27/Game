void checks84(bool save){
 namespace A=Age84;namespace P=Polity23;
 A::testMode=true;Stealth77::testMode=true;Slice58::active=false;Scenes48::testMode=true;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();g.vk=140;for(auto &q:rpg.material)q=40;for(auto &q:g.yp)q=30;
 positionAt(Living::bench(0)+Z*1.1f);expect(A::here()==0,"V84 actual bench");
 keyDown(37);expect(page==A::ritualPage,"V84 ritual inventory");A::selection=1;screen("v84-kopuz.ppm",save);
 int old=g.vk,m=rpg.material[1];decide(1);expect(A::s.grade[1]==1&&A::s.selected==1&&g.vk==old-7&&rpg.material[1]==m-2,"V83 physical recipe debit");
 openPage(0);for(int i=2;i<A::instruments;i++)expect(A::craft(i),"V84 ten ritual recipes");expect(A::craft(1)&&A::craft(1)&&!A::craft(1),"V84 quality cap");openPage(0);
 // NPC memory and peer rumor with actual resident.
 int id=0;positionAt(Life75::actor(id));int peer=Life75::peer(id);A::remember(id,4);expect(A::s.memory[id]==4&&A::s.rumor[peer]==1,"V78 direct and peer reputation");
 Life75::addTrust(id,3);A::remember(id,-2);expect(A::s.memory[id]==2,"V78 positive and negative memory");
 // Political crisis consumes real resources and affects border risk; rival influence may change.
 int t=0,owner=A::s.owner[t],r=P::Primus;P::s.power[r]=100;P::s.power[owner]=10;P::bond(owner,r,-100);World76::s.stress[t]=90;Society::s.tick=20;
 int stock=Society::s.town[t].stock[1];A::s.tension[t]=70;A::advance();expect(A::s.tension[t]>=75&&A::risk(owner)>0&&A::tariff(t)>0&&Society::s.town[t].stock[1]<stock,"V79 conflict pressure ledger");
 A::s.influence[t]=98;Society::s.tick++;A::advance();expect(A::s.owner[t]==r,"V79 influence change");
 // Supply contract consumes inventory, transfers to finite local stock and pays from treasury.
 positionAt(Living::bench(0)+Z*1.1f);A::s.tension[t]=30;World76::s.stress[t]=70;Society::s.town[t].stock[0]=2;for(int k=1;k<4;k++)Society::s.town[t].stock[k]=16;Relic::s.town[t].treasury=90;
 keyDown(38);expect(page==A::worldPage,"V84 world ledger");screen("v84-dunya.ppm",save);decide(0);expect(page==A::missionPage,"V80 mission UI");screen("v84-gorev.ppm",save);decide(0);expect(A::s.job.town==t&&A::s.job.kind==0,"V80 shortage dynamic request");
 auto j=A::s.job;old=g.vk;m=rpg.material[j.item];stock=Society::s.town[t].stock[j.item];int cash=Relic::s.town[t].treasury;
 positionAt(Grove::floor(Grove::lair[0]));expect(!A::complete(),"V80 remote payout rejected");positionAt(Living::bench(0)+Z*1.1f);
 expect(A::complete()&&g.vk==old+8+j.qty*2&&rpg.material[j.item]==m-j.qty&&Society::s.town[t].stock[j.item]==stock+j.qty&&Relic::s.town[t].treasury==cash-8-j.qty*2&&!A::complete(),"V80 contract conservation");
 // Mediation requires actual known NPC and proof; no free cash.
 Society::s.tick=A::s.ready[t];A::s.tension[t]=70;expect(A::accept()&&A::s.job.kind==2,"V80 mediation offer");
 expect(!A::complete(),"V80 mediation needs witness");int witness=A::s.job.witness;positionAt(Life75::actor(witness));Life75::open(witness);expect(A::s.job.proof,"V80 actual talk proof");openPage(0);positionAt(Living::bench(0)+Z*1.1f);expect(A::complete(),"V80 mediation finish");
 rpg.material[2]=40;rpg.material[3]=40;g.vk=120;expect(A::calibrate()&&A::implantScale()>1&&A::implantCooldown()<1,"V81 implant calibration");
 int path=route();int points=g.yp[path];expect(A::train(0)&&A::s.mastery[path]==1&&g.yp[path]==points-4&&!A::train(1)&&A::damageScale()>1,"V82 path exclusivity");
 // Combat on genuine open cells. Drum uses live clock and correct 4-note order.
 Grove::w.seconds=45;Grove::nextTime(0)=Grove::emerged(0)=8;Stealth77::ensure(0);V a{},b{};bool found=false;
 for(int x=-5;x<=5&&!found;x++)for(int z=-5;z<=5&&!found;z++){V q=Grove::floor(Grove::lair[0]+X*float(x)+Z*float(z)),r=Grove::floor(q+Z*3);if(Grove::pass(q)&&Grove::pass(r)&&Grove::campAt(q)<0&&Stealth77::clear(q,r,1.25f,1.25f)){a=q;b=r;found=true;}}
 expect(found,"V84 ritual fight fixture");positionAt(a);Grove::engage(0);foes[0].pos=b;foes[1].hp=0;foes[0].hp=foes[0].maxHP=200;charge=100;stamina=100;A::s.selected=0;guardBuff=0;
 keyDown(39);expect(A::rhythm&&inFight()&&!Drum24::open,"V84 live rhythm no paused minigame");A::tick(A::interval());keyDown(31);expect(A::combo==0&&guardBuff==0,"V84 wrong note rejected");
 keyDown(30);expect(guardBuff>0&&A::combo==1,"V84 drum shield correct note");
 A::tick(A::interval());keyDown(31);expect(A::weak[0]>0,"V84 drum debuff");
 float life=foes[0].hp;A::tick(A::interval());keyDown(32);expect(foes[0].hp<life,"V84 drum damage");
 A::tick(A::interval());keyDown(33);expect(A::allyTime>0&&A::cooldown[0]>0,"V84 summoned actual ally");screen("v84-davul.ppm",save);
 life=foes[0].hp;A::tick(.4f);expect(foes[0].hp<life,"V84 autonomous ally damages enemy");keyDown(39);
 // Mouth harp only long range, no consumption at close range.
 A::s.selected=1;charge=100;stamina=100;attackCD=0;A::start();expect(charge==100&&A::cooldown[1]==0,"V84 mouth harp short-range rejected");
 V far{};found=false;for(int i=0;i<36&&!found;i++){V p=Grove::floor(a+flat(i*TAU/36)*10);if(Grove::pass(p)&&Stealth77::clear(a,p,1.25f,1.25f)){far=p;found=true;}}
 expect(found,"V84 long-range fixture");foes[0].pos=far;A::start();expect(charge<100&&A::confuse[0]>0,"V84 mouth harp ranged confusion");screen("v84-zihin.ppm",save);
 for(int i=2;i<A::instruments;i++){
  A::s.selected=i;A::cooldown[i]=0;charge=100;stamina=100;attackCD=0;foes[0].hp=200;foes[0].pos=(i==9?far:b);hp=hpMax()*.5f;guardBuff=0;
  A::start();expect(A::cooldown[i]>0&&charge<100,"V84 instrument distinct activation");
 }
 A::finishFight();Grove::leave(0);positionAt(Living::bench(0)+Z*1.1f);
 // Expiry and finite black market transaction.
 Society::s.tick=A::s.ready[0];A::s.tension[0]=20;expect(A::accept(),"V80 expiry fixture");Society::s.tick=A::s.job.due+1;A::advance();expect(A::s.job.town<0&&A::s.expired==1,"V80 expired contract cleared");
 Grove::ex.fields=1;loadedZone=-1;Grove::layout();Living::ensure();positionAt(Living::bench(5)+Z*1.1f);
 expect(A::here()==8,"V84 Obscura desk");P::bond(P::Obscura,P::Primus,-100);A::s.ready[8]=0;Society::s.town[8].stock[3]=10;Relic::s.town[8].treasury=80;g.vk=60;rpg.material[3]=10;
 expect(A::smuggle()&&g.vk==48&&Society::s.town[8].stock[3]==8&&rpg.material[3]==12&&!A::smuggle(),"V79 finite black market and cooldown");
 Grove::ex.fields=0;loadedZone=-1;Grove::layout();Living::ensure();positionAt(Living::bench(0)+Z*1.1f);
 // Save, restore and V77 migration (remove only the V84 extension).
 A::s.selected=1;char original[4096];snprintf(original,sizeof(original),"%s",saveFile);snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v84-check-%ld.dat",long(getpid()));
 bool was=testing;testing=false;saveHealth=0;expect(writeGame(false),"V84 write");testing=was;A::s=A::State{};
 expect(readGame(saveFile,false)&&A::s.grade[1]==3&&A::s.implant==1&&A::s.completed==2&&A::s.smuggled==1&&A::s.expired==1&&A::s.valid(),"V84 CRC load");
 FILE *f=fopen(saveFile,"rb");expect(f!=nullptr,"V84 old fixture");fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);std::vector<u8> bytes(size);expect(fread(bytes.data(),1,size,f)==size_t(size),"V84 fixture read");fclose(f);
 long tail=sizeof(Road::data)+sizeof(Road::pact)+4+sizeof(Road::s),at=size-tail-sizeof(A::State)-sizeof(Spirit85::State)-sizeof(Realm86::State);bytes.erase(bytes.begin()+at,bytes.begin()+at+sizeof(A::State)+sizeof(Spirit85::State)+sizeof(Realm86::State));long crcAt=bytes.size()-4-sizeof(Road::s);u32 crc=crc32(0,bytes.data(),crcAt);crc=crc32(crc,bytes.data()+crcAt+4,sizeof(Road::s));memcpy(bytes.data()+crcAt,&crc,4);
 char prior[4150];snprintf(prior,sizeof(prior),"%s-v77-fixture",saveFile);f=fopen(prior,"wb");expect(f&&fwrite(bytes.data(),1,bytes.size(),f)==bytes.size(),"V84 fixture write");fclose(f);
 expect(readGame(prior,false)&&A::s.grade[0]==1&&A::s.grade[1]==0&&A::s.valid(),"V77 migration");unlink(prior);unlink(saveFile);char lock[4150];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 puts("PASS V84: recipes, grade, NPC memory, peer rumor, faction influence, dynamic aid and mediation, expiration, black market, implant calibration, path specialization, live drum, ally damage, harp range and confusion, CRC and V77 migration.");
}
