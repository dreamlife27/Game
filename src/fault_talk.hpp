int evidence(){
 return clues()+s.echo+3*int(route()==2&&s.overrideChoice>0)+data.asked+data.log+2*data.smoke+
  2*data.kai+(data.pact==1?3:data.pact==2?2:0)+int(data.crystal==1)+data.read;
}
int price(){return int(42*discount()*(Chronicle49::s.choices[1]==1?.8f:1.f));}
bool bargain(){return trained(NEGOTIATE)||trained(ORATOR)||g.obscura>=15;}
bool bypass(){return trained(QUIET)||trained(DEVICE)||stat(INTEL)>=6||s.side==3;}
const char* souvenir(){
 return data.eye?"İçe bakan bir tohum":data.crystal==1?"Kristalin sakladığı veda":data.reflection==1?"Yabancı yüz":data.reflection==2?"Gizli yolun çizgisi":"Ayakkabındaki kara iz";
}
Speech beyondTalk(){
 static char line[410],a[150],b[150];int u=s.sub;
 if(page==75&&jump==3)return {-1,"Üç mektup   /   AHG-10","Duvarın içinden döndün. Sarka üç mektubu masaya bırakıyor. Önce hangi yoldan geldiğini söyle. Bu başlangıç kendi yuvasına kaydolur.","Norm","Künbit","Omnis"};
 if(page==75)return {-1,jump==2?"Kara Duvar   /   AHG-09":"Ferrum Nex   /   AHG-07",jump==2?
 "Sarka bana kendi adımı duysam bile dönüp bakmamamı söyledi. Beş iz cebimde. Duvarın önündeki patikada başlıyorum. F3 ile paraziti kapatabilirim.":
 "Luxora'dan gelen son tren. Kapıdaki mühendis kayıt istiyor. Arkasında bir işçi el ediyor. Bu başlangıç için ayrı bir kayıt açılır.","Norm","Künbit","Omnis"};
 if(page==76){
  if(s.step==WAIT)return {-1,"Geçit   /   Ses kırılması","Taş avucunun altında nefes alıyor. Elini çekiyorsun. Bir saniye sonra taşın içinden bir el daha çekiliyor.","İçeri gir.","Patikada kal."};
  return {-1,"Mavi yarık",data.read?"Ses susuyor. Duvar elinin izini saklıyor.":"Cızırtının altında bir anons. “Silme kaydı tutuldu.” Bu, Ferrum Nex arşivinden kalan bir iz.",data.read?"Elini çek.":"Kaydet.   /   AHG-08 için bir ipucu","Geri çekil."};
 }
 switch(s.step){
 case NORTH:
  if(Grove::dist(hero,secret)<2.32)return {-1,"Mühürsüz kapak","Yedi cıvatadan biri yeni. Havalandırma vardiya değişiminde duruyor.",bypass()?"Sessizce gir.   /   Eğitim veya Genç Kanat":"İki enerji hücresiyle fanı durdur.","Kapağı kapat."};
  return {1,"Protokol Mühendisi","Derin Katman mı? Burada öyle bir kat yok. Formu doldurabilirsin tabii. Arkadaki işçinin sesini duyuyorsun. “Beni izle.”","İzin başvurusu yap.    /    Üst kademe +5","İşçiye güven.    /    Alt kademe +15","Önce çevreye bak."};
 case WORKER:return {2,"Teknik İşçi","Şu bakır boruya elini koy. Hissediyor musun? Kâğıt üstünde olmayan bir kat için ne çok enerji harcıyorlar.","Yük asansörüne bin."};
 case VENT:return {-1,"7. bölme","Başvurun reddedildi. Mühendisin gizlice uzattığı kâğıt kapıya uyuyor. “Vardiya, bölme, vardiya.” Kartta vardiya 4 yazıyor.","4   /   4   /   7","4   /   7   /   4","7   /   4   /   7"};
 case SARKA:
  if(!u)return {4,"Sarka Ü'ül","Biraz önce terminalde bütün kent için ölüm kaydımı sorguladım. Hâlâ ölüyüm. Peki sen beni nasıl buldun?","Kimse göndermedi. Kendim buldum.","Kai Valdimyr gönderdi.","Norm'u araştırıyorum. Ne saklıyorsun?"};
  return {4,"Sarka Ü'ül","NORM_İLK_SES.dat. Büyük Temizleme günü Norm'un Omnis'e söylediği ilk söz. Ölüler arşive giremez. Benim yerime beş iz bul.","Nereden başlayayım?"};
 case HUNT:switch(stationIndex()){
  case ASK:
   if(u==2)return {4,"Altıncı giriş","Norm Ormanı'nda bir suret gördüm. Bir yankı yerinden kımıldamaz. Bu bana döndü. Sesini duyamadım. Dudaklarını okudum. Adımı söyledi.","Sarka'nın titreyen elini tut."};
   if(data.asked)return {4,"Sarka Ü'ül","Sol elim o gün titremeye başladı. Altıncı kez girdiğimde. Hikâyenin devamını duymak istediğinden emin misin?","Dinle.    /    Norm Basıncı +10","Şimdi değil."};
   return {4,"Silinen gün","Omnis o günü sildi. Silme emrinin kendisini unuttu. Sol terminale git. İlk kaydın saati 04.17. Sonrasındaki boşluğa bak.","Not al.   /   Bir ipucu"};
  case LOG:return {-1,"Silme kaydı","04.17'de bir paket var. Sonraki paket 04.19'da. Düzenli aralık bir dakika. Silme emrini hangi anın boşluğunda arayacaksın?","04.19","04.17","04.18"};
  case SMOKE:
   if(!u)return {-1,"Büyük Duman","IV. Çağ kâğıdı, bir satır is. “Bizi hatırlayacak bir makine yaptık.” Kâğıdın arka yüzünde kabartma izleri var.","Kâğıdı lambaya tut.","Mürekkebi kazı.","Sonra dön."};
   return {-1,"Arşiv   /   IV. Çağ","Işığa tutunca ikinci satır beliriyor. “Unutmak istediğimizde onun da unutacağını sandık.” Damganın altında Omnis'in ilk arşiv adresi var.","Satırları kopyala.    /    İki ipucu"};
  case CAR:return {-1,"Vapora hattı","Kai doğu kapısına mal indiriyor. Araya imzasız bir mesaj düşüyor. “Aradığınızı biliyoruz. Gece gelin.”","Gece trenine bin.","Atölyede kal."};
  default:
   snprintf(line,sizeof(line),"Birleşen izler    %d / 5. %s",evidence(),evidence()>=5?"Dosya Omnis'in Kayıp Veri katmanında. Sarka, Vardün'deki mavi yarığın koordinatlarını veriyor.":"Sarka, iki terminal ve Vapora hattı sana açık. J ile eksik izlere bak.");
   return {-1,"Kayıp Veri",line,evidence()>=5?"Vardün'e git.   /   AHG-09":"İzleri aramaya dön.","Atölyede kal."};
 }
 case PORT:switch(stationIndex()){
  case BUY:
   if(u)return {1,"Kai Valdimyr","Omnis'in Kayıp Veri katmanı. Erozyonun en az 50 olmalı. Ya da içeriden biri sana kapıyı açacak. Benim adımı karıştırma.","Haritayı al.    /    İki ipucu"};
   snprintf(a,sizeof(a),"%d VK öde.    /    Sende %d VK",price(),g.vk);
   return {1,"Kai Valdimyr","Bu defa çay ikram edemeyeceğim. İstediğin kaydın iki parçası var. İkisini de alırsan bir daha buraya gelme.",a,"Kesemi kapat."};
  case MASK:
   if(u==1)return {-1,"Beşinci Gölge","Kai'nin üçüncü alıcısı bizdik. Beşinci Gölge belki de insan suretine girmiş Norm'du. Kanıt yok. Sana arşivi açarız. Karşılığında bu izleyiciyi taşı.","İzleyiciyi kabul et.    /    Üç ipucu","Kendi koşullarımı teklif ediyorum.","Anlaşmayı reddet."};
   if(u==2)return {-1,"Koşullar","Yalnızca geçiş kayıtlarını paylaşmak istiyorsun. Seni tanımamız gerek. Müzakere, hitabet veya 15 Obscura itibarı gerekli.",bargain()?"Sadece geçişler.    /    İki ipucu":"Şimdilik geri çekil.","İlk teklife dön."};
   return {-1,"İlk Gölgelerin İzi","NORM_İLK_SES. Biz de arıyoruz. Sen neden peşindesin?","Gerçeği öğrenmek için.","Dünyayı değiştirmek için.","Omnis'i anlamak için."};
  default:return {-1,"Dönüş hattı","Son vagon boş. Doğu kapısındaki siluet camda bir an daha kalıyor.","Ferrum Nex'e dön.","Gece pazarında kal."};
 }
 case WAIT:return {-1,"Doğu yamacı","Ulu Kök'ten doğuya giden patika iki yarığın ortasında bitiyor. İki yanında nöbetçiler var. Ortadan yürü.","Mavi yarığa dön.","Burada kal."};
 case SOUND:return {-1,paths[route()],!route()?"Burada her şeyi daha net duyuyorum. O ses benim mi?":route()==1?"İşaretler taşa çizilmemiş. Hep buradaymış gibi.":"Sistem sinyali yok. İlk kez kendimle baş başayım.","Geciken adımlarımı say."};
 case RESIST:
  snprintf(a,sizeof(a),"Kök %d    /    Yere tutun. Gerekli 7",stat(ROOT));
  snprintf(b,sizeof(b),"Yankı %d    /    Sesi takip et. Gerekli 7",stat(INSIGHT));
  return {-1,"Geri dön","Bedenin sana ait olmayan bir emri dinliyor. Dizlerin titriyor. Bir an için ellerini unutuyorsun.",a,b,"Obanın adını tekrarla.    /    Basınç +5"};
 case CITY:return {-1,"Kayıp Şehir","Kırık pencerede bir ışık. Yoldan geçen kimse yok. Taşlar düşmeyi yarıda bırakmış.","Sokağa gir."};
 case IMAGE:return {-1,"Yankı Yürüyücüsü","Kendi yüzünü taşıyor. Yalnız, senin hiç yapmadığın bir hareketle ellerini göğsünde birleştiriyor.","Yaklaş.    /    Yankı +2, kimlik kaybı +10","Dur ve izle.    /    Gizli yol, basınç +5","Geri çekil.    /    Güvenli dönüş"};
 case GLASS:return {-1,"Bilgi Kristali","Bir kadın çocuğunun avucunu kapatıyor. Kadraj sabit. Elindeki ışık sanki o günden beri bu sokakta bekliyor.","Dokun.    /    Kimlik kaybı +20, bir ipucu","Anıyı olduğu yerde bırak."};
 case FORK:return {-1,"Şehrin sonu","Taşlar yerini içe doğru eğilmiş amber sütunlara bırakıyor. İki saatten fazla kalırsan yol kapanacak.","Sarka'ya geri dön.",data.reflection==2?"Gizli yoldan Norm Ormanı'na gir.":"Norm Ormanı'na zorla gir.   /   Basınç +10"};
 case FOREST:return {-1,"Norm'un Gözü","Kristaller boşluğa doğru eğiliyor. Hepsi aynı yere bakıyor. Avucunun içinde bir tohum beliriyor. Gözlerini kapattığında hâlâ seni görüyor.","Tohumu al.    /    Kimlik kaybı +5","Ellerimi aç. Tohumu bırak."};
 case BACK:
  snprintf(line,sizeof(line),"“Döndün. Ne getirdin? Peki ne bıraktın?”   %s. Sarka izin üzerinden geçiyor. Defterindeki bir satırı başparmağıyla kapatıyor.",souvenir());
  return {4,"Sarka Ü'ül",line,"İzi kayda geçir.    /    AHG-09'u bitir."};
 default:return {4,"Derin Katman","Masada üç mektup var. Zarfların üçünde de aynı tarih var. Mühürleri kırarsan bir daha kimse sana tarafsız demeyecek.","Mektupları aç.    /    AHG-10","Vardün'e git.","Kararlarımı incele."};
 }
}
