namespace Chronicle49 {
bool enabled(){return (!testing||testMode)&&slot()==0&&!Raid24::preview&&!Polity23::preview&&!Motion26::preview;}
int localArea(){
 if(!enabled()||inFight())return -1;
 if(zone==0&&story.stage==1&&Evac25::task()&&Evac25::s.active<0)return 0;
 if(zone==1&&story.stage==3&&Scenes48::s.ledger)return 1;
 if(zone==2&&story.stage==4&&Scenes48::s.rescue==4)return 2;
 return -1;
}
int local(){int q=localArea();return q>=0&&s.steps[q]<4?q:-1;}
bool memoryAvailable(){return enabled()&&zone==14&&Road::s.step==Road::HUNT&&Road::data.asked&&Road::data.log&&s.memory<4;}
bool projection(){return enabled()&&zone==14&&Road::s.step==Road::HUNT&&s.memory>0&&s.memory<4;}
V target(int i){
 if(i==3)return s.memory?memAt[s.memory-1]:terminal;
 return sites[i][s.steps[i]==1?1:s.steps[i]==2?2:0];
}
const char* label(int i){
 if(i==3)return s.memory==1?"Yalın'ın eski mührü":s.memory==2?"İki araca ait çizelge":s.memory==3?"Eksik görüşme": "Eren / kayıt masası";
 if(s.steps[i]==0||s.steps[i]==3)return titles[i];
 static const char* labels[3][2]={{"Kırık mercek","Bakır halka"},{"Kervan sayımı","İkinci depo"},{"Boş kapsül etiketi","Gönüllü çıkış fişi"}};
 return labels[i][s.steps[i]-1];
}
const char* guide(int i){
 if(i==3)return s.memory==1?"Mühür kaydına yaklaş":s.memory==2?"İki taşıma kaydını incele":s.memory==3?"Eksik konuşmanın sınırını belirle":"Eren'in izini yeniden canlandır";
 if(s.steps[i]==0)return "Yan görev / görüşmeye başla";
 if(s.steps[i]==3)return "İzlerle geri dön";
 return label(i);
}
int near(){
 if(projection())return dxz(hero,target(3))<1.55f?923+s.memory:-1;
 if(memoryAvailable()&&dxz(hero,terminal)<1.45f)return 923;
 int q=localArea();if(q>=0&&s.steps[q]==4&&dxz(hero,sites[q][0])<1.55f)return 912+q;
 if(q>=0&&s.steps[q]<4&&dxz(hero,target(q))<1.55f)return 900+q*4+s.steps[q];
 return -1;
}
const char* prompt(int n){
 if(n>=912&&n<=914)return "Sonucu konuş";
 if(n>=923&&n<=926)return n==923?"Eren'in izini aç":"Yankı kaydını incele";
 if(n>=900&&n<=911){int p=(n-900)%4;return p==0?"Yan görevi aç":p==3?"İzleri teslim et":"İzi incele";}
 return nullptr;
}
bool owns(int pg){return pg>=96&&pg<=111;}
void interact(int n){
 if(n>=912&&n<=914){openPage(97+(n-912)*4);return;}
 if(n>=923&&n<=926){openPage(108+n-923);return;}
 if(n<900||n>911)return;
 int q=(n-900)/4,p=(n-900)%4;
 if(p==0||p==3){openPage(96+q*4+p);return;}
 static const char* notice[3][2]={
  {"Merceğin kenarında iki kısa çizik. Yalın'ın tamir imzası.","Bakır halkada üçüncü çizik: kırık yarım ay tamamlanıyor."},
  {"Kervan sayımı: ilaçlar taşınmış, işçiler teslim fişinde yok.","İkinci depo: mühür değiştirilmiş, işçi çıkış sayısı aynı."},
  {"Kapsül etiketi: boş görünüyor, bakım saati hâlâ yazılı.","Gönüllü çıkış fişi: kimlik adı isteğe bağlı; güvenli yol talebi var."}
 };
 s.steps[q]++;Audio::event(1);message(notice[q][p-1],5);checkpoint();
}
Speech talk(){
 switch(page){
 case 96:return {-1,"Tülin / Kırık mercek","Yalın'ın merceğini saldırıdan sonra parçalanmış buldum. Onun imzasını biliyorsun. Merceğin çentiği ve Eren'in bıraktığı bakır halkayı bul. İkisini birleştirirsek kaydı açarız.","İzleri arayacağım.","Şimdilik değil."};
 case 97:return {-1,"Tülin / Emanet",s.choices[0]==1?"Mercek parçaları artık revirde. İki liflik pansuman ayırdık; tamir ettiğimiz her şey birinin hayatına değiyor.":"Kopya sende; aslı bizde. Yalın’ın izini saklayan tek kişi sen değilsin.","Görüşürüz."};
 case 99:return {-1,"Tülin / Yalın'ın emaneti","İki kısa çizik ve kırık yarım ay bir bakım kaydına ait. Bu, Yalın'ın işini gösteriyor; nerede olduğunu değil. Merceği revirde bırakırsan tahliye aletlerini onarırız. İstersen kaydın bir kopyasını taşı.","Revirde bırak. (+Outnodes, lif)","Kopyayı taşı. (+Hurda, Techmenders)"};
 case 100:return {-1,"Kai'nin sevk vekili","Kai iki ilaç arabasının birini kervan çizelgesinde gördü. Fakat işçi çıkış satırlarını kapatmışlar. İki depodaki sayımı karşılaştır; önce insanlar mı yoksa yük sözleşmesi mi korunuyor, öğrenelim.","Sayımı inceleyeceğim.","Şimdilik değil."};
 case 101:return {-1,"Kai'nin vekili",s.choices[1]==1?"İlaç sevki Çarklara ulaştı. Kai deftere teşekkür işareti koydu; ileride senden daha az ücret alacak.":"Meclis kervanı ödedi ama denetçiler de geldi. Yeni yüklerin mühürlerini iki kez kontrol ediyoruz.","Görüşürüz."};
 case 103:return {-1,"Kai'nin sevk vekili","İki depoda da aynı işçiler eksik. Kaydı Kai'ye kapalı gönderirsek ilaç hattını güvene alır. Ticaret meclisine sunarsak para kazanırız ama hat üzerinde yeni denetim doğar.","İlaç hattını koru. (+Vapora, Çarklar)","Meclise sun. (+VK, Primus denetimi)"};
 case 104:return {-1,"İlkin / Kendi adımız","Beni çıkardın. Ama içeridekiler adına konuşmayacağım. İki fişi bul: biri boş sanılan kapsüle, diğeri gönüllü çıkış talebine ait. Adlarını sistem yeniden ele geçirmesin.","İki kaydı bulacağım.","Şimdilik değil."};
 case 105:return {-1,"İlkin",s.choices[2]==1?"Anonim sayım dolaşmaya başladı. Bir isim değil, çıkış hakkı istiyoruz. Bir gün tekrar karşılaşırsak bu kararı hatırlayacağım.":"Şifreli fişleri seçtiğimiz temsilciler taşıyor. Bundan sonrası bizim kararımız. Teşekkür ederim.","Görüşürüz."};
 case 107:return {-1,"İlkin / Kendi adımız","İkisi de burada. İnsanların çıkma hakkı var, kalma hakkı da. Anonim olarak çıkış sayısını yayımlayabiliriz veya şifreli fişleri temsilcilere bırakabiliriz. İsimleri açık etmeyeceğiz.","Anonim sayımı paylaş. (+Çarklar)","Temsilcilere şifreli kopya. (+Obscura)"};
 case 108:return {-1,"Derin Katman / Yeniden canlandırma","Sarka'nın tanıklığı ve silme kaydı birbiriyle örtüşüyor. Bu bir kurgu rekonstrüksiyonu: gerçek bir anı değil. Eren'in rolünde üç kayıt noktasını yürü; gördüğün şeyin kanıtla sınırlı olduğunu unutma.","Yankıya gir.","Şimdi değil."};
 case 109:return {-1,"Eren / kayıt yansıması I","Bakım numarası ölü görünen Yalın'a ait; altı kişi ise canlı. Kayıt bize onların adını değiştirmeyi kabul ettiğini söylüyor. Hangi eylem belgelerle uyuşuyor?","İzinli çıkış kaydını koru.","Yeni isimleri zorunlu ata.","Kaydı ölüm diye kapat."};
 case 110:return {-1,"Eren / kayıt yansıması II","İki taşıma mührü bir araç kaydına bağlı. Henüz konuşmanın eksiksiz dökümü yok. Hangi çıkarımı güvenle yazabilirsin?","Eren'in suçlu olduğu kesin.","İki çıkışın kaydı var; niyet belirsiz.","Eren'in masum olduğu kesin."};
 case 111:return {-1,"Eren / kayıt yansıması III","İmzanın altı okunmuyor. Eren'in verdiği bilgiyi hangi şartta söylediği belirsiz. Yeniden canlandırma burada bitiyor. Nerede tutalım bu yorumu?","Özel, anonim çalışma notu.","Bağımsız Sarka ağıyla paylaş."};
 default:return {-1,"","","Kapat"};
 }
}
void apply(int p,int a){
 using Polity23::change;using Polity23::bond;using Polity23::bounded;using Polity23::Outnodes;using Polity23::Techmenders;using Polity23::Vapora;using Polity23::Cogs;using Polity23::Primus;using Polity23::Obscura;
 if(p>=96&&p<=107){
  int q=(p-96)/4,step=(p-96)%4;
  if(local()!=q||s.steps[q]!=step)return;
  if(step==0){if(a)return;s.steps[q]=1;message("Yan görev başladı. Yeşil işareti izle.",4);}
  else if(step==3){
   s.steps[q]=4;s.choices[q]=a+1;g.gxp+=6;
   if(q==0){
    if(a==0){rpg.material[0]+=2;change(Outnodes,6);Polity23::s.supply[Outnodes]=bounded(Polity23::s.supply[Outnodes]+4,0,100);}
    else{rpg.material[1]+=2;change(Techmenders,5);}
   }else if(q==1){
    if(a==0){story.trust+=10;change(Vapora,6);change(Cogs,4);bond(Vapora,Cogs,8);Polity23::s.supply[Cogs]=bounded(Polity23::s.supply[Cogs]+8,0,100);}
    else{g.vk+=18;story.trust-=5;change(Vapora,2);change(Primus,4);Polity23::s.heat=bounded(Polity23::s.heat+6,0,100);}
   }else{
    if(a==0){change(Cogs,8);bond(Primus,Cogs,-8);Polity23::s.supply[Cogs]=bounded(Polity23::s.supply[Cogs]+4,0,100);}
    else{change(Cogs,4);change(Obscura,7);bond(Cogs,Obscura,9);}
   }
   message("Yan görev tamamlandı. +6 deneyim / Kalıcı ilişkiler",5);Audio::event(1);
  }
  checkpoint();return;
 }
 if(p==108&&memoryAvailable()&&!s.memory&&!a){
  s.anchor=hero;s.view=yaw;s.memory=1;Road::s.sub=0;cameraMode=0;positionAt({0,.323f,5.0f});message("YENİDEN CANLANDIRMA / Eren rolü / Doğrulanmış izlerle sınırlı",6);checkpoint();return;
 }
 if(!projection()||p!=108+s.memory)return;
 if((p==109&&a!=0)||(p==110&&a!=1)){openPage(p);message("Bu çıkarım eldeki kanıtın ötesine geçiyor.",4);return;}
 if(p==109||p==110){s.memory++;Audio::event(1);checkpoint();return;}
 if(p==111){
  s.memory=4;s.conclusion=a+1;g.gxp+=8;Road::data.sarka+=5;
  if(a==0)change(Outnodes,4);else change(Obscura,5);
  positionAt(legal(s.anchor)?s.anchor:terminal);yaw=bodyAngle=s.view;camera();checkpoint();message("Yankı kapandı. Kanıt değil, yorum kaydı. +8 deneyim",6);
 }
}
int completed(){return (s.steps[0]==4)+(s.steps[1]==4)+(s.steps[2]==4)+(s.memory==4);}
const char* recap(int i){
 if(i==0&&s.choices[0])return s.choices[0]==1?"Yalın'ın merceği revirin onarım kaynağı oldu.":"Yalın'ın mercek kopyasını taşıyorsun.";
 if(i==1&&s.choices[1])return s.choices[1]==1?"Kai'nin ilaç hattı korundu; Çarklara malzeme ulaştı.":"Kervan sayımı meclise sunuldu; denetim arttı.";
 if(i==2&&s.choices[2])return s.choices[2]==1?"İlkin anonim çıkış sayımını yayımladı.":"İlkin şifreli fişleri temsilcilere verdi.";
 if(i==7&&s.conclusion)return "Eren'in üç izini canlandırdın; yorum, gerçek hatıra değil.";
 return "";
}
}
