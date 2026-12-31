// Guided arena only. All contacts come from normal combat and defense.
namespace Drill111 {
constexpr int summary=208;
struct Run {
 int mode=0,step=0,blocks=0,parries=0,hitsTaken=0;
 float seconds=0;
 bool slow=false,assisted=false,record=false;
 int leadMs=-1;

} run;
struct Best {int rounds=0,hits=0;float seconds=0;} best[6];
const char* lesson(){
 return run.mode==1?"Karşı saldırı":run.mode==2?"Üçlü seri":"Tam ders";
}
int category(){return 2*run.mode+run.assisted;}
bool active(){return arena&&run.step>0&&zone==2&&story.stage==6;}
float pace(){return active()&&run.slow?.5f:1.f;}
void toggle(){
 if(!active())return;
 run.slow=!run.slow;
 if(run.slow)run.assisted=true;
}
void guardPressed(){
 if(active())run.leadMs=foes[0].wind>0?int(foes[0].wind*1000+.5f):-1;
}
void start(bool slow=false,int mode=0){
 story.path=story.origin=0;story.clue=1;
 battle();run={};run.mode=mode;run.step=mode+1;run.slow=run.assisted=slow;
 Kit::bag.wear[0]=0;Kit::draw=1;tracking=true;Defense22::selected=0;
 foes[1]={};foes[0].pos=hero-Z*1.7f;foes[0].delay=1.2f;
 sceneTitle=noticeTime=0;
}
void defense(int result){
 if(!active())return;
 if(result==Defense22::Parried)run.parries++;
 else if(result==Defense22::Blocked)run.blocks++;
 else{
  run.hitsTaken++;
  message(result==Defense22::Broken?"Gard kırıldı. Ctrl tuşunu bırak ve nefeslen.":"Rakibe dön. Darbe gelmeden Ctrl tuşuna bas.",2);
  return;
 }
 if(run.step==1)run.step=2;
 else if(run.step==2&&result==Defense22::Blocked){
  if(run.leadMs>190){
   char note[120];
   snprintf(note,sizeof(note),"Gard %d ms erken. Yeşil işareti bekle.",run.leadMs-190);
   message(note,2);
  }else message("Ctrl tuşunu bırak. İşarette yeniden bas.",2);
 }
 if(result==Defense22::Parried&&run.leadMs>=0){
  char note[120];
  snprintf(note,sizeof(note),"Darbeye %d ms kala savuşturdun. Şimdi sol tık!",run.leadMs);
  message(note,1.05f);
 }
 run.leadMs=-1;
}
void contact(bool counter){
 if(!active()||run.step!=2||!counter)return;
 run.step=3;
 Chain105::clear();
 message("Karşı saldırı başarılı. Şimdi üç kez isabet ettir.",2);
}
void finish(){
 if(!active()||run.step!=3)return;
 auto &b=best[category()];
 run.record=!b.rounds||run.hitsTaken<b.hits||
            (run.hitsTaken==b.hits&&run.seconds<b.seconds);
 if(run.record){b.hits=run.hitsTaken;b.seconds=run.seconds;}
 b.rounds++;
 clearSequence105();Defense22::clear();tact=tracking=false;actionCount=0;
 story.stage=5;openPage(summary);
}
const char* hint(){
 if(Kit::ranged(Kit::weapon()))return "Yakın dövüş silahı kuşan";
 if(run.step==1)return "Ctrl basılı tut / Darbeyi karşıla";
 if(run.step==3){
  if(Chain105::best==2)return "2 / 3   Son bir isabet!";
  if(Chain105::best==1)return "1 / 3   Seriyi sürdür";
  return "0 / 3   Sol tıkla seri başlat";
 }
 if(Defense22::canRiposte(0))return "Ctrl bırak / Sol tıkla karşılık ver";
 if(Defense22::held)return "Ctrl tuşunu bırak, tekrar dene";
 return foes[0].wind>0&&foes[0].wind<=.19f?"ŞİMDİ / Ctrl":"Son anda Ctrl ile savuştur";
}
Speech result(){
 static char body[320];
 const auto &b=best[category()];
 snprintf(body,sizeof(body),"%s / %s tur %d / %d blok, %d savuşturma, %d darbe aldın. Süre %.1f oyun sn. Oturumun en iyisi %d darbe, %.1f sn.",lesson(),run.assisted?"Destekli":"Normal",b.rounds,run.blocks,run.parries,run.hitsTaken,run.seconds,b.hits,b.seconds);
 return {-1,run.record?"Yeni oturum rekoru":"Talim tamamlandı",body,"Normal hızda tekrarla","Yol seçimine dön","Yarı hızda tekrarla"};
}
}
