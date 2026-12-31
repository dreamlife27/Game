namespace Spirit85 {
struct Patron{const char* name,*lore,*demand,*gift;int material;V tint;};
const Patron patrons[count]={
 {"Böri / Sürü Yemini","Böri, yok edilen obanın izlerini saklıyor. Gücünü ancak sürüyü savunanla paylaşır.","İki farklı Veri Rahibi devriyesini yen.","Ritüel gücü +%14.",1,{.25f,2.2f,1.9f}},
 {"Kır At / Açık Yol","Bağı çözülmüş at, yolların kime ait olduğunu sorar. Toprağın ürününü koruyanla koşar.","İki farklı doğal kaynak sandığını topla.","Hareket +%12, ritüel enerji bedeli -%15.",0,{2.6f,1.35f,.24f}},
 {"Gök Kartal / Göz Yemini","Kartal, rahiplerin mühürleri göğü sustururken hangi sesi koruyacağını sorar.","İki farklı düşman yankı taşını sustur.","Ritüel durum süreleri +%20; devriyelerin görüş menzili -%15.",2,{.35f,1.55f,2.8f}},
 {"Eşikteki Yankı / Kırık Söz","Duvarın ardındaki ses kendisinin Omnis olmadığını iddia ediyor. Her çağrı bir iz bırakır.","İki farklı Kara Duvar gölge yuvasını temizle.","Müttefik +4 sn, vuruş gücü +%30; her ritüelde ek yankı.",3,{2.2f,.36f,2.9f}}
};
int tier(){return s.resonance>=85?3:s.resonance>=60?2:s.resonance>=30?1:0;}
const char* curse(){static const char* n[]={"Dingin","Parazit","Kök tutulması","Duvar çağrısı"};return n[tier()];}
bool boon(int i){return enabled()&&s.active==i&&s.favor[i]>0;}
float power(){return boon(0)?1.14f:1.f;}
float cost(){return boon(1)?.85f:1.f;}
float duration(){return boon(2)?1.20f:1.f;}
float summonTime(){return boon(3)?4.f:0.f;}
float allyDamage(){return boon(3)?1.30f:1.f;}
float energyRegen(){return enabled()?(tier()==3?.65f:tier()==2?.8f:tier()==1?.90f:1.f):1.f;}
float speed(){return ((enabled()&&tier()>=2)?.90f:1.f)*(boon(1)?1.12f:1.f);}
float harm(){return enabled()&&tier()>=3?1.12f:1.f;}
float sight(bool shade){return (boon(2)?.85f:1.f)*(enabled()&&shade&&tier()>=2?1.25f:1.f);}
float sound(bool shade){return enabled()&&shade&&tier()>=2?1.40f:1.f;}
int risk(int faction){return enabled()&&faction==Polity23::Primus&&tier()>=2?1:0;}
V altar(int i){return i<3?Grove::nest[i]:Grove::fracture;}
bool forest(){return zone==3&&!Grove::field()&&!Border74::active()&&!Chronicle49::projection()&&story.path>=0&&!arena;}
bool at(int i){return forest()&&!inFight()&&dxz(hero,altar(i))<4.f;}
bool camp(){return forest()&&!inFight()&&Grove::campAt(hero)>=0&&dxz(hero,Grove::fire(Grove::campAt(hero)))<4.2f;}
int done(int i){return __builtin_popcount(s.proof[i]);}
void add(float n){
 int old=tier();s.resonance=lim(s.resonance+n,0,100);
 if(tier()>old){char b[120];snprintf(b,sizeof(b),"Kara Duvar / %s: yankı %.0f%%",curse(),s.resonance);message(b,3);}
}
void rite(int i,int kind){
 if(!enabled())return;
 s.rites++;int a=s.active;bool echo=boon(3);
 add((kind==1?10.f:i==0?1.5f:4.f)+(echo?2.f:0.f)+(forest()&&hero.x>165?1.f:0.f));
 if(a>=0&&s.favor[a]>0){int cut=kind==1?6:i==0?1:3;s.favor[a]=std::max(0,int(s.favor[a])-cut);if(!s.favor[a])message("Ruhun bağı sustu / sunağa sunu götür.",3);}
}
void deed(int type,int idx){
 if(!enabled()||type<0||type>=count||idx<0||idx>=16)return;
 if(s.stage[type]==0)return;
 unsigned bit=1u<<idx;if(s.proof[type]&bit)return;
 s.proof[type]|=bit;
 if(s.stage[type]==1){if(done(type)>=2){s.track=type;message("Ruh yemini hazır / sunağa dön.",3);}else message("Ruh yemini: 1 / 2 farklı iz",2);}
 else s.favor[type]=std::min(100,int(s.favor[type])+8);
}
void tick(float dt){
 if(!enabled()||story.path<0)return;
 if(forest()&&hero.x>166&&Grove::campAt(hero)<0){period+=dt;if(period>=5){period-=5;add(2);}}
 else period=0;
 if(camp()&&s.resonance>30){calm+=dt;if(calm>=10){calm-=10;s.resonance=mx(30,s.resonance-1);}}else calm=0;
 // At high resonance the existing shadow waves are re-armed sooner, never spawned beside the hero.
 if(forest()&&!inFight()&&tier()>=2&&hero.x>166&&Grove::campAt(hero)<0&&!Stealth77::scripted()){
  for(int j=8;j<Grove::threatCount;j++){
   float d=dxz(hero,Grove::portal(j));
   if(d>12&&d<32&&Grove::emerged(j)<0&&Grove::nextTime(j)>Grove::w.seconds+9&&!Grove::quieted(j)){
    Grove::nextTime(j)=Grove::w.seconds+8;message("Duvar izini sezdi / yakın yarığın dalgası erkene çekildi.",3);break;
   }
  }
 }
}
bool transact(int i){
 if(!at(i))return false;
 int m=patrons[i].material;
 if(s.stage[i]==0){
  if((i<3&&!(Grove::w.bonds>>i&1))||rpg.material[m]<1)return false;
  rpg.material[m]--;s.stage[i]=1;s.track=i;checkpoint();return true;
 }
 if(s.stage[i]==1){
  if(done(i)<2||rpg.material[m]<2)return false;
  rpg.material[m]-=2;s.stage[i]=2;s.favor[i]=70;s.active=i;s.track=-1;checkpoint();return true;
 }
 if(s.active!=i){if(!s.favor[i]){if(rpg.material[m]<1)return false;rpg.material[m]--;s.favor[i]=30;}s.active=i;s.track=-1;checkpoint();return true;}
 if(s.favor[i]>=100||rpg.material[m]<1)return false;
 rpg.material[m]--;s.favor[i]=std::min(100,int(s.favor[i])+30);checkpoint();return true;
}
bool cleanse(){
 if(!camp()||s.resonance<=0||rpg.material[0]<1||rpg.material[3]<1)return false;
 rpg.material[0]--;rpg.material[3]--;add(-35);s.cleanses++;checkpoint();return true;
}
bool sever(int i){
 if(!at(i)||s.active!=i)return false;
 s.active=-1;s.favor[i]=std::max(0,int(s.favor[i])-20);s.broken++;add(15);checkpoint();return true;
}
bool marker(V& p){
 if(!enabled()||!forest()||inFight()||s.track<0)return false;
 int i=s.track;if(s.stage[i]!=1||done(i)>=2){p=Grove::floor(altar(i));return true;}
 float d=1e9f;bool found=false;
 if(i==1){for(int k=0;k<16;k++)if(!(s.proof[i]>>k&1)&&Grove::w.regrow[k]<=Grove::w.seconds){float n=dxz(hero,Grove::caches[k]);if(n<d){d=n;p=Grove::caches[k];found=true;}}}
 else for(int k=0;k<Grove::threatCount;k++)if(!(s.proof[i]>>k&1)&&(i==0?!Grove::shade(k):i==3?Grove::shade(k):!Grove::quieted(k))){
  V q=i==2?Grove::portal(k):Grove::lair[k];float n=dxz(hero,q);if(n<d){d=n;p=q;found=true;}}
 if(!found)p=altar(i);p=Grove::floor(p);return true;
}
const char* targetLabel(){return s.track<0?"Ruh sunağı":s.stage[s.track]!=1||done(s.track)>=2?"Ruh sunağı":s.track==1?"Yemin / kaynak":s.track==2?"Yemin / yankı taşı":"Yemin / devriye";}
void open(){selection=s.track>=0?s.track:s.active>=0?s.active:0;for(int j=0;j<count;j++)if(at(j))selection=j;if(s.track<0)s.track=selection;openPage(ledger);}
Speech line(){
 static char body[540],a[100],b[100];
 int i=selection;auto &p=patrons[i];int m=p.material;
 if(s.stage[i]==0)snprintf(a,sizeof(a),"Yemin et / 1 %s",Artisan::materialNames[m]);
 else if(s.stage[i]==1)snprintf(a,sizeof(a),"Bağı kur / 2 %s",Artisan::materialNames[m]);
 else if(s.active!=i)snprintf(a,sizeof(a),s.favor[i]?"Ruhu kuşan":"Bağ sustu / sunu gerekli");
 else snprintf(a,sizeof(a),"Sunu / 1 %s",Artisan::materialNames[m]);
 snprintf(b,sizeof(b),"Sonraki ruh / hedefi izle");
 snprintf(body,sizeof(body),"%s %s %s İz %d/2. Sadakat %d/100. %s%s",p.lore,p.demand,p.gift,std::min(2,done(i)),s.favor[i],at(i)?"Sunaktasın.":"Sunak için harita işaretini izle.",i<3&&!(Grove::w.bonds>>i&1)?" Önce mevcut hayvan bağı.":"");
 return {-1,p.name,body,a,b,"Oba ateşinde arın / 1 Lif + 1 Yankı","Bağı bırak / +15 yankı"};
}
bool choose(int n){
 if(!owns(page))return false;
 int i=selection;
 if(n==1){selection=(selection+1)%count;s.track=selection;checkpoint();return true;}
 openPage(0);
 bool ok=n==0?transact(i):n==2?cleanse():sever(i);
 if(!ok)message("Ruh, konum, yemin, sadakat veya malzeme koşulu eksik.",3);
 else message(n==2?"Yankı 35 puan azaldı.":n==3?"Ruh bağı bırakıldı.":"Ruh yemini güncellendi.",3);
 return true;
}
}
