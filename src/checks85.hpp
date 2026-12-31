void checks85(bool save) {
 namespace S=Spirit85;namespace A=Age84;
 S::testMode=A::testMode=Stealth77::testMode=true;
 Slice58::active=false;Scenes48::testMode=true;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(1);menu=false;Grove::clean();Living::ensure();
 for(auto &m:rpg.material)m=40;for(auto &q:A::s.grade)q=1;g.vk=120;Grove::w.bonds=7;
 // Four real geographical sites; remote offer rejected, existing animal bond required.
 positionAt(Living::bench(0)+Z*1.1f);expect(!S::transact(0),"V85 remote vow rejected");
 for(int i=0;i<4;i++){
  positionAt(Grove::floor(S::altar(i)));expect(S::at(i),"V85 physical altar");
  int m=S::patrons[i].material,before=rpg.material[m];
  if(i<3){Grove::w.bonds&=~(1<<i);expect(!S::transact(i)&&rpg.material[m]==before,"V85 prior beast bond");Grove::w.bonds|=1<<i;}
  keyDown(65);expect(page==S::ledger&&S::selection==i,"V85 F8 detects altar");if(i==1)screen("v85-ruh-yemini.ppm",save);
  decide(0);expect(S::s.stage[i]==1&&rpg.material[m]==before-1&&!S::transact(i),"V85 vow and early reward rejection");
 }
 // Game's actual source collection, ward, and encounter completion hooks.
 for(int k:{0,1}){positionAt(Grove::floor(Grove::caches[k]));Grove::w.regrow[k]=0;Grove::use(k+20);}
 expect(S::done(1)==2,"V85 two actual cache collections");Grove::use(20);expect(S::done(1)==2,"V85 duplicate proof rejected");
 Grove::w.seconds=40;for(int k:{0,4}){positionAt(Grove::floor(Grove::portal(k)));Grove::nextTime(k)=Grove::w.seconds+20;Grove::emerged(k)=-1;Grove::quieted(k)=0;Grove::use(k<4?13+k:100+k-4);}
 expect(S::done(2)==2,"V85 actual ward proof");
 for(int k:{0,1,2,3}){positionAt(Grove::floor(Grove::lair[k]));Grove::nextTime(k)=Grove::emerged(k)=1;Grove::engage(k);foes[0].hp=foes[1].hp=0;Grove::leave(1);}
 expect(S::done(0)==2&&S::done(3)==2,"V85 both real encounter-outcome hooks");
 for(int i=0;i<4;i++){positionAt(Grove::floor(S::altar(i)));int m=S::patrons[i].material,before=rpg.material[m];expect(S::transact(i)&&S::s.active==i&&S::s.favor[i]==70&&rpg.material[m]==before-2,"V85 binding payment and exclusivity");
  expect(i==0?S::power()>1:i==1?S::cost()<1&&S::speed()>1:i==2?S::duration()>1&&S::sight(false)<1:S::summonTime()==4&&S::allyDamage()>1,"V85 distinct actual passive");
 }
 keyDown(65);screen("v85-yanki-antlasmasi.ppm",save);openPage(0);
 // Actual combat ritual timing, bonus spirit, accumulated resonance and loyalty depletion.
 Grove::w.seconds=80;Grove::nextTime(0)=Grove::emerged(0)=5;Stealth77::ensure(0);
 V a{},b{};bool found=false;
 for(int x=-5;x<=5&&!found;x++)for(int z=-5;z<=5&&!found;z++){
  V q=Grove::floor(Grove::lair[0]+X*float(x)+Z*float(z)),r=Grove::floor(q+Z*3);
  if(Grove::pass(q)&&Grove::pass(r)&&Grove::campAt(q)<0&&Stealth77::clear(q,r,1.25f,1.25f)){a=q;b=r;found=true;}
 }
 expect(found,"V85 combat fixture");positionAt(a);Grove::engage(0);foes[0].pos=b;foes[0].hp=foes[0].maxHP=220;foes[1].hp=0;charge=100;stamina=100;A::s.selected=0;
 int loyalty=S::s.favor[3];float before=S::s.resonance;
 keyDown(39);A::tick(A::interval());keyDown(30);A::tick(A::interval());keyDown(31);A::tick(A::interval());keyDown(32);A::tick(A::interval());keyDown(33);
 expect(A::allyTime>=13&&S::s.favor[3]<loyalty&&S::s.resonance>before+20&&S::s.rites==5,"V85 live rhythm, powered companion, five real costs");
 float life=foes[0].hp;A::tick(.4f);expect(foes[0].hp<life-10,"V85 empowered companion damage");
 screen("v85-ruh-savas.ppm",save);Grove::leave(0);
 // Pressure and three functional thresholds, including loss of passive at zero loyalty.
 S::s.resonance=86;expect(S::tier()==3&&S::energyRegen()<.7f&&S::harm()>1&&S::speed()<1&&S::sight(true)>1&&S::risk(Polity23::Primus),"V85 curse actual multipliers");
 S::s.favor[3]=1;S::rite(9);expect(!S::boon(3)&&S::summonTime()==0&&S::s.favor[3]==0,"V85 exhausted loyalty");
 positionAt(Grove::floor(S::altar(3)));expect(S::transact(3)&&S::s.favor[3]==30,"V85 offering restore");
 S::s.resonance=60;
 positionAt(Grove::floor(Grove::fracture-Z*20));int wave=-1;for(int j=8;j<Grove::threatCount;j++){float d=dxz(hero,Grove::portal(j));if(d>12&&d<32){wave=j;break;}}expect(wave>=0,"V85 wave fixture");
 for(int j=8;j<Grove::threatCount;j++)Grove::quieted(j)=j==wave?0:1;
 Grove::nextTime(wave)=Grove::w.seconds+50;Grove::emerged(wave)=-1;
 float old=S::s.resonance;S::tick(5);expect(S::s.resonance>old&&Grove::nextTime(wave)==Grove::w.seconds+8&&Grove::emerged(wave)<0,"V85 proximity and safe earlier wave");
 screen("v85-duvar-paraziti.ppm",save);
 expect(!S::cleanse(),"V85 no remote cleanse");
 positionAt(Grove::fire(0));int m0=rpg.material[0],m3=rpg.material[3];old=S::s.resonance;
 expect(S::cleanse()&&S::s.resonance==old-35&&rpg.material[0]==m0-1&&rpg.material[3]==m3-1,"V85 paid camp cleanse");
 positionAt(Grove::floor(S::altar(3)));expect(S::sever(3)&&S::s.active==-1&&S::s.broken==1,"V85 broken-pact consequence");
 // Real CRC save/load, backward migration using exact prior file layout.
 char original[4096];snprintf(original,sizeof(original),"%s",saveFile);snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v85-check-%ld.dat",long(getpid()));
 float res=S::s.resonance;A::s.grade[1]=3;
 bool was=testing;testing=false;saveHealth=0;expect(writeGame(false),"V85 save");testing=was;S::s=S::State{};
 expect(readGame(saveFile,false)&&S::s.cleanses==1&&S::s.broken==1&&S::s.resonance==res&&S::s.valid()&&A::s.grade[1]==3,"V85 CRC restore");
 FILE *f=fopen(saveFile,"rb");expect(f!=nullptr,"V85 old fixture");fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);std::vector<u8> bytes(size);expect(fread(bytes.data(),1,size,f)==size_t(size),"V85 fixture read");fclose(f);
 long tail=sizeof(Road::data)+sizeof(Road::pact)+4+sizeof(Road::s),at=size-tail-sizeof(S::State)-sizeof(Realm86::State);bytes.erase(bytes.begin()+at,bytes.begin()+at+sizeof(S::State)+sizeof(Realm86::State));long crcAt=bytes.size()-4-sizeof(Road::s);u32 crc=crc32(0,bytes.data(),crcAt);crc=crc32(crc,bytes.data()+crcAt+4,sizeof(Road::s));memcpy(bytes.data()+crcAt,&crc,4);
 char prior[4150];snprintf(prior,sizeof(prior),"%s-v84-fixture",saveFile);f=fopen(prior,"wb");expect(f&&fwrite(bytes.data(),1,bytes.size(),f)==bytes.size(),"V85 V84 fixture write");fclose(f);
 expect(readGame(prior,false)&&A::s.grade[1]==3&&S::s.active==-1&&S::s.resonance==0&&S::s.valid(),"V84 migrates into V85");
 unlink(prior);unlink(saveFile);char lock[4150];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 puts("PASS V85: four physical pacts, unique proof hooks, finite offerings, four bonuses, live rhythm, companion, loyalty, curse modifiers, wall pressure, paid cleansing, severance, CRC and V84 migration.");
}
