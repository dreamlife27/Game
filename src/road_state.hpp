// The V7 memory prefix stays intact. The V8 quest state is serialized separately.
namespace Road {
enum Step {OFF,LESSON,POOL,ECHO,LISTEN,PRICE_N,ELDER,WOMAN,CHILD,NYRA,PRICE_K,VERENA,OFFER,UPLINK,MEMORY,QUESTIONS,SELF,PRICE_O,
 GATE,INVITE,AUDIENCE,CROSSING,CIRCLE,PROOF,REPORT,END,NORTH,VENT,WORKER,SARKA,HUNT,PORT,WAIT,SOUND,RESIST,CITY,IMAGE,GLASS,FORK,FOREST,BACK,DONE,LETTERS,WING,COGS,VOTE,SORTIE,TRIAL1,TRIAL2,OATH,VOICE,GRID,FILEZERO,CODA};
struct State {
 int magic=803159,step=OFF,forest=0,sub=0,visits=0,echo=0,loss=0,practices=0,days=0,control=0,temp=0;
 int saved=0,child=0,healer=0,cogs=0,nyra=0,contract=0,mods[8]={},offered=-1,ritual=0;
 int syn=0,faith=0,doubt=0,belief=0,profiles=0,questions=0,self=0,overrideChoice=0;
 int cost=0,guest=0,invite=0,motive=0,young=0,side=0,primusWatch=0,tension=0,wing=0;
 int pieces=0,round=0,pair=0,roll=-1,kun=50,initial=0,first=0,choice=0,agreement=0;
 float silence=0,view=0; V place={0,.323,10};
} s;
#include "fault_state.hpp"
#include "pact.hpp"
bool shortcut=false;
float elapsedSave=0;
int area(){
 switch(s.step){
 case LETTERS:return 14;
 case WING:return 8;
 case COGS:return 6;
 case VOTE:return 15;
 case SORTIE:return 13;
 case TRIAL1:return !route()?14:route()==1?10:6;
 case TRIAL2:return !route()?5:route()==1?8:7;
 case OATH:return !route()?14:route()==1?10:11;
 case VOICE:return 4;
 case GRID:case FILEZERO:case CODA:return 19;
 case NORTH:case VENT:case WORKER:return 13;
 case SARKA:case HUNT:case WAIT:case BACK:case DONE:return 14;
 case PORT:return 15;
 case SOUND:case RESIST:case CITY:return 16;
 case IMAGE:case GLASS:case FORK:return 17;
 case FOREST:return 18;
 case POOL:case ECHO:return 4;
 case LISTEN:return 5;
 case ELDER:case WOMAN:case CHILD:return 6;
 case MEMORY:case QUESTIONS:case SELF:return 7;
 case PROOF:return 9;
 case PRICE_N:case PRICE_K:case NYRA:return 10;
 case VERENA:case OFFER:case UPLINK:case PRICE_O:return 11;
 default:return 8;
 }
}
const char* location(){
 switch(zone){
 case 20:return "KARA YOLU / SINIR DENETİMİ";
 case 19:return "VERAXIS    /    SIFIR ARŞİVİ";
 case 13:return "FERRUM NEX    /    KUZEY KAPISI";
 case 14:return "FERRUM NEX    /    DERİN KATMAN";
 case 15:return "VAPORA    /    DOĞU KAPISI";
 case 16:return "I    /    SES KIRILMASI";
 case 17:return "II    /    KAYIP ŞEHİR";
 case 18:return "III    /    NORM ORMANI";
 case 4:return "OUTNODES    /    BATI HAVZASI";
 case 5:return "VARDÜN    /    RÜZGÂR SIRTI";
 case 6:return "NODE SECTOR    /    ALT GEÇİT";
 case 7:return "OMNİS    /    DERİN ARŞİV";
 case 8:return "LUXORA    /    TAPINAK AVLUSU";
 case 9:return "FERRUM NEX    /    GECE VARDİYASI";
 case 10:return "OUTNODES    /    SINIR KAMPI";
 default:return "LUXORA    /    ENTEGRASYON MERKEZİ";
 }
}
const V whisper={-7.4f,.323f,-1.9f},basin={0,.323f,-3},lectern={-4.65f,.323f,-7.2f},door={0,.323f,-10.7f};
V target(int n){
 switch(n){
 case POOL:return basin;
 case ECHO:return basin-Z*2.04f;
 case LISTEN:return {0,.323,-3.3};
 case PRICE_N:return {2.62,.323,-2};
 case NYRA:case PRICE_K:return {-1.1,.323,-4};
 case ELDER:return {-4.66,.323,5};
 case WOMAN:return {4.66,.323,-.22};
 case CHILD:return {-4.66,.323,-6.25};
 case VERENA:case AUDIENCE:return lectern;
 case OFFER:return {2.71,.323,-3.1};
 case UPLINK:case PRICE_O:return {4.83,.323,3.9};
 case MEMORY:return {-4.3,.323,4.3};
 case QUESTIONS:return {4.29,.323,-1.1};
 case SELF:return {0,.323,-8};
 case GATE:return {.1,.323,5.3};
 case INVITE:return {-3.5,.323,.53};
 case CIRCLE:case REPORT:return {7.14,.323,-6.86};
 case PROOF:return s.pieces<3?V{s.pieces==1?4.3f:-4.3f,.323f,5.5f-s.pieces*6.f}:door;
 default:return door;
 }
}
V focus(){
 if(s.step>DONE)switch(s.step){
 case LETTERS:return desk;
 case WING:return target(CIRCLE);
 case COGS:return {-3.5,.323,-6.25};
 case VOTE:return jack;
 case SORTIE:return door;
 case TRIAL1:return !route()?desk:route()==1?target(NYRA):V{3.5,.323,-1};
 case TRIAL2:return !route()?target(LISTEN):route()==1?lectern:target(QUESTIONS);
 case OATH:return !route()?desk:route()==1?target(PRICE_N):target(UPLINK);
 case VOICE:return basin;
 case GRID:return relays[std::min(2,pact.picks)];
 default:return relays[2];}
 return s.step>END?newFocus():target(s.step);}
const char *name(){
 if(s.step>DONE)return actName();
 const char* names[]={"","İlk eğitim","Norm Havuzu","Yankı","Rüzgâr Sırtı","Yolcu","Yaşlı adam","Genç kadın","Çocuk","Nyra 'Esh","Künmelek","Verena Lux","Bellek Sunumu","Bağlantı","Durgun profiller","4.847 soru","Kendi kaydın","Karar terminali","Primus memuru","Synaptik elçi","Verena Lux","Kuzey geçidi","Genç Kanat","Kayıt masası","Genç Kanat","Kuzey geçidi"};
 return s.step>END?nextName():names[s.step];
}
const char* title(){
 if(s.step>DONE)return actTitle();
 int k=s.step;
 if(k>END)return nextTitle();
 if(k==POOL||k==ECHO)return "NYG-02    NORM HAVUZU";
 if(k==LISTEN)return "NYG-03    TENGRİ'NİN SESİ";
 if(k>=ELDER&&k<=CHILD)return "KYG-02    UMAY'IN KORUCULARI";
 if(k==NYRA)return "KYG-03    NODR SECTER'İN SORUSU";
 if(k>=VERENA&&k<=UPLINK)return "OYG-02    VERİ RAHİBİ";
 if(k>=MEMORY&&k<=SELF)return "OYG-03    OMNİS'İN İÇİ";
 if(k==PRICE_N||k==PRICE_K||k==PRICE_O)return "AHG-05    İLK BEDELİ";
 if(k>=CIRCLE&&k<=REPORT)return "YG-03    GENÇ KANAT";
 return k==END?"AHG-06    LUXORA  /  TAMAMLANDI":"AHG-06    LUXORA";
}
const char* guide(){
 if(s.step>DONE)return actHint();
 if(s.step>END)return nextGuide();
 switch(s.step){
 case POOL:return "Amber halkanın merkezine gir.";
 case ECHO:return "Havuzdaki yabancıya yaklaş.";
 case LISTEN:return "Eğitmenin yanında sessizce bekle.";
 case PRICE_N:return "Yolcu gözlerindeki izi gördü.";
 case ELDER:return "İlk hastada Su işaretini kullan.";
 case WOMAN:return "Su ve Ot'u art arda üç kez işle.";
 case CHILD:return "Son yatağa git, risk sana ait.";
 case NYRA:return "Nyra'nın sorusunu yanıtla.";
 case PRICE_K:return "Fedakârlık için Künmelek'e git.";
 case VERENA:return "Verena'yı tapınak katında bul.";
 case OFFER:return "Bellek Sunumu'na karar ver.";
 case UPLINK:return "Erozyon 30 olana kadar bağlan.";
 case MEMORY:return "Beyaz arşivde bir profil aç.";
 case QUESTIONS:return "Sorular dizisini incele.";
 case SELF:return "Adını taşıyan kaydı bul.";
 case PRICE_O:return "Omnis'e kararını bildir.";
 case GATE:return "Kapıda kaydını yaptır.";
 case INVITE:return "Tapınak elçisi seni bekliyor.";
 case AUDIENCE:return "Tapınağın solunda Verena'yı bul.";
 case CROSSING:return s.young?"Kuzey geçidine git.":"Gençle konuş veya geçide git.";
 case CIRCLE:return "Sağ koridorda lideri dinle.";
 case PROOF:return "Üç kayıt masasındaki izleri eşleştir.";
 case REPORT:return "Kopyayı Genç Kanat'a ulaştır.";
 default:return "Geçitte E ile Ferrum Nex'e git.";
 }
}
bool canWhisper(){return s.step<=END&&zone==8&&s.guest&&s.invite&&!s.young&&s.step!=END;}
bool npc(){int k=s.step;
 if(k>DONE)return k==LETTERS||k==WING||k==COGS||k==VOTE||(k>=TRIAL1&&k<=OATH&&route()!=2);
 if(k>END)return (k==NORTH&&Grove::dist(hero,secret)>=2.32)||k==WORKER||k==SARKA||k==BACK||k==DONE||
   (k==HUNT&&stationIndex()==ASK)||(k==PORT&&stationIndex()==BUY);
 return k==LISTEN||k==PRICE_N||k==NYRA||k==PRICE_K||k==VERENA||k==GATE||k==INVITE||k==AUDIENCE||k==CIRCLE||k==REPORT||k==ELDER||k==WOMAN;}
bool pass(V p){
 if(fabsf(p.x)>8.45||p.z>12.5||p.z<(zone==16?-90.5f:-11.7f))return false;
 auto near=[&](V q,float d){return Grove::dist(p,q)<d;};
 if(zone==13&&(near(operatorPos,.62)||near(workerPos,.62)||near(secret,.53)))return false;
 if(zone==14&&(near(console,.8)||near(cabinet,.8)||near(desk,.59)||near(shuttle,.77)))return false;
 if(zone==15&&(near(jack,.58)||near(shade,.54)))return false;
 if(zone==13&&fabsf(p.x+6.8)<1.46&&fabsf(p.z+9.34)<.58)return false;
 if(zone==17&&fabsf(fabsf(p.x)-7.54)<1.04&&fabsf(p.z-3.9)<1.29)return false;
 if(zone==18&&Grove::dist(p,ringPos)>3.85&&Grove::dist(p,ringPos)<5.55&&p.z<ringPos.z+2.97f)return false;
 if(zone==17&&s.step==IMAGE&&near(echoPos,.58))return false;
 if(zone==8||zone==11){
  if(near(lectern,.67f))return false;
  if(zone==8&&(near(target(GATE),.67)||near(target(INVITE),.57)||near(whisper,.52)||near(target(CIRCLE),.54)))return false;
  if(zone==11&&(near(target(OFFER),.68)||near(target(UPLINK),.69)))return false;
 }
 if(zone==6||zone==7)for(int k=0;k<3;k++)if(near(target((zone==6?ELDER:MEMORY)+k),.78))return false;
 if(zone==9)for(int i=0;i<3;i++)if(near({i==1?4.3f:-4.3f,0,5.5f-6*i},.72f))return false;
 if(npc()&&near(focus(),.56))return false;
 if(zone==10&&near({.4,.323,1.5},1.06))return false;
 return true;
}
int hit(){
 if(canWhisper()&&Grove::dist(hero,whisper)<2.26)return 72;
 return Grove::dist(hero,focus())<(s.step==POOL?1.68f:2.32f)?71:-1;
}
void travel();
void restore();
void initial();
void enter(int k,bool force);
void start();
void tick(float dt);
void interact();

void apply(int old,int option);
void savePosition();
}
