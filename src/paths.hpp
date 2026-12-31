// The first 15 slots on each page match the identifiers in Mechanic A1.
// The fourth constellation holds the additional layer in chapter 22.
struct Growth {
 int bits[4]={},level=1,bp=2,gxp=6,yp[3]={},awards=0;
 int spentLife=0,threshold=0,erosion=0,threat=0,terminals=0,tradeoff=0,stabilized=0;
 int visited=0,cup=0,recipients=0,trace=0,secret=0,receipt=0,contact=0,vk=50,book=0;
 int primus=0,obscura=0,lore=0,voice=0,halfScar=0,breach=0;
};
enum Talent {
 HK1,HK2,HK3,HK4,HK5,KS1,KS2,KS3,KS4,KS5,SY1,SY2,SY3,SY4,SY5,TACT,DATA,FAST,REFLEX,BLACK,
 AK1,AK2,AK3,AK4,AK5,BS1,BS2,BS3,BS4,BS5,DN1,DN2,DN3,DN4,DN5,SIPHON,OVERFLOW,ARMOR2,WHISPER,IDENTITY,
 SM1,SM2,SM3,SM4,SM5,KB1,KB2,KB3,KB4,KB5,FK1,FK2,FK3,FK4,FK5,READ,RESIST,STORM,CHAIN,TENTH,
 EN1,EN2,EN3,EN4,EN5,ST1,ST2,ST3,ST4,ST5,KN1,KN2,KN3,KN4,KN5,ADAPT,SCAN,PROTOCOL,ARCHIVE,VOICE,TALENTS
};
struct Rune {const char*name,*desc;};
const Rune sigils[]={
 {"Demir Deri","Kökün 7'den 8'e çıkar. Azami can +10. Primus saldırılarından ve şok halkasından %10 daha az hasar al."},
 {"Hızlı Toparlanma","Savaş dışındaki can yenilenmen %25 hızlanır."},
 {"Darbe Emici","İlk ölümcül darbeyi atlat ve azami canının %30'u ile ayağa kalk. Yolculuk başına bir kez."},
 {"Norm Kalkanı","Basınç 50 veya üstündeyken fiziksel hasar %15 azalır."},
 {"Son Nefes","Canın %10'un altındayken tüm vuruşların %50 güçlenir. Bu durumda 2 saniyede bir 1 Çapa kaybedersin."},
 {"Norm Sezgisi","Pazardaki silik yankıyı ve Kara Duvar yakınındaki uyanmamış mühürleri uzaktan gör."},
 {"Gölge Adımı","Çatışma dışında %20 daha hızlı yürü ve koş."},
 {"Derin Okuma","Beş saniye kıpırdamadan bekle. Bölgedeki gizli anı işaretlenir. Yanında E ile dinle ve deneyim topla."},
 {"Sistem Taraması","Pazarda Omnis'in durum raporunu otomatik al. Aktarıcının yerini ve son alıcı sayısını öğren."},
 {"Hata İzi","Silinmiş alıcının izini çöz. Aktarıcının gürültüsü azalır ve AHG-08 için bir ek ipucu kazanırsın."},
 {"Yüz Okuma","Kai'nin yüzünden bilgi teklifinin her cevabına vereceği tepkiyi seçmeden önce sez."},
 {"Güven İnşası","Kai ile olumlu her ilişki değişiminde bir ek güven kazan."},
 {"Müzakere","Pazardaki fiyatlar %15 düşer. Röleden kazanacağın VK %10 artar."},
 {"Faksiyon Hafızası","Pazarda kararlarının Primus ve Obscura itibarına etkisi %25 artar. Olumsuz etkiler de büyür."},
 {"Çift Dil","Bir faksiyona bilgi aktarırken diğerinin itibar kaybını yarıya indir."},
 {"Taktik Göz","Tab ile zaman yavaşladığında Sinyal tüketimi %20 azalır."},
 {"Veri Okuyucu","Kai'nin mevcut güvenini konuşma sırasında, faksiyonlarının itibarını günlükte gör."},
 {"Hızlı Eklenti","Şifa otundan sonra 3 saniye boyunca saldırı ve yetenek hazırlık sürelerin %30 kısalır."},
 {"Çapa Refleksi","Kimlik kaybı 80'e ulaştığında 2 Çapa ve 20 kalkan kazan. Her sınavda bir kez."},
 {"Kara Borsa Ağı","Vapora'da beceri kitabı %15 ucuzlar. Müzakere indirimiyle birleşir."},

 {"Hızlı Dolum","Vuruş, kaçınma ve doğal yenilenmeyle elde ettiğin Akım %20 artar."},
 {"Kontrollü Salım","Norm Dalgası %15 fazla hasar verir ve Çapa bedeli yaklaşık %30 düşer."},
 {"Rezonans","Akım tamamen doluyken Norm Dalgası ile Serbest Akış menzili %25 artar."},
 {"Absorpsiyon","Bekçi'nin geçmişe vuran yankısını %50 ihtimalle tersine çevir. Hasar yerine 30 Akım al."},
 {"Sonsuz Akış","Akım ilk kez bittiğinde 6 saniye ücretsiz güç kullan. Ardından 50 Akım kaybet. Her sınavda bir kez."},
 {"Basınç Okuma","Basıncı savaşta gör. 40 üzerinde hedef açıkları sürekli görünür ve vuruşlar %10 güçlenir."},
 {"Basınç Silahı","Basınç 30 veya üstündeyken fiziksel saldırıların %10 güçlenir."},
 {"Kontrol Eşiği","Basınç 60'a her ulaştığında 10 puan düşür. Yolculuk boyunca üç kez."},
 {"Basınç Zırhı","50 Basınçtan itibaren alınan hasar %20 azalır. Bedeli 2 saniyede bir +2 Basınç."},
 {"Kritik Basınç","80 Basınçtan itibaren güçler %50 etkili olur. Her kullanım 5 kimlik kaybı doğurur."},
 {"Norm Görüsü","1 ile açtığın zayıf noktalara %30 ek hasar ver. Basınç 25 üzerindeyken üç saniye beklemek gizli yankıyı gösterir."},
 {"Kimlik Kalkanı","Kimlik kaybı 40'ın altındayken bir ek Çapa ve vuruş başına 1 hasar emilimi kazan."},
 {"Norm Kimliği","Kimlik kaybı en az 25 iken Görü kullan. Kalkanı çözdüğünde kaybın Bekçi'ye ek hasar verir."},
 {"Çözülme Direnci","Silinme eşiğin 120 olur. 100 kayıpta aşama başına bir kere otomatik 10 kayıp temizle."},
 {"Norm Biçimi","T ile 6 saniye dönüş. Gelen fiziksel hasar yarıya iner, Norm saldırıların iki katına çıkar. Bedeli 2 Çapa."},
 {"Norm Soğurma","Hasar aldığında 13 ek Akım kazan. Kusursuz kaçışta Emme Döngüsü ile 50 Akım daha geri al."},
 {"Kontrollü Taşma","Serbest Akış'ın Çapa bedeli %30 azalır."},
 {"Norm Zırhı II","Zırhın süresi 6 saniyeden 12'ye çıkar. Ağır darbe bonusu etkin kaldığı sürece uygulanır."},
 {"Ses Tanıma","Duvarın fısıltısını duy. Gizli anıya eriş ve her mühür açılışında 10 ek kalkan kazan."},
 {"Norm Kimliği II","Her 20 Akım kazancı Çapa kaybını 0,2 azaltır. İki hafif vuruş, R ve 3 ile Norm Fırtınası kur."},

 {"Hızlı Kazıma","Tek Sembol hazırlığı %40, diğer semboller %20 hızlanır."},
 {"Verimli Kün","Tek Sembol bedeli %15 düşer. Küsurat en yakın tam sayıya yuvarlanır."},
 {"Sembol Hafızası","1 yenilenirken iki kat bedelle bir kez daha kullanılabilir. Kombinasyon %20 ucuzlar."},
 {"Paralel Sembol","Tek Sembol Taş ve Ok'u aynı anda işler. İki etki sürerken E ile Kün dolumu %30 azalır."},
 {"Derin Sembol Direnci","Derin Sembol'ün bıraktığı kalıcı azami can kaybı yarıya iner. Küsurlar bir sonraki kullanıma aktarılır."},
 {"Kombinasyon Sezgisi","Hazırlıksız bir Kombinasyonun doğru sembolü bulma şansını %10 artır."},
 {"Geri Tepme Direnci","Hatalı birleştirme canına %30 daha az zarar verir."},
 {"Üçlü Potansiyel","1 ardından 2 kullanınca üçüncü işareti işle. Birleşime 26 ek hasar kat."},
 {"Kombinasyon Hafızası","Başarılı birleşimden sonraki 6 saniyede ikinci birleşim %20 güçlenir."},
 {"Uçmag Anahtarı","T ile Uçmag veya Tamag'ı çağır. 12 can vererek alana 105 hasar yay ve kilit uygula. Canın yetmezse çağrı durur."},
 {"Bedel Kabulü","Kalıcı veya bedensel bedel ödeyeceğin zaman onay istenir. Bir saniye içinde aynı tuşa tekrar bas. Bekleyerek reddet."},
 {"Beden Direnci","Bedenden alınan Kök harcını %20 azaltır. Uçmag ve hatalı birleşimlerde daha az can ödersin."},
 {"Fedakârlık Bonusu","Bilinçli bir bedelden sonraki 4 saniyede Künbit saldırıların %30 güçlenir."},
 {"Miras Taşıyıcı","Mirasını kullandığında Uçmag'ın can bedeli %40 azalır ve Künmelek kalkanın güçlenir."},
 {"Nihai Fedakârlık","Y tuşuyla kalıcı olarak 3 Kök ver, 5 Beden kazan. Azami can 5 azalır ve yakın dövüş hasarın 15 artar. Tek kullanımlık."},
 {"Derin Okuma","Hedefin zayıflığını sürekli gör. Hafif darbeyle Yankı Okuma tetiklenir ve sonraki vuruşun %35 güçlenir."},
 {"Fedakârlık Direnci","Derin Sembol'ün kalıcı azami can bedeli %25 düşer. Sembol direnciyle birleşir."},
 {"Sembol Fırtınası","Tek Sembol, Kombinasyon ve Derin Sembol'ü art arda kullan. Son patlamaya 60 hasar ve 2 saniye kilit ekle."},
 {"Derin Zincir","İki Tek Sembol ardından R ve 3 kullan. Zincir son darbenin hasarını 80 artırır ve kalkan verir."},
 {"Onuncu Sembol","Derin Sembol'den sonra son glif belirir. 40 Kün geri al, 20 kalkan kazan ve Kanal Kilidi'ni hemen yenile."},

 {"Hızlı Bağlantı","Omnis veri bağlantısı ve E ile yenilenme süresi %30 azalır."},
 {"Veri Verimliliği","Sinyal, taktik ve tarama yoluyla kazandığın Veri %20 artar."},
 {"Derin Erişim","Omnis arşivinde bir üst izin düzeyi kazan. Sınır terminalinin gizli kaydına ulaş."},
 {"Pasif Tarama","Bağlantı kurarken ve her 30 saniyede bir paket çöz. Veri ve yakındaki Primus birimleri hakkında bilgi al."},
 {"Sistem Kimliği","Çatışma başında Primus seni sistem parçası sanır. İki devriye üç saniye boyunca eylemsiz kalır."},
 {"Hack Uzmanı","Yüksek tehditte röle devralma şansı %15 artar. Başarısızlığın hasarı %20 azalır."},
 {"Protokol Analizi","Protokol Kilidi iki saniye daha uzun sürer. Bekçi'nin zaman direnci geçerlidir."},
 {"Çoklu Hack","Yeterli Veri varsa R ikinci röleyi de altı saniye ele geçirir. Veri bedeli %50 artar."},
 {"Sistem Farkındalığı","Omnis'in tehdit eşiğini 60'tan 80'e çıkar. Eşik altında röle güvenle ele geçirilir."},
 {"Sistem Ele Geçirme","R ile önce bir, sonra ikinci röleyi kalıcı ele geçir. Her biri her çatışmada destek ateşi sağlar."},
 {"Erozyon Direnci","Sistem Erozyonu %10 daha yavaş birikir."},
 {"Kimlik Çapası","Erozyon 40 ve üzerindeyken kimlik kaybı %30 yavaşlar."},
 {"Kontrollü Erozyon","Sistem Erozyonu en az 50 ise Veri yeteneklerinin hasarı %20 artar."},
 {"Sistem Bariyeri","Omnis müdahalelerinin %40'ını engelle. Başarılı müdahalede Erozyon artışı 5 yerine 3 olur."},
 {"Özerk Modül","T ile 6 saniye ağdan ayrıl. Müdahale, kayıt ve Erozyon durur. Dönüşte 15 Erozyon kazanırsın."},
 {"Sistem Adaptasyonu","Erozyon kazanımı %20 düşer. Erozyon Direnci ile birlikte işler."},
 {"Çoklu Tarama","Tarama tüm canlı düşmanları işaretler ve anında her birine 16 hasar verir. Tarama + R + 3 Sistem Fırtınası yaratır."},
 {"Protokol Hızlandırma","Veri kazanımı %30 artar. Verimlilik ile birlikte çalışır."},
 {"Anomali Arşivi","Silinen dosyayı işit. Tarama ardından 2 ve R ile Anomali Avı yap. Hedefi kilitle ve 35 ek hasar ver."},
 {"Anomali Sesi","Geçit terminalinde Omnis'in iç sesiyle doğrudan konuş. Savaşta her bağlantıda 12 ek Veri kazan."}
};
static_assert(sizeof(sigils)/sizeof(Rune)==TALENTS);
const char *schools[]={"Evrensel","Norm","Künbit","Omnis"};
const char *limbs[]={"Hayatta Kalma","Keşif","Sosyal","Ustalık","Akış","Basınç","Dönüşüm","Derin katman","Sembol","Kombinasyon","Fedakârlık","Derin katman","Entegrasyon","Sistem","Kontrol","Derin katman"};
const char *codes[]={"HK","KS","SY","EV","AK","BS","DN","NA","SM","KB","FK","KA","EN","ST","KN","OA"};
struct TreeMode {bool open=false; int tab=0,focus=0,over=-1; float time=0; char note[156]={};} tree;
struct CombatPlus{
 float freeTime=0,morph=0,boost=0,mem=0,fast=0,scan=0,confirm=0,next=0,tick=0,prime=0,invisible=0,stand=0,streak=0,passive=0,comboTimer=0;
 bool freeSpent=false,reflex=false,steady=false,twice=false,deep=false;
 int queued=-1,last=-1,number=0,chain=0,drones=0,light=0;
} plus;
bool directMarket=false;
