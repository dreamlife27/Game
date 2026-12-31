// Additive V18 extension; original V17 binary inventory layout stays intact.
namespace Relic {
struct Legacy{const char*name,*effect;int recipe,site;V color;};
const Legacy legacy[]={
 {"Tengri'nin Gazabı","Her üç isabette +18 yıldırım gücü.",11,4,{3.6f,1.8f,.22f}},
 {"Sıfırın Dişi","İsabet: 6 can şifa, 3 sn bekleme.",15,13,{1.8f,.28f,3.5f}},
 {"Omnis'in Gözü","Ağır isabet: +16 hasar ve 8 enerji, 4 sn.",21,9,{.10f,2.9f,2.5f}},
 {"Üç Canın Nefesi","İsabet: yakındaki ikinci hedefe 14 hasar, 4 sn.",23,3,{.31f,2.65f,1.05f}},
 {"Ulu Kök'ün Kabuğu","+18 can; cana darbe: +12 kalkan, 10 sn.",25,1,{.35f,2.2f,.72f}},
 {"Kayıp Rahibin Vizörü","+12% güç hasarı, +8% enerji kazanımı.",36,6,{.18f,1.5f,3.4f}},
 {"Kara Hiçlik Halkası","+6% direnç; isabet: +5 kalkan, 5 sn.",51,11,{1.35f,.22f,3.0f}},
 {"Duvarın Kalbi","+15 can, +7% nefes; darbe: +10 enerji, 8 sn.",72,15,{3.2f,.36f,.17f}}
};
constexpr int relics=sizeof(legacy)/sizeof(legacy[0]);
struct Sigil{const char*name,*effect;V color;int rank,material,amount,cost;};
const Sigil sigil[]={
 {"Alaz mührü","Her isabette +7 ek hasar.",{3.5f,.47f,.12f},1,15,2,8},
 {"Su damgası","İsabet: 5 can, 4 sn bekleme.",{.10f,1.65f,3.5f},1,18,2,8},
 {"Dağ bağı","İsabet: +7 kalkan, 5 sn bekleme.",{3.1f,1.7f,.24f},1,14,2,9},
 {"Kün iletkeni","İsabet: +6 enerji, 3 sn bekleme.",{.09f,2.75f,1.65f},2,16,2,12},
 {"Bozkurt izi","İsabet: +9 nefes, 3 sn bekleme.",{1.35f,1.8f,.46f},1,13,2,9},
 {"Boşluk düğümü","İsabet: 0,65 sn sersemletme, 6 sn (bekçi hariç).",{1.9f,.29f,3.5f},3,19,1,18}
};
constexpr int seals=sizeof(sigil)/sizeof(sigil[0]),lots=6;
struct Cargo{int item=-1,n=0,dest=-1,eta=0;};
struct Lot{int code=-1,condition=0,ask=0;};
struct Town{int treasury=90,gathered=0,refined=0,consumed=0,sent=0,received=0,orders=0;int demand=-1,amount=0,ready=0;Cargo cargo;Lot used[lots];};
struct State{
 int magic=180428,earned[relics]={},socket[Artisan::count][3][2]={};Town town[9];
 bool valid(const Artisan::State&a)const{
  if(magic!=180428)return false;
  for(int k=0;k<relics;k++)if(earned[k]<0||earned[k]>1||(earned[k]&&!a.inventory[legacy[k].recipe][2]))return false;
  for(int i=0;i<Artisan::count;i++)for(int q=0;q<3;q++){const auto&x=socket[i][q];for(int k=0;k<2;k++)if(x[k]<0||x[k]>seals||(x[k]&&(!a.inventory[i][q]||Artisan::recipes[i].slot!=0||q<k+1)))return false;if(x[0]&&x[0]==x[1])return false;}
  for(int t=0;t<9;t++){auto &v=town[t];auto&c=v.cargo;
   if(v.treasury<0||v.treasury>240||v.gathered<0||v.refined<0||v.consumed<0||v.sent<0||v.received<0||v.orders<0)return false;
   if(v.demand< -1||v.demand>=7||v.amount<0||v.amount>4||v.ready<0||v.ready>100000010||(v.demand<0)!=(v.amount==0))return false;
   if(c.item< -1||c.item>=12||c.n<0||c.n>4||c.dest< -1||c.dest>=9||c.dest==t||c.eta<0||c.eta>100000010)return false;
   if(c.item<0?(c.n||c.dest!=-1):(c.n<1||c.dest<0))return false;
   for(auto &l:v.used){if(l.code< -1||l.code>=Artisan::count*3||l.condition<0||l.condition>100||l.ask<0||l.ask>99)return false;if(l.code>=0&&(Artisan::recipes[l.code/3].kind!=1||l.ask<1))return false;}
  }return true;
 }
} s;
int relicFor(int i){for(int k=0;k<relics;k++)if(legacy[k].recipe==i)return k;return -1;}
bool legendary(int i,int q){int k=relicFor(i);return q==2&&k>=0&&s.earned[k];}
const char* title(int i,int q){int k=relicFor(i);return q==2&&k>=0&&s.earned[k]?legacy[k].name:Artisan::recipes[i].name;}
bool equippedRelic(int k){int r=legacy[k].recipe,slot=Artisan::recipes[r].slot,c=Artisan::code(r,2);return s.earned[k]&&((Artisan::s.worn[slot]==c&&Artisan::matches(slot,c))||(slot==6&&Artisan::s.worn[7]==c&&Artisan::matches(7,c)));}
int activeWeapon(int k){int n=Artisan::s.worn[0];return Artisan::matches(0,n)?s.socket[n/3][n%3][k]-1:-1;}
float passive(int e){
 using namespace Artisan;float v=0;
 if(equippedRelic(4)&&e==CAN)v+=18;
 if(equippedRelic(5)){if(e==GUC)v+=12;if(e==ENERJI)v+=8;}
 if(equippedRelic(6)&&e==ZIRH)v+=6;
 if(equippedRelic(7)){if(e==CAN)v+=15;if(e==NEFES)v+=7;}
 return v;
}
float cd[seals]={},relicCD[relics]={};int thunder=0;
int sub=0,socketChoice=0;
struct Work{int mode=0,id=0,choice=0,kind=0,town=-1;float time=0,duration=0,pulse=0;V pos={};float savedYaw=0,savedPitch=0;int savedCam=0;};
Work work;
void resetRuntime(){work=Work{};std::fill(cd,cd+seals,0);std::fill(relicCD,relicCD+relics,0);thunder=0;sub=socketChoice=0;}
void tick(float dt){for(float &x:cd)x=mx(0,x-dt);for(float &x:relicCD)x=mx(0,x-dt);}
void key(int);
std::vector<int> listed();
bool begin(int,int,int);
void advance(float);
void cancel(bool);
bool allowedSale(int,int);
bool storeUsed(int,int,int,int);
}
