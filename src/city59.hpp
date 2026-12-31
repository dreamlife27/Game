namespace City59 {
int selected=0,item=0;
const int weapons[]={4,5,6};
const char* tasks[4]={"İş başında","Yolda","İkinci görev","Dinleniyor"};
bool material(int n,bool sell){
 if(n<0||n>=4||zone!=1||inFight()||!Polity23::tradeAllowed(town)){message("Pazar kapalı / ticaret izni yok.");return false;}
 int &q=rpg.material[n], &stock=Society::s.town[town].stock[n],&cash=Relic::s.town[town].treasury;
 int cost=Society::price(town,n,sell);
 if(sell){if(q<1||stock>=30||cash<cost){message("Satış için malzeme, depo alanı veya kasa yetersiz.");return false;}q--;stock++;cash-=cost;g.vk+=cost;}
 else{if(stock<1||g.vk<cost||q>=9999){message("Stok, VK veya çanta alanı yetersiz.");return false;}q++;stock--;g.vk-=cost;cash=std::min(240,cash+cost);}
 checkpoint();Audio::event(3);message(sell?"Malzeme satıldı.":"Malzeme satın alındı.");return true;
}
bool weapon(int n){
 if(n<0||n>=3||zone!=1||inFight()||!Polity23::tradeAllowed(town)){message("Silah pazarı kapalı.");return false;}
 int w=weapons[n],&stock=Society::s.town[town].arms[n],cost=Society::armPrice(town,Kit::arms[w].price,n);
 if(Kit::bag.own[0]&(1<<w)){message("Bu silah zaten çantanda.");return false;}
 if(stock<1||g.vk<cost){message("Silah stoğu veya VK yetersiz.");return false;}
 stock--;g.vk-=cost;Kit::bag.own[0]|=1<<w;
 Relic::s.town[town].treasury=std::min(240,Relic::s.town[town].treasury+cost);
 checkpoint();Audio::event(3);message("Silah çantana alındı. I ile kuşan.",4);return true;
}
void interact(int k){if(k==first+count){Artisan::show(0);return;}selected=k-first;openPage(homePage);}
bool pageOwned(int p){return p>=homePage&&p<=armsPage;}
Speech line(){
 auto&r=residents[selected];auto a=sample(selected,Grove::w.seconds);
 static char body[440], op[4][102];char *b=body;auto&t=Society::s.town[town];auto&c=Society::s.cargo[town];
 if(page==stockPage){
  snprintf(b,440,"Vapora'nın gerçek depo stoğu. Alış ve satış fiyatları arz, itibar ve vergilere göre değişir. Cüzdan: %d VK.",g.vk);
  for(int i=0;i<4;i++)snprintf(op[i],102,"%s / %d adet",Artisan::materialNames[i],t.stock[i]);
  return {-1,r.name,b,op[0],op[1],op[2],op[3]};
 }
 if(page==itemPage){snprintf(b,440,"%s: depoda %d, çantanda %d. Kasa %d VK. Her işlem bir adet.",Artisan::materialNames[item],t.stock[item],rpg.material[item],Relic::s.town[town].treasury);
  snprintf(op[0],102,"Al / %d VK",Society::price(town,item,false));snprintf(op[1],102,"Sat / %d VK",Society::price(town,item,true));
  return {-1,r.name,b,op[0],op[1],"Malzemelere dön","Kapat"};
 }
 if(page==armsPage){snprintf(b,440,"Devre, çelik ve ruh kristaliyle çalışan silahlar. Stok, üretim ve ticarete bağlıdır. Cüzdan: %d VK.",g.vk);
  for(int i=0;i<3;i++){int w=weapons[i];snprintf(op[i],102,"%s / %d VK / %s",Kit::arms[w].name,Society::armPrice(town,Kit::arms[w].price,i),Kit::bag.own[0]&(1<<w)?"Sende var":t.arms[i]?"Stokta":"Tükendi");}
  return {-1,r.name,b,op[0],op[1],op[2],"Kapat"};
 }
 const char* lore[]={"Kara Duvar'ın kıyısından gelen parçalar metalin sesini değiştiriyor. Tamir tezgâhım burada.","Her konvoy geçiş vergisi ödüyor. Mal azalırsa fiyat yükselir; Primus hattı kilitlenirse sevkiyat gecikir.","Pazarın yük terminali mal bekliyor. Depodan çıkan her sandık bir ticaret kaydı.","Künbit devrelerini onarıyorum. Bazı hatlar Omnis'in izni olmadan açılmıyor.","Şehir sakini olmak her yere girmek demek değil. Primus izin belgelerini kontrol ediyor.","Ruh tuzu ile elektronik hücrenin ikisi de gerek. Şamanlık burada makinelerle birlikte yaşıyor."};
 snprintf(b,440,"%s / %s. %s\n\n",r.job,tasks[a.phase],lore[selected]);
 if(selected==Smith)return {-1,r.name,b,"Silah satın al","Zanaat tezgâhı","Kişisel hikâye ve görev","Kapat"};
 if(selected==Merchant)return {-1,r.name,b,"Depoyu incele / al ve sat","Kişisel hikâye ve görev","Kapat"};
 if(selected==Carrier){size_t len=strlen(b);snprintf(b+len,440-len,"Sevkiyat: %s. Üretim %d / teslim %d.",c.item<0?"Yeni yük bekleniyor":Polity23::routeAllowed(town,c.dest)?"Yolda":"Siyasi engel",t.produced,t.received);}
 if(selected==Tech)return {-1,r.name,b,"Zanaat tezgâhına yol tarifi","Kişisel hikâye ve görev","Kapat"};
 return {-1,r.name,b,"Kişisel hikâye ve görev","Kapat"};
}
bool select(int a){
 if(!pageOwned(page))return false;
 if(page==stockPage){item=a;openPage(itemPage);return true;}
 if(page==itemPage){if(a<2)material(item,a==1);else openPage(a==2?stockPage:0);return true;}
 if(page==armsPage){if(a==3)openPage(0);else weapon(a);return true;}
 if(selected==Smith&&a==0){openPage(armsPage);return true;}
 if(selected==Smith&&a==1){openPage(0);if(station()>=0)Artisan::show(0);else message("Demir'in atölyesi güneybatıda. Tezgâha yaklaş.",4);return true;}
 if(selected==Merchant&&a==0){openPage(stockPage);return true;}
 if(selected==Tech&&a==0){openPage(0);message("Demir'in güneybatı silah tezgâhına git.",4);return true;}
 if((selected==Smith&&a==2)||((selected==Merchant||selected==Tech)&&a==1)||((selected==Carrier||selected==Guard||selected==Healer)&&a==0)){Life75::open(102+selected);return true;}
 openPage(0);return true;
}
}
