// v9 keeps the older memory and mission layouts intact.
namespace Kit {
struct Outfit{const char* name;const char* effect;V body,plate,braid,mantle;int price;};
const Outfit coats[]={
 {"Kızıl kam keçesi","Kök boyalı yün, kürk yaka ve bakır ayna.",{.244,.026,.016},{1.09,.67,.31},{1.49,1.08,.63},{1,1,1},0},
 {"Kemik bağları","Kök +3, Sinyal -1. Kök 10 ile sınırlı.",{.158,.074,.032},{1.91,1.83,1.43},{1.54,1.31,1.03},{.33,.22,.137},26},
 {"Vapora tozu","Hafif seyyah ceketi. Koşu hızı +%13.",{.141,.298,.271},{1.08,.94,.64},{1.89,1.39,.512},{.055,.28,.29},0},
 {"Synaptik sırması","Luxora dokuması. Güç hasarı için Akım +1.",{.163,.023,.31},{1.68,1.22,.57},{1.68,1.19,.47},{.181,.048,.324},22},
 {"Obscura örtüsü","Gölge +1. Vardün'de algılanma uzaklığı -2 m.",{.013,.023,.039},{.46,.613,.74},{.61,1.06,1.27},{.022,.038,.065},28}
};
struct Arm{const char* name;const char* effect;float size,reach,tempo;int hit,price;};
const Arm arms[]={
 {"Oba palası","Kavisli tek ağız. Dengeli kesiş.",1.08,2.62,1,0,0},
 {"Ferrum baltası","Döküm baş. Yukarıdan ağır darbe.",.96,2.42,1.22,8,22},
 {"Obscura kaması","Yakın mesafe. Hızlı ters kesiş.",.61,2.08,.71,-3,0},
 {"Taş uçlu kargı","İki el. Dar açıda uzun saplama.",1.64,3.41,1.09,2,24},
 {"Yankı Atıcısı","Hafif enerji tabancası; nefesle beslenen seri atış.",.54,12.5,.73,4,24},
 {"Kün Tüfeği","Hücreli nabız tüfeği; ağır atış hedefi sersemletir.",1.04,19,1.30,13,46},
 {"Kam Asası","Ruh kıvılcımı; ağır atış alan etkisi, Kün/Akım/Veri harcar.",1.41,13,1.17,8,35}
};
struct Glyph{const char* name;const char* effect;V glow;int price;};
const Glyph signs[]={
 {"Yalın çelik","İşleme yok. İlave bedel yok.",{.95,.67,.32},0},
 {"Su","Yarayı kapatır. +12 can.",{.047,1.42,3.67},0},
 {"Dağ","Taş bariyer. +16 kalkan.",{3.04,1.68,.245},0},
 {"Kök","Akışı dengeler. Basınç -9.",{.024,2.75,1.41},8},
 {"Su + Ot","+26 can. İki işaret, +4 basınç.",{.46,2.65,.23},16},
 {"Ok","Tek hedefe +18 hasar. 4 nefes harcar.",{2.92,.29,.067},12},
 {"Böri","Yakındaki diğer düşmana 19 hasar. 6 nefes harcar.",{1.64,.47,3.47},18}
};
struct Bag {
 int magic=908155,wear[3]={0,0,0},own[3]={5,5,7};
 bool valid()const{
  if(magic!=908155)return false;
  for(int n=0;n<3;n++)if(wear[n]<0||wear[n]>=(n==0?7:n==1?5:7)||!(own[n]>>wear[n]&1))return false;
  return true;
 }
} bag;
int tab=0,row=0;
bool open=false;
V point={};
float lock=0,burst=0,draw=0,run=0,gesture=0;
int size(){return tab==0?7:tab==1?5:7;}
int price(int n){return tab==0?arms[n].price:tab==1?coats[n].price:signs[n].price;}
bool owned(int n){return bag.own[tab]>>n&1;}
const char* name(int n){return tab==0?arms[n].name:tab==1?coats[n].name:signs[n].name;}
const char* hint(){return tab==0?arms[row].effect:tab==1?coats[row].effect:signs[row].effect;}
int shown(int n){return open&&n==tab?row:bag.wear[n];}
int weapon(){return shown(0);}
bool ranged(int w){return w>=4&&w<7;}
int coat(){return shown(1);}
int sign(){return shown(2);}
int buff(int k){
 int c=bag.wear[1];
 if(c==1)return k==ROOT?3:k==REFLEXES?-1:0;
 return (c==3&&k==CURRENT)||(c==4&&k==CHARM);
}
void clearMotion(){lock=burst=draw=run=gesture=0;}
void key(int code);
}
