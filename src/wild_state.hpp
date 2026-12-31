namespace Grove {
struct Record{
 int magic=715443,visited=4,met=0,bonds=0,wards=0,ritual=0,last=2,waypoint=4,kills=0;
 float seconds=0,next[4]={8,19,13,26},regrow[16]={};
 float emergence[4]={8,19,13,26};
 int silenced[4]={},clears[4]={},gift=0;
 int stock=2,favors=0;
 V location={0,.57,177};float view=0,life=100;
} w;
// Separate extension keeps the older four-site Record byte-for-byte readable.
struct Frontier {
 int magic=140816;
 float next[extraCount],emergence[extraCount];
 int silenced[extraCount]={},clears[extraCount]={};
 Frontier(){for(int j=0;j<extraCount;j++)next[j]=emergence[j]=-1;}
 bool valid()const{
  if(magic!=140816)return false;
  for(int j=0;j<extraCount;j++)if(!std::isfinite(next[j])||!std::isfinite(emergence[j])||
   next[j]<-1||emergence[j]<-1||clears[j]<0||silenced[j]<0||silenced[j]>1)return false;
  return true;
 }
} frontier;
float &nextTime(int i){return i<originalSites?w.next[i]:frontier.next[i-originalSites];}
float &emerged(int i){return i<originalSites?w.emergence[i]:frontier.emergence[i-originalSites];}
int &quieted(int i){return i<originalSites?w.silenced[i]:frontier.silenced[i-originalSites];}
int &clearCount(int i){return i<originalSites?w.clears[i]:frontier.clears[i-originalSites];}
int encounter=-1,talker=0,current=-1,chosen=0;
float autoTime=0,leash=0;
const int timeouts[threatCount]={55,65,80,90,55,65,60,70,34,40,36,38,38,36,40,34};
const char* names[]={"Eren Kün","Yalın","İlter","Tülin","Ayça","Batur"};
const int jobs[]={1,3,2,5,4,0},faces[]={0,3,1,2,4,5};
const int sentry[]={0,2,0,1,3,1};
const char* diversion[]={
 "Taşa başka bir ses bağlayabilirim. Rahipler o sesi izlerken patika bizim olur.",
 "Eski bir Norm darbesiyle yarığın izini silebilirim. Biraz zaman kazanırsın.",
 "Boş bir zırhı patikanın öbür ucuna dikerim. Nöbetçilerin fark etmesi biraz sürer.",
 "İzleri batı sırtına çevirebilirim. Rahipler ayak izlerini takip eder.",
 "Karanfil reçinesi gölgelerin kokunu almasını engeller. Bir tütsülük kaldı.",
 "İzlerini dereye kadar örterim. Peşinden gelenler suya girdiğini sanır."
};
const char* elders[]={
 "Köklerin arasındaki sesi duydun mu? Kuzeybatıda Böri'nin dolaştığı bir açıklık var. Ona elini uzat. Avcını değil, dostunu tanır.",
 "Meşelerin ardına kulak ver. Taşlar çınlamadan dört nefes önce yola çıkarsan rahipleri arkadan dolaşabilirsin. Benim işim işaretleri okumak.",
 "Demire bir kez, kabzaya üç kez bak. Elinle kılıç arasındaki son söz kabzanındır. Kır At'ı gördüysen ayağına dolanan ipi de görmüşsündür.",
 "Batı sırtı iki sunağı da görür. Düşmanın arasından geçmek zorunda değilsin. Orman seni saklar, fakat ayak sesini saklamaz.",
 "Kara Duvar'ın yarıklarından çıkanlar önce gölgelerini gönderir. Mor halka belirirse dışına çık. Şifa otunu yanında taşı.",
 "Kökler, üç obanın altından geçip aynı gövdede buluşur. Üç kadim cana dokunup Ulu Kök'e gidersen ağacın sesini duyarsın."
};
const char* animalLore[]={
 "Böri sürünün izini arıyor. Avucunu koklayıp başını eğiyor. Omzundan bileğine mavi bir ışık akıyor.",
 "Kır At'ın yelesine bakır bir tel dolanmış. Elini yaklaştırınca başını sana doğru çeviriyor.",
 "Kartal tam tepende bir tur atıp dala konuyor. Pençesinden bıraktığı tüye iki yarığın yeri işlenmiş."
};
const char* boons[]={"Sürü bağı    /    Savaş başında 18 kalkan","Özgür koşu    /    Hareket hızı +%20","Tengri'nin Gözü    /    Kaynakları uzaktan gör"};
const char* routeName[]={"Norm","Künbit","Omnis"};
int campAt(V p){if(field())return -1;for(int i=0;i<3;i++)if(dist(p,camps[i])<10.65)return i;return -1;}
bool active(int i){return nextTime(i)>=0&&emerged(i)>=0&&w.seconds>=nextTime(i)&&w.seconds>=emerged(i);}
float left(int i){return nextTime(i)<0?0:mx(0,nextTime(i)-w.seconds);}
bool dormant(int i){return i>=originalSites&&emerged(i)<0&&nextTime(i)<0;}
float detection(int i);
int bits(int v){return __builtin_popcount(unsigned(v));}
constexpr int mapCount=12+extraCount;
V goal(int i){return i<3?camps[i]:i<6?nest[i-3]:i<10?lair[i-6]:i==11?fracture:i>=12?lair[originalSites+i-12]:shrine;}
const char* title(int i){return i<3?campName[i]:i<6?beast[i-3]:i<10?site[i-6]:i==11?"Kara Duvar":i>=12?site[originalSites+i-12]:"Ulu Kök";}
V beastPos(int i){
 float a=w.seconds*(i==0?.37f:i==1?.246f:.51f);
 V p=nest[i]+flat(a)*(i==2?1.9f:2.32f);
 return floor(p);
}
V patrol(int i,int j){
 float age=mx(0,w.seconds-emerged(i));
 float a=age*(i<originalSites?.58f:.27f)+i*2+j*PI;
 V orbit=flat(a)*(i<originalSites?(j==0?2.48f:3.74f):(j==0?4.55f:6.15f));
 if(!shade(i)&&j==0)orbit.x*=.56f;
 if(i>=8){orbit.x=-fabsf(orbit.x)*1.08f;orbit.z*=1.18f;}
 V dst=floor(lair[i]+orbit);
 V start=portal(i)+(shade(i)?-X*.33+Z*(j?1:-1):X*(j?1:-1));
 V p=floor(mix(start,dst,fade(age/(i<originalSites?3.57f:4.8f))));
 // Keep actors within the playable side and out of solid geometry.
 if(pass(p))return p;
 if(i>=8){for(float step:{.24f,.48f,.72f}){V q=floor(mix(p,lair[i],step));if(pass(q))return q;}}
 return pass(dst)?dst:floor(lair[i]);
}
int near(V p){
 if(field()){for(int i=0;i<6;i++)if(dist(p,port[i])<2.55)return 40+i;return -1;}
 if(dist(p,fracture)<3.2)return 90;
 for(int i=0;i<6;i++)if(dist(p,obelisk[i])<2.42)return 50+i;
 for(int i=0;i<6;i++)if(dist(p,master(i))<2.31)return i;
 for(int i=0;i<3;i++)if(dist(p,fire(i))<2.62)return 6+i;
 for(int i=0;i<3;i++)if(dist(p,beastPos(i))<3.12||dist(p,nest[i])<2.4)return 9+i;
 if(dist(p,shrine)<5.3)return 12;
 for(int i=0;i<originalSites;i++)if(!active(i)&&dist(p,portal(i))<3.4)return 13+i;
 for(int i=originalSites;i<threatCount;i++)if(!active(i)&&dist(p,portal(i))<3.4)return 100+i-originalSites;
 for(int i=0;i<16;i++)if(w.regrow[i]<=w.seconds&&dist(p,caches[i])<1.92)return 20+i;
 return -1;
}
const char* promptText(int k){
 static char s[144];if(k<0)return nullptr;
 if(k>=100&&k<100+extraCount)return "Yankıyı sustur   /   Dalgayı geciktir";
 if(k==90)return "Kara Duvar   /   Yarığı dinle";
 if(k>=50)return "Yol taşı   /   İşareti oku";
 if(k>=40)return carrier[k-40];
 if(k<6)snprintf(s,sizeof(s),"%s   /   %s",names[k],crafts[jobs[k]].job);
 else if(k<9)return "Oba ateşi   /   Dinlen veya yolculuk et";
 else if(k<12)snprintf(s,sizeof(s),"%s   /   %s",beast[k-9],(w.bonds>>(k-9)&1)?"Bağı dinle":"Yaklaş");
 else if(k==12)return "Ulu Kök   /   Üç canın sesi";
 else if(k<17)return "Taşı sustur   /   Düşmanları 45 sn geciktir";
 else snprintf(s,sizeof(s),"%s   /   Topla",parts[(k-20)%4]);
 return s;
}
void begin(bool resume);
void resolve(int code,int choice);
void use(int k);
void pulse(float dt);
void leave(int outcome);
void clean();
void hud();
}
