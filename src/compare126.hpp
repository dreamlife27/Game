// A read-only index of current shortages. Local settlement still uses refusal().
struct MarketList {
 SupplyQuote rows[9];
 int count=0;
};
bool readyOnly=false;
int offset=0;
MarketList offers(bool ready){
 MarketList list;
 for(int t=0;t<9;t++){
  auto q=quote(t);
  if(q.item<0)continue;
  if(ready&&(!Polity23::tradeAllowed(t)||Relic::s.town[t].treasury<q.pay||
             rpg.material[q.item]<q.qty||s.cargo.from>=0||Grove::ex.cargo>=0))continue;
  int j=list.count++;
  while(j>0&&list.rows[j-1].pay<q.pay){
   list.rows[j]=list.rows[j-1];--j;
  }
  list.rows[j]=q;
 }
 return list;
}
void compare(bool ready){
 readyOnly=ready;offset=0;openPage(comparePage);
}
Speech comparison(){
 static char heading[120],rows[2][160];
 auto list=offers(readyOnly);
 if(!list.count)return {-1,"Tedarik pazarı",readyOnly?"Çantana ve yerel kasalara uygun teklif yok.":"Hiçbir yerleşimde acil ihtiyaç yok.","Geri dön"};
 if(offset>=list.count)offset=0;
 snprintf(heading,sizeof(heading),"%s   (%d/%d)",readyOnly?"Çantama uygun":"Tüm ihtiyaçlar",offset/2+1,(list.count+1)/2);
 for(int i=0;i<2&&offset+i<list.count;i++){
  auto q=list.rows[offset+i];
  snprintf(rows[i],sizeof(rows[i]),"%s / %d %s / %d VK",Living::townName(q.town),q.qty,Artisan::materialNames[q.item],q.pay);
 }
 const char* actions[4]={rows[0]};
 int k=1;
 if(offset+1<list.count)actions[k++]=rows[1];
 if(list.count>2)actions[k++]="Sonraki sayfa";
 actions[k]="Geri dön";
 return {-1,heading,"Toplam ödemeye göre sıralı. Ayrıntılar için yerleşimi seç. Satış için yerel tezgâha veya sakine yaklaş.",actions[0],actions[1],actions[2],actions[3]};
}
void chooseOffer(int n){
 auto list=offers(readyOnly);
 if(list.count>2&&n==std::min(2,list.count-offset)){
  offset=offset+2<list.count?offset+2:0;openPage(comparePage);return;
 }
 if(n>=0&&n<2&&offset+n<list.count){
  quoted=list.rows[offset+n];viewed=quoted.town;
 }
 openPage(supplyPage);
}
