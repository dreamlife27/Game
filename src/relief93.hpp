// Included inside World76. Browsing never reserves stock or changes the manifest.
int viewed=0;
int shortage(int t){
 auto &stock=Society::s.town[t].stock;
 int m=0;
 for(int i=1;i<4;i++)if(stock[i]<stock[m])m=i;
 return stock[m]<7?m:-1;
}
int witness(int t){
 for(int i=0;i<Life75::count;i++){
  if(!Life75::beside(i)||Life75::town(i)!=t)continue;
  V end;
  if(shotClear(hero+Y,Life75::actor(i)+Y,end))return i;
 }
 return -1;
}
bool donate(int t){
 int m=shortage(t);
 if(m<0||!Polity23::tradeAllowed(t)||rpg.material[m]<2)return false;
 int id=witness(t);
 if(desk()!=t&&id<0)return false;
 auto &town=Society::s.town[t];
 rpg.material[m]-=2;town.stock[m]+=2;town.received+=2;
 s.stress[t]=std::max(0,s.stress[t]-4);
 auto &tension=Age84::s.tension[t];tension=std::max(0,int(tension)-3);
 if(id>=0){Life75::addTrust(id,1);Age84::remember(id,1);}
 checkpoint();
 message(id>=0?"Yardım ulaştı / Tanığın güveni arttı":"İki malzeme yerel depoya ulaştı",3);
 return true;
}
bool blocked(const Cargo &c){
 return c.from>=0&&(!Polity23::routeAllowed(c.from,c.to)||!Polity23::tradeAllowed(c.to));
}
int newPay(int t){
 const auto &c=s.cargo;
 if(!blocked(c)||t==c.from||t==c.to||!Polity23::routeAllowed(c.from,t)||
    !Polity23::tradeAllowed(c.from)||!Polity23::tradeAllowed(t))return 0;
 if(Society::s.town[t].stock[c.item]>=7)return 0;
 int cap=4+2*c.qty+((c.from<3)!=(t<3)?6:0)+2*surcharge(t);
 int pay=std::min(c.pay,cap);
 return Relic::s.town[t].treasury>=pay?pay:0;
}
bool redirect(int t){
 int pay=newPay(t);
 if(!pay||desk()!=s.cargo.from)return false;
 s.cargo.to=t;s.cargo.pay=pay;
 checkpoint();message("Yeni teslim noktası mühürlendi. Süre değişmedi.",3);
 return true;
}
void report(){
 int best=-1;
 for(int t=0;t<9;t++){
  int score=(newPay(t)?500:0)+(shortage(t)>=0?200:0)+s.stress[t]+Age84::s.tension[t];
  if(score>best){best=score;viewed=t;}
 }
 openPage(relief);
}
#include "supply123.hpp"
Speech reliefLine(){
 static char title[128],body[420],aid[104],route[120];
 int t=viewed,m=shortage(t),pay=newPay(t);
 snprintf(title,sizeof(title),"%s / %d / 9",Living::townName(t),t+1);
 snprintf(body,sizeof(body),"Baskı %d, gerilim %d. En az bulunan malzeme öncelikli. Yardımı yerel tezgâha veya yakındaki sakine ver. Kapalı hattı kaynak tezgâhında değiştir. Süre uzamaz.",s.stress[t],Age84::s.tension[t]);
 if(m>=0)snprintf(aid,sizeof(aid),"2 %s bağışla / sende %d",Artisan::materialNames[m],rpg.material[m]);
 if(pay)snprintf(route,sizeof(route),"Hedefi değiştir / en çok %d VK",pay);
 return {-1,title,body,"Sonraki yerleşim",m<0?"Acil ihtiyaç yok":aid,s.cargo.from<0?"Yerel tedarik fiyatı":pay?route:"Alternatif hat yok","Deftere dön"};
}
