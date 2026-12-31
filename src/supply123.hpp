// Inside World76. Quotes are temporary and never reserve goods or money.
struct SupplyQuote {
 int town=-1,item=-1,qty=0,pay=0;
} quoted;
SupplyQuote quote(int t){
 int m=shortage(t);
 if(m<0)return {};
 int qty=std::min(2,7-Society::s.town[t].stock[m]);
 return {t,m,qty,qty*Society::price(t,m,true)};
}
const char* refusal(const SupplyQuote &q){
 if(q.town<0||q.town>=9||q.item<0)return "Acil ihtiyaç yok";
 auto live=quote(q.town);
 if(live.item!=q.item||live.qty!=q.qty||live.pay!=q.pay)return "Teklif değişti";
 if(s.cargo.from>=0||Grove::ex.cargo>=0)return "Önce yükü teslim et";
 if(!Polity23::tradeAllowed(q.town))return "Ticaret izni yok";
 if(desk()!=q.town&&witness(q.town)<0)return "Yerel tezgâha veya sakine yaklaş";
 if(rpg.material[q.item]<q.qty)return "Malzemen yetersiz";
 if(Relic::s.town[q.town].treasury<q.pay)return "Yerel kasa yetersiz";
 return nullptr;
}
bool supplyLocal(const SupplyQuote &q){
 if(refusal(q))return false;
 auto &town=Society::s.town[q.town];
 rpg.material[q.item]-=q.qty;town.stock[q.item]+=q.qty;town.received+=q.qty;
 Relic::s.town[q.town].treasury-=q.pay;g.vk+=q.pay;
 checkpoint();message("Tedarik tamamlandı / Ödeme alındı",3);
 return true;
}
#include "compare126.hpp"
Speech supplyLine(){
 static char body[400],action[128];
 const auto &q=quoted;
 if(q.item<0)return {-1,"Yerel tedarik","Acil ihtiyaç yok.","Geri dön","Tüm ihtiyaçlar","Çantama uygun"};
 const char* why=refusal(q);
 snprintf(body,sizeof(body),"%s / %s. Depoda %d, sende %d. Kasa %d VK. %d adet için toplam %d VK. Satış güven kazandırmaz. %s",Living::townName(q.town),Artisan::materialNames[q.item],Society::s.town[q.town].stock[q.item],rpg.material[q.item],Relic::s.town[q.town].treasury,q.qty,q.pay,why?why:"");
 snprintf(action,sizeof(action),"%d adet sat / %d VK",q.qty,q.pay);
 return {-1,"Yerel tedarik",body,why?"Teklifi yenile":action,"Geri dön","Tüm ihtiyaçlar","Çantama uygun"};
}
