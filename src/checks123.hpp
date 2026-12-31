void checks123(bool save){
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
 decide(2);expect(page==W::supplyPage&&!W::supplyLocal(W::quoted),"V121 remote quote only");
 openPage(0);positionAt(Life75::actor(0));
 int t=Life75::town(0),id=W::witness(t);expect(id>=0,"V122 witness");
 auto &town=Society::s.town[t];auto &cash=Relic::s.town[t].treasury;
 town.stock[1]=5;rpg.material[1]=2;
 W::viewed=t;openPage(W::relief);decide(2);
 auto q=W::quoted;int vk=g.vk,trust=Life75::trust(id),received=town.received;
 expect(q.item==1&&q.qty==2&&q.pay>0,"V121 live price");
 screen("v123-supply.ppm",save);
 cash=0;decide(0);expect(page==W::supplyPage&&town.stock[1]==5&&g.vk==vk,"V122 treasury");
 cash=80;town.stock[1]=6;expect(!W::supplyLocal(q)&&W::quote(t).qty==1,"V122 changed demand");
 town.stock[1]=5;rpg.material[1]=0;expect(!W::supplyLocal(q),"V122 inventory");
 rpg.material[1]=2;decide(0);
 expect(page==W::relief&&town.stock[1]==7&&town.received==received+2&&cash==80-q.pay&&g.vk==vk+q.pay&&!rpg.material[1]&&Life75::trust(id)==trust&&!W::supplyLocal(q),"V123 settlement");
 openPage(0);
 char old[4096],folder[]="/tmp/veraxis123-XXXXXX";
 expect(mkdtemp(folder)!=nullptr,"V123 temporary save");
 snprintf(old,sizeof(old),"%s",saveFile);snprintf(saveFile,sizeof(saveFile),"%s/test.dat",folder);
 testing=false;saveHealth=0;expect(writeGame(false),"V123 save");testing=true;
 cash=0;town.stock[1]=0;g.vk=0;
 expect(readGame(saveFile,false)&&cash==80-q.pay&&town.stock[1]==7&&g.vk==vk+q.pay,"V123 reload");
 unlink(saveFile);char lock[4120];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);rmdir(folder);snprintf(saveFile,sizeof(saveFile),"%s",old);
 puts("PASS V121-V123: local quote, finite treasury, demand, settlement and reload.");
}
