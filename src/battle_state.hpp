// One loadout per path. Order: 1, 2, 3 (spends the pool), R.
struct Power {const char *name,*text;int cost;float cooldown;};
const Power kit[3][4]={
 {{"Norm Görüsü","Zayıf noktayı 7 sn gösterir. Vuruşların %35 güçlenir.",12,7},
  {"Norm Zırhı","6 sn içinde 48 hasar emer. Ağır darbe %60 güçlenir. Çapa -0,3.",48,9},
  {"Serbest Akış","Tüm Akım ile 9 m içinde patlama. Saçılma yönü değişir. Çapa -2.",70,13},
  {"Norm Dalgası","8 m içinde itme ve sersemletme. Hafif darbe ardından %40 ek hasar. Çapa -0,5.",32,2.4}},
 {{"Tek Sembol","Taş kalkan verir, Ok hasar verir. Sırayla işlenir. İkinci farklı işaret ek hasar verir.",12,1.4},
  {"Kombinasyon","Taş ve Ok birleşir. Önce Tek Sembol işle, yoksa kalkan kazanamazsın ve 6 can kaybedersin.",30,4},
  {"Derin Sembol","Tüm Kün ile ağır hasar ve kalıcı zayıflık. Yolculuk boyunca azami can -3, toplam en çok -18.",70,14},
  {"Kanal Kilidi","Düşmanın saldırısını duraklatır ve kalkan verir. Kaçınma ardından kilit uzar.",42,5}},
 {{"Tarama","Canı ve açığı gösterir. 7 sn boyunca %35 ek hasar. İki hedefte ilk darbe daha güçlü.",10,6},
  {"Protokol Kilidi","Hedefi dondurur. Taranmış hedef bir sonraki darbeye karşı koruma verir.",45,6},
  {"Veri Silah","Tüm Veri ile zayıf Primus'u siler. Bekçi'nin geçerli yankısına ağır hasar verir. Kayda geçer.",70,14},
  {"Sistem Hack","Bir Omnis rölesine el koyar. 6 sn otomatik ateş. İlk vuruşta hedef kısa süre donar.",30,8}}
};
const char *bindKey[]={"1","2","3","R"};
const char *trials[]={"","Zaman çarpıtması","Kimlik sorgusu","Silinme tehdidi"};
const char *questions[]={"","İçeride ne arıyorsun?","Ne bırakmaya hazırsın?","Geri dönemezsen ne olur?"};
const char *responses[3][4]={{"Norm'u anlamak.","Bilgi.","Gerçeği.","Bilmiyorum."},{"Güvende olma hissini.","Kontrolü.","Sistem güvencesini.","Bilmiyorum."},{"Norm beni taşır.","Bilgi kalır.","Sistem devam eder.","Bilmiyorum."}};
const char *advice[]={"","İlk darbe bugüne, ikincisi geçmişe iner. İki halkanın da dışına çık.","Altın mühre git ve E ile adını geri al. Kalkanı indirip Bekçi'ye saldır.","Halkayı Space ile aş. Silinme hazırlanırken yakından ağır darbe ile kes."};
const V phaseColor[]={{},{.045,2.4,2.92},{3.9,1.56,.123},{4.17,.069,.47}};
struct Effects {
 float cd[4]={},focus=0,armor=0,absorb=0,relay=0,nextShot=0,beam=0,prime=0,
 shield=0,recharge=0,quick=0,dodged=0,sigil=0,burst=0,injury=0;
 int fx=-1,sequence=0,device=0;
 bool doubleScan=false;
 V destination={};
} skill;
struct Trial {
 int pattern=0,round=0,loss=0,rune=0;
 float time=0,wait=0,clock=0,limit=0,pulse=0,wall=0,shock=0,shockTime=0,
 blast=0,age=0,spawn=0,echo=0;
 V now={},past={},trail[60]={},source={},center={},last={};
 int index=0;
 bool hit=false,seal=false,exposed=false;
} fight;
const V links[]={{-2.57f,0,3.86f},{0,0,1.61f},{2.57f,0,3.86f}};
const V relays[]={{-3.67f,2.41f,6.4f},{3.83f,2.41f,1.3f}};
bool arena=false,book=false,showBones=false;
bool boss(){return story.stage==6&&story.phase>0;}
bool testimony(){return page==27;}
bool honest(){return (story.answers&63)==63;}
float healthFor(int phase){return phase==1?332:phase==2?380:455;}
int slotFor(int a){return a==3?3:a-5;}
void startTrial(int phase);
void verdict(int response);
void invokeSeal();
void practice();
void usePower(int k,int id);
void tickEffects(float dt);
void trialAI(float dt);
