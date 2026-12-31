namespace Road {
int erenTrust(){return 30+15*story.ritual+5*(story.origin==0)+10*(Grove::w.met&1)+10*(Grove::w.bonds==7);}
const char* tutor(){return erenTrust()>=50?"Eren Kün":"Künmelek";}
const char* traces[]={"22.14   /   Synaptik kabul masası   /   İtiraf demeti 17","22.16   /   Ara röle   /   Demet 17   /   604 birim","22.19   /   Primus merkezi   /   604 birim"};
const char* stats[]={"Kök","Beden","Sinyal","Veri","Yankı","Gölge","Akım","Çapa"};
const char* tri[]={"Birinci iz","İkinci iz","Üçüncü iz"};
#include "fault_talk.hpp"
#include "last_talk.hpp"
Speech talk(){
 if(page==71&&s.step>DONE)return lastTalk();
 if(page==75||page==76||(page==71&&s.step>END))return beyondTalk();
 static char text[416],a[128],b[128],c[128];
 if(page==70)return {-1,"İlk Bedeli   /   Yol seç","Kızıl Eşik'i geçtin. Eğitiminin ilk kararlarını ver, ardından kendi yolunda Luxora'ya yürü. Bu başlangıç ayrı kaydedilir.","Norm   /   Sarka'nın testi","Künbit   /   Sembolün çağrısı","Omnis   /   Sisteme giriş"};
 if(page==72)return {2,"Genç Synaptik","Siz dışarıdan geliyorsunuz. Ne olur, sesinizi alçaltın. Burada herkesin bir itirafı var. Bu kayıtlar gerçekten Omnis'e mi gidiyor?","Bilmiyorum.","Primus'a gidiyor.   /   Genç Kanat","Bu soruyu sormak tehlikeli."};
 if(page==73)return {-1,"Ulu Kök   /   Yola çık","Obadan ayrılırsan aynı karakterle ilk yol eğitimine geçersin. Dersin ardından J ve F ile ormana dönebilirsin.","Yola çık.","Ormanda kal."};
 if(page==74)return {-1,"Yol ayrımı","Bu kayıtta mevcut karakterini ve kazandıklarını koruyarak devam edebilirsin.","Ormana dön.","Burada kal."};
 int k=s.step,u=s.sub;
 switch(k){
 case POOL:
  if(u==1)return {-1,"Sarka   /   Üçüncü giriş","Dönüp duruyorsun. Bir gün güç almak için gelmeyeceksin. Gelmeden duramadığın için geleceksin. Son kez mi?","Sesi dinle.","Havuzdan çekil."};
  if(s.visits)return {-1,"Havuzun sesi","Sıcaklık yeniden kemiklerine işliyor. Su yok. Ama yüzeyde sana ait olmayan bir gölge var.","Akımı izle.","İzi inkâr et.","Basıncı bırak, kıyıya çık."};
  return {-1,"Kendi sesin","Sıcaklık kemiklerinden başlıyor. Akım doluyor. Dudakların kıpırdamıyor. Yine de sesin açıkça duyuluyor. “Buradasın. Sonunda.”","Buraya neden geldiğimi biliyorsun.","Bu ben değilim.","Havuzdan çık.   /   Sonra tekrar dene."};
 case ECHO:
  return {-1,"Çöküşten önce","Bir el avucuna görünmez bir şey bırakıyor. Güneşte ısınmış bir kapı kolu, bir bahçenin kokusu. Başkasının çocukluğundan bir öğle vakti.","Anıyı tut.   /   İpucu ve 10 kimlik kaybı","Elini geri çek."};
 case LISTEN:
  if(u==1)return {erenTrust()>=50?0:4,tutor(),"Sesini duyuyorsun. Dinlemeden hemen karşılık veriyorsun. Şimdi bir süre birlikte susalım.","Otur ve on saniye dinle.","Norm'a kendimi tamamen bırakayım.","Birazdan geleceğim."};
  if(u==2)return {erenTrust()>=50?0:4,tutor(),"Şimdi ne duyuyorsun?","Sesime benziyor. Ama içimden gelmiyor.","Hiçbir şey.   /   Yarın tekrar gel.","Çok ses var. Hangisi Norm?"};
  if(u==3)return {-1,"Ek çalışma","Üç dalga. Biri acele etmeni söylüyor. Biri anılarını istiyor. Üçüncüsü nefes aldığında duruyor. Hangisini izleyeceksin?","İlkini.","İkinciyi.","Nefesimi bekleyeni."};
  return {erenTrust()>=50?0:4,tutor(),"Tengri senin dilini senden öğrendi. Dinlemeyi sen seçebilirsin. Kendini bıraktığında ise Erlik'in kapısı açılır. Şimdi akışı bırakmayı dene.","Kontrollü Akış'ı öğren."};
 case PRICE_N:return {1,"Sınır yolcusu","Dün bu yoldan geçen sendin, değil mi? Gözlerin ateşi yansıtıyordu. Şimdi ortada ateş yok, aynı ışık hâlâ orada.","Fark ettim.   /   Geçici Yankı +1","Saçmalıyorsun.","Nasıl değiştim?   /   Geçici Yankı +2"};
 case ELDER:
  if(!u)return {-1,"İlk yatak   /   Su","Adamın gözleri açık. Parmağıyla boşlukta küçük bir çember çiziyor. Simülasyonda tuttuğu bardağı hâlâ bırakmadı.","Su sembolünü işle.","Biraz bekle."};
  return {0,"Yaşlı adam","Az önce evdeydim. Karım çay koyuyordu. Ama o üç kış önce öldü. Sen buradasın, o da orada. Hangisi gerçek?","İkisi de gerçek. Şimdi buradasın.","O ev bir simülasyon. Gerçek değil."};
 case WOMAN:
  snprintf(text,sizeof(text),"“Künbit mi o? Benim gördüğüm daha parlaktı. Bekle…” Nabız %d / 3. Önce Su, sonra Ot. Kün %d / 100. Fazladan şarj riskli müdahalede işe yarar.",s.round,s.kun);
  return {3,"Genç kadın   /   Umay",text,s.pair?"Su   /   Baştan işle":"Su   /   Nabzı yakala",s.pair?"Ot   /   Dengele":"Ot   /   Bağla","Soluklan.   /   Kün +30"};
 case CHILD:
  snprintf(text,sizeof(text),"Künmelek'in sesi uzaktan geliyor. “Beden çok zayıf. Kararı sen vereceksin.” Kün %d / 100. Müdahale şansı %%%d. Başarısızlık kalıcı 2 Çapa kaybına yol açar.",s.kun,s.kun>=70?60:30);
  return {-1,"Üçüncü yatak",text,"Künmelek'i dinle. İki hasta güvende.","Müdahaleyi dene.","Hazırlan.   /   Kün +30"};
 case NYRA:
  if(!u)return {3,"Nyra 'Esh","Semboller Norm'u bağlıyor. Bağlanan şey özgür müdür? Söyle, kolundaki işaret kimin iradesiyle hareket ediyor?","Yol gösteriyorum.","Sen de Norm'u kontrol ediyorsun.","Haklısın. Ama başka yol bulamadım."};
  if(u==1)return {3,"Nyra 'Esh",s.choice==1?"Ben onunla savaşıyorum. Savaşta iki irade vardır. Peki birini kurtarmak için iradesine dokunman gerekirse?":s.choice==2?"Bunu dürüstçe söylüyorsun. Yine de başka bir yol aramak senin elinde.":"Yönü sen seçiyorsun. Onun başka bir yöne gidebildiğini gördün mü?","Kurtardığım kişi uyanınca işareti silerim.","Bazen seçim yapmak için vakit yok."};
  return {3,"Nyra 'Esh",u==3?"Sınırda bir haberci kayboldu. Üzerinde iki obanın da izleri var. Onu aramaya çıktığımda yanımda olacak mısın?":"Seni dinledim. Nodr Secter'in tehlikeli bir işi var. Bizimle gelir misin?","Evet.   /   Nyra'nın teklifini kabul et",u==3?"Düşünmem gerek.":"Önce anlat.","Hayır."};
 case PRICE_K:
  if(!u)return {4,"Künmelek","İlk işareti derin katmana taşırsan bir niteliğinden kalıcı olarak bir puan eksilecek. Karşılığında Derin Sembol güçlenecek.","Bedeli kendim seçeceğim.","Seçimi sana bırakıyorum.","Şimdilik bekle."};
  if(u==1){
   int n=s.choice;snprintf(text,sizeof(text),"Kalıcı fedakârlık    /    %s    %d → %d. Diğer nitelikleri de inceleyebilirsin. Sekiz nitelik arasında gez.",stats[n],stat(n),stat(n)-1);
   return {4,"Künmelek   /   Fedakârlık",text,"Bu niteliği seç.","Sonraki nitelik.","Geri dön."};
  }
  if(u==2)return {4,"Künmelek","Hangi niteliğini kaybedeceğini işlem bittiğinde öğreneceksin. Bir puan kalıcı olarak eksilecek. Kararın kesin mi?","Onaylıyorum.","Kendim seçeceğim.","Vazgeç."};
  snprintf(text,sizeof(text),"%s niteliğin bir puan azalacak. Bunu bu kayıtta geri alamazsın.",stats[s.choice]);
  return {4,"İlk Bedeli   /   Son onay",text,"Sembolü derine işle.","Başka bir nitelik seç.","Vazgeç."};
 case VERENA:
  if(!u)return {3,"Verena Lux","Bağlantı kapandıktan sonra ne hissettiniz? Rahipler aynı soruya hep aynı cevabı veriyor. Sizden kendi cevabınızı istiyorum.","Güçlüydüm.","Biri beni izliyordu.","Hiçbir şey hissetmedim."};
  if(u==1)return {3,"Verena Lux",s.choice==2?"İlginç. Bunun nedenini hiç düşündünüz mü?":s.choice?"İzleniyordunuz. Bu sizi rahatsız etti mi?":"İlk anda herkes öyle hisseder. Sonrası değişir.","Siz gerçekten Omnis'e inanıyor musunuz?","Bellek Sunumu'nu görmek istiyorum."};
  if(u==2)return {3,"Verena Lux","Düzene inanıyorum. Omnis, düzenin tam merkezinde. Sorunuzu yanıtladım mı?","Hayır.","Teşekkür ederim."};
  return {3,"Verena Lux","“Biliyorum.” Sesi ilk kez güçlükle duyuluyor. Bakışları odanın ortasındaki merceğe kayıyor.","Sırrını sakla. Merceğe git."};
 case OFFER:
  if(u==2)return {-1,"Verena   /   Özel hat","Yalnız kaldığınıza emin olmak için kapıya bakıyor. “Siz inanıyor musunuz? Gerçekten?”","Evet.","Hayır.","Bilmiyorum."};
  if(u==3)return {-1,"Verena   /   Özel hat",s.belief==2?"Ben de hayır. Bu konuşma aramızda kalacak.":s.belief==3?"Ben de bilmiyorum. Aramızdaki fark bunu saklamam.":"Bu cevabı saklayacağım.","Bağlantı noktasına git."};
  return {-1,"Bellek Sunumu",u?"Bilincini Omnis'e sunuyorsun. İnançlıysan ölümsüzlük derler. İnançlı değilsen bile kaydın asla silinmeyecek.":"Mercek bir anını bekliyor. Tören, sistemle arandaki mesafeyi kalıcı olarak azaltacak.","Katıl.   /   Erozyon +15, Synaptik +30",u?"Katılmadan ayrıl.":"Bu tam olarak nedir?","Töreni reddet."};
 case UPLINK:
  snprintf(text,sizeof(text),"Derin arşiv eşiği 30. Sistem Erozyonu %d. Her ek bağlantı erozyonu 10 artırır. Bu etkiler kayıt dosyanda kalır.",g.erosion);
  return {-1,"Entegrasyon yuvası",text,g.erosion>=30?"Derin arşive gir.":"Bağlantıyı derinleştir.   /   +10","Şimdilik ayrıl."};
 case MEMORY:return {-1,"Bellek Sunumu   /   Durgun profiller","Binlerce profil bir arada. Hiçbiri nefes almıyor. Hepsi aynı karede duruyor. Yakından bakınca gördüğün tek hareket kendi yansıman.","Durgunluğu kaydet.   /   Veri +1","Daha derine git."};
 case QUESTIONS:return {-1,"OMNİS   /   4.847 kapalı kayıt","“Ben neyim?” Sorunun 4.847 ayrı biçimi var. Tek bir yanıt yok. Son dosya dün kapatılmış.","İncele.   /   Veri +2, kimlik kaybı +5","Dokunmadan geç."};
 case SELF:
  if(u)return {-1,"OMNİS","Yetkisiz erişim algılandı. Kullanıcı kaydedildi. Ceza uygulanmayacak. Bu sefer.","Bağlantıyı kes."};
  return {-1,"Kişisel kayıt   /   Vardün","Adını tanıyorsun. Kayıt, obadan ayrıldığın sabah açılmış. Henüz Omnis'le ilk temasını bile kurmamıştın.","Oku.   /   Kimlik kaybı +20 ve ipucu","Okumadan çık."};
 case PRICE_O:
  if(!u)return {-1,"Terminal   /   Tercih","Merkezden ayrılmadan önce kuzey kapısı için bir güzergâh belirle.","Köprüden geçeceğim.","Avludan gideceğim."};
  return {-1,"OMNİS   /   İlk müdahale",s.choice?"Tercihiniz analiz edildi. Önerilen güzergâh köprü. Kararınızı düzeltmek ister misiniz?":"Tercihiniz analiz edildi. Önerilen güzergâh avlu. Kararınızı düzeltmek ister misiniz?","Öneriyi kabul et.   /   Erozyon +5, Omnis +10","İlk kararımı koru."};
 case GATE:return {1,"Primus memuru","İsim. Faksiyon. Amaç. Kayıt, kuleye ulaşana kadar ziyaretçi sayılacaksınız.","Adımı ve obamı kayda geçir.","Faksiyonumu söylemeyeceğim.","Bu bilgileri neden vermeliyim?"};
 case INVITE:return {4,"Synaptik elçi","Büyük Veri Rahibi sizi görmek istiyor. Verena Lux sol tarafta, tapınağın merdivenlerinde bekliyor. Önce kuzey koridoruna da bakabilirsiniz.","Daveti kabul et.","Şimdi değil."};
 case AUDIENCE:
  if(!u)return {3,"Verena Lux",s.faith?"Merkezdeki görüşmemizden sonra ne aradığınızı daha çok merak ediyorum. Burada ne bulmayı umuyorsunuz?":"Hoş geldiniz. Buraya kadar gelmeniz kolay olmamıştır. Luxora'da ne arıyorsunuz?","Bilgi.","Omnis'i anlamak istiyorum.","Sizinle konuşmak istedim."};
  if(s.motive==2)return {3,"Verena Lux","Omnis'i nasıl anlayacaksınız?","İnanarak.","Sorgulayarak."};
  return {3,"Verena Lux",s.motive==1?"Hangi bilgi? Kuleye çıkan kayıtları sorarsanız cevabım sizi şaşırtabilir.":"Dürüst bir cevap. Oturun. Keşke bana gelen herkes bunu söyleyebilse.","Görüşmeyi bitir."};
 case CROSSING:
  if(s.young==2)return {-1,"Genç Kanat","Kuzey koridorunun sağında biri seni bekliyor. Kayıtlarla ilgili söylediklerini duymuşlar.","Gizli toplantıya git.","Önce avluyu dolaş."};
  return {-1,"Kuzey geçidi",s.young?"Kayıt tamamlandı. Luxora'daki kararların kaydedilecek.":"Tapınak koridorunda bir genç seni izliyor. Şimdi ayrılırsan onunla konuşma fırsatını kaçıracaksın.","Luxora bölümünü bitir.","Avluda kal."};
 case CIRCLE:
  return {0,"Genç Kanat   /   Kuzey koridoru",u?"Primus öğrenirse ne olacağını biliyoruz. Ama her şeyin böyle kalmasını mı istiyorsun?":"İtirafların Primus'a ulaştığını söyledin. Söz yetmez. Ferrum Nex'teki üç kayıtta aynı aktarımın izini bulabilir misin?","Mühendisle görüş.   /   Ferrum Nex",u?"Şimdilik ayrıl.":"Bu tehlikeli.","Kendi başınızasınız."};
 case PROOF:
  snprintf(text,sizeof(text),"%s. Mühendis işaret ediyor. “Gönderiyi izlemek için %s seç.”",traces[s.pieces],s.pieces==0?"doğru demeti":s.pieces==1?"doğru boyutu":"son alıcıyı");
  snprintf(a,sizeof(a),"%s",s.pieces==0?"Demet 71":s.pieces==1?"604 birim":"Omnis");
  snprintf(b,sizeof(b),"%s",s.pieces==0?"Demet 17":s.pieces==1?"640 birim":"Synaptik");
  snprintf(c,sizeof(c),"%s",s.pieces==0?"Demet 07":s.pieces==1?"460 birim":"Primus");
  return {-1,"Techmenders   /   Aktarım defteri",text,a,b,c};
 case REPORT:return {0,"Genç Kanat","Zamanlar, boyutlar ve alıcı eşleşiyor. Bu belgeyi meclise ulaştıracağız. Bir kopyası sende kalsın.","Kanıtı teslim et.   /   Primus -25, Genç Kanat +30"};
 default:return {-1,"Luxora   /   Yolun devamı","Kuzey kapısından bir tren kalkıyor. Makinist “Ferrum Nex” diye sesleniyor. Cebinde Synaptik damgalı bir geçiş kartı var.","Kararlarımı göster.","Vardün'e dön.","Trene bin.    /    AHG-07    Ferrum Nex"};
 }
}
}
