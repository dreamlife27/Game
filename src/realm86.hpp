namespace Realm86 {
using namespace Realm86Geo;
V gate(){return Grove::floor(Grove::shrine+Z*7);}
bool gateNear(){return enabled()&&zone==3&&!Grove::field()&&story.path>=0&&!inFight()&&!Border74::active()&&!Stealth77::scripted()&&!Chronicle49::projection()&&dxz(hero,gate())<1.85f;}
bool legal(V p){if(fabsf(p.x)>7.35f||p.z< -14.45f||p.z>14.f||(s.progress<2&&p.z< -4.5f))return false;for(V q:posts)if(dxz(p,q)<1.0f)return false;return true;}
V target(){return s.progress==0?first:s.progress==1?battleAt:s.progress==2?second:s.progress==3?altar:s.progress==4?battleAt:exitAt;}
const char* goal(){
 if(hunting()){
  if(foes[0].wind>0)return phase87==1?"I / Gard al veya kaç":phase87==3?"III / İki halkadan da çık":"II / Halkadan çık!";
  if(foes[0].delay>0||foes[0].stun>0)return "Savunması açık / saldır";
  return phase87==1?"I / Boynuz":phase87==2?"II / Gölge":"III / Çifte yankı";
 }
 const char* g[]={"İlk yankıyı dinle","Eşik muhafızlarını yen","İkinci yankıyı incele","Hafızanın kaderini seç","Ayboynuz’u çağır (isteğe bağlı)","Fiziksel dünyaya dön"};return g[s.progress];}
const char* foeName(int j){if(hunting())return "Ayboynuz";return j?"Yankı Dokuyucu":"Kırık Eşik Bekçisi";}
int near(){if(!active())return -1;if(dxz(hero,exitAt)<1.75f)return gateObject;if(!inFight()&&dxz(hero,target())<1.65f)return gateObject+1;return -1;}
bool ready(){int a=Spirit85::s.active;return a>=0&&Spirit85::boon(a)&&Spirit85::s.favor[a]>=20&&rpg.material[3]>=2;}
const char* prompt(){if(gateNear())return "Ruh eşiği / antlaşmayı sınayarak aç";if(near()==gateObject)return "Vardün'e dön";return near()>=0?goal():nullptr;}
void restoreAnchor(){zone=3;Grove::layout();positionAt(Grove::pass(anchor)?anchor:gate());yaw=bodyAngle=view;camera();}
void returnWorld(bool fall,bool retreat){if(!active())return;phase87=0;float life=hp;int stock=potions;Grove::clean();restoreAnchor();hp=fall?mx(1,hpMax()*.35f):mx(1,life);potions=stock;if(fall){s.falls++;Spirit85::add(12);}else if(retreat){s.retreats++;Spirit85::add(6);}openPage(0);checkpoint();message(fall?"Ruh bağı seni Vardün'e çekti.":retreat?"Eşikten çekildin; muhafızlar yeniden hazır.":"Vardün / bedenine geri döndün.",3);}
void defeat(){returnWorld(true);}
void enter(){if(!gateNear()||!ready())return;anchor=hero;view=yaw;s.visits++;rpg.material[3]-=2;Spirit85::add(5);int a=Spirit85::s.active;Spirit85::s.favor[a]-=5;Grove::clean();zone=area;positionAt(arrival);exposure=0;openPage(0);sceneTitle=3;checkpoint();message("Kırık Hafıza / ruh sınırına girdin.",3);}
void engage(){Grove::clean();story.stage=6;phaseStart=story;int stock=potions;freshPlus();potions=stock;charge=mx(charge,55);guardBuff=12;for(int j=0;j<2;j++){V p=j?V{3.5f,.323f,-.8f}:V{-1.7f,.323f,-1.8f};float life=j?95:125;foes[j]={p,{},life,life,1.55f+j*.5f,0,0,0,0,0,turnTo(hero-p),0};}message("Bekçi yakın dövüş, Dokuyucu alan saldırısı kullanır.",3);}
void challenge(){
 Grove::clean();
 story.stage=6;phaseStart=story;
 int stock=potions;freshPlus();potions=stock;
 charge=mx(charge,55);phase87=1;
 foes[0]={{0,.323f,-6},{},450,450,1.5f,0,0,0,0,0,0,0};
 message("Ayboynuz / Boynuzu savuştur, ruh halkalarından kaç.",3);
}
void finish(){
 if(hunting()&&foes[0].hp<=0){
  phase87=0;Grove::clean();s.progress=5;
  g.gxp+=15;rpg.material[3]+=4;Spirit85::add(-12);
  checkpoint();message("Ayboynuz dindi / +4 Yankı, +15 XP, -12 rezonans",4);
  return;
 }
 if(!active()||s.progress!=1)return;
 Grove::clean();s.progress=2;g.gxp+=5;g.vk+=14;checkpoint();message("Muhafızlar sustu. Mühür çözüldü.",3);}
void interact(){if(gateNear()){openPage(gatePage);return;}if(!active()||near()<0)return;if(near()==gateObject){returnWorld(false,inFight());return;}if(inFight())return;switch(s.progress){case 0:s.progress=1;checkpoint();message("Yankı: 'Eren kaydı durdurdu; bir sesi korumaya çalışıyordu.'",5);break;case 1:engage();break;case 2:s.progress=3;checkpoint();message("Yankı: 'Kayıt gerçek bir can mı, yoksa onun kopyası mı?'",5);break;case 3:openPage(choicePage);break;case 4:challenge();break;}}
Speech line(){if(page==gatePage)return {-1,"Kırık Hafıza / Ulu Kök",ready()?"Ruh bağın kapıyı açabilir. İki Yankı ve beş sadakat harcanır; rezonans beş artar.":"Bir etkin ruh antlaşması, 20 sadakat ve 2 Yankı gerekli.",ready()?"Eşiği aç":"Şartları henüz karşılamadın.","Vardün'de kal."};return {-1,"Eren'in yankısı / Kırık Hafıza","Bu kayıt bir tanık olabilir; gerçek Eren olduğuna dair kanıt yok. Hatırayı özgür bırakmak Outnodes'un elini güçlendirir. Arşive aktarmak Techmenders'a bilgi sağlar.","Hafızayı özgür bırak / -20 rezonans","Hafızayı arşivle / +20 rezonans","Henüz karar verme."};}
bool choose(int a){if(!owns(page))return false;int p=page;openPage(0);if(p==gatePage){if(a==0&&ready())enter();return true;}if(active()&&s.progress==3&&dxz(hero,altar)<1.65f&&a<2){s.choice=a+1;s.progress=4;int f=a?Polity23::Techmenders:Polity23::Outnodes;Polity23::s.rep[f]=std::min(100,Polity23::s.rep[f]+12);if(a){rpg.material[3]+=3;rpg.material[2]+=2;Spirit85::add(20);}else{Polity23::s.supply[f]=std::min(100,Polity23::s.supply[f]+5);Spirit85::add(-20);}g.gxp+=8;checkpoint();message("Hafızanın kaderi belirlendi. Ayboynuz’u çağır veya dön.",4);}return true;}
void tick(float dt){if(!active())return;if(inFight()&&dxz(hero,exitAt)<1.65f){returnWorld(false,true);return;}if(s.progress<4){exposure+=dt;if(exposure>=10){exposure-=10;Spirit85::add(1);}}}
}
