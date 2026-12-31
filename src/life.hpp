float counterCut=0;
int ordersDone(){return __builtin_popcount(unsigned(rpg.orders));}
int skillPoints(){return (arena?40:4+g.level+ordersDone()/2+2*(rpg.quest>=2))-rpg.spend;}
int workPoints(){return (arena?48:5+g.level/2+ordersDone()+(rpg.quest>=2?2:0))-rpg.train;}
int spare(){int n=6;for(int v:rpg.attr)n-=v;return n;}
int persuade(){return stat(CHARM)+2*trained(PERSUADE)+3*trained(ORATOR)+equipped(MEDIATOR);}
int bluff(){return stat(INTEL)+trained(BLUFF)*3-(stat(CHARM)>=7?2:0);}
int fear(){return stat(BODY)+trained(THREATS)*3;}
int lifeCost(int n){return lifePrice[n%6];}
const char *blockSkill(int i){
 if(trained(i))return "Öğrenildi";
 int mask=lifePre[i%6],base=i-i%6;
 for(int k=0;k<6;k++)if((mask>>k&1)&&!trained(base+k))return lifeNodes[base+k].name;
 if(lifeCost(i)>skillPoints())return "Karakter puanın yetmiyor.";
 return nullptr;
}
const char *blockWork(int i,int k){
 int bits=rpg.courses[i];
 if(bits&(1<<k))return "Öğrenildi";
 if(k&&!(bits&1))return "Önce Çıraklık öğren.";
 if(k&&rpg.made[i]<1)return "Bir adet üret.";
 if(k==3&&(bits&6)!=6)return "İki uzmanlığı da öğren.";
 if(k==3&&rpg.made[i]<2)return "İkinci ürünü tamamla.";
 if(workPoints()<=0)return "Meslek puanı yetmiyor.";
 return nullptr;
}
int needPart(int job,int index){
 int n=index?1:2-(bool(rpg.courses[job]&2));
 if((index?crafts[job].b:crafts[job].a)==2&&trained(DEVICE))n--;
 return std::max(index?0:1,n);
}
int pricePart(){return std::max(1,int(roundf(5*discount())));}
int orderPay(int job){return 14+4*trained(NEGOTIATE)+6*bool(rpg.courses[job]&8);}
void lifeInfo(const char*s,bool good=false){snprintf(folio.note,sizeof(folio.note),"%s",s);folio.good=good;}
void commitLife(const char*msg,int oldMax){
 hp=lim(hp+hpMax()-oldMax,1,hpMax());
 if(inFight()&&!arena){
  // Retain purchases across death without committing the outcome of a fight.
  phaseStart.heroBuild=rpg;
  phaseStart.g.vk=g.vk;
  syncGrowth();
 }else checkpoint();
 Audio::event(3);lifeInfo(msg,true);
}
void spendLife(int id){
 if(auto why=blockSkill(id)){lifeInfo(why);return;}
 int old=hpMax();rpg.spend+=lifeCost(id);rpg.learned|=1<<id;
 if(id==BOTANY&&inFight())potions++;
 if(id==QUIET&&inFight()&&!boss())plus.invisible+=2;
 commitLife("Beceri öğrenildi.",old);
}
void addStat(int n){
 if(!spare()){lifeInfo("Serbest puan kalmadı.");return;}
 if(stat(n)>=10||rpg.attr[n]>=3){lifeInfo("Nitelik sınırına ulaştın.");return;}
 int old=hpMax();rpg.attr[n]++;
 commitLife("Nitelik yükseldi.",old);
}
void remember(){
 if(rpg.background>=0){lifeInfo("Geçmiş seçimin kalıcı.");return;}
 int old=hpMax();int i=folio.choice;
 auto a=backstories[i];
 if(stat(a.a)>8||stat(a.b)>8){lifeInfo("Bu geçmiş 10 sınırını aşar. Başkasını seç.");return;}
 rpg.background=i;
 if(i==1){rpg.material[1]+=3;rpg.material[2]+=2;}
 if(i==2)g.vk+=24;
 if(i==4&&inFight()&&!boss())plus.invisible+=2;
 if(i==5){g.obscura+=10;if(inFight())phaseStart.g.obscura=g.obscura;}
 commitLife("Geçmişini hatırladın.",old);
}
void learnWork(int job,int k){
 if(auto why=blockWork(job,k)){lifeInfo(why);return;}
 int old=hpMax();rpg.courses[job]|=1<<k;rpg.train++;
 commitLife(k?"Meslek ilerledi.":"Çırak oldun. Space ile üret.",old);
}
void loseProduct(int i){
 auto &slot=rpg.slots[crafts[i].slot];
 if(--rpg.bag[i]==0&&slot==i)slot=-1;
}
void produce(int i){
 if(!(rpg.courses[i]&1)){lifeInfo("Önce Çıraklık öğren.");return;}
 if(inFight()&&!arena){lifeInfo("Çatışma bitince üretebilirsin.");return;}
 auto c=crafts[i];int a=needPart(i,0),b=needPart(i,1);
 if(rpg.material[c.a]<a||rpg.material[c.b]<b){lifeInfo(zone==3?"Obada F1 - F4 ile malzeme al.":"Malzeme eksik. Topla veya Vapora'dan al.");return;}
 int old=hpMax();rpg.material[c.a]-=a;rpg.material[c.b]-=b;
 ++rpg.made[i];++rpg.bag[i];rpg.slots[c.slot]=i;
 commitLife("Üretildi ve kuşanıldı.",old);
}
void wear(int i){
 if(!rpg.bag[i]){lifeInfo("Önce bu ürünü yap.");return;}
 if(inFight()&&!arena){lifeInfo("Ekipmanı savaş dışında değiştir.");return;}
 int old=hpMax();auto&s=rpg.slots[crafts[i].slot];s=s==i?-1:i;
 commitLife(s<0?"Çantaya kaldırıldı.":"Kuşanıldı.",old);
}
void submitOrder(int i){
 if(zone==3&&Grove::campAt(hero)<0){lifeInfo("Teslim için bir obaya git.");return;}
 if(zone!=3&&zone!=1&&!arena){lifeInfo("Teslim yeri Vapora pazarı.");return;}
 if((rpg.orders>>i)&1){lifeInfo("Bu sipariş zaten tamamlandı.");return;}
 if(!rpg.bag[i]){lifeInfo("Teslim edecek ürün yok.");return;}
 int old=hpMax(),pay=orderPay(i);loseProduct(i);g.vk+=pay;rpg.orders|=1<<i;g.gxp+=2+trained(SAGE)*2;
 char note[136];snprintf(note,sizeof(note),"Teslim edildi. +%d VK   +1 MP   +%d GXP",pay,2+trained(SAGE)*2);commitLife(note,old);
}
void purchase(int i){
 if(zone==3&&Grove::campAt(hero)<0){lifeInfo("Alışveriş için bir obaya git.");return;}
 if(zone!=3&&zone!=1&&!arena){lifeInfo("Alışveriş için Vapora'ya git.");return;}
 if(g.vk<pricePart()){lifeInfo("Yeterli VK yok.");return;}
 g.vk-=pricePart();rpg.material[i]+=2;commitLife("Çantaya 2 malzeme eklendi.",hpMax());
}
void folioMode(int mode){
 if(tree.open&&folio.mode==mode){toggleTree();folio.mode=0;return;}
 if(!tree.open){book=false;toggleTree();}
 folio.mode=mode;folio.inventory=false;folio.note[0]=0;folio.hover=-1;
 if(!mode)treeTab(story.path+1);
 if(rpg.background>=0)folio.choice=rpg.background;
}
void folioKey(int key){
 auto& f=folio;
 if(key==41){if(f.mode==2&&f.inventory){f.inventory=false;return;}folioMode(f.mode);return;}
 f.note[0]=0;
 int delta=(key==82||key==26?-1:key==81||key==22?1:0);
 int lr=key==80||key==4?-1:key==79||key==7?1:0;
 if(f.mode==1){
  if(key==43||(key>=30&&key<=34)){f.group=key==43?(f.group+1)%5:key-30;f.sel=0;return;}
  if(f.group==4){
   f.sel=(f.sel+delta+8)%8;
   if(rpg.background<0)f.choice=(f.choice+lr+6)%6;
   if(key==9)remember();
   if(key==40)addStat(f.sel);
  }else{
   f.sel=(f.sel+lr+delta+6)%6;
   if(key==40||key==44)spendLife(f.group*6+f.sel);
  }
 }else{
  if(key==33){f.inventory=!f.inventory;return;}
  if(key>=30&&key<33){f.inventory=false;f.profession=(key-30)*4;f.step=0;return;}
  if(f.inventory){
   f.profession=(f.profession+delta*3+lr+12)%12;
   if(key==10||key==44)wear(f.profession);
   if(key==40||key==43){f.inventory=false;f.step=0;}
   return;
  }
  if(key==43)f.profession=(f.profession+4)%12;
  if(delta||key==43){f.profession=(f.profession+delta+12)%12;f.step=0;}
  f.step=(f.step+lr+4)%4;
  if(key==40)learnWork(f.profession,f.step);
  if(key==44)produce(f.profession);
  if(key==10)wear(f.profession);
  if(key==23)submitOrder(f.profession);
  if(key>=58&&key<=61)purchase(key-58);
 }
}
int lifeNear(){
 if(zone==1&&dxz(hero,arbitrator)<1.88)return 40;
 for(int i=0;i<4;i++)if(!(rpg.harvest&(1<<(zone*4+i)))&&dxz(hero,caches[zone][i])<1.19)return 41+i;
 return -1;
}
void gather(int k){
 int i=k-41,n=3+trained(LOOT)+2*(i==0&&trained(BOTANY));
 rpg.harvest|=1<<(zone*4+i);rpg.material[i]+=n;
 if(zone==1&&i==2)rpg.lead=1;
 char text[144];snprintf(text,sizeof(text),"%s  +%d     /     %s",parts[i],n,zone==1&&i==2?"Çift seri numarası buldun. Esma'ya git.":"O   Meslekler");
 message(text);Audio::event(1);checkpoint();
}
bool proof(){return rpg.lead||trained(SLEUTH)||trained(TRACKER);}
int mediation(){return persuade()+(bool(rpg.courses[MEDIATOR]&1)?2:0);}
void finishDebt(int method){
 if(rpg.quest>=2)return;
 int n=method==4?18:method==5?34:method==6?12:27;
 rpg.quest=method;g.vk+=n;g.primus+=method==4?-7:method==3?-3:3;
 g.obscura+=method==4?-3:6;
 if(method!=4&&trained(ORATOR))story.trust+=4;
 earn(20,1,6,2);checkpoint();openPage(47);Audio::event(3);
}
