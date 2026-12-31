// Disk layout before Road::State. Version 9 still has its original footer.
struct Trace {
 int magic=100312,access=0,upper=0,lower=0,sarka=0,heard=0,asked=0,log=0,smoke=0,kai=0,pact=0,reason=0;
 int choice=0,reflection=0,crystal=0,eye=0,left=0,fragment=0,passed=0,read=0,seat=0,logsSent=0,burns=0;
 float hours[3]={},pressure=0,loss=0;
 bool valid()const{
  if(magic!=100312||access<0||access>3||choice<0||choice>3||reflection<0||reflection>3||pact<0||pact>3)return false;
  for(float t:hours)if(!(t>=0&&t<1e5f))return false;
  return pressure>=0&&pressure<1&&loss>=0&&loss<1;
 }
} data;
// A red band expands across each erasure point, then breaks up.
const V breach[]={{-.46,.398,5.18},{1.86,.398,-1.79},{-.69,.398,-7.52}};
float storm(int i){return fmodf(data.hours[1]*60+1.87f*i,5.f);}
int jump=0;
void preview();
void approachWall();
int evidence();
void depthTick(float dt);
const V console={-4.6,.323,2.7},cabinet={4.85,.323,-4.9},desk={-3.93,.323,-5.45},shuttle={4.35,.323,4.8};
const V secret={7.37,.323,-3.2},operatorPos={-1.5,.323,4.7},workerPos={4.7,.323,1.1};
const V jack={-4.3,.323,3.1},shade={4.7,.323,-5.1};
const V echoPos={-1.4,.323,1.4},amberPos={4.72,.323,-4.25},ringPos={0,.323,-6.25};
enum Node {ASK,LOG,SMOKE,CAR,LAUNCH,BUY,MASK,LEAVE};
V stationAt(int i){
 switch(i){case ASK:return desk;case LOG:return console;case SMOKE:return cabinet;case CAR:return shuttle;
 case BUY:return jack;case MASK:return shade;default:return {0,.323,-10.7};}
}
bool activeNode(int i){
 switch(i){
 case ASK:return !data.asked||(!data.heard&&data.sarka>=30);
 case LOG:return !data.log;
 case SMOKE:return !data.smoke;
 case BUY:return !data.kai;
 case MASK:return !data.pact||data.pact==3;
 default:return true;
 }
}
int stationIndex(){
 int goal=s.step==HUNT?(evidence()>=5?LAUNCH:!data.asked?ASK:!data.log?LOG:!data.smoke?SMOKE:CAR):
  !data.kai&&!data.pact?BUY:!data.pact?MASK:LEAVE;
 for(int i=s.step==HUNT?ASK:BUY;i<=(s.step==HUNT?LAUNCH:LEAVE);i++){
  if(activeNode(i)&&Grove::dist(hero,stationAt(i))<2.33)return i;
 }
 return goal;
}
const char* nodeName(int i){
 const char*names[]={"Sarka","Silme kaydı","IV. Çağ arşivi","Vapora hattı","Duvar rotası","Kai Valdimyr","Obscura","Ferrum hattı"};
 return names[i];
}
V newFocus(){
 switch(s.step){
  case NORTH:return Grove::dist(hero,secret)<2.32?secret:operatorPos;
  case VENT:return {-6.8,.323,-8.6};
  case WORKER:return workerPos;
  case SARKA:case BACK:case DONE:return desk;
  case HUNT:case PORT:return stationAt(stationIndex());
  case SOUND:return {0,.323,-18};
  case RESIST:return {0,.323,-53};
  case CITY:return {0,.323,-89};
  case IMAGE:return echoPos;
  case GLASS:return amberPos;
  case FOREST:return ringPos;
  default:return {0,.323,-10.7};
 }
}
const char* nextGuide(){
 switch(s.step){
 case NORTH:return "Mühendisle konuş ya da geçit ara.";
 case VENT:return "7. bölmedeki menfezi aç.";
 case WORKER:return "İşçiye ulaş. Vardiya değişiyor.";
 case SARKA:return "Sarka'yı amber ışıkta bul.";
 case HUNT:return evidence()>=5?"Kuzey kapısı açıldı. İpuçları yeterli.":"İzleri topla. J ile kaynakları gör.";
 case PORT:return "Gece pazarı ve doğu kapısını ara.";
 case WAIT:return "Duvar rotasını aç. Doğuya git.";
 case SOUND:return "Sesini bul. Adımların geç geliyor.";
 case RESIST:return "Boşluktaki ikinci halkaya ulaş.";
 case CITY:return "Yıkık şehrin ışıklarına ilerle.";
 case IMAGE:return "Sokaktaki sureti izle.";
 case GLASS:return "Havada asılı anıyı incele.";
 case FORK:return "Çıkışı ya da üçüncü katmanı seç.";
 case FOREST:return "İçe bakan kristallerin arasına gir.";
 case BACK:return "Getirdiğin izi Sarka'ya göster.";
 default:return "Sarka ile üç mektubu aç.";
 }
}
const char* nextTitle(){
 if(s.step<=SARKA)return "AHG-07    FERRUM NEX";
 if(s.step==PORT&&stationIndex()==MASK)return "YG-08    İLK GÖLGELERİN İZİ";
 if(s.step==HUNT&&stationIndex()==SMOKE)return "YG-12    BÜYÜK DUMAN'IN HATIRASI";
 if(s.step<=PORT)return "AHG-08    VERİ ÇÖKÜŞÜ'NÜN İZİ";
 return s.step==DONE?"AHG-09    DÖNÜŞ   /   TAMAMLANDI":"AHG-09    KARA DUVAR'IN İÇİ";
}
const char* nextName(){
 switch(s.step){
 case NORTH:return Grove::dist(hero,secret)<2.32?"Bakım kapağı":"Protokol Mühendisi";
 case VENT:return "7. bölme";
 case WORKER:return "Teknik İşçi";
 case SARKA:case BACK:case DONE:return "Sarka Ü'ül";
 case HUNT:case PORT:return nodeName(stationIndex());
 case WAIT:return "Vardün sırtı";
 case SOUND:return "İlk ses";
 case RESIST:return "Kök bağı";
 case CITY:return "Kayıp Şehir";
 case IMAGE:return "Yankı Yürüyücüsü";
 case GLASS:return "Bilgi Kristali";
 case FORK:return "Yol ayrımı";
 default:return "Norm'un Gözü";
 }
}
