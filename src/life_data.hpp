// Separate from the power trees. Keys U and O use separate point pools.
enum LifeStat {ROOT,BODY,REFLEXES,INTEL,INSIGHT,CHARM,CURRENT,ANCHOR};
enum Social {SPEECH,PERSUADE,BLUFF,NEGOTIATE,THREATS,ORATOR,
 SWORD,FINESSE,CRUSH,DUEL,RIPOSTE,VETERAN,
 TRAVEL,QUIET,TRACKER,FLEET,LOOT,SHADOW,
 STUDY,FIRSTAID,SLEUTH,BOTANY,DEVICE,SAGE};
enum Trade {SOIL,VOICEKEEPER,CARVER,SEER,HEALER,RANGER,MEDIATOR,MERCHANT,BROKER,ENGINEER,MECHANIC,SCRIBE};
struct Character{
 int learned=0,spend=0,train=0,background=-1,attr[8]={};
 int material[4]={5,5,5,5},courses[12]={},made[12]={},bag[12]={},slots[3]={-1,-1,-1};
 int harvest=0,orders=0,quest=0,stance=0,lead=0,word=0,warning=0,pledge=0,secret=0,recovery=0;
 int salvage=0,kit=0,check=0;
};
struct Folio{
 int mode=0,group=0,sel=0,hover=-1,choice=0,profession=0,step=0;bool inventory=false;
 float t=0;char note[180]={};bool good=true;
} folio;
bool directRPG=false;
const char*statNames[]={"Kök","Beden","Sinyal","Veri","Yankı","Gölge","Akım","Çapa"};
const int foundations[]={7,6,5,4,7,4,5,7};
const char*statEffects[]={"Her ek puan 10 azami can verir.","Puan başına +3 yakın hasar, +5 azami can.","Kaçınmayı hızlandırır. 8 ile jestleri sez.","Tüccar kayıtlarını çöz. 7 ile aktarıcıyı oku.","Söylenmeyeni duy. 7 ile sessizliği oku.","7 ile ikna kolaylaşır ama blöf zorlaşır.","Her ek puan güç hasarını %5 artırır.","Bir ek Çapa, kimlik kaybını 1 yavaşlatır."};
struct OriginBonus {const char*name;int a,b;const char*gift;};
const OriginBonus backstories[]={
 {"Şaman Torunu",INSIGHT,ANCHOR,"Mühürleri uzaktan sezer."},
 {"Kaçak Mühendis",INTEL,REFLEXES,"3 hurda ve 2 hücre taşır."},
 {"Kara Borsa Tüccarı",CHARM,INTEL,"+24 VK, pazarda ek %10 indirim."},
 {"Hayatta Kalan",ROOT,BODY,"İlk ölümcül darbeyi atlatır."},
 {"Veri Kaçağı",CURRENT,INSIGHT,"İlk devriyeden 2 sn saklanır."},
 {"Gölge Öğrencisi",CHARM,REFLEXES,"Obscura itibarı +10."}
};
const char*specialties[]={"Hitabet","Silah ustalığı","Gezginlik","Bilgelik"};
const Rune lifeNodes[]={
 {"Söz Sanatı","Gölge +1. Kai'yle pazarlık ederken ek bir konuşma seçeneği açar."},
 {"İkna","Söz sınamalarına +2 ekler. Kai'nin izini gizlemesini ve pazarda ortaklık kurulmasını isteyebilirsin."},
 {"Blöf","Vapora'da sahte bir yetkiyle tarafları masaya oturtmayı dene. Blöf sınaması +3."},
 {"Sıkı Pazarlık","Beceri kitabı ve hammadde fiyatları %20 düşer. Meslek tesliminde +4 VK kazan."},
 {"Gözdağı","Kayıp parçayı geri vermelerini Beden gücünle iste. Zorla alınan adalet itibarına mal olur."},
 {"Usta Hatip","İkna puanın +3. Uyanan'ı teskin edebilirsin. Pazar uzlaşması Kai'nin güvenini de artırır."},
 {"Kılıç Eğitimi","Silah tutuşun değişir. Hafif ve ağır vuruşlara 3 hasar ekle."},
 {"Seri Kesik","Hafif vuruşlar %18 daha çabuk yenilenir."},
 {"Balyoz Darbesi","Ağır darbelerin hasarını %20 artırır."},
 {"Düellocu","Tek düşman kaldığında fiziksel saldırıların %18 güçlenir. Bekçi'ye de işler."},
 {"Karşı Hamle","Kusursuz kaçıştan sonraki 2 saniye içinde isabet eden ilk darben +25 hasar verir."},
 {"Kılıç Ustası","Üçüncü vuruşa 20 ek hasar kat. Her üçlü dizide 14 dayanıklılık geri al."},
 {"Yol Alışkanlığı","Dayanıklılık %20 daha hızlı geri gelir."},
 {"Sessiz Yürüyüş","İlk saldırıya hazırlanırken Primus devriyesi seni 2 saniye geç fark eder."},
 {"İz Sürme","Bölgedeki bitki, parça ve anı kaynaklarını işaretle. Vapora'daki kayıp parçanın izini bul."},
 {"Çevik Adım","Kaçınma %25 daha çabuk yenilenir ve 3 daha az dayanıklılık harcar."},
 {"Yağmacı","Topladığın kaynaklardan bir fazla al. Devriyeyi yenince 2 ek hurda bul."},
 {"Gölge Geçidi","Zamanında kaçındığında 12 kalkan kazan. Koşarken %15 daha hızlı hareket et."},
 {"Çözümleme","Veri +1. Pazar tezgâhındaki defterle ilgili bir ayrıntıyı fark et."},
 {"İlk Yardım","Şifa otu kullanınca 14 ek can kazan."},
 {"Sorgulama","Kayıp parçanın satış defterini incele. Veri +1. Aktarıcı hatlarını otomatik çöz."},
 {"Otacılık","Her çatışma ve Bekçi aşamasında bir şifa otu fazla taşı. Bitki toplarken iki ek lif al."},
 {"Mekanik Bilgi","E ile kaynak dolum süren %20 kısalır. Hücre gerektiren tarifler bir hücre daha az harcar."},
 {"Bilge","Taktik Mod Sinyal tüketimi %25 azalır. Çözdüğün meslek siparişlerinden +2 GXP kazan."}
};
const char*parts[]={"Lif","Hurda","Hücre","Yankı"};
const char*gearTypes[]={"Gövde","Alet","Tılsım"};
const char*gilds[]={"Oba","Vapora","Teknik"};
const char*ranks[]={"Çıraklık","Tedarik","İnce işçilik","Ustalık"};
struct Work {const char*job,*guild,*product,*effect,*client; int slot,a,b;};
const Work crafts[]={
 {"Toprak Okuyucu","Outnodes","Yer-Sub Örgüsü","Azami can","Hasat ambarı",0,0,3},
 {"Ses Taşıyıcı","Outnodes","Bitig Kolyası","Savaş başı kalkan","Masalcı Ekin",2,3,0},
 {"El Ustası","Outnodes","Taş Oymalı Kabza","Yakın vuruş hasarı","Oba nöbetçisi",1,1,0},
 {"Norm Gözlemcisi","Outnodes","Kün Merceği","Güç hasarı","Sarka",2,3,2},
 {"Şifa Veren","Outnodes","Otçu Heybesi","Şifa başına can","Esma",0,0,2},
 {"Gölge Yürüyücü","Outnodes","Kanat Çizmesi","Yürüme ve koşu hızı","Sınır kuryesi",0,0,1},
 {"Denge Tutucu","Vapora","Meclis Mührü","İkna puanı","Vapora Meclisi",2,3,1},
 {"Kervan Tüccarı","Vapora","Kantar Taşı","Alışveriş indirimi","Bakır Kervanı",1,1,3},
 {"Bilgi Simsarı","Vapora","Sır Kapsülü","Savaş başı enerji","Kai Valdimyr",2,2,3},
 {"Protokol Mühendisi","Techmenders","Röle Çekirdeği","Enerji kazanımı","Atölye ustası",1,2,1},
 {"Kapsül Teknisyeni","Techmenders","Çark Zırhı","Hasar azaltma","Çarkhalk",0,1,2},
 {"Yankı Arşivcisi","Obscura","Bellek Prizması","Taktik Sinyal tasarrufu","Gölge arşivi",1,2,0}
};
const int craftScale[]={10,12,3,8,8,6,1,6,9,10,5,10};
const int lifePre[]={0,1,1,2,4,24},lifePrice[]={1,1,1,2,2,3};
const V arbitrator={2.38f,.32f,-4.19f};
const V caches[3][4]={
 {{-2.33,.32,8.86},{3.18,.32,8.31},{-2.66,.32,-3.89},{2.54,.32,-5.8}},
 {{-1.73,.32,9.27},{2.78,.32,6.47},{-2.36,.32,.41},{2.77,.32,-6.72}},
 {{1.99,.32,11.06},{-3.03,.32,12.62},{4.71,.32,6.06},{-5.18,.32,-1.43}}
};
const char*goods[]={"Keten demeti","Metal hurdası","Enerji hücresi","Yankı taşı"};
