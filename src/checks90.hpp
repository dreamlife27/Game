void checks90(){
 namespace A=Age84;namespace P=Polity23;namespace I=Implant30;
 A::testMode=Spirit85::testMode=Border74::testMode=true;
 Slice58::active=false;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();
 positionAt(Living::bench(0)+Z*1.1f);g.vk=120;rpg.material[2]=20;
 expect(A::calibrate()&&A::calibrate()&&!I::graft(),"V88 requires equipment");
 int risk=Border74::risk();
 Artisan::s.inventory[73][2]=1;Artisan::s.condition[73][2]=100;
 Artisan::s.worn[11]=Artisan::code(73,2);
 expect(I::graft()==1&&I::regen()>1&&Border74::risk()==risk+1,"V88 graft and checkpoint");
 expect(strcmp(I::reaction(0),I::reaction(4))!=0,"V88 NPC trust");
 charge=80;expect(I::activate()&&Spirit85::s.resonance==1&&Artisan::s.condition[73][2]==97,"V88 wear and resonance");
 screen("v88-arm.ppm",false);
 Artisan::s.condition[73][2]=0;expect(!I::graft(),"V88 broken arm");
 Artisan::s.condition[73][2]=97;
 int a=P::Outnodes,b=P::Vapora,r=P::Primus;
 auto bond=[](int x,int y,int n){P::bond(x,y,n-P::s.diplomacy[x][y]);};
 bond(a,b,-50);bond(b,r,-60);A::s.rival[3]=r;A::s.tension[3]=80;
 auto &cargo=Society::s.cargo[0];auto &town=Society::s.town[3];
 cargo={0,4,3,1};town.stock[0]=2;int received=town.received;
 Society::simulate(1);expect(cargo.amount==4&&town.received==received,"V89 embargo holds cargo");
 bond(a,b,0);Society::simulate(2);
 expect(town.received==received+3&&P::s.diplomacy[b][r]==-62,"V89 raid deducts one");
 bond(a,b,40);cargo={0,4,3,3};int tension=A::s.tension[3];
 Society::simulate(3);expect(town.received==received+7&&A::s.tension[3]==tension-8,"V89 escort");
 char old[4096];snprintf(old,sizeof(old),"%s",saveFile);
 snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-%d-v96life.dat",getpid());saveHealth=0;
 testing=false;expect(writeGame(),"V90 save");testing=true;
 char prior[128];snprintf(prior,sizeof(prior),"/tmp/veraxis-%d-v87life.dat",getpid());
 expect(rename(saveFile,prior)==0,"V87 fixture");
 A::s.implant=0;bond(a,b,0);
 expect(readGame(saveFile,true)&&I::graft()==1&&P::s.diplomacy[a][b]==40&&A::s.tension[3]==tension-8,"V90 CRC restore");
 unlink(prior);
 for(auto suffix:{"",".bak",".lock"}){char name[4120];snprintf(name,sizeof(name),"%s%s",saveFile,suffix);unlink(name);}
 snprintf(saveFile,sizeof(saveFile),"%s",old);
 zone=Realm86Geo::area;positionAt(Realm86Geo::battleAt);Realm86::engage();
 auto &e=foes[0];e.hp=e.maxHP=900;
 Hybrid90::spell(e,5);expect(!A::linkTime[0],"V90 no ritual");
 story.path=0;charge=100;stamina=100;
 A::mark(0,0,0,0,4,0);usePower(3,0);
 expect(A::linkTime[0]>0,"V90 direct Norm power");
 e.pos=hero-Z;strikeDir=-Z;connecting=true;swing=.1f;swingTime=.5f;attackType=0;
 float life=e.hp;combat(.02f);
 expect(!A::linkTime[0]&&e.hp<life&&stamina<90,"V90 melee pipeline");
 for(int path=0;path<3;path++){
  story.path=path;A::mark(0,0,0,0,4,0);Hybrid90::spell(e,8);
  expect(A::linkTime[0]==(path==1?5:3)&&!Hybrid90::finish(foes[1],false),"V90 target lock");
  stamina=5;expect(!Hybrid90::finish(e,true)&&A::linkTime[0]>0,"V90 insufficient stamina");
  stamina=50;charge=10;dashCD=2;float before=Spirit85::s.resonance;
  expect(Hybrid90::finish(e,path==2)==(path==2?17:25)&&stamina==38&&!Hybrid90::finish(e,false),"V90 one use");
  expect(path==0?charge>10:path==1?Spirit85::s.resonance==before+1:dashCD==0,"V90 path bonus");
 }
 A::mark(0,0,0,0,4,0);Hybrid90::spell(e,5);A::tick(6);
 expect(!Hybrid90::finish(e,false),"V90 timeout");
 puts("PASS V88-V90: cybernetics, trust, border, embargo, raid, alliance, persistence, combos and paths.");
}
