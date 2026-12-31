void checks93(){
 namespace W=World76;namespace P=Polity23;
 Age84::testMode=true;Slice58::active=false;woodland=true;
 arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();
 for(int i=0;i<9;i++){
  for(int &n:Society::s.town[i].stock)n=12;
  Relic::s.town[i].treasury=80;
 }
 auto bench=[](int i){positionAt(Living::bench(i)+Z*1.1f);};
 bench(0);auto &src=Society::s.town[0];src.stock[0]=24;
 Society::s.town[3].stock[0]=4;
 keyDown(64);decide(2);expect(page==W::relief&&W::viewed==3,"V91 shortage first");
 screen("v91.ppm",false);rpg.material[0]=10;decide(1);
 expect(rpg.material[0]==10&&Society::s.town[3].stock[0]==4,"V92 remote aid blocked");
 positionAt(Life75::actor(0));int t=Life75::town(0),id=W::witness(t);
 expect(id>=0,"V92 actual witness");
 auto &town=Society::s.town[t];town.stock[1]=5;rpg.material[1]=2;
 int trust=Life75::trust(id);Age84::s.tension[t]=40;
 expect(W::donate(t)&&Life75::trust(id)==trust+1&&Age84::s.memory[id]==1,"V92 trust and memory");
 expect(!W::donate(t)&&town.stock[1]==7&&rpg.material[1]==0&&Age84::s.tension[t]==37,"V92 finite donation");
 bench(0);expect(W::accept(3),"V93 book");
 int due=W::s.cargo.due;Society::s.town[2].stock[0]=2;
 expect(!W::redirect(2),"V93 open contract locked");
 P::bond(P::Outnodes,P::Vapora,-100);
 bench(1);expect(!W::redirect(2),"V93 source desk required");
 bench(0);Relic::s.town[2].treasury=0;expect(!W::redirect(2),"V93 funds required");
 Relic::s.town[2].treasury=80;
 keyDown(64);decide(3);expect(page==W::relief&&W::viewed==2,"V93 valid diversion first");
 decide(2);expect(W::s.cargo.to==2&&W::s.cargo.due==due&&W::s.cargo.pay==12&&src.stock[0]==20,"V93 preserve load and deadline");
 char old[4096],prior[128];snprintf(old,sizeof(old),"%s",saveFile);
 snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-%d-v93life.dat",getpid());
 snprintf(prior,sizeof(prior),"/tmp/veraxis-%d-v90life.dat",getpid());
 saveHealth=0;testing=false;expect(writeGame(),"V93 save");testing=true;
 expect(rename(saveFile,prior)==0,"V90 fixture");W::s={};
 expect(readGame(saveFile,true)&&W::s.cargo.to==2&&W::s.cargo.due==due,"V90 compatible manifest");
 bench(2);int cash=g.vk;
 expect(W::deliver()&&!W::deliver()&&g.vk==cash+12&&Relic::s.town[2].treasury==68&&Society::s.town[2].stock[0]==6,"V93 single settlement");
 unlink(prior);char lock[4120];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",old);
 puts("PASS V91-V93: shortage report, local aid, witness, diversion, CRC and finite settlement.");
}
