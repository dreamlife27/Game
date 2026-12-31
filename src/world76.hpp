bool shotClear(V,V,V&);
namespace World76 {
int factionRisk(int f){for(int i=0;i<9;i++)if(Polity23::townFaction(i)==f&&s.stress[i]>=75)return 1;return 0;}
int pressure(int t){
 auto &v=Society::s.town[t];int low=0,empty=0;
 for(int n:v.stock){low+=n<7;empty+=n<3;}
 int f=Polity23::townFaction(t);auto &c=Society::s.cargo[t];
 return std::clamp(low*13+empty*9+(Polity23::s.supply[f]<25?24:Polity23::s.supply[f]<45?10:0)+(c.item>=0&&!Polity23::routeAllowed(t,c.dest)?16:0),0,100);
}
void advance(){
 int now=Society::s.tick;if(now<=s.last)return;
 // Avoid fictional offline catch-up: smooth once per elapsed economic step, using the current real ledger.
 int steps=std::min(12,now-s.last);s.last=now;
 for(int t=0;t<9;t++){int target=pressure(t);s.stress[t]+=std::clamp(target-s.stress[t],-steps*8,steps*8);}
}
int desk(){
 if(inFight()||Border74::active()||Chronicle49::projection()||Evac25::visiting())return -1;
 if(zone==1)return City59::station();
 if(zone==3){for(int i=0;i<Living::settlements();i++)if(dxz(hero,Living::bench(i))<3.15f||(Grove::field()&&dxz(hero,Grove::port[i])<2.5f))return Society::townID(Grove::field(),i);}
 return -1;
}
const char* level(int t){return s.stress[t]>=75?"KRİZ":s.stress[t]>=50?"KITLIK":s.stress[t]>=25?"GERGİN":"İSTİKRARLI";}
struct Offer{int item=-1,qty=0,pay=0;};
Offer offer(int from,int to){
 if(from<0||from>=9||to<0||to>=9||from==to||!Polity23::routeAllowed(from,to)||!Polity23::tradeAllowed(from)||!Polity23::tradeAllowed(to))return {};
 int item=-1,gap=0;
 for(int m=0;m<4;m++){int a=Society::s.town[from].stock[m],b=Society::s.town[to].stock[m];if(a>=10&&b<=18&&a-b>=5&&a-b>gap){item=m;gap=a-b;}}
 if(item<0)return {};
 int qty=std::min(4,gap/2),pay=0;
 // Cross-region journeys receive an additional premium; destination pays from its own treasury.
 pay=4+qty*2+((from<3)!=(to<3)?6:0)+surcharge(to)*2;
 if(Relic::s.town[to].treasury<pay)return {};
 return {item,qty,pay};
}
int nextDest(int from,int after){
 for(int k=1;k<=9;k++){int t=(after+k+9)%9;if(offer(from,t).item>=0)return t;}return -1;
}
bool accept(int to){
 int from=desk();auto o=offer(from,to);
 if(s.cargo.from>=0||Grove::ex.cargo>=0||o.item<0)return false;
 Society::s.town[from].stock[o.item]-=o.qty;s.cargo={from,to,o.item,o.qty,o.pay,Society::s.tick+12};
 checkpoint();message("Kervan yükü mühürlendi. F7 ile teslim yerini izle.",4);return true;
}
int payout(){return s.cargo.from<0?0:(Society::s.tick<=s.cargo.due?s.cargo.pay:std::max(4,s.cargo.pay-4));}
bool deliver(){
 auto c=s.cargo;if(c.from<0||desk()!=c.to||!Polity23::routeAllowed(c.from,c.to)||!Polity23::tradeAllowed(c.to))return false;
 auto &stock=Society::s.town[c.to].stock[c.item];auto &cash=Relic::s.town[c.to].treasury;int fee=payout();
 if(stock+c.qty>30||cash<fee)return false;
 stock+=c.qty;cash-=fee;g.vk+=fee;g.gxp+=3;Society::s.town[c.to].received+=c.qty;Society::reputation(c.to,2);
 Polity23::change(Polity23::townFaction(c.to),1);Convoy89::arrived(c.from,c.to,c.qty,true);s.delivered++;s.cargo=Cargo{};checkpoint();message("Yük teslim edildi / yerel depo ve itibar güncellendi.",4);return true;
}
bool returnCargo(){
 auto c=s.cargo;if(c.from<0||desk()!=c.from||Society::s.town[c.from].stock[c.item]+c.qty>30)return false;
 Society::s.town[c.from].stock[c.item]+=c.qty;s.returned++;s.cargo=Cargo{};checkpoint();message("Mühürlü yük kaynak depoya iade edildi.",3);return true;
}
void resolved(int id,bool communal){
 if(communal){int p=Life75::peer(id);if(p!=id&&Life75::validID(p))Life75::addTrust(p,1);}
 else s.favor[id]=1;
}
int patron(int t){
 // Favors require the real known resident to be nearby, not merely a distant name in a journal.
 for(int i=0;i<Life75::count;i++)if(s.favor[i]&&Life75::trust(i)>=3&&Life75::beside(i)&&(t<0||Life75::town(i)==t))return i;
 return -1;
}
void injure(float n){if(zone==3&&!arena&&n>0){float old=s.strain;s.strain=std::min(100.f,s.strain+n*.45f);if(old<35&&s.strain>=35)message("Yara yükü arttı / F7 şifa veya kamp ateşinde dinlen.",4);}}
void rest(){s.strain=std::max(0.f,s.strain-30.f);}
bool treatment(bool favor){
 int t=desk();int p=favor?patron(t):-1;if(favor&&p>=0)t=Life75::town(p);
 if(t<0||(favor&&p<0)||(!s.strain&&hp>=hpMax()))return false;
 auto &stock=Society::s.town[t].stock[0];auto &cash=Relic::s.town[t].treasury;int cost=favor?0:4;
 if(stock<1||g.vk<cost||cash>240-cost||!Polity23::tradeAllowed(t))return false;
 stock--;g.vk-=cost;cash+=cost;if(favor)s.favor[p]=0;
 s.strain=std::max(0.f,s.strain-45.f);hp=std::min(float(hpMax()),hp+40.f);stamina=std::min(100.f,stamina+25.f);
 checkpoint();message("Şifa / 1 Lif tüketildi, yaralanma yükü azaldı.",3);return true;
}
#include "relief93.hpp"
bool marker(V& p){
 auto c=s.cargo;if(c.from<0||Border74::active()||inFight())return false;
 if(blocked(c))c.to=c.from;
 if(zone==1&&c.to==3){p=City59::residents[0].work;return true;}
 if(zone!=3||Grove::field()!=(c.to>=3))return false;
 p=Living::bench(c.to>=3?c.to-3:c.to);return true;
}
const char* targetLabel(){return blocked(s.cargo)?"Kapalı hat / Kaynağa dön":"Kervan teslimi";}
void open(){selectedTown=desk();selectedDest=nextDest(selectedTown,-1);openPage(board);}
Speech line(){
 static char title[120],body[480],a[120],b[120],d[120];
 int here=desk();auto c=s.cargo;
 if(page==comparePage)return comparison();
 if(page==supplyPage)return supplyLine();
 if(page==relief)return reliefLine();
 if(page==care){
  int p=patron(here);snprintf(body,sizeof(body),"Yara yükü %.0f/100. Tedavi 1 yerel Lif tüketir, 45 yara yükünü azaltır ve 40 can verir. %s",s.strain,p>=0?"Yakındaki tanıdığın bir iyilik borçlu.":here<0?"Yerleşim tezgâhına yaklaş.":"Tedavi ücreti 4 VK.");
  return {-1,"Şifa ve toparlanma",body,"Tedavi / 4 VK",p>=0?"Kişisel iyilik kullan":"İyilik yok","Geri dön"};
 }
 if(page==detail&&c.from<0){
  auto o=offer(here,selectedDest);if(o.item<0)return {-1,"Kervan sözleşmesi","Teklif artık geçerli değil.","Geri dön"};
  snprintf(title,sizeof(title),"%s / %s",Living::townName(here),Living::townName(selectedDest));
  snprintf(body,sizeof(body),"%d %s kaynak depodan mühürlü yüke alınır. Varışta gerçek depoya teslim; %d VK. 12 ekonomi adımı içinde tam ödeme; gecikirse 4 VK azalır. Yük hareket hızını %%12 azaltır.",o.qty,Artisan::materialNames[o.item],o.pay);
  return {-1,title,body,"Sözleşmeyi kabul et","Sonraki teklif","Geri dön"};
 }
 if(c.from>=0){
  snprintf(body,sizeof(body),"%s → %s. %d %s / %d VK. %s. %s. Yara %.0f/100.",Living::townName(c.from),Living::townName(c.to),c.qty,Artisan::materialNames[c.item],payout(),blocked(c)?"Hat kapalı / Kaynağa dön":Convoy89::allied(Polity23::townFaction(c.from),Polity23::townFaction(c.to))?"İttifak / ek kriz yardımı":"Hat açık",Society::s.tick>c.due?"Gecikmiş yük":"Süre devam ediyor",s.strain);
  return {-1,"Mühürlü kervan yükü",body,here==c.to?"Teslim et":"Teslim yerine git",here==c.from?"Kaynak depoya iade":"İade için kaynağa dön","Şifa hizmeti","Bölgesel yardım"};
 }
 if(Grove::ex.cargo>=0)return {-1,"Önceki mühürlü yük","Eski kayıtla gelen kervan yükünü önce ilgili Vapora kervancısına teslim et. Aynı anda ikinci bir yük alınamaz.","Kapat"};
 if(here<0)return {-1,"Kervan ve şifa defteri","Sözleşme almak için yerleşim atölyesinin yanına git. Kıtlık ve siyasi hatlar teklifleri belirler. Yakındaki tanıdığın bir iyilik borçluysa şifa isteyebilirsin.",patron(-1)>=0?"Şifa iyiliği iste":"Kapat","Bölgesel yardım"};
 snprintf(title,sizeof(title),"%s / Kervan defteri",Living::townName(here));auto &t=Society::s.town[here];
 snprintf(body,sizeof(body),"%s / Baskı %d/100. Depo: Lif %d, Hurda %d, Hücre %d, Yankı %d. Kasa %d VK. Yara %.0f/100. Başarılı teslim %d.",level(here),s.stress[here],t.stock[0],t.stock[1],t.stock[2],t.stock[3],Relic::s.town[here].treasury,s.strain,s.delivered);
 return {-1,title,body,selectedDest>=0?"Açık yük teklifleri":"Uygun yük yok","Şifa hizmeti","Bölgesel yardım"};
}
bool choose(int n){
 if(!owned(page))return false;int pg=page;openPage(0);
 if(pg==comparePage){chooseOffer(n);return true;}
 if(pg==supplyPage){
  int first=quoted.item<0?1:2;
  if(n>=first){compare(n==first+1);return true;}
  if(n==0&&quoted.item>=0&&!supplyLocal(quoted)){quoted=quote(viewed);openPage(supplyPage);}
  else openPage(relief);
  return true;
 }
 if(pg==relief){
  if(n==0){viewed=(viewed+1)%9;openPage(relief);}
  else if(n==1){if(!donate(viewed))message("Yerel tanık veya tezgâh, izin ve iki ihtiyaç malzemesi gerekir.",3);}
  else if(n==2&&s.cargo.from<0){quoted=quote(viewed);openPage(supplyPage);}
  else if(n==2){if(!redirect(viewed))message("Kaynakta olmalısın. Açık hat, ihtiyaç ve yeterli kasa gerekir.",3);}
  else open();
  return true;
 }
 if(pg==board&&n==(s.cargo.from>=0?3:desk()<0?1:2)&&Grove::ex.cargo<0){report();return true;}
 if(pg==care){if(n==2)open();else{if(!treatment(n==1))message("Şifa koşulları karşılanmadı.",3);openPage(care);}return true;}
 if(pg==detail){if(n==0&&offer(desk(),selectedDest).item>=0){if(!accept(selectedDest))message("Teklif değişti.",2);}else if(n==1){selectedDest=nextDest(desk(),selectedDest);openPage(detail);return true;}open();return true;}
 if(s.cargo.from>=0){if(n==0){if(!deliver())message("Teslim için açık hat, uygun depo ve kasa gerekir.",4);}else if(n==1){if(!returnCargo())message("İade için kaynak depo ve boş yer gerekir.",4);}else if(n==2){openPage(care);return true;}else return true;openPage(board);return true;}
 if(Grove::ex.cargo>=0)return true;
 if(desk()<0){if(n==0&&patron(-1)>=0)openPage(care);return true;}
 if(n==0&&selectedDest>=0)openPage(detail);else if(n==1)openPage(care);return true;
}
}
