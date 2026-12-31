// V17 original crafting catalogue. Stable indices are part of the save format.
namespace Artisan {
constexpr int materialCount=20,extraMaterials=16,slots=12,professions=6,qualities=3;
enum Effect {CAN,ZIRH,HASAR,GUC,TEMPO,ENERJI,NEFES,HIZ,SIFA,GANIMET,KALKAN,PAZAR,effectCount};
const char* materialNames[]={"Lif","Hurda","Hücre","Yankı","Reçine","Bozkır postu","Bakır cevheri","Obsidyen","Ruh tuzu","Kün kristali","Biyotel","Gölge özü","Kün dokuması","İşlenmiş deri","Bakır-çelik","Obsidyen camı","Kün devresi","Ruh mührü","Şifa özütü","Kara çekirdek"};
const char* skillNames[]={"Arıtma","Silahçılık","Zırh ve terzilik","Kuyumculuk","Simya","Siber zanaat"};
const char* skillShort[]={"Arıtma","Silah","Zırh","Takı","Simya","Siber"};
const char* rankNames[]={"Çırak","Kalfa","Usta","Başusta"};
const char* gradeNames[]={"Sade","İnce","Ustalık"};
const char* slotNames[]={"Silah","Gövde","Başlık","Eldiven","Bacak","Çizme","Yüzük I","Yüzük II","Kolye","Kemer","Tılsım","İmplant"};
const char* effectNames[]={"Azami can","Hasar direnci %","Silah hasarı","Güç hasarı %","Tempo %","Enerji kazanımı %","Nefes yenileme %","Hareket hızı %","Şifa canı","Ek ganimet %","Savaş başı kalkan","Pazar indirimi %"};
struct Ingredient{int mat,qty;};
struct Stat{int effect,value;};
struct Recipe{const char*name,*desc;int prof,rank,kind,slot,base,output,qty;Ingredient in[4];Stat effect[2];};
const Recipe recipes[]={
 {"Kün dokuması","Lif ve reçineyi su geçirmez rünlü kumaşa dönüştür.",0,0,0,-1,-1,12,2, {{0,3},{4,1},{-1,0},{-1,0}}, {{-1,0},{-1,0}}},
 {"İşlenmiş bozkır derisi","Postu lif ve reçineyle sertleştir.",0,0,0,-1,-1,13,2, {{5,2},{0,1},{4,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Bakır-çelik alaşımı","Hurdadan ve bakır cevherinden dayanıklı külçe.",0,0,0,-1,-1,14,2, {{1,2},{6,2},{2,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Obsidyen camı","Keskin kara cam, yüzük ve bıçak çekirdeği.",0,1,0,-1,-1,15,2, {{7,2},{8,1},{2,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Kün devresi","Biyotel ve kristalle enerji ileten devre.",0,1,0,-1,-1,16,2, {{10,2},{9,1},{2,2},{-1,0}}, {{-1,0},{-1,0}}},
 {"Ruh mührü","Tuz, yankı ve kristali ritüel diske bağla.",0,1,0,-1,-1,17,2, {{8,2},{3,2},{9,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Şifa özütü","Ot reçinesini ruh tuzuyla arıt.",0,0,0,-1,-1,18,2, {{4,2},{0,2},{8,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Kara çekirdek","Gölge özünü kararlı bir çekirdeğe hapset.",0,2,0,-1,-1,19,1, {{11,2},{16,1},{17,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Hurda ayrıştırma","Alaşımı yeniden kullanılabilir hurdaya ayır.",0,0,0,-1,-1,1,3, {{14,1},{-1,0},{-1,0},{-1,0}}, {{-1,0},{-1,0}}},
 {"Ruh tuzu damıtımı","Yankı ve şifa özünden ruh tuzu çıkar.",0,1,0,-1,-1,8,2, {{3,2},{18,1},{-1,0},{-1,0}}, {{-1,0},{-1,0}}},
 {"Bozkır dişi palası","Bakır ağızlı hafif av palası.",1,0,1,0,0,-1,1, {{1,3},{6,2},{13,1},{-1,0}}, {{2,5},{6,4}}},
 {"Tengri'nin yıldırımı","Ruh damarlı ustalık palası.",1,3,1,0,0,-1,1, {{14,3},{17,2},{19,1},{3,3}}, {{2,12},{4,8}}},
 {"Demirci çekici baltası","Ağır bakır baş, sağlam post tutamak.",1,0,1,0,1,-1,1, {{1,4},{6,2},{5,1},{-1,0}}, {{2,7},{10,5}}},
 {"Ferrum nabız baltası","Hücre destekli vuruş.",1,2,1,0,1,-1,1, {{14,3},{16,2},{17,1},{-1,0}}, {{2,11},{3,8}}},
 {"Gölge camı kama","Obsidyen kama, hızlı ters kesiş.",1,1,1,0,2,-1,1, {{15,2},{13,1},{8,1},{-1,0}}, {{2,5},{4,10}}},
 {"Kara iz kaması","Kara Duvar'ın susturulmuş yankısı.",1,3,1,0,2,-1,1, {{15,3},{19,1},{17,2},{-1,0}}, {{2,10},{4,12}}},
 {"Kurt avcısı kargı","Uzun av kargısı, örgülü sap.",1,0,1,0,3,-1,1, {{1,3},{6,1},{0,2},{-1,0}}, {{2,6},{6,6}}},
 {"Gök direği","Ruh iletkenli kargı.",1,2,1,0,3,-1,1, {{14,3},{17,2},{9,2},{-1,0}}, {{2,9},{3,10}}},
 {"Yankı çırağı","Atıcının bakır kasalı sürümü.",1,0,1,0,4,-1,1, {{1,3},{2,3},{6,2},{3,1}}, {{2,6},{4,5}}},
 {"Vapora darbe atıcısı","Hızlı şarjlı kervan savunması.",1,2,1,0,4,-1,1, {{14,2},{16,2},{9,2},{-1,0}}, {{2,9},{6,8}}},
 {"Kervan Kün tüfeği","Uzun namlulu koruma tüfeği.",1,1,1,0,5,-1,1, {{14,2},{2,4},{10,2},{-1,0}}, {{2,8},{6,5}}},
 {"Omnis yarık tüfeği","Kara çekirdekli nabız tüfeği.",1,3,1,0,5,-1,1, {{14,4},{16,3},{19,1},{17,1}}, {{2,13},{4,8}}},
 {"Kök kam asası","Canlı rün örgüsüyle güç odaklar.",1,0,1,0,6,-1,1, {{0,3},{8,2},{3,3},{9,1}}, {{3,10},{5,5}}},
 {"Üç canın asası","Kadim ruh ve veri iletkeni.",1,3,1,0,6,-1,1, {{17,3},{16,2},{19,1},{9,3}}, {{2,8},{3,18}}},
 {"Kızıl kam kaftanı","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,0,1,1,0,-1,1, {{12,2},{13,1},{4,1},{-1,0}}, {{0,12},{3,4}}},
 {"Ulu kök tören kaftanı","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,3,1,1,0,-1,1, {{12,4},{17,3},{19,1},{-1,0}}, {{0,24},{3,14}}},
 {"Kemik örülü avcı zırhı","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,0,1,1,1,-1,1, {{5,3},{13,2},{6,1},{-1,0}}, {{0,14},{1,4}}},
 {"Bozkır muhafız zırhı","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,2,1,1,1,-1,1, {{13,3},{14,2},{17,1},{-1,0}}, {{0,20},{1,8}}},
 {"Vapora seyyah ceketi","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,0,1,1,2,-1,1, {{12,2},{13,1},{10,1},{-1,0}}, {{7,5},{6,5}}},
 {"Kervancı yeleği","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,1,1,1,2,-1,1, {{12,3},{14,1},{16,1},{-1,0}}, {{7,7},{9,8}}},
 {"Synaptik örümcek sırması","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,1,1,1,3,-1,1, {{12,2},{16,2},{9,1},{-1,0}}, {{3,9},{5,7}}},
 {"Luxora nöral pelerini","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,3,1,1,3,-1,1, {{12,4},{16,3},{19,1},{-1,0}}, {{3,15},{5,12}}},
 {"Obscura gölge örtüsü","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,1,1,1,4,-1,1, {{12,2},{15,1},{11,1},{-1,0}}, {{1,4},{7,6}}},
 {"Kara Duvar mantosu","Mevcut kaftan kalıbının rünlü, işlevsel üretim varyantı.",2,3,1,1,4,-1,1, {{12,4},{15,2},{19,1},{17,2}}, {{1,9},{0,18}}},
 {"Bakır alınlık","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,0,1,2,-1,-1,1, {{6,2},{0,2},{-1,0},{-1,0}}, {{10,5},{0,4}}},
 {"Kurt postu başlığı","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,1,1,2,-1,-1,1, {{13,2},{12,1},{8,1},{-1,0}}, {{0,10},{1,3}}},
 {"Omnis göz vizörü","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,3,1,2,-1,-1,1, {{14,1},{16,3},{19,1},{-1,0}}, {{3,10},{5,7}}},
 {"Deri avcı eldivenleri","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,0,1,3,-1,-1,1, {{13,1},{0,2},{-1,0},{-1,0}}, {{2,3},{6,4}}},
 {"Çark eklem eldiveni","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,1,1,3,-1,-1,1, {{14,1},{16,1},{13,1},{-1,0}}, {{2,5},{4,6}}},
 {"Yıldırım pençeleri","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,3,1,3,-1,-1,1, {{14,2},{16,2},{17,2},{-1,0}}, {{2,7},{4,8}}},
 {"Keçe dizlikler","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,0,1,4,-1,-1,1, {{12,1},{13,1},{-1,0},{-1,0}}, {{0,8},{1,2}}},
 {"Ferrum diz plakası","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,1,1,4,-1,-1,1, {{14,2},{13,1},{-1,0},{-1,0}}, {{1,5},{10,4}}},
 {"Kara cam zırh taytı","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,2,1,4,-1,-1,1, {{15,2},{14,1},{12,2},{-1,0}}, {{1,7},{0,10}}},
 {"Bozkır çizmeleri","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,0,1,5,-1,-1,1, {{13,2},{0,2},{-1,0},{-1,0}}, {{7,4},{6,3}}},
 {"Kervan yaylı çizme","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,1,1,5,-1,-1,1, {{13,2},{16,1},{14,1},{-1,0}}, {{7,7},{6,5}}},
 {"Gölge adım çizmeleri","Bağımsız zırh parçası. Donanım yuvasına takılır.",2,3,1,5,-1,-1,1, {{13,3},{16,2},{19,1},{-1,0}}, {{7,10},{1,4}}},
 {"Bakır kök yüzüğü","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,0,1,6,-1,-1,1, {{6,2},{8,1},{-1,0},{-1,0}}, {{0,8},{10,3}}},
 {"Kurt gözü yüzüğü","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,0,1,6,-1,-1,1, {{6,1},{9,1},{5,1},{-1,0}}, {{2,4},{9,3}}},
 {"Obsidyen halka","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,1,1,6,-1,-1,1, {{15,1},{14,1},{8,1},{-1,0}}, {{1,3},{4,4}}},
 {"Kün rezonans yüzüğü","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,1,1,6,-1,-1,1, {{16,1},{9,2},{6,1},{-1,0}}, {{3,7},{5,5}}},
 {"Kervan mührü yüzüğü","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,2,1,6,-1,-1,1, {{14,1},{17,1},{9,1},{-1,0}}, {{11,5},{9,6}}},
 {"Kara Duvar yüzüğü","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,3,1,6,-1,-1,1, {{19,1},{15,2},{17,1},{-1,0}}, {{3,10},{1,4}}},
 {"Ruh tuzu kolyesi","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,0,1,8,-1,-1,1, {{8,2},{0,2},{3,1},{-1,0}}, {{8,7},{0,7}}},
 {"Gök kartal kolyesi","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,1,1,8,-1,-1,1, {{17,1},{13,1},{9,1},{-1,0}}, {{7,5},{10,7}}},
 {"Bitig veri kolyesi","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,3,1,8,-1,-1,1, {{17,2},{16,2},{19,1},{-1,0}}, {{3,12},{5,7}}},
 {"Avcı nazarlığı","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,0,1,10,-1,-1,1, {{5,1},{8,1},{3,2},{-1,0}}, {{9,6},{10,4}}},
 {"Üç canın tılsımı","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,2,1,10,-1,-1,1, {{17,2},{9,2},{18,1},{-1,0}}, {{8,8},{10,10}}},
 {"Kara yankı muskası","Ritüel işaretli aksesuar; etkisi takıldığında işler.",3,3,1,10,-1,-1,1, {{19,1},{17,2},{15,1},{-1,0}}, {{3,10},{2,5}}},
 {"Bozkır merhemi","Canı 35 yeniler.",4,0,2,-1,0,-1,1, {{18,1},{4,1},{-1,0},{-1,0}}, {{-1,0},{-1,0}}},
 {"Kam şifa iksiri","Canı 70 yeniler.",4,1,2,-1,1,-1,1, {{18,2},{17,1},{-1,0},{-1,0}}, {{-1,0},{-1,0}}},
 {"Kün şarj kapsülü","30 güç enerjisi yeniler.",4,0,2,-1,2,-1,1, {{2,2},{9,1},{-1,0},{-1,0}}, {{-1,0},{-1,0}}},
 {"Ruh nektarı","50 güç enerjisi yeniler.",4,2,2,-1,3,-1,1, {{18,2},{17,2},{-1,0},{-1,0}}, {{-1,0},{-1,0}}},
 {"Avcı nefesi","45 nefes yeniler.",4,0,2,-1,4,-1,1, {{18,1},{8,1},{-1,0},{-1,0}}, {{-1,0},{-1,0}}},
 {"Taş ten iksiri","25 geçici kalkan verir.",4,1,2,-1,5,-1,1, {{18,1},{15,1},{8,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Yıldırım özü","25 saniye saldırı temposu %15 artar.",4,2,2,-1,6,-1,1, {{18,1},{16,2},{9,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Yankı koruyucu","35 saniye gelen hasar %18 azalır.",4,3,2,-1,7,-1,1, {{18,2},{19,1},{17,1},{-1,0}}, {{-1,0},{-1,0}}},
 {"Avcı hücre kemeri","Rünlerle yalıtılmış siber donanım; kemer veya implant yuvası.",5,0,1,9,-1,-1,1, {{13,1},{2,2},{6,1},{-1,0}}, {{6,7},{5,4}}},
 {"Kervan alet kemeri","Rünlerle yalıtılmış siber donanım; kemer veya implant yuvası.",5,1,1,9,-1,-1,1, {{13,2},{14,1},{16,1},{-1,0}}, {{9,8},{11,4}}},
 {"Tengri batarya kemeri","Rünlerle yalıtılmış siber donanım; kemer veya implant yuvası.",5,3,1,9,-1,-1,1, {{13,2},{16,3},{17,2},{-1,0}}, {{5,13},{10,8}}},
 {"Norm bilek rölesi","6: 20 nefes harca, kaliteye göre 28-42 enerji kazan. 10 sn.",5,0,1,11,-1,-1,1, {{10,2},{2,2},{6,1},{-1,0}}, {{5,6},{3,4}}},
 {"Künbit sinir ağı","6: 5 sn boyunca saldırı temposu ve nefes yenilenmesi. 18 enerji.",5,1,1,11,-1,-1,1, {{16,2},{17,1},{10,2},{-1,0}}, {{4,6},{6,7}}},
 {"Omnis veri soketi","6: görüş hattındaki hedefi 6 sn işaretle, +%15 hasar. 22 enerji.",5,2,1,11,-1,-1,1, {{16,3},{9,2},{17,1},{-1,0}}, {{3,12},{5,8}}},
 {"Kara Duvar çapa implantı","6: 26 enerjiyle kaliteye göre 28-42 kalkan. 18 sn soğuma.",5,3,1,11,-1,-1,1, {{19,1},{16,3},{17,2},{-1,0}}, {{1,7},{0,18}}},
 {"Çark refleks implantı","6: 5 sn boyunca +%15 hız, kaçış toparlanması. 18 enerji.",5,2,1,11,-1,-1,1, {{16,2},{14,2},{10,2},{-1,0}}, {{4,10},{7,5}}},
};
constexpr int count=sizeof(recipes)/sizeof(recipes[0]);
constexpr int nodes=24;
struct State{
 int magic=170321,stockTick=0,material[extraMaterials]={};
 int xp[professions]={},known[count]={},crafted[count]={};
 int inventory[count][qualities]={},condition[count][qualities]={};
 int worn[slots],quick=-1;
 int stock[9][12]={}; // raw (8) + four refined commodities; rarest outputs remain crafted
 float ready[2][nodes]={},buff[2]={};
 State(){
  std::fill(worn,worn+slots,-1);
  for(int t=0;t<9;t++)for(int j=0;j<12;j++)stock[t][j]=j<7?4+(t+j)%4:j==7?1:2;
  for(int i=0;i<count;i++)known[i]=recipes[i].rank<3;
 }
 bool valid()const{
  if(magic!=170321||stockTick<0||stockTick>100000000)return false;
  for(int n:material)if(n<0||n>9999)return false;
  for(int n:xp)if(n<0||n>1000000)return false;
  for(int i=0;i<count;i++){if(known[i]<0||known[i]>1||crafted[i]<0||crafted[i]>1000000)return false;
   for(int q=0;q<qualities;q++)if(inventory[i][q]<0||inventory[i][q]>(recipes[i].kind==1?1:99)||condition[i][q]<0||condition[i][q]>100)return false;}
  for(int k=0;k<slots;k++){int n=worn[k];if(n< -1||n>=count*qualities)return false;if(n>=0){int i=n/qualities,q=n%qualities;if(!inventory[i][q]||recipes[i].kind!=1||(recipes[i].slot!=k&&!(k==7&&recipes[i].slot==6)))return false;}}
  if(worn[6]>=0&&worn[7]>=0&&worn[6]/qualities==worn[7]/qualities)return false;
  if(quick< -1||quick>=count*qualities||(quick>=0&&recipes[quick/qualities].kind!=2))return false;
  for(auto&t:stock)for(int n:t)if(n<0||n>20)return false;
  for(auto &r:ready)for(float n:r)if(!std::isfinite(n)||n<0||n>3e9f)return false;
  for(float n:buff)if(!std::isfinite(n)||n<0||n>120)return false;
  return true;
 }
} s;
bool open=false;
int tab=0,category=0,row=0,qualityChoice=0,scroll=0,ringSlot=6;
int selectedTown=-1;
char note[220]={};bool good=true;
int rank(int p){int n=s.xp[p];return n>=18?3:n>=9?2:n>=3?1:0;}
int code(int i,int q){return i*qualities+q;}
int find(int n){return n>=0?n/qualities:-1;}
float scaleGrade(int q){return 1.f+.25f*q;}
bool matches(int slot,int n,bool condition=true){
 if(n<0)return false;
 int i=find(n),q=n%qualities;auto&r=recipes[i];
 if(!s.inventory[i][q]||(condition&&!s.condition[i][q]))return false;
 if(slot==0&&r.base!=Kit::bag.wear[0])return false;
 if(slot==1&&r.base!=Kit::bag.wear[1])return false;
 return true;
}
int wornRecipe(int slot){return matches(slot,s.worn[slot])?find(s.worn[slot]):-1;}
const char* setNames[]={"Bozkır","Kün Devresi","Kara Gölge","Tengri"};
const char* setEffect[]={"2: +8 can / 4: +5 hasar","2: +8% enerji / 4: +6% tempo","2: +4% direnç / 4: +6% hız","2: +8 kalkan / 4: +10% güç"};
int family(int i){
 switch(i){
  case 10:case 16:case 26:case 27:case 35:case 37:case 40:case 43:case 47:case 55:case 66:return 0;
  case 13:case 19:case 20:case 29:case 30:case 38:case 41:case 44:case 49:case 50:case 67:case 70:case 73:return 1;
  case 14:case 15:case 21:case 32:case 33:case 36:case 42:case 45:case 48:case 51:case 57:case 71:case 72:return 2;
  case 11:case 17:case 22:case 23:case 24:case 25:case 31:case 39:case 46:case 52:case 53:case 54:case 56:case 68:case 69:return 3;
  default:return -1;
 }
}
int setPieces(int f){int n=0;for(int k=0;k<slots;k++){int i=wornRecipe(k);if(i>=0&&family(i)==f)n++;}return n;}
float bonus(int effect){
 float n=0;int set[4]={};
 for(int k=0;k<slots;k++){int c=s.worn[k];if(!matches(k,c))continue;int i=find(c);auto&r=recipes[i];int f=family(i);if(f>=0)set[f]++;for(auto st:r.effect)if(st.effect==effect)n+=st.value*scaleGrade(c%qualities);}
 if(set[0]>=2&&effect==CAN)n+=8;
 if(set[0]>=4&&effect==HASAR)n+=5;
 if(set[1]>=2&&effect==ENERJI)n+=8;
 if(set[1]>=4&&effect==TEMPO)n+=6;
 if(set[2]>=2&&effect==ZIRH)n+=4;
 if(set[2]>=4&&effect==HIZ)n+=6;
 if(set[3]>=2&&effect==KALKAN)n+=8;
 if(set[3]>=4&&effect==GUC)n+=10;
 static const float caps[]={100,45,50,55,35,55,45,25,45,65,60,25};
 return mn(n+Relic::passive(effect),caps[effect]);
}
float tempo(){return (1-bonus(TEMPO)*.01f)*(s.buff[0]>0?.85f:1.f);}
float resistance(){return (1-bonus(ZIRH)*.01f)*(s.buff[1]>0?.82f:1.f);}
void degrade(int slot,int amount){
 int n=s.worn[slot];if(!matches(slot,n))return;int &c=s.condition[find(n)][n%qualities];c=std::max(0,c-amount);
}
void hitWear(){degrade(0,1);}
void armorWear(){for(int k:{1,2,3,4,5})degrade(k,1);}
void tick(float dt){for(float &x:s.buff)x=mx(0,x-dt);}
void tell(const char*msg,bool ok=true){snprintf(note,sizeof(note),"%s",msg);good=ok;}
void advance(float clock);
void show(int mode=0);
void close();
void key(int code);
}
