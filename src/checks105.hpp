void checks105(bool save){
 namespace B=InputBuf102;namespace C=Chain105;
 Slice58::active=false;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();
 char old[4096],folder[]="/tmp/veraxis105-XXXXXX";
 expect(mkdtemp(folder)!=nullptr,"V105 isolated save");
 snprintf(old,sizeof(old),"%s",saveFile);
 snprintf(saveFile,sizeof(saveFile),"%s/test.dat",folder);
 testing=false;expect(writeGame(),"V105 save");testing=true;
 C::resolve(1);B::push(0);Defense22::riposteTarget=1;Defense22::riposte=1;
 expect(readGame(saveFile,false)&&!C::best&&B::kind<0&&Defense22::riposteTarget==-1&&!Defense22::riposte,"V105 transient state cleared on load");
 unlink(saveFile);char lock[4120];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);
 rmdir(folder);snprintf(saveFile,sizeof(saveFile),"%s",old);
 zone=Realm86Geo::area;positionAt(Realm86Geo::battleAt);Realm86::engage();
 foes[1].hp=0;auto &e=foes[0];e.hp=e.maxHP=2000;e.delay=60;
 e.pos=hero-Z;stamina=100;attackCD=.119f;
 keyDown(12);expect(B::kind==0,"V103 light queued");
 screen("v105-buffer.ppm",save);
 for(int i=0;i<4;i++)combat(.03f);
 expect(connecting&&B::kind<0,"V103 107 ms accepted across a 120 ms frame boundary");
 for(int i=0;i<30&&connecting;i++)combat(.02f);
 expect(C::best==1&&e.hp<2000,"V104 actual melee contact");
 for(int n=2;n<=3;n++){
  e.pos=hero-Z;attackCD=swing=0;stamina=70;keyDown(12);
  expect(connecting,"V104 attack started");
  for(int i=0;i<30&&connecting;i++)combat(.02f);
  expect(C::best==n,"V104 consecutive contact");
 }
 screen("v105-chain.ppm",save);
 e.pos=hero-Z*6;attackCD=swing=0;keyDown(12);
 for(int i=0;i<30&&connecting;i++)combat(.02f);
 expect(!C::best,"V104 missed swing clears chain");
 C::resolve(1);C::resolve(2);expect(C::best==1,"V104 different target");
 C::tick(1.26f);expect(!C::best,"V104 timeout");
 stamina=50;for(int n=0;n<3;n++)C::resolve(3);
 expect(stamina==58,"V104 one reward for two targets");
 dashCD=.111f;evade=0;keyDown(44);
 for(int i=0;i<4;i++)combat(.03f);
 expect(B::kind<0&&evade<=0,"V103 late dash rejected");
 dashCD=.11f;keyDown(44);
 for(int i=0;i<4;i++)combat(.03f);
 expect(evade>0&&B::kind<0,"V103 exact dash boundary");
 B::push(1);pauseGame(true);expect(B::kind<0,"V103 pause cancels");pauseGame(false);
 B::push(1);signal=100;tactical();expect(B::kind<0,"V103 tactical cancels");tactical();
 positionAt(hero);expect(!C::best,"V105 relocation");
 puts("PASS V103-V105: input timing, dash, melee contacts, miss, target change, sweep, timeout, pause and reload.");
}
