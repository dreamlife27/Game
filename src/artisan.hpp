namespace Artisan {
int &quantity(int mat){return mat<4?rpg.material[mat]:s.material[mat-4];}
int station(){
 if(zone==1)return City59::station();
 if(zone!=3||inFight()||story.path<0)return -1;
 for(int i=0;i<Living::settlements();i++)if(dxz(hero,Living::bench(i))<3.15f)return Society::townID(Grove::field(),i);
 return -1;
}
void show(int mode){if(inFight()||menu||page)return;open=true;tab=mode;row=scroll=0;qualityChoice=0;selectedTown=station();note[0]=0;cursorMode();}
void close(){open=false;cursorMode();}
void committed(const char*msg,int before){hp=lim(hp+hpMax()-before,1,hpMax());tell(msg);message(msg,2.5);Audio::event(3);checkpoint();}
int units(int i,int q,int mat){
 auto&r=recipes[i];int n=0;for(auto a:r.in)if(a.mat==mat)n+=a.qty;
 // Fine and master work use extra material, not a random failure or free stat roll.
 if(r.kind!=0&&q>0&&r.in[0].mat==mat)n+=q;
 if(r.kind!=0&&q>0&&mat==8)n+=q;
 if(r.kind!=0&&q==2&&mat==17)n++;
 return n;
}
int gradeRank(int q){return q==2?2:q==1?1:0;}
int productionCost(int i,int q){return recipes[i].kind==0?0:2+recipes[i].rank*2+q*3;}
const char* block(int i,int q){
 if(i<0||i>=count||q<0||q>=qualities)return "Geçersiz tarif.";
 auto&r=recipes[i];if(station()<0)return "Üretim için yerleşim atölyesine yaklaş.";
 if(!s.known[i])return "Başusta planı gerekli. R ile araştır.";
 if(rank(r.prof)<r.rank)return "Meslek rütben düşük.";
 if(r.kind==0&&q)return "Arıtma tek kalite üretir.";
 if(rank(r.prof)<gradeRank(q))return "Bu kalite için meslek rütbesi eksik.";
 if(r.kind==0&&quantity(r.output)+r.qty>9999)return "Malzeme çantası dolu.";
 if(r.kind==1&&s.inventory[i][q])return "Bu kalitede ekipmanın var.";
 if(r.kind==2&&s.inventory[i][q]>=99)return "Bu iksirden daha fazla taşıyamazsın.";
 if(g.vk<productionCost(i,q))return "İşçilik için VK eksik.";
 for(int m=0;m<materialCount;m++)if(quantity(m)<units(i,q,m))return "Tarif malzemeleri eksik.";
 return nullptr;
}
int xpGain(int i){return 1+recipes[i].rank;}
bool produce(int i,int q){
 if(auto why=block(i,q)){tell(why,false);return false;}
 int before=hpMax();auto&r=recipes[i];for(int m=0;m<materialCount;m++)quantity(m)-=units(i,q,m);g.vk-=productionCost(i,q);
 if(r.kind==0)quantity(r.output)+=r.qty;else {s.inventory[i][q]++;if(r.kind==1)s.condition[i][q]=100;}
 s.crafted[i]++;s.xp[r.prof]=std::min(1000000,s.xp[r.prof]+xpGain(i));g.gxp+=r.kind==0?1:2;
 char msg[170];snprintf(msg,sizeof(msg),"%s üretildi. +%d meslek XP.",r.name,xpGain(i));committed(msg,before);return true;
}
bool research(int i){
 if(i<0||i>=count||station()<0){tell("Plan araştırmak için atölye gerekli.",false);return false;}
 auto&r=recipes[i];if(s.known[i]){tell("Tarif zaten biliniyor.",false);return false;}
 if(rank(r.prof)<3||g.vk<12||quantity(11)<1||quantity(3)<3){tell("Başusta + 12 VK + 1 Gölge özü + 3 Yankı gerekir.",false);return false;}
 g.vk-=12;quantity(11)--;quantity(3)-=3;s.known[i]=1;committed("Nadir üretim planı çözüldü.",hpMax());return true;
}
int equipSlot(int i){return recipes[i].slot==6?ringSlot:recipes[i].slot;}
bool equip(int i,int q){
 if(inFight()||i<0||i>=count||q<0||q>=3||!s.inventory[i][q]||recipes[i].kind!=1){tell("Bu ekipman kuşanılamaz.",false);return false;}
 int c=code(i,q),k=equipSlot(i),before=hpMax();
 if(s.worn[k]==c){s.worn[k]=-1;committed("Ekipman çantaya kaldırıldı.",before);return true;}
 if(s.condition[i][q]<=0){tell("Ekipman kırık. Atölyede onar.",false);return false;}
 if(k==6||k==7){int other=k==6?7:6;if(find(s.worn[other])==i){tell("Aynı yüzük modeli iki yuvaya takılamaz.",false);return false;}}
 s.worn[k]=c;
 if(k==0||k==1){Kit::bag.own[k]|=1<<recipes[i].base;Kit::bag.wear[k]=recipes[i].base;Kit::clearMotion();}
 shadowDirty=true;committed("Ekipman kuşanıldı.",before);return true;
}
bool equippedCode(int c){for(int n:s.worn)if(n==c)return true;return false;}
int repairCost(int i,int q){return (100-s.condition[i][q]+24)/25;}
int repairMat(int i){return recipes[i].prof==2?0:recipes[i].prof==3?6:recipes[i].prof==5?2:1;}
bool repair(int i,int q){
 if(i<0||i>=count||q<0||q>=3||station()<0||recipes[i].kind!=1||!s.inventory[i][q]){tell("Onarım için ekipman ve atölye gerekli.",false);return false;}
 int n=repairCost(i,q),m=repairMat(i);
 if(!n){tell("Ekipman tam sağlam.");return false;}
 if(quantity(m)<n||g.vk<2*n){tell("Onarım malzemesi veya VK yetersiz.",false);return false;}
 int before=hpMax();quantity(m)-=n;g.vk-=2*n;s.condition[i][q]=100;committed("Ekipman tamir edildi.",before);return true;
}
int resale(int i,int q){
 // Never turn crafted items into unbounded cash from a free conversion.
 auto&r=recipes[i];return std::max(1,2+r.rank*3+q*3+(r.kind==1?int(s.condition[i][q]/25):0));
}
bool recycle(int i,int q,bool sell){
 if(i<0||i>=count||q<0||q>=3||station()<0||!s.inventory[i][q]||equippedCode(code(i,q))){tell("Atölyeye git; önce takılı ürünü çıkar.",false);return false;}
 auto&r=recipes[i];int before=hpMax();
 if(!Relic::allowedSale(i,q))return false;
 if(sell){int price=resale(i,q);if(!Relic::storeUsed(station(),i,q,price))return false;g.vk+=price;}
 else {auto a=r.in[0];quantity(a.mat)=std::min(9999,quantity(a.mat)+std::max(1,a.qty/2));}
 s.inventory[i][q]--;if(r.kind==1)s.condition[i][q]=0;
 if(s.quick==code(i,q)&&!s.inventory[i][q])s.quick=-1;
 committed(sell?"Ürün yerel ustaya satıldı.":"Ürün söküldü, bir miktar hammadde döndü.",before);return true;
}
int stockIndex(int m){return m>=4&&m<16?m-4:-1;}
int marketPrice(int town,int m,bool sell){
 int j=stockIndex(m);if(j<0)return 0;
 static const int base[]={4,5,4,6,5,7,6,15,8,8,9,11};
 int n=s.stock[town][j],rep=Society::s.town[town].rep,buy=base[j]+(n<3?4:n>=12?-1:0)-(rep>=6?1:0)+(rep< -5?1:0);
 buy=std::max(2,int(ceilf((buy+Polity23::tariff(town))*(1-Artisan::bonus(PAZAR)*.01f)*(trained(NEGOTIATE)?.85f:1.f))));
 return sell?std::max(1,buy/2):buy;
}
bool trade(int m,bool sell,int n=1){
 int town=station(),j=stockIndex(m);if(town<0||j<0||n<1||n>3){tell("Yerel zanaat pazarına yaklaş.",false);return false;}
 if(!Polity23::tradeAllowed(town)){tell("Siyasi ambargo / zanaat ticareti kapalı.",false);return false;}
 int &st=s.stock[town][j],price=marketPrice(town,m,sell)*n,before=hpMax();
 if(sell){if(Relic::s.town[town].treasury<price){tell("Tüccarın kasası yetersiz.",false);return false;}if(quantity(m)<n||st+n>20){tell("Çantada malzeme yok veya depo dolu.",false);return false;}quantity(m)-=n;st+=n;g.vk+=price;Relic::s.town[town].treasury-=price;}
 else{if(st<n||g.vk<price||quantity(m)+n>9999){tell("Yerel stok, VK veya çanta alanı yetersiz.",false);return false;}quantity(m)+=n;st-=n;g.vk-=price;Relic::s.town[town].treasury=std::min(240,Relic::s.town[town].treasury+price);}
 char msg[140];snprintf(msg,sizeof(msg),"%d %s %s. %d VK.",n,materialNames[m],sell?"satıldı":"alındı",price);committed(msg,before);return true;
}
void selectQuick(int i,int q){if(i<0||i>=count||q<0||q>=3||recipes[i].kind!=2||!s.inventory[i][q]){tell("Çantada kullanılabilir iksir yok.",false);return;}s.quick=code(i,q);committed("Hızlı iksir X tuşuna bağlandı.",hpMax());}
bool drink();
V nodePos[nodes];int nodeType[nodes];int builtNodes=-1;
void ensureNodes(){
 if(builtNodes==Living::revision)return;
 builtNodes=Living::revision;
 // Each world has 24 resources distributed around real settlements and road stops.
 for(int i=0;i<nodes;i++){
  int h=i%Living::hubs();V c=Living::center(h);bool found=false;
  for(int a=0;a<48&&!found;a++){
   float angle=(i*.731f+a*2.39996f);float radius= (h<Living::settlements()?11.8f:4.9f)+(a%5)*.95f;
   V p=Grove::floor(c+flat(angle)*radius);
   if(!Grove::pass(p)||Grove::collide(p,.5f)||p.y<.08f)continue;
   bool clear=true;for(int j=0;j<i;j++)if(dxz(p,nodePos[j])<3.4f)clear=false;
   if(!Grove::field())for(auto l:Grove::lair)if(dxz(p,l)<12)clear=false;
   if(!clear)continue;
   nodePos[i]=p;found=true;
  }
  // Set inaccessible nodes outside the map instead of granting unreachable materials.
  if(!found)nodePos[i]={999,0,999};
  nodeType[i]=4+(i+(Grove::field()?3:0))%7;
 }
}
bool ready(int i){return i>=0&&i<nodes&&Grove::w.seconds>=s.ready[Grove::field()?1:0][i]&&nodePos[i].x<200;}
int near(V p){ensureNodes();int best=-1;float d=1.55f;for(int i=0;i<nodes;i++)if(ready(i)&&dxz(p,nodePos[i])<d){best=i;d=dxz(p,nodePos[i]);}return best<0?-1:500+best;}
const char* prompt(int i){ensureNodes();static char msg[100];snprintf(msg,sizeof(msg),"%s / Topla",materialNames[nodeType[i]]);return msg;}
bool gather(int i){
 ensureNodes();if(!ready(i)||dxz(hero,nodePos[i])>1.7f)return false;
 int m=nodeType[i],n=2+trained(LOOT)+(m==4&&trained(BOTANY))+int(Artisan::bonus(GANIMET)/25.f);
 quantity(m)=std::min(9999,quantity(m)+n);s.ready[Grove::field()?1:0][i]=Grove::w.seconds+95+i%4*8;
 char msg[110];snprintf(msg,sizeof(msg),"%s +%d",materialNames[m],n);committed(msg,hpMax());return true;
}
int loot(int site,bool shade,int kills){
 int material=shade?11:6;quantity(material)=std::min(9999,quantity(material)+1+int(Artisan::bonus(GANIMET)/30.f));
 int extra=shade?9:10;quantity(extra)=std::min(9999,quantity(extra)+1);
 // First clear of each frontier site teaches a matching high-tier pattern if possible.
 if(kills==1){int p=shade?(site%2?3:5):(site%2?1:2);for(int i=0;i<count;i++)if(recipes[i].prof==p&&!s.known[i]){s.known[i]=1;return i;}}
 return -1;
}
std::vector<int> listed(){
 std::vector<int> v;
 if(tab==0){for(int i=0;i<count;i++)if(recipes[i].prof==category)v.push_back(i);}
 else if(tab==1){for(int i=0;i<count;i++)for(int q=0;q<3;q++)if(s.inventory[i][q])v.push_back(code(i,q));}
 else if(tab==2){for(int k=0;k<slots;k++)v.push_back(k);}
 else if(tab==3){for(int m=0;m<materialCount;m++)v.push_back(m);}
 else if(tab==4)return Relic::listed();
 return v;
}
void normalize(){auto v=listed();row=std::max(0,std::min(row,int(v.size())-1));if(row<scroll)scroll=row;if(row>=scroll+10)scroll=row-9;scroll=std::max(0,scroll);}
void key(int codeKey){
 if(codeKey==41||codeKey==17){close();return;}
 auto list=listed();if(codeKey==43){tab=(tab+1)%5;row=scroll=0;note[0]=0;return;}
 if(tab==4&&codeKey>=30&&codeKey<=33){Relic::key(codeKey);return;}
 if(codeKey>=30&&codeKey<=35&&tab==0){category=codeKey-30;row=scroll=0;qualityChoice=0;note[0]=0;return;}
 if(codeKey==82||codeKey==26)row--;
 if(codeKey==81||codeKey==22)row++;
 normalize();list=listed();if(list.empty())return;
 int n=list[row];if(tab==0){
  if(codeKey==79||codeKey==7||codeKey==80||codeKey==4){qualityChoice=(qualityChoice+(codeKey==79||codeKey==7?1:2))%3;if(recipes[n].kind==0)qualityChoice=0;}
  if(codeKey==40||codeKey==44)Relic::begin(1,n,recipes[n].kind==0?0:qualityChoice);
  if(codeKey==21)research(n);
 }else if(tab==1){
  int i=find(n),q=n%qualities;
  if(codeKey==79||codeKey==80||codeKey==7||codeKey==4)ringSlot=ringSlot==6?7:6;
  if(codeKey==40){if(recipes[i].kind==2)selectQuick(i,q);else equip(i,q);}
  if(codeKey==21)repair(i,q);
  if(codeKey==23)recycle(i,q,true);
  if(codeKey==14)recycle(i,q,false);
 }else if(tab==2){if(codeKey==40&&s.worn[n]>=0){int old=hpMax();s.worn[n]=-1;committed("Yuva boşaltıldı.",old);}}
 else if(tab==3){if(codeKey==40)trade(n,false);if(codeKey==44)trade(n,false,3);if(codeKey==23)trade(n,true);}
 else if(tab==4)Relic::key(codeKey);
 normalize();
}
}
