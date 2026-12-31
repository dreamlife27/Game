// Guided arena only. All contacts come from normal combat and defense.
namespace Drill111 {
constexpr int summary=208;
struct Run {
 int step=0,blocks=0,parries=0,hitsTaken=0;
 float seconds=0;
} run;
bool active(){return arena&&run.step>0&&zone==2&&story.stage==6;}
void start(){
 story.path=story.origin=0;story.clue=1;
 battle();run={};run.step=1;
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
 else if(run.step==2&&result==Defense22::Blocked)
  message("Erken gard aldın. Ctrl tuşunu bırak ve son anda tekrar bas.",2);
}
void contact(bool counter){
 if(!active()||run.step!=2||!counter)return;
 run.step=3;
 Chain105::clear();
 message("Karşı saldırı başarılı. Şimdi üç kez isabet ettir.",2);
}
void finish(){
 clearSequence105();Defense22::clear();tact=tracking=false;actionCount=0;
 story.stage=5;openPage(summary);
}
const char* hint(){
 if(Kit::ranged(Kit::weapon()))return "Yakın dövüş silahı kuşan";
 if(run.step==1)return "Ctrl basılı tut / Darbeyi karşıla";
 if(run.step==3)return "Sol tık / Üç kez isabet ettir";
 if(Defense22::canRiposte(0))return "Ctrl bırak / Sol tıkla karşılık ver";
 if(Defense22::held)return "Ctrl tuşunu bırak, tekrar dene";
 return foes[0].wind>0&&foes[0].wind<=.19f?"ŞİMDİ / Ctrl":"Son anda Ctrl ile savuştur";
}
Speech result(){
 static char body[320];
 snprintf(body,sizeof(body),"Gard %d, kusursuz savuşturma %d, alınan darbe %d. Talim süresi %.1f oyun saniyesi. Hikâye kaydın değişmedi.",run.blocks,run.parries,run.hitsTaken,run.seconds);
 return {-1,"Talim tamamlandı",body,"Tekrar çalış","Yol seçimine dön"};
}
}
