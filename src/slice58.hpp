// Persistent milestones use the existing campaign serializer in a separate profile.
namespace Slice58 {
constexpr int prologuePage=158,endPage=159,aftermath=160;
bool live(){return active&&slot()==0;}
void launch(){
 if(!live()||story.stage!=0||Raid24::s.seen)return;
 if(Raid24::s.started||Scenes48::s.intro==5)Raid24::begin();
 else{prologue=0;openPage(prologuePage);}
}
int chapter(){
 if(story.stage<2)return Raid24::s.seen?1:0;
 if(story.stage<=3)return 2;
 if(story.stage==4&&Scenes48::s.rescue<4)return 3;
 return story.stage<7?4:5;
}
const char* heading(){
 const char* names[]={"SON GECE","KÜLLER","İKİ BARDAK","İLKİN","KIZIL EŞİK","TANIKLAR"};
 return names[chapter()];
}
const char* hint(){
 if(story.stage==0)return Scenes48::morning()?Scenes48::goal():"Eren'i ocakta bul";
 if(story.stage==1){
  if(!Evac25::rescued())return "J   Tahliyeyi izle";
  if(!Evac25::s.choice)return "Yalın'ın fişini ara";
  if(!Evac25::s.convoy)return "Kuzeyde konvoyu bul";
  if(!Evac25::s.trail)return "Teker izini incele";
  return "Kuzey kapısından çık";
 }
 if(story.stage==2)return "Kai'nin masasına git";
 if(story.stage==3&&!g.receipt)return "Aktarıcıyı dinle";
 if(Scenes48::objective())return Scenes48::goal();
 if(story.stage==3)return "Doğu kapısından çık";
 if(story.stage<6)return "Bileğindeki izi takip et";
 return "F10   Hikâye günlüğü";
}
Speech line(){
 if(page==prologuePage)return {-1,"Kül ve Kayıt   /   Kuzey Obası","Yalın gece yarısı kapıma üç kez vurdu. Birlikte büyüdük, sesini bilirim. Bu kez aramızdaki ahşabın içinden iki ses geldi. Biri onun, öteki bileğimdeki Norm'un sesiydi.","Baskına geç. Yalın'ın bıraktığı yedek parçaları al.","Önce obanın son akşamını oyna."};
 if(page==endPage){
  static char result[470];
  const char* routeName=story.path==0?"Norm":story.path==1?"Künbit":"Omnis";
  const char* escort=Scenes48::s.rescue<4?"İlkin'in izi hâlâ belirsiz.":Scenes48::s.alarm?"Devriye İlkin'i gördü ama geçişi durduramadı.":Scenes48::s.method==1?"İlkin'in adı kayda girmedi.":"İlkin herkesin önünde kendi adını söyledi.";
  snprintf(result,sizeof(result),"Obada %d grubu kurtardın. %s %s yolunu seçtiğin an Norm'da bir ses açıldı. Üç vuruş. Bu defa sesin nereden geldiğini biliyorsun.",Evac25::rescued(),escort,routeName);
  return {-1,"Kül ve Kayıt   /   Eşikten sonra",result,"Yalın'ın son kaydını dinle."};
 }
 return {-1,"Yalın   /   Kesik kayıt",g.receipt==3?"Kopyayı sakladığını gördüm. Defterin boş satırına bak. Adımı kazıdığımda altında babanın imzası vardı. Eren'e sor. O gece hangi kapıyı açık bıraktı?":g.receipt?"Kopya el değiştirdi. Beni bulmak için adımı arayacaklar. Adımı çoktan sildim. Babana sor. O gece hangi kapıyı açık bıraktı?":"Bileğinden bir yanıt gelmedi. Hâlâ beni duyabiliyorsan babana tek bir şey sor. O gece hangi kapıyı açık bıraktı?","Aynı kayıtla yolculuğa devam et.","Demoyu burada bitir ve çık."};
}
bool select(int a){
 if(!live()||page<prologuePage||page>aftermath)return false;
 int was=page;openPage(0);
 if(was==prologuePage){
  if(a==0){Scenes48::s.intro=5;Scenes48::s.provision=2;Raid24::begin();}
  else Scenes48::startOrResume();
 }else if(was==endPage)openPage(aftermath);
 else{checkpoint();if(a==1)running=false;else message("Kızıl Eşik / Geçide dön. Yolculuğun sürüyor.",4);}
 return true;
}
}
