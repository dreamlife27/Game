// The Missing Names: follow the evidence, then choose whose sovereignty to protect.
namespace Frontier66 {
bool available(){return !inFight()&&!Chronicle49::projection()&&((zone==1&&story.stage>=2&&s.stage<4)||(zone==2&&story.stage>=4&&s.stage==4));}
V target(){return records[s.stage>=4?3:s.stage==3?0:s.stage];}
const char* objective(){
 static const char* goals[]={"Kayıp İsimler / gizli kayıt","Kayıp İsimler / sevk mührü","Kayıp İsimler / bağımsız kopya","Kayıp İsimler / karar","Kayıp İsimler / Eşik tanığı","Kayıp İsimler / tamamlandı"};
 return goals[s.stage];
}
bool owns(int n){return n>=first&&n<=first+4;}
bool pageOwned(int n){return n>=pg&&n<=pg+4;}
int near(){return available()&&dxz(hero,target())<1.32f?first+s.stage:-1;}
const char* prompt(int){return objective();}
void interact(int n){if(owns(n)&&available()&&n==first+s.stage)openPage(pg+s.stage);}
Speech line(){
 switch(page-pg){
 case 0:return {-1,"KAYIP İSİMLER / Bağımsız arşiv","Oba baskınından kalan kayıt: aynı kişi hem ölü hem de aktif işçi olarak görünüyor. Üst kayıt Omnis'ten geliyor; alt imza Veri Rahiplerinin. İkisi aynı şey değil. Önce sevk mührünü bul, sonra bağımsız kopyayla karşılaştır.","İki kaydı karşılaştır","Şimdilik ayrıl"};
 case 1:return {-1,"Sevk mührü / Vapora","Mühür, yolculuk yapanların fiziksel teslimini değil; veri yetkisinin devrini kaydediyor. Oba saldırısının amacı yalnızca öldürmek olmayabilir. İkinci kayıt, bağımsız bir Künbit cihazında tutulmuş.","Mührü kopyala","Ayrıl"};
 case 2:return {-1,"Çift kayıt / Künbit","Bir veri satırı Prime merkezine, diğer satır Derin Ağ'a bağlı. Her ikisi de aynı kimliği hak iddia ederek saklıyor. Eren'in bu olayda hangi rolü oynadığı henüz bilinmiyor. Son kararı orijinal kayıt noktasında ver.","Kopyayı sakla","Ayrıl"};
 case 3:return {-1,"Kayıt bekçisi","Kanıt iki otoritenin de kontrol iddiasını gösteriyor. Anonim kayıtlar Cogs'un çıkış hakkını koruyabilir, ancak Primus tepki verir. Şifreli kayıtlar Vapora'nın ticaret hattını korur; insanlar izini bağımsız ağda sürdürebilir. İsimlerin hiçbiri yayımlanmayacak.","Anonim kanıt / Cogs ve özgürlük","Şifreli emanet / Vapora ve Derin Ağ","Henüz karar verme"};
 default:return {-1,"Eşik / Tanıklık",s.choice==1?"Çarklardan biri kaydı duydu; kendi adının kendisine ait olduğunu söylüyor. Primus karşıtlığı artmış. Özgürlük kararının bedeli ekonomik baskı.":"Şifreli iz Vapora'dan geçti. Kervan, bağımsız ağla dostluğunu güçlendirdi. Fakat şimdi tanıklığa erişim için yerel bir aracıya bağımlı.","Tanıklığı kaydet","Ayrıl"};
 }
}
bool choose(int a){
 if(!pageOwned(page))return false;
 int p=page-pg;openPage(0);
 if(p!=s.stage||!available())return true;
 if(p<3){if(a==0){s.stage++;checkpoint();message(objective(),4);Audio::event(1);}return true;}
 if(p==3&&a<2){
  using namespace Polity23;
  s.choice=a+1;s.stage=4;
  if(a==0){change(Cogs,12);change(Primus,-10);bond(Primus,Cogs,-16);Polity23::s.supply[Cogs]=bounded(Polity23::s.supply[Cogs]+8,0,100);}
  else{change(Vapora,12);change(Derin,8);bond(Vapora,Derin,16);Society::reputation(3,4);}
  g.gxp+=6;checkpoint();message("Kayıt korundu. Eşik'teki tanık sonraki izinleri açıklayacak.",5);return true;
 }
 if(p==4&&a==0){s.stage=5;s.verified=1;g.gxp+=4;rpg.material[3]+=2;checkpoint();message("Kayıp İsimler tamamlandı / +4 deneyim, +2 Yankı",5);Audio::event(3);}
 return true;
}
}
