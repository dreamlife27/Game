namespace Slice58 {bool active=false;}
namespace Hub { void home(); }
int difficulty=1;
float prologue=0,hitPause=0;
Window win;
bool running=true,fullscreen=false,showHUD=true,showFPS=false,help=false,journal=false;
int choice=0,page=0,answer=0,pendingPath=0;
float fps=0,playTime=0,walk=0,gaitPhase=0,bob=0,noticeTime=0,glide=0,speedMix=0,bodyAngle=0,sceneTitle=0;
char notice[196]={};
float dxz(V a,V b){return sqrtf(sq(a.x-b.x)+sq(a.z-b.z));}
V planar(V v){return {v.x,0,v.z};}
float turnTo(V d){return atan2f(d.x,-d.z);}
#include "paths.hpp"
#include "life_data.hpp"
#include "wild_state.hpp"
struct Memory {
 int magic=247128,stage=0,origin=-1,ritual=0,kaiReply=-1,clue=0,trust=0,cogs=0,pressure=0,approached=0,path=-1,stones=0,herb=0,perk=0,trade=0,debt=0,link=0,style=0,lesson=0,stock=1;
 int phase=0,answers=0,anchor=0,scar=0,hacks=0,erased=0;
 Growth g;
 Character heroBuild;
} story,phaseStart;
V hero={0,.299,11.56},facing={0,0,-1},moveDir={},evadeDir={},pulseCenter={},lastHit={},strikeDir={};
V teacher={-4.75,.321,2.87};
V border={0,0,4.24},herbSpot={3.48,.32,2.72},finishSpot={0,0,-2.64};
const char*origins[]={"Merak","Kaçış","Görev"},*paths[]={"Norm","Künbit","Omnis"},*pools[]={"AKIM","KÜN","VERİ"};
const char*powers[]={"Norm Dalgası","Kanal Kilidi","Sistem Hack"};
V colors[]={{.082,2.52,1.87},{3.6,1.41,.127},{1.71,.492,3.43}};
V pathGlow(){return story.path<0?V{.079f,1.38f,1.21f}:colors[story.path];}
int route(){return std::max(0,story.path);}
bool has(int);
Character& rpg=story.heroBuild;
bool trained(int n){return (rpg.learned&(1<<n))!=0;}
#include "road_state.hpp"
#include "kit.hpp"
#include "polity23_state.hpp"
#include "raid24_state.hpp"
#include "evac25_state.hpp"
#include "lore47_state.hpp"
#include "scenes48_state.hpp"
#include "chronicle49_state.hpp"
#include "frontier66_state.hpp"
#include "border74_state.hpp"
#include "world76_state.hpp"
#include "society_state.hpp"
#include "life75_state.hpp"
namespace Relic {float passive(int);}
#include "artisan_state.hpp"
#include "relic_state.hpp"
extern bool examine;
float worldNightValue(){return zone==3&&!Kit::open&&!examine?Society::night(Grove::w.seconds):0.f;}
float energyCap(){return Road::s.cost&&story.path==2?102.f:100.f;}
int stat(int k){
 int v=foundations[k]+rpg.attr[k];
 if(rpg.background>=0){auto a=backstories[rpg.background];if(k==a.a||k==a.b)v+=2;}
 if(k==CHARM&&trained(SPEECH))v++;
 if(k==INTEL)v+=trained(STUDY)+trained(SLEUTH);
 int adjustment=Road::s.mods[k]+Kit::buff(k);
 if(Road::s.cost&&story.path==1&&Road::s.offered==k)return std::max(1,std::min(10,v+adjustment+1)-1);
 return std::max(1,std::min(10,v+adjustment+(k==INSIGHT?Road::s.temp:0)));
}
int workQuality(int id){return 1+bool(rpg.courses[id]&4)+bool(rpg.courses[id]&8);}
int equipped(int id){return rpg.slots[crafts[id].slot]==id?workQuality(id)*craftScale[id]:0;}
float discount(){return (trained(NEGOTIATE)?.8f:1.f)*(rpg.background==2?.9f:1.f)*(1-.01f*equipped(MERCHANT));}
int rpgHealth(){return 10*(stat(ROOT)-7)+5*(stat(BODY)-6)+equipped(SOIL);}
int speechGains(){return rpg.word+(rpg.quest>=2&&rpg.quest!=4&&trained(ORATOR)?4:0);}

int hpMax(){return 100+rpgHealth()+int(Artisan::bonus(Artisan::CAN))+(has(HK1)?10:0)-story.g.tradeoff*5+((story.trade&1)?10:0)-story.scar+(story.origin==2?18:0)+(story.ritual?6:0);}
float hp=100,charge=0,signal=100,stamina=100;
float attackCD=0,dashCD=0,evade=0,iFrames=0,swing=0,swingTime=0,comboTime=0,castTimer=0,hitTimer=0,damage=0,faceLock=0,waitAction=0;
float guardBuff=0,practiceTime=0;
int combo=0,attackType=0,actionCount=0,actions[3]={},potions=1;
namespace InputBuf102 {
 constexpr float Window=.11f;
 int kind=-1;float timer=0;
 void clear(){kind=-1;timer=0;}
 void push(int k){if(k>=0&&k<=2){kind=k;timer=Window;}}
 void tick(float dt){if(timer>0){timer=mx(0,timer-dt);if(timer<=0)kind=-1;}}
}
#include "chain105.hpp"
bool tact=false,connecting=false,didParry=false;
struct Foe{
 V pos,aim;float hp,maxHP,delay,wind,stun,hit,slash,stride,yaw,death;
};
Foe foes[2]={};
#include "combat_fx.hpp"
bool inFight(){return story.stage==6&&page!=11;}
bool testing=false,tracking=false;
float weatherClock(){return zone==3?Grove::w.seconds:Road::pact.seconds;}
namespace Implant30 {void reset();void clear();}int pageBeforeReset=0;
#include "feel21.hpp"
#include "defense22_state.hpp"
#include "battle_state.hpp"
#include "stealth77_state.hpp"
#include "age84_state.hpp"
#include "spirit85_state.hpp"
#include "realm86_state.hpp"
#include "gait19.hpp"
#include "motion26.hpp"
bool wet(V p){return zone==3?Grove::level(p)<.017f:zone==2&&p.z<9&&p.z> -5.44&&fabsf(p.x)<3.54;}
float floorY(V p){return zone==3?Grove::level(p):wet(p)?-.12f:zone==0?.296f:.323f;}

#include "mocap36.hpp"
#include "m2m_actions.hpp"
#include "anim35.hpp"
void message(const char*s,float t=2.5f){snprintf(notice,sizeof(notice),"%s",s);noticeTime=t;}
void cursorMode(){
 if(testing)return;
 bool pointer=Artisan::open||Kit::open||menu||page||journal||help||book||tree.open;
 SDL_SetRelativeMouseMode(pointer?0:1);SDL_ShowCursor(pointer?1:0);
}
void pauseGame(bool state){if(state){InputBuf102::clear();Feel21::cancel();Defense22::stop();if(Drum24::open)Drum24::close();}if(state&&!menu)choice=9;if(state)lookout=false;if(state&&Kit::open)Kit::key(41);if(state){Relic::cancel(false);Artisan::open=false;}if(state&&tree.open){tree.open=false;folio.mode=0;}menu=state;cursorMode();}
void openPage(int state){if(Border74::active()&&state==71)return;if(state){InputBuf102::clear();Feel21::cancel();Defense22::stop();if(Drum24::open)Drum24::close();}page=state;answer=0;noticeTime=0;Lore47::onPage(state);cursorMode();}
#include "roots.hpp"
#include "life.hpp"
extern "C" char* SDL_GetPrefPath(const char*,const char*);
extern "C" void SDL_free(void*);
char saveFile[4096]={};
float saveFlash=0,saveError=0;
bool restoredBackup=false;
int saveHealth=0; // 0=new slot, 1=ok, 2=recovered, -1=damaged
#include "slots94.hpp"
const char*slotName[]={"esik","pazar","lonca","vardun","yol","ferrum","duvar","final","arena"};
int slot(){return arena?8:Road::jump?4+Road::jump:Road::shortcut?4:woodland?3:directRPG?2:directMarket?1:0;}
bool fileCRC(FILE*f,u32 &v){
 long size=ftell(f);if(size<0||size>65536||fseek(f,0,SEEK_SET))return false;
 u8 buf[2048];v=crc32(0,nullptr,0);
 while(size>0){size_t n=std::min(size,2048L);if(fread(buf,1,n,f)!=n)return false;v=crc32(v,buf,n);size-=n;}
 return fseek(f,0,SEEK_CUR)==0;
}
bool storeError(){saveError=6;message("Kaydedilemedi. Disk alanını ve izinleri kontrol et.",6);return false;}

void storage(){
 if(testing)return;
 char*p=SDL_GetPrefPath("Omni",Slice58::active?"VeraxisDemo58":"Veraxis");
 *saveFile=0;restoredBackup=false;saveHealth=0;
 if(p){Slots94::path(saveFile,sizeof(saveFile),p,slotName[slot()],Slots94::current);SDL_free(p);}
}
// Each slot has a persistent lock inode. Never unlink it while another process may hold it.
#include <fcntl.h>
#include <sys/file.h>
namespace Save33 {
 struct Lock{
  int fd=-1;
  explicit Lock(const char*name){
   char path[4140];snprintf(path,sizeof(path),"%s.lock",name);
   fd=open(path,O_CREAT|O_RDWR|O_CLOEXEC,0600);
   if(fd>=0&&flock(fd,LOCK_EX|LOCK_NB)){close(fd);fd=-1;}
  }
  ~Lock(){if(fd>=0)close(fd);}
  Lock(const Lock&)=delete;Lock&operator=(const Lock&)=delete;
 };
 bool syncDirectory(const char*file){
  char dir[4140];snprintf(dir,sizeof(dir),"%s",file);char*p=strrchr(dir,'/');
  if(p){if(p==dir)p[1]=0;else *p=0;}else strcpy(dir,".");
  int fd=open(dir,O_RDONLY|O_DIRECTORY|O_CLOEXEC);
  if(fd<0)return false;
  int result=fsync(fd);close(fd);return result==0;
 }
}
bool writeGame(bool pinned=false){
 if(testing||arena||Realm86::preview||Spirit85::preview||Age84::preview||Stealth77::preview||World76::preview||Life75::preview||Border74::preview||Polity23::preview||Raid24::preview||Motion26::preview)return false;
 char tmp[4140],name[4110],backup[4120];
 snprintf(name,sizeof(name),"%s%s",saveFile,pinned?".pin":"");
 snprintf(tmp,sizeof(tmp),"%s.tmp.XXXXXX",name);
 snprintf(backup,sizeof(backup),"%s.bak",name);
 if(!*saveFile)return storeError();
 Save33::Lock lock(name);
 if(lock.fd<0){saveError=6;message("Kayıt yuvası kilitli veya erişilemiyor.",6);return false;}
 int fd=mkstemp(tmp);
 if(fd<0)return storeError();
 FILE*f=fdopen(fd,"w+b");
 if(!f){close(fd);unlink(tmp);return storeError();}
 Memory snapshot=story;
 Road::savePosition();Border74::remember();Evac25::remember();Scenes48::remember();Frontier66::s.cityClock=Grove::w.seconds;
 if(Realm86::active()){snapshot.stage=5;snapshot.phase=0;Grove::w.location=Realm86::anchor;Grove::w.view=Realm86::view;Grove::w.life=mx(1,hp);Grove::w.stock=potions;}
 if(zone==3){
  auto &w=Grove::w;
  if(story.stage==6||page==65){snapshot.stage=5;w.location=Road::s.step==Road::SORTIE&&Road::pact.battle==1?V{179,0,-80}:Grove::camps[w.last]+Z*3.4f;w.life=hpMax();w.stock=2+trained(BOTANY);w.view=Road::s.step==Road::SORTIE&&Road::pact.battle==1?PI*.5:0;}
  else{w.location=hero;w.life=hp;w.view=yaw;w.stock=potions;}
 }
 bool ok=fwrite(&snapshot,sizeof(snapshot),1,f)==1;
 if(ok)ok=fwrite(&Kit::bag,sizeof(Kit::bag),1,f)==1&&fwrite(&Grove::ex,sizeof(Grove::ex),1,f)==1;
 if((woodland||Road::s.step)&&ok)ok=fwrite(&Grove::w,sizeof(Grove::w),1,f)==1
  &&fwrite(&Grove::frontier,sizeof(Grove::frontier),1,f)==1;
 if(ok)ok=fwrite(&Society::s,sizeof(Society::s),1,f)==1&&fwrite(&Artisan::s,sizeof(Artisan::s),1,f)==1&&fwrite(&Relic::s,sizeof(Relic::s),1,f)==1&&fwrite(&Polity23::s,sizeof(Polity23::s),1,f)==1&&fwrite(&Raid24::s,sizeof(Raid24::s),1,f)==1&&fwrite(&Evac25::s,sizeof(Evac25::s),1,f)==1&&fwrite(&Lore47::s,sizeof(Lore47::s),1,f)==1&&fwrite(&Scenes48::s,sizeof(Scenes48::s),1,f)==1&&fwrite(&Chronicle49::s,sizeof(Chronicle49::s),1,f)==1&&fwrite(&Frontier66::s,sizeof(Frontier66::s),1,f)==1&&fwrite(&Border74::s,sizeof(Border74::s),1,f)==1&&fwrite(&Life75::s,sizeof(Life75::s),1,f)==1&&fwrite(&World76::s,sizeof(World76::s),1,f)==1&&fwrite(&Stealth77::s,sizeof(Stealth77::s),1,f)==1&&fwrite(&Age84::s,sizeof(Age84::s),1,f)==1&&fwrite(&Spirit85::s,sizeof(Spirit85::s),1,f)==1&&fwrite(&Realm86::s,sizeof(Realm86::s),1,f)==1&&fwrite(&Road::data,sizeof(Road::data),1,f)==1;
 u32 crc=0;
 if(ok)ok=fwrite(&Road::pact,sizeof(Road::pact),1,f)==1&&fileCRC(f,crc);
 crc=crc32(crc,(const u8*)&Road::s,sizeof(Road::s));
 if(ok)ok=fwrite(&crc,4,1,f)==1&&fwrite(&Road::s,sizeof(Road::s),1,f)==1&&!fflush(f)&&!fsync(fileno(f));
 if(fclose(f)||!ok){unlink(tmp);return storeError();}
 if(!pinned&&saveHealth==1&&access(name,F_OK)==0){
  char next[4130];snprintf(next,sizeof(next),"%s.tmp",backup);unlink(next);
  if(link(name,next)||rename(next,backup)||!Save33::syncDirectory(name)){unlink(next);unlink(tmp);return storeError();}
 }
 if(rename(tmp,name)){unlink(tmp);return storeError();}
 if(!pinned)saveHealth=1;
 if(!Save33::syncDirectory(name)){
  saveError=6;message("Kayıt yazıldı; disk kalıcılığı doğrulanamadı.",6);return false;
 }
 saveFlash=1.38f;saveError=0;
 return true;
}
void checkpoint(){writeGame(false);}
bool readGame(const char*file,bool allowLegacy){
 FILE*f=*file?fopen(file,"rb"):nullptr;
 int legacy=0;
 if(!f&&!allowLegacy)return false;
 if(!f&&*saveFile){
  char suffix[32];Slots94::path(suffix,sizeof(suffix),"","",Slots94::current);
  const size_t n=strlen(saveFile),k=strlen(suffix);
  if(n>k&&!strcmp(saveFile+n-k,suffix)){
   for(int rev:Slots94::versions){
    if(rev==Slots94::current||rev<8)continue;
    if(rev<11&&Road::jump&&(Road::jump==3||rev!=10))continue;
    char path[4096];memcpy(path,saveFile,n-k);
    Slots94::path(path+n-k,sizeof(path)-n+k,"","",rev);
    bool backup=false;f=Slots94::open(path,rev,backup);
    if(f){legacy=rev>=11?0:rev;restoredBackup=backup;break;}
   }
  }
 }
 if(!f&&Road::shortcut)return false;
 if(!f&&*saveFile){
  char path[4096];snprintf(path,sizeof(path),"%s",saveFile);
  char *p=strrchr(path,'/');if(p){strcpy(p+1,woodland?"vardun-v7.dat":directRPG?"lonca-v7.dat":directMarket?"pazar-v7.dat":"esik-v7.dat");f=fopen(path,"rb");if(f)legacy=7;}
 }
 if(!f&&*saveFile&&!woodland){
  char path[4096];snprintf(path,sizeof(path),"%s",saveFile);
  char *p=strrchr(path,'/');if(p){strcpy(p+1,directRPG?"lonca-v6.dat":directMarket?"pazar-v6.dat":"esik-v6.dat");f=fopen(path,"rb");if(f)legacy=6;}
 }
 if(!f&&*saveFile&&!directRPG&&!woodland){
  char path[4096];snprintf(path,sizeof(path),"%s",saveFile);
  char *p=strrchr(path,'/');
  if(p){strcpy(p+1,directMarket?"pazar-v5.dat":"esik-v5.dat");f=fopen(path,"rb");legacy=5;}
  if(p&&!directMarket&&!f){strcpy(p+1,"esik-v4.dat");f=fopen(path,"rb");legacy=4;if(!f){strcpy(p+1,"esik-v2.dat");f=fopen(path,"rb");legacy=2;}}
 }
 if(!f)return false;
 Memory x{};int size=legacy==2?int((char*)&x.phase-(char*)&x):legacy==4?int((char*)&x.g-(char*)&x):legacy==5?int((char*)&x.heroBuild-(char*)&x):sizeof(x);
 bool ok=fread(&x,1,size,f)==size_t(size);
 Grove::Record rec{};Grove::Frontier front{};Road::State progress{};Society::State soc{};Artisan::State craft{};Relic::State relic{};Polity23::State political{};Raid24::State raid{};Evac25::State evac{};bool evacLoaded=false,socLoaded=false,craftLoaded=false;
 Kit::Bag kit{};Grove::Expedition trip{};
 Road::Trace ext{};Lore47::State lore{};Scenes48::State scenes{};Chronicle49::State chronicle{};Frontier66::State frontier66{};Border74::State border74{};Life75::State life75{};World76::State world76{};Stealth77::State stealth77{};Age84::State age84{};Spirit85::State spirit85{};Realm86::State realm86{};
 if((!legacy||legacy>=9)&&ok){
  ok=fread(&kit,sizeof(kit),1,f)==1&&fread(&trip,sizeof(trip),1,f)==1&&kit.valid();
  auto valid=[](V a){return fabsf(a.x)<=200&&fabsf(a.z)<=200;};
  ok=ok&&valid(trip.forestAt)&&valid(trip.marketAt)&&std::isfinite(trip.marketView)&&std::isfinite(trip.forestView);
  ok=ok&&(trip.fields==0||trip.fields==1)&&trip.selected>=0&&trip.selected<6&&trip.cargo>=-1&&trip.cargo<6;
 }
 if((!legacy||legacy>=8)&&ok){
  long bytes=ftell(f);
  ok=!fseek(f,-long(sizeof(progress)),SEEK_END)&&ftell(f)>=bytes&&fread(&progress,sizeof(progress),1,f)==1;
  ok=ok&&progress.magic==803159&&progress.step>=0&&progress.step<=(!legacy?Road::CODA:legacy==10?Road::DONE:Road::END)&&progress.offered>=-1&&progress.offered<8;
  ok=ok&&(!progress.cost||x.path!=1||progress.offered>=0)&&(!progress.forest||progress.step>=Road::POOL);
  ok=ok&&progress.pieces>=0&&progress.pieces<=3&&!(progress.step==Road::PROOF&&progress.pieces>=3);
  ok=ok&&progress.choice>=0&&progress.choice<8&&fabsf(progress.place.x)<10&&fabsf(progress.place.z)<(progress.step>=Road::SOUND&&progress.step<=Road::CITY?92:14)&&std::isfinite(progress.view);
  ok=ok&&(!progress.step||x.path>=0)&&!fseek(f,bytes,SEEK_SET);
 }
 if(woodland||progress.step){
  ok=ok&&fread(&rec,sizeof(rec),1,f)==1&&rec.magic==715443&&rec.last>=0&&rec.last<3&&rec.waypoint>=0&&rec.waypoint<Grove::mapCount&&((!progress.step||progress.forest)?x.stage==5:x.stage>=8);
  ok=ok&&std::isfinite(rec.seconds)&&fabsf(rec.location.x)<=(legacy&&legacy<9?59:200)&&fabsf(rec.location.z)<=(legacy&&legacy<9?57:200)&&std::isfinite(rec.view);
 }
 Road::Pact pact{};
 if(!legacy&&ok){
  // V11-13: no frontier, V14-15: frontier on world slots, V16: additional society block.
  long at=ftell(f);ok=at>=0&&!fseek(f,0,SEEK_END);long remain=ftell(f)-at;ok=ok&&!fseek(f,at,SEEK_SET);
  long tail=sizeof(ext)+sizeof(pact)+4+sizeof(progress);
  bool wild=woodland||progress.step;
  bool has86=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle))+long(sizeof(frontier66))+long(sizeof(border74))+long(sizeof(life75))+long(sizeof(world76))+long(sizeof(stealth77))+long(sizeof(age84))+long(sizeof(spirit85))+long(sizeof(realm86));
  if(has86)remain-=sizeof(realm86);
  bool has85=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle))+long(sizeof(frontier66))+long(sizeof(border74))+long(sizeof(life75))+long(sizeof(world76))+long(sizeof(stealth77))+long(sizeof(age84))+long(sizeof(spirit85));
  if(has85)remain-=sizeof(spirit85);
  bool has84=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle))+long(sizeof(frontier66))+long(sizeof(border74))+long(sizeof(life75))+long(sizeof(world76))+long(sizeof(stealth77))+long(sizeof(age84));
  if(has84)remain-=sizeof(age84);
  bool has77=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle))+long(sizeof(frontier66))+long(sizeof(border74))+long(sizeof(life75))+long(sizeof(world76))+long(sizeof(stealth77));
  if(has77)remain-=sizeof(stealth77);
  bool has76=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle))+long(sizeof(frontier66))+long(sizeof(border74))+long(sizeof(life75))+long(sizeof(world76));
  if(has76)remain-=sizeof(world76);
  bool has75=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle))+long(sizeof(frontier66))+long(sizeof(border74))+long(sizeof(life75));
  if(has75)remain-=sizeof(life75);
  bool has74=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle))+long(sizeof(frontier66))+long(sizeof(border74));
  if(has74)remain-=sizeof(border74);
  bool has66=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle))+long(sizeof(frontier66));
  if(has66)remain-=sizeof(frontier66);
  bool hasChronicle=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes))+long(sizeof(chronicle));
  if(hasChronicle)remain-=sizeof(chronicle);
  bool hasScenes=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore))+long(sizeof(scenes));
  if(hasScenes)remain-=sizeof(scenes);
  bool hasLore=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac))+long(sizeof(lore));
  if(hasLore)remain-=sizeof(lore);
  bool hasEvac=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid))+long(sizeof(evac));
  if(hasEvac)remain-=sizeof(evac);
  bool hasRaid=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political))+long(sizeof(raid));
  if(hasRaid)remain-=sizeof(raid);
  bool hasPolitics=remain==tail+long(wild?sizeof(front):0)+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))+long(sizeof(political));
  if(hasPolitics)remain-=sizeof(political);
  if(wild&&(remain==tail+long(sizeof(front))||remain==tail+long(sizeof(front))+long(sizeof(soc))||remain==tail+long(sizeof(front))+long(sizeof(soc))+long(sizeof(craft))||remain==tail+long(sizeof(front))+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic)))){
   ok=ok&&fread(&front,sizeof(front),1,f)==1&&front.valid();remain-=sizeof(front);
  }
  if(remain==tail+long(sizeof(soc))||remain==tail+long(sizeof(soc))+long(sizeof(craft))||remain==tail+long(sizeof(soc))+long(sizeof(craft))+long(sizeof(relic))){ok=ok&&fread(&soc,sizeof(soc),1,f)==1&&soc.valid();socLoaded=true;remain-=sizeof(soc);}
  if((remain==tail+long(sizeof(craft))||remain==tail+long(sizeof(craft))+long(sizeof(relic)))&&socLoaded){ok=ok&&fread(&craft,sizeof(craft),1,f)==1&&craft.valid();craftLoaded=true;remain-=sizeof(craft);}
  if(remain==tail+long(sizeof(relic))&&craftLoaded){ok=ok&&fread(&relic,sizeof(relic),1,f)==1&&relic.valid(craft);remain-=sizeof(relic);}
  if(hasPolitics)ok=ok&&fread(&political,sizeof(political),1,f)==1&&political.valid();
  if(hasRaid)ok=ok&&fread(&raid,sizeof(raid),1,f)==1&&raid.valid();
  if(hasEvac){ok=ok&&fread(&evac,sizeof(evac),1,f)==1&&evac.valid();evacLoaded=true;}
  if(hasLore)ok=ok&&fread(&lore,sizeof(lore),1,f)==1&&lore.valid();
  if(hasScenes)ok=ok&&fread(&scenes,sizeof(scenes),1,f)==1&&scenes.valid();
  if(hasChronicle)ok=ok&&fread(&chronicle,sizeof(chronicle),1,f)==1&&chronicle.valid()&&(!(chronicle.memory>0&&chronicle.memory<4)||progress.step==Road::HUNT);
  if(has66)ok=ok&&fread(&frontier66,sizeof(frontier66),1,f)==1&&frontier66.valid();
  if(has74)ok=ok&&fread(&border74,sizeof(border74),1,f)==1&&border74.valid();
  if(has75)ok=ok&&fread(&life75,sizeof(life75),1,f)==1&&life75.valid();
  if(has76)ok=ok&&fread(&world76,sizeof(world76),1,f)==1&&world76.valid();
  else if(has75&&ok){world76.last=soc.tick;for(int i=0;i<Life75::count;i++)world76.favor[i]=life75.stage[i]==4;}
  if(has77)ok=ok&&fread(&stealth77,sizeof(stealth77),1,f)==1&&stealth77.valid();else stealth77.last=soc.tick;
  if(has84)ok=ok&&fread(&age84,sizeof(age84),1,f)==1&&age84.valid();else age84.last=soc.tick;
  if(has85)ok=ok&&fread(&spirit85,sizeof(spirit85),1,f)==1&&spirit85.valid();
  if(has86)ok=ok&&fread(&realm86,sizeof(realm86),1,f)==1&&realm86.valid();
  ok=ok&&remain==tail;
 }
 if(!legacy||legacy==10)ok=ok&&fread(&ext,sizeof(ext),1,f)==1&&ext.valid();
 if(!legacy){
  u32 actual=0,stored=0;
  ok=ok&&fread(&pact,sizeof(pact),1,f)==1&&pact.valid()&&fileCRC(f,actual)&&fread(&stored,4,1,f)==1;
  ok=ok&&stored==crc32(actual,(const u8*)&progress,sizeof(progress));
  ok=ok&&(progress.step!=Road::GRID||pact.picks<3)&&(progress.step!=Road::CODA||pact.ending>0);
 }
 if(!legacy||legacy==10)ok=ok&&fseek(f,sizeof(progress),SEEK_CUR)==0&&fgetc(f)==EOF;
 fclose(f);
 if(x.phase<0||x.phase>3||x.scar<0||x.scar>18||x.answers<0||x.answers>63)return false;
 if(x.stage!=6)x.phase=0;
 if(!ok||x.magic!=247128||x.stage<0||x.stage>9||x.origin< -1||x.origin>2||x.path< -1||x.path>2||(x.stage>=6&&x.path<0)||(x.stage>0&&x.origin<0)||x.style<0||x.style>3||x.kaiReply< -1||x.kaiReply>2)return false;
 if(x.heroBuild.background< -1||x.heroBuild.background>5)return false;
 for(int s:x.heroBuild.slots)if(s< -1||s>=12)return false;
 if(x.heroBuild.quest<0||x.heroBuild.quest>6)return false;
 if(x.g.level<1||x.g.level>30||x.g.trace<0||x.g.trace>3||x.g.receipt<0||x.g.receipt>4)return false;
 if(legacy&&legacy<5){
  if(x.stage>=3){x.g.cup=1;x.g.recipients=7;x.g.receipt=x.stage>3?3:0;}
  x.g.level=1+x.stage;x.g.bp=2*x.g.level;x.g.gxp=6+4*x.stage;
  if(x.path>=0)x.g.yp[x.path]=24;
 }
 Kit::bag=kit;Kit::open=false;Kit::clearMotion();Grove::ex=trip;
 if(legacy&&legacy<9&&(woodland||progress.step)){
  // Preserve a camp-relative position. Else rescale world distance, with a safe fallback.
  V p=rec.location;bool placed=false;V old[]={{0,0,-43},{-44,0,0},{0,0,43}};
  for(int i=0;i<3;i++)if(dxz(p,old[i])<10.7f){p=Grove::camps[i]+(p-old[i]);placed=true;break;}
  if(!placed)p={lim(p.x*4,-198,198),0,lim(p.z*4,-198,198)};
  Grove::layout();
  rec.location=Grove::pass(p)?Grove::floor(p):Grove::camps[rec.last]+Z*3.4f;
 }
 if(!socLoaded)soc.tick=Society::clock(rec.seconds);
 Society::s=soc;Polity23::s=political;Polity23::runtime();
 if(!craftLoaded)craft.stockTick=Society::clock(rec.seconds);
 Artisan::s=craft;Artisan::open=false;Relic::s=relic;Relic::resetRuntime();
 Road::pact=pact;Grove::w=rec;Grove::frontier=front;Road::s=progress;Road::data=ext;
 clearSequence105();Defense22::cancelRiposte();story=x;Realm86::s=realm86;Realm86::runtime();Spirit85::s=spirit85;Spirit85::runtime();Age84::s=age84;Age84::runtime();Stealth77::s=stealth77;Stealth77::runtime();World76::s=world76;Life75::s=life75;Life75::selected=Life75::bookID=-1;Border74::s=border74;Frontier66::s=frontier66;if(!woodland&&!progress.step)Grove::w.seconds=mx(frontier66.cityClock,float(soc.tick)*30.f);Chronicle49::s=chronicle;Scenes48::s=scenes;Scenes48::runtime();Lore47::s=lore;Lore47::clearRuntime();Raid24::resetRuntime();Raid24::s=raid;Evac25::s=evac;Evac25::runtime();if(!evacLoaded)Evac25::migrate();return true;
}
bool canContinue(){
 restoredBackup=false;
 bool exists=*saveFile&&access(saveFile,F_OK)==0;
 if(exists&&readGame(saveFile,false)){saveHealth=1;return true;}
 char other[4112];snprintf(other,sizeof(other),"%s.bak",saveFile);
 if(readGame(other,false)){restoredBackup=true;saveHealth=2;return true;}
 if(!exists&&readGame(saveFile,true)){saveHealth=0;return true;}
 saveHealth=exists?-1:0;return false;
}
void camera(){
 if(cameraMode==1){pitch=-.94;fov=47;}
 float sway=Feel21::reduced?0.f:bob;
 V d=forward(),r=norm(cross(d,Y));
 if(cameraMode==2){eye=hero+Y*(1.62f+sway-.44f*Polity23::crouchMix);return;}
 V pivot=hero+Y*(cameraMode==1?.63f:1.416f+sway*.24f-.30f*Polity23::crouchMix);
 float lenCam=cameraMode==1?(boss()?12.4f:9.1f):boss()?5.39f:4.23f;
 if(cameraMode==0){V shoulder=r*(inFight()?(boss()?.81f:1.07f):.91f);if(zone<2&&fabsf(pivot.x+shoulder.x)>3.95f)shoulder=-shoulder;pivot=pivot+shoulder;}
 for(float j=.45;j<lenCam;j+=.13){
  V q=pivot-d*j;
  bool hit=q.y<floorY(q)+.31||Evac25::cameraBlocked(q);
  if(zone==3&&(Grove::collide(q,.25,true)||(!Grove::field()&&q.x>200.55)))hit=true;
  if(zone==8&&q.y<2.9f&&fabsf(q.z-3.3f)<.28f&&(!Polity23::pass(q)))hit=true;
  if((zone==13||zone==14||zone==17)&&(fabsf(q.x)>8.64||q.z< -12))hit=true;
  if(zone==0&&fabsf(q.x)>4.87&&q.y<4.2)hit=true;
  if(zone<2&&q.y>3.21&&q.y<5.6&&fabsf(q.x)<4.35&&cameraMode==1)continue;
  if(zone==1){
   if(fabsf(q.x)>4.29f||q.z< -12.03f||q.z>13.99f)hit=true;
   if(q.y>3.29f&&q.y<6.8f&&fabsf(q.x)>3.36f&&cameraMode!=1)hit=true;
  }
  if(zone==2){
   if(fabsf(q.x)>6.69)hit=true;
   if(fabsf(q.z+4.34)<.98&&fabsf(fabsf(q.x)-5.38)<.89)hit=true;
   if(fabsf(q.z-13.54)<.98&&fabsf(fabsf(q.x)-5.84)<.85)hit=true;
   if(fabsf(q.z+4.65)<.61&&fabsf(q.x)<3.57)hit=true;
  }
  if(hit){lenCam=mx(.38,j-.14);break;}
 }
 eye=pivot-d*lenCam;
}
void positionAt(V p){
 Kit::clearMotion();CombatFX::clear();Feel21::clear();Defense22::clear();clearSequence105();practiceTime=0;connecting=false;
 hero=p;hero.y=floorY(p);yaw=bodyAngle=0;faceLock=0;Motion26::reset();pitch=cameraMode==1?-.94:-.171;
 fov=cameraMode==1?47:55;walk=gaitPhase=bob=glide=speedMix=0;Anim35::reset();facing=-Z;moveDir={};stepWave.z=9;camera();shadowDirty=true;
}
void battle(){
 story.phase=story.answers=0;fight=Trial{};skill=Effects{};book=false;
 story.stage=6;phaseStart=story;zone=2;positionAt({0,0,7.73});
 hp=hpMax();potions=1+story.herb;signal=stamina=100;charge=story.clue?72:52;
 guardBuff=12*rpg.pledge+(story.cogs==1?18:0)+((story.trade&2)?10:0);
 if(story.link&&route()==1&&story.style==1)guardBuff+=has(FK4)?24:15;
 if(story.link&&route()==2&&story.style==1)charge+=20;
 if(story.trade&4)charge+=8;
 if(story.link&&route()==0&&story.lesson==1)charge+=10;
 charge=mn(100,charge);
 attackCD=dashCD=evade=iFrames=swing=comboTime=castTimer=hitTimer=faceLock=waitAction=0;clearSequence105();
 combo=actionCount=0;tracking=false;tact=connecting=false;redHit=slowFx=0;
 foes[0]={{-.68f,-.12f,2.5f},{},262,262,story.path==2?3.f:.85f,0,0,0,0,0,PI,0};
 foes[1]={{2.06f,-.12f,-.37f},{},177,177,3.15,0,0,0,0,0,PI,0};
 freshPlus();message("Primus devriyesi     /     P   Beceri ağacı      B   Güçler",3);
}
void arrive(int area){
 Implant30::clear();
 plus.stand=0;zone=area;positionAt({0,0,zone==2?11.67f:11.4f});sceneTitle=3.65;pitch=cameraMode==1?-.94:(zone==2?-.053:-.12);camera();
 for(int i=0;i<3;i++)seal[i]=(story.stones>>i)&1;
 opened=story.stage>=7?1:0;flash=0;
}
void resumeGame(){
 Implant30::clear();
 if(Border74::active()){Border74::restore();return;}
 if(Road::s.step){Road::restore();return;}
 if(woodland){Grove::begin(true);return;}
 openPage(0);journal=help=false;tact=false;actionCount=0;slowFx=0;
 arrive(Evac25::s.visit?0:story.stage<2?0:story.stage<4?1:2);hp=hpMax();Evac25::restorePosition();Scenes48::restorePosition();
 if(zone==1&&g.cup)plus.prime=1;
 if(story.stage==6){if(story.phase)startTrial(story.phase);else battle();}
 if(story.stage>=7)potions=story.stock;
 if(story.stage==7)openPage(12);
 if(story.stage==9)openPage(13);
 cursorMode();
}
void newMarket(){
 Kit::bag=Kit::Bag{};
 story=Memory{};story.origin=0;story.stage=2;story.ritual=1;earn(0,2,5,1);earn(1,1,4,1);
 resumeGame();checkpoint();message(directRPG?"U   Karakter     O   Meslekler     /     Esma pazarın ilerisinde.":"İlk Temas    /    Kai pazarın ortasında.   P   Beceriler",4);
}
void reset(){
 clearSequence105();Defense22::cancelRiposte();
 Realm86::s=Realm86::State{};Realm86::runtime();Spirit85::s=Spirit85::State{};Spirit85::runtime();Age84::s=Age84::State{};Age84::runtime();Stealth77::s=Stealth77::State{};Stealth77::runtime();World76::s=World76::State{};Life75::s=Life75::State{};Life75::selected=Life75::bookID=-1;
 Border74::s=Border74::State{};
 Chronicle49::s=Chronicle49::State{};Frontier66::s=Frontier66::State{};
 Scenes48::s=Scenes48::State{};Scenes48::runtime();
 Lore47::s=Lore47::State{};Lore47::clearRuntime();
 Implant30::reset();Weather30::clear();
 Evac25::s=Evac25::State{};Evac25::runtime();
 Raid24::resetRuntime();Raid24::s=Raid24::State{};
 Polity23::reset();
 prologue=hitPause=0;
 lookout=false;
 Kit::bag=Kit::Bag{};Kit::clearMotion();Kit::open=false;
 Grove::ex=Grove::Expedition{};if(zone==3)loadedZone=-1;
 Road::pact=Road::Pact{};Road::data=Road::Trace{};Road::s=Road::State{};Grove::w=Grove::Record{};Grove::frontier=Grove::Frontier{};Society::s=Society::State{};Artisan::s=Artisan::State{};Artisan::open=false;Relic::s=Relic::State{};Relic::resetRuntime();
 tree=TreeMode{};folio=Folio{};plus=CombatPlus{};
 if(Polity23::preview){
  story=Memory{};story.origin=0;story.path=0;story.stage=9;story.ritual=1;story.link=1;g.level=8;g.vk=75;
  rpg.material[1]=6;rpg.material[2]=6;g.bp=12;for(auto &v:g.yp)v=30;
  openPage(0);Road::enter(Road::GATE,true);hp=hpMax();message("Luxora denemesi / F12 Siyaset, E Kontrol, Alt Gizlilik (kayıtsız).",6);return;
 }
 if(Road::jump){Road::preview();return;}
 if(Road::shortcut){Road::initial();return;}
 if(woodland){Grove::begin(false);checkpoint();return;}
 if(arena){practice();return;}
 fight=Trial{};skill=Effects{};book=false;story=Memory{};playTime=0;attackCD=dashCD=swing=castTimer=evade=redHit=faceLock=hitTimer=0;
 foes[0]=foes[1]=Foe{};noticeTime=0;if(directMarket||directRPG)newMarket();else{resumeGame();checkpoint();}
}
bool legal(V p){
 if(Realm86::active())return Realm86::legal(p);
 if(zone==20)return Border74::legal(p);
 if(zone>=4)return Road::pass(p)&&Polity23::pass(p);
 if(zone==3)return Grove::pass(p);
 float x=fabsf(p.x),z=p.z;
 if(zone<2){
  if(!Evac25::pass(p))return false;
  if(x>(zone==0?4.65f:4.14f)||z>13.18||z< -10.45)return false;
  if(zone==0&&(dxz(p,ash)<1.04||(!Evac25::visiting()&&dxz(p,eren)<.62)))return false;
  if(zone==1&&dxz(p,arbitrator)<.60)return false;
  if(zone==1&&(dxz(p,relayPoint)<.48||dxz(p,bookseller)<.5))return false;
  if(zone==1&&(dxz(p,kai)<.63||dxz(p,kai+Z*1.03)<1.09))return false;
  return true;
 }
 if(x>6.49f||z>14.56f||z< -9.56f)return false;
 if(fabsf(z+4.65)<.925&&x<2.22)return false;
 if(fabsf(z+4.65)<.59&&x<3.11&&x>1.66)return false;
 if(fabsf(z+4.34)<1.29&&fabsf(x-5.38)<1.28)return false;
 if(fabsf(z-13.54)<1.24&&fabsf(x-5.84)<1.19)return false;
 for(auto p0:pillars)if(fabsf(p.x-p0.x)<.76&&fabsf(z-p0.z)<.745)return false;
 V q={x,0,z};
 for(V lp:{V{3.48,0,9.52},V{3.89,0,3.7},V{4.07,0,-2.44},V{5.84,0,-8.97}})
  if(dxz(q,lp)<.57)return false;
 return true;
}
void shift(V&who,V delta){
 int pieces=1+int(len(delta)/.11);
 for(int i=0;i<pieces;i++){
  V p=who+X*(delta.x/pieces);if(legal(p))who=p;
  p=who+Z*(delta.z/pieces);if(legal(p))who=p;
 }
}
void move(V delta,float dt){
 V old=hero;shift(hero,delta);
 if(inFight())for(auto&e:foes)if(e.hp>0&&dxz(e.pos,hero)<.86)
  shift(hero,norm(planar(hero-e.pos))*(.86-dxz(e.pos,hero)));
 float d=dxz(old,hero);walk+=d;Motion26::moved(old,dt);
 if(Anim35::enabled&&Anim35::driving)Anim35::advanceMove(d,dt);
 float previous=gaitPhase;gaitPhase=fmodf(gaitPhase+d*TAU/lerp(1.31f,2.10f,Kit::run),TAU);
 bool water=wet(hero);Stealth77::movement(d/mx(.001f,dt),water);
 if(d>.002f&&(int(previous/PI)!=int(gaitPhase/PI)||gaitPhase<previous)){
  Audio::event(water?-2:-1);
  if(water)stepWave={hero.x,hero.z,0};
 }
 if(!Anim35::enabled||!Anim35::driving)speedMix=lerp(speedMix,d>.0001?lim(d/mx(.001f,dt*1.72f)):0,Motion26::damp(dt,d>.0001f?13.f:16.f));
 bob=.021f*sinf(gaitPhase*2)*speedMix;
 hero.y=lerp(hero.y,floorY(hero),lim(14*dt));
}
int nearest(){
 if(zone!=2||inFight())return -1;
 for(int i=0;i<3;i++)if(!(story.stones&(1<<i))&&dxz(hero,pillars[i])<2.14)return i;
 return -1;
}
V targetPoint(){
 if(Scenes48::objective())return Scenes48::target();
 if(Evac25::visiting())return exitPoint;
 if(Evac25::task())return Evac25::goal();
 switch(story.stage){
  case 0:return eren;
  case 1:case 3:return exitPoint;
  case 2:return kai;
  case 4:case 5:return border;
  case 6:return foes[0].hp>0?foes[0].pos:foes[1].pos;
  default:return story.stage==8&&!story.link?teacher:finishSpot;
 }
}
bool training(){return story.stage==8&&!story.link;}
const char*lessons[]={"Sarka'nın testine gir","Künmelek ile konuş","Terminale bağlan"};
const char*goal[]={"Eren Kün ile konuş","Kuzey kapısından ayrıl","Kai Valdimyr'ı bul","Doğu kapısına git","Kara Duvar'ı incele","Güç yolunu seç","Primus devriyesini yen","Bir yetenek öğren","Geçidin yankısını dinle","Kızıl Eşik tamamlandı"};
const char*goalText(){if(Scenes48::objective())return Scenes48::goal();if(Evac25::visiting())return "Oba yardımı / Vapora’ya dönüş";if(Evac25::task())return Evac25::goalText();if(cityContact())return g.cup?"Kai ile konuş":"İki bardaklı masayı bul";if(boss())return trials[story.phase];return training()?lessons[route()]:goal[story.stage];}
namespace Living {int near(V);const char* prompt(int);}
namespace Artisan {int near(V);const char* prompt(int);}
#include "city59_state.hpp"
int nearObject(){
 if(Realm86::active())return Realm86::near();
 if(Realm86::gateNear())return Realm86::gateObject;
 if(Border74::active()&&!inFight()){if(dxz(hero,Border74::target())<2.0f)return Border74::object;return -1;}
 if(!inFight()){int n=Chronicle49::near();if(n>=0||Chronicle49::projection())return n;}
 if(!inFight()){int sc=Scenes48::near();if(sc>=0||Scenes48::morning())return sc;}
 if(!inFight()){int ev=Evac25::near();if(ev>=0)return ev;}
 if(Evac25::visiting())return -1;
 if(int n=Frontier66::near();n>=0)return n;
 if(int n=Life75::near();n>=0)return n;
 if(zone>=4){int v=Polity23::near();return v>=0?v:Road::hit();}
 if(zone==3){if(inFight())return -1;int a=Grove::near(hero),b=Living::near(hero),c=Artisan::near(hero);return b>=400?b:b>=300&&dxz(hero,Living::bench(b-300))<1.65f?b:a>=0?a:c>=0?c:b;}
 if(inFight())return -1;
 if(zone==0&&Raid24::s.seen&&!Evac25::s.enabled){if(!Raid24::s.rescued&&dxz(hero,Raid24::rescue)<1.45f)return 82;if(!Raid24::s.evidence&&dxz(hero,Raid24::evidence)<1.45f)return 83;}
 if(findLore()&&dxz(hero,loreSpots[zone])<1.38)return 22;
 if(zone==1&&dxz(hero,bookseller)<1.66)return 20;
 if(zone==1&&dxz(hero,relayPoint)<1.78&&story.stage==3)return 21;
 if(zone==0&&!story.herb&&dxz(hero,herbSpot)<1.85&&dxz(hero,herbSpot)<dxz(hero,eren))return 2;
 if(zone==2&&story.stage==4&&!story.cogs&&dxz(hero,cog)<2.18)return 3;
 if(training()&&dxz(hero,teacher)<2.02)return 1;
 if(story.debt==1&&zone==2&&dxz(hero,pillars[1])<2.25)return 6;
 int k=nearest();if(k>=0)return 10+k;
 if(dxz(hero,Scenes48::objective()?(zone==1?exitPoint:border):Evac25::task()?exitPoint:targetPoint())<2.44f)return 1;
 if(int p=lifeNear();p>=0)return p;
 if(zone==0&&dxz(hero,eren)<2.4)return 4;
 if(zone==1&&dxz(hero,kai)<2.4)return 5;
 if(int n=City59::near();n>=0)return n;
 return -1;
}
const char*prompt(){
 if(Realm86::active()||Realm86::gateNear())return Realm86::prompt();
 if(Border74::active()&&!inFight())return nearObject()==Border74::object?Border74::prompt():nullptr;
 if(!inFight()){int n=Chronicle49::near();if(n>=0||Chronicle49::projection())return Chronicle49::prompt(n);}
 if(!inFight()){int sc=Scenes48::near();if(sc>=0||Scenes48::morning())return Scenes48::prompt(sc);}
 if(!inFight()){int ev=Evac25::near();if(ev>=0)return Evac25::prompt(ev);}
 if(zone>=4&&Polity23::near()>=0)return Polity23::prompt();
 if(zone>=4)return Road::hit()==72?"Genç Synaptik":Road::hit()==71?Road::name():nullptr;
 if(nearObject()==Life75::object)return Life75::prompt();
 if(zone==3){int a=nearObject();return a>=500?Artisan::prompt(a-500):a>=200?Living::prompt(a):Grove::promptText(a);}
 int i=nearObject();
 if(Frontier66::owns(i))return Frontier66::prompt(i);
 if(City59::owns(i))return City59::prompt(i);
 if(i==82)return "Yaralı obalıya yardım et";
 if(i==83)return "Veri Rahibi izini incele";
 if(i==40)return "Esma   /   Denge Borcu";
 if(i>=41&&i<=44)return goods[i-41];
 if(i==20)return "Sahafla konuş";
 if(i==21)return g.receipt?"Gönderim kaydını oku":"Üç sinyali dinle";
 if(i==22)return "Anıya dokun";
 if(i==1&&Evac25::task())return Evac25::ready()?"Kuzey kapısından ayrıl":"Tahliye ve sevk izini tamamla";
 if(i==1&&cityContact()&&!g.cup)return "Boş bardağa uzan";
 return i==1?goalText():i==2?"Şifa otunu al":i==3?"Uyanan ile konuş":i>=10?"Mührü uyandır":i==4?"Babana dön":i==5?"Kai ile takas yap":i==6?"Yankıyı kaydet":nullptr;
}
void activate(){
 if(Realm86::active()||Realm86::gateNear()){Realm86::interact();return;}
 if(Border74::active()&&!inFight()){Border74::interact();return;}
 if(!inFight()){int n=Chronicle49::near();if(n>=0){Kit::gesture=.66f;Chronicle49::interact(n);return;}if(Chronicle49::projection()){message("Yankı işaretine yaklaş.");return;}}
 if(!inFight()){int sc=Scenes48::near();if(sc>=0){Kit::gesture=.66f;Scenes48::interact(sc);return;}if(Scenes48::morning()){message("Görev işaretine yaklaş.");return;}}
 if(!inFight()){int ev=Evac25::near();if(ev>=0){Evac25::interact(ev);return;}}
 if(!inFight()&&nearObject()>=0)Kit::gesture=.66;
 if(zone>=4){if(Polity23::near()>=0)Polity23::interact();else Road::interact();return;}
 if(inFight())return;
 int k=nearObject();
 if(k==Life75::object){Life75::interact();return;}
 if(Frontier66::owns(k)){Frontier66::interact(k);return;}
 if(City59::owns(k)){City59::interact(k);return;}
 if(zone==3){Grove::use(k);return;}
 if(k==82){Raid24::s.rescued=1;g.gxp+=6;Audio::event(1);checkpoint();message("Obalı kurtarıldı. +6 deneyim",4);return;}
 if(k==83){Raid24::s.evidence=1;g.gxp+=4;checkpoint();message("Primus işaretli emir parçası bulundu. +4 deneyim",4);return;}
 if(k==40){openPage(rpg.quest>=2?47:rpg.quest?41:40);return;}
 if(k>=41&&k<=44){gather(k);return;}
 if(k==20){openPage(30);return;}
 if(k==21){openPage(g.receipt?36:g.trace==3?35:34);return;}
 if(k==22){g.lore|=1<<zone;earn(9+zone,1,6,2);checkpoint();openPage(37);return;}
 if(k==2){story.herb=1;checkpoint();message("Çantaya bir şifa otu eklendi.");Audio::event(1);return;}
 if(k==3){openPage(5);return;}
 if(k==4){message("Eren Kün   /   Dön.");return;}
 if(k==5){if(story.trade==7)openPage(19);else openPage(17);return;}
 if(k==6){openPage(20);return;}
 if(k>=10){story.stones|=1<<(k-10);Audio::event(k-10);checkpoint();flash=.13;message("Mühür uyandı. Savaşta ek enerji yenilemesi.");return;}
 if(k!=1){message("Altın işarete yaklaş.",1.27);return;}
 switch(story.stage){
 case 0:openPage(1);break;
 case 1:if(Evac25::task()){if(!Evac25::ready()){message("Obada kalan işi bitir. J ile tahliye günlüğünü aç.",4);return;}Evac25::depart();}story.stage=2;earn(1,1,4,1);if(!Border74::early(1))arrive(1);noticeTime=0;checkpoint();
 message(has(KS4)?"Omnis    /    Batı pazarı. Üç hat, tek gönderici.":"Vapora    /    P   Beceri ağacı     J   Günlük",3);break;
 case 2:openPage(g.cup?3:31);break;
 case 3:if(rpg.quest==1){openPage(51);break;}if(!g.receipt){openPage(33);break;}story.stage=4;if(!Border74::early(2))arrive(2);noticeTime=0;checkpoint();break;
 case 4:openPage(6);break;
 case 5:openPage(7);break;
 case 8:if(!story.link){openPage(21+route()*2);break;}if(has(VOICE)&&!g.voice){openPage(38);break;}story.stage=9;checkpoint();openPage(13);break;
 case 9:openPage(13);break;
 }
}
struct Speech {int face;const char*name,*line,*a,*b=nullptr,*c=nullptr,*d=nullptr;};
#include "drill111.hpp"
#include "living.hpp"
#include "artisan.hpp"
#include "relic.hpp"
#include "wild_logic.hpp"
#include "road_talk.hpp"
#include "road_logic.hpp"
#include "polity23.hpp"
Speech baseSpeech(){
 if(Chronicle49::owns(page))return Chronicle49::talk();
 if(Scenes48::owns(page))return Scenes48::talk();
 if(Evac25::pageOwned(page))return Evac25::talk();
 if(page==77||page==78||page==79)return Polity23::talk();
 if(page>=70)return Road::talk();
 if(zone==3&&page>=60)return Grove::talk();
 static char first[170],second[170];
 switch(page){
 case 40:return {4,"Esma   /   Denge Borcu","Bir soğutma hücresi aldım. Meclis iki hücrenin parasını istiyor. Ödemezsem akşama ilaçlarımı alacaklar. Ben tezgâhı kapatırsam kapsüldekilere kim bakar?","Borç defterini göster. Bir yol buluruz.","Şimdi zamanım yok."};
 case 41:{
  snprintf(first,sizeof(first),"İkna   %d / 8     Bir ödemeyle hesabı kapatalım.",mediation());
  return {4,"Esma   /   Çifte kayıt","İki satırın mührü aynı. Kervancı, kayıp parçayı benim sattığımı söylüyor. Pazarın solundaki hücreye de bakabilirsin.",first,"Blöf yap veya kervancıya gözdağı ver.","Kanıt göster, parça üret veya sonra gel."};
 }
 case 42:{
  snprintf(first,sizeof(first),"Blöf   %d / 8     Meclis adına buradayım.",bluff());
  if(!trained(BLUFF))strcpy(first,"Önce Hitabet dalında Blöf öğren.");
  snprintf(second,sizeof(second),"Gözdağı   %d / 9     Bu kantarı sökerim.",fear());
  if(!trained(THREATS))strcpy(second,"Önce Hitabet dalında Gözdağı öğren.");
  return {4,"Kervancının şartı","Bir iddiada bulunacaksan sonunu getireceksin. Tanıksız yemin, Vapora'da ikinci bir borç sayılır.",first,second,"Esma'ya dön."};
 }
 case 43:return {4,"Esma   /   Son teklif","Bir Röle Çekirdeği bulursan kervancı borcu silecek. Ya da tek hücre aldığımı ispat edebiliriz.",proof()?"Aynı seri numarasını iki defa yazmışlar.":"İz Sürme, Sorgulama veya hücre kanıtı gerekir.",rpg.bag[ENGINEER]?"Bir Röle Çekirdeği ver.":"Protokol Mühendisi ile Röle Çekirdeği üret.","Düşünmem gerek. Sonra gelirim."};
 case 44:return {4,"Esma   /   İtiraz","Kervancı buna razı olmadı. Elinde bir kayıt varsa aç, yoksa o hücrenin yerini alacak bir şey bul. Meclis yalnızca gün batımına kadar bekler.","Başka bir yol deneyelim.","Hazırlanıp döneceğim."};
 case 47:{
  const char*ending[]={"","","Kervancı ikinci satırı sildi. Bundan böyle ikimiz de aynı defteri tutacağız. Bir daha kimse başkasının borcunu üstlenmesin.","Meclis mührünü sorunca yüzünün rengi kaçtı. Yalanımızı ikimiz de biliyoruz. Bir dahaki sefere gerçek bir mühür getir.","Kantar indi, kervan çekildi. Hesabı kapattın, ama şimdi bütün pazar adını biliyor.","Çekirdeği verdiğin an ilaç dolabı sessizleşti. Kayıp hücre kimin cebindeyse orada kalsın. Bu akşam kimse ilacından olmayacak.","Aynı seri numarası iki ayrı satırda. Meclis defterine düzeltme düştü. Kaybolan parça değilmiş. Birinin dürüstlüğüymüş."};
  return {4,"Esma   /   Borç kapandı",ending[rpg.quest],"Anlaşma tamam.   /   J ile sonucu gör."};
 }
 case 48:return {1,"Kai   /   Masadaki sessizlik",rpg.word==5?"Peki. Geliş saatin ve geldiğin yer deftere girecek ama adının yerine boş bir satır bırakacağım.    Güven +5":rpg.word==2?"Üçüncü bardağı aradığını görüyorum. O masada artık oturmuyor. Defterde AHG-08 işaretini ara.    Güven +2    İpucu +1":"Her şeyi satın alabilirsin, güven hariç. Onu ikinci karşılaşmada yeniden konuşuruz.","İlk teklifini dinleyeyim."};
 case 49:return {2,"Uyanan   /   Bir isim","Hatırladım. Kapsülü açmadan önce seslendikleri isim benimmiş. Toprağını sakla. Ben yine yürümeyi deneyeceğim.","Elini tut.   /   +12 kalkan, +2 GXP"};
 case 50:return {4,"Esma   /   Yeterli kanıt yok","Eksik bir şey var. Pazarın solundaki mavi enerji hücresini bul veya meslekler ekranında bir Röle Çekirdeği üret.","Esma'nın yanına geri dön.","Uzaklaş ve hazırlan."};
 case 30:{
  static char s[300];snprintf(s,sizeof(s),"İki bardaklı masayı ara. Kai hep boş bardağı misafire iter. Duyduklarını sakla, adını burada her duvar işitir.    Paran %d VK    /    Kitap %d VK",g.vk,bookPrice());
  if(trained(STUDY))strcat(s,"    /    Defterde aynı hücre iki kez yazılmış.");
  return {-1,"Batı pazarı   /   Sahaf",s,"Kai'nin yerini işaretle.",g.book?"Kitap alındı.":"Beceri kitabını al.   +2 BP", "Pazara dön."};
 }
 case 31:return {-1,"İlk Temas   /   İki bardak","Masada iki bardak var. Adam dolu olanı eliyle kapatıp boş olanı önüne sürüyor. Bakışı bir an bileğinin üstünde duruyor.","Otur. Bardağı ona doğru it.","Ayakta kal. Önce onu dinle."};
 case 32:snprintf(first,sizeof(first),"İkna   %d / 7     Adımı satma.",persuade());return {1,"Kai Valdimyr",story.kaiReply==0?"Outnodes... Bardağın dolsun. O kadar yol boşuna yürünmez. Buraya ne için geldiğini sormayacağım.":story.kaiReply==1?"Gezmek mi? Kimse o dağları sırf manzara için aşmaz. Ama peki, gezgin.":"Sana adımı kim verdi? Gülme. İyi bir açılıştı. Biri seni buraya göndermiş olmalı.","Peki burada ne satılıyor?",stat(INSIGHT)>=7?"Sessizliğini oku.   /   Yankı 7":nullptr,stat(INSIGHT)>=7&&trained(SPEECH)?first:nullptr};
 case 51:return {-1,"Doğu kapısı   /   Denge Borcu","Esma hâlâ seni bekliyor. Sınırı geçersen bu pazara geri dönemezsin. Yarım kalan siparişleri burada teslim edebilirsin.","Pazara dön.","Esma’nın borcunu bırak ve yola devam et."};
 case 33:return {-1,"Doğu kapısı","Geçide yaklaştığında bileğin aynı sözcüğü üç kez tekrarlıyor. Gönderildi. Ses, pazarın solundaki bakır aktarıcıdan geliyor.","Aktarıcıya geri dön.","Pazardan ayrıl. İz silinsin."};
 case 34:{
  const char *q[]={"İlk hat askeri bir devriyeye ait. Mesajı bozmadan taşıyan damgayı bul.","İkinci hat gözlemcilerin kullandığı işareti taşıyor. Gölgede kimin beklediğini bul.","Son hat bir isim taşımıyor. Adı silinen tek damgayı ayır."};
  snprintf(first,sizeof(first),"%s%s",q[g.trace],trained(SLEUTH)||stat(INTEL)>=7?"    /    Doğru hat otomatik seçilecek.":"");
  return {-1,g.trace==0?"Aktarıcı   /   I":g.trace==1?"Aktarıcı   /   II":"Aktarıcı   /   III",first,"Adı kazınmış    /    Boş mühür","Primus    /    Devriye","Obscura    /    Gözlem"};
 }
 case 35:return {-1,"Üçüncü alıcı","Primus'a kökenin, Obscura'ya geçiş saatin iletilmiş. Üçüncü kayıt isimsiz. Üstelik cevap, sen pazara girmeden önce yazılmış. Kopyayı kim alsın?","Obscura'ya yönlendir.    +20 VK","Primus'a yönlendir.    +20 VK","Kimseye verme.   AHG-08 için izi sakla."};
 case 36:return {-1,"İlk Temas   /   Gönderim kaydı",g.receipt==3?"Üçüncü ses bir cümleyi tekrar ediyor. Onu ilk kez görmüyoruz. İsim alanı silinmiş.":"Kopya karşı tarafa ulaştı. Satırın altına tek sözcük düşüyor. Alındı.","Doğu kapısına yönel."};
 case 37:return {-1,"Bellek yankısı   /   +2 BP",zone==0?"Annemin düğümlediği kırmızı ip. Üç düğümden sonuncusuna daha dokunulmamış.":zone==1?"Burada alınıp satılan ilk şey bir harita değildi. Haritayı çizenin çocukluğuydu.":has(ARCHIVE)?"Bir komut iki kez işlenmiş. Omnis ilkinde kapıyı açmış, ikincisinde içeri girenin adını silmiş.":"Babanın sesi taşın altından geliyor. Kapıyı açtığımda önümde yine bu kıyı vardı.","Anıyı yanına al."};
 case 38:return {-1,"Anomali Sesi","Birbirini tutmayan iki kaydım var. Birinde seni durdurdum. Ötekinde bana kendi adımı söyledin. Hangimizi saklayayım?","Beni durduranı.","Adını hatırlayanı."};
 case 1:if(Raid24::s.seen)return {0,"Eren Kün","Veri Rahipleri obayı işaretledi. Ateşleri söndürürüz; ama neden geldiğini öğrenmelisin. Kuzeye hangi niyetle gideceksin?","Merak. Norm rüyama girdi.","Kaçış. Burada nefes alamıyorum.","Görev. Baskının emrini bulacağım."};return {0,"Eren Kün","Gidiyorsun. Daha ateşin külü soğumadı. Söyle oğlum, seni bu obadan ne çıkarıyor?","Merak. Norm rüyama girdi.","Kaçış. Burada nefes alamıyorum.","Görev. Sınırdaki kayıpları bulacağım."};
 case 2:if(Raid24::s.seen)return {0,"Eren Kün","Külün içinden sesimizi geri alalım. Kam davulunu çıkar, oğlum. Vakit darsa seni tutmam.","Ritüele katıl. Kam davulunu çal.","Vakit yok baba. Şimdi çıkmalıyım."};return {0,"Eren Kün",story.origin==0?"Bana da söyledi. Rüyanda ne gördüğünü sormayacağım. Son kez toprağa birlikte kulak verelim mi?":story.origin==1?"Rüzgâr da tutulunca yönünü kaybeder. Son kez sabah ritüeline kalır mısın?":"Yolunu seçmişsin. Çıkmadan önce toprağın sesini son kez birlikte dinleyelim mi?","Ritüele katıl.   +10 Outnodes, +1 Çapa","Vakit yok baba. Şimdi çıkmalıyım."};
 case 3:if(Evac25::s.departed)return {1,"Kai Valdimyr",Evac25::s.convoy==2?"Babana ait bir sevk pulu duydum. Fakat kimin ödediğini bilmiyorum.":"Kuzeyden gelen arabanın tekeri beyaz kil taşır. Eren’in adını burada yüksek sesle söyleme.","Outnodes’tan geliyorum.","Kıtayı geziyorum.","Seni arıyordum, Kai."};return {1,"Kai Valdimyr",g.cup==2?"Ayakta bekliyorsun. Acele mi ediyorsun, yoksa benden mi kuşkulandın? Nereden geliyorsun?":"Bardak boş kaldı mı sorular başlıyor. Vapora'ya ilk gelişin, belli. Nereden geliyorsun?","Outnodes'tan geliyorum.","Kıtayı geziyorum.","Seni arıyordum, Kai."};
 case 4:return {1,"Kai Valdimyr","Vapora bir bilgi pazarı. Kimin ne bildiğini satın alırsın. İlk bilgiyi senden para almadan vereceğim. Sonrakilerin bir bedeli var.","Söyle. Ne duydun?","Bedava bilgiye güvenmem."};
 case 5:return {2,"Uyanan   /   Çarkhalk","Gözlerin farklı. Senin orada gerçek toprak var mı? Kapsülde ayaklarımın altında bir şey hissederdim. Şimdi sadece soğuk var.","Avucuna obanın toprağından bırak.","Neden benimle konuşuyorsun?",trained(ORATOR)?"Usta Hatip   /   Kendi adını sana hatırlatayım.":"Sessizce geç."};
 case 6:return {-1,"Kara Duvar","Duvarın içinde, çocukken kaybettiğin bir sabah dönüp duruyor. Küllerin arasında babanın eli. Bir adım daha atarsan eline dokunabilirsin.","Yaklaş.   +15 Norm Basıncı","Geri çekil. Kendini burada tut."};
 case 7:return {-1,"Yol ayrımı",story.approached?"Kayada göz kırpan işaret bir an bileğinde beliriyor. Üç ayrı iz duyuyorsun. Hangisini takip edeceksin?":"Sesi susturdun. Ama bileğinde üç ayrı nabız kaldı. Hangisini taşıyacaksın?","Norm   /   Alan hasarı ve geri itme","Künbit   /   Sembol ile sersemletme","Omnis   /   Düşman sistemini ele geçir"};
 case 8:return {pendingPath==0?3:pendingPath==1?4:5,paths[pendingPath],pendingPath==0?"Norm Basıncı 10 artar. Akım darbelerle dolar. Bu kayıt için diğer iki yol kapanacak.":pendingPath==1?"Kün havuzun açılır. E ile sembolleri besle. Bu kayıt için diğer iki yol kapanacak.":"Omnis sistemine kaydolursun. Taktik tarama Veri üretir. Bu kayıt için diğer iki yol kapanacak.","Bu yolu kilitle.","Diğer yolları incele."};
 case 9:return {story.path==0?3:story.path==1?4:5,story.path==0?"Sarka Ü'ül":story.path==1?"Künmelek":"Luxora   /   Primus",story.path==0?"Gelmeni bekliyordum. Devriye seni çoktan gördü. Darbelerle Akım topla, sonra dalgayı serbest bırak.":story.path==1?"Yaşlı kadın avucuna bir taş bırakıyor. Taştaki Kün, bileğinde yanıyor. Arkanda iki metal adım.":"Kayıt kabul edildi. Yetkisiz bağlantı saptandı. İki Primus birimi konumunuza yönlendirildi.","Silahını çek.   1, 2, 3 ve R   /   B ile güçlerini gör"};
 case 27:{
  auto r=responses[story.phase-1];
  return {-1,"Kapı Bekçisi",questions[story.phase],r[0],r[1],r[2],r[3]};
 }
 case 28:return {-1,"Kara Duvar   /   Antrenman","Üç yoldan biriyle Primus ve Bekçi'ye karşı savaş veya tek rakiple gard, karşı saldırı ve seri çalış. Hikâye kaydın değişmez.","Norm   /   Akım ve alan hasarı","Künbit   /   Semboller ve denetim","Omnis   /   Tarama ve cihazlar","Rehberli yakın dövüş talimi"};
 case 29:return {-1,"Eşik aşıldı",honest()?"İlk dürüst cevap. Üç kez bilmiyorum dedin. Bekçi sana bir yol açtı.":"Üç sınavı da geçtin. Duvar seni hatırlıyor.","Başka bir yol seç.","Aynı yolla tekrar dene.","Oyundan çık."};
 case 11:if(boss())return {-1,"Silinme Noktası","Adın henüz silinmedi. Bekçi, kaldığın sınavın sorusunu yeniden soracak. Primus devriyesi geri gelmez.","Bu aşamayı tekrar dene."};
 return {5,"Bağlantı koptu","Gözlerini açıyorsun. Devriye henüz suya basmadı. Kırmızı çizginin dışına çık ya da darbe anında kaçın.","Çatışmayı tekrar dene."};
 case 12:return {story.path==0?3:story.path==1?4:5,"Savaş izi   /   1 yetenek puanı",honest()?"Üç defa bilmediğini söyledin. Bekçi kapıyı sessizce açtı. Bu anıdan bileğine bir iz işle.":"Bekçi geri çekildi. Bileğindeki işarete bir savaş anısı işle. Bu seçim tekrar dövüşünde de geçerli.","Keskinlik   /   Fiziksel hasar +%25","Derin okuma   /   Taktik süre iki kat","İkinci nefes   /   Kaçınma enerjisi yarı bedel"};
 case 13:return {-1,"Kızıl Eşik   /   Yeni yolculuk",g.voice==1?"Omnis kaydı sakladı. Artık kapının öteki yanında seni bekleyen bir tanık var.":g.voice==2?"İlk defa sesini tanıyorsun. Omnis sana kendi adını fısıldıyor.":story.path==0?"Duvar babanın sesiyle geri sesleniyor. Dön. Sarka başını çeviriyor. Bu kez sesi o da duydu.":story.path==1?"Kün taşı çatlıyor. İçinde obanın işareti var. Eren'in sana veda ederken avucunda sakladığı işaret.":"Kayıt arşivi açılıyor. İlk satırda babanın adı var. Kayıt zamanı doğduğun günden eski.","Yol görevlerine devam et.","Çatışmayı tekrar oyna.","Yeni bir yol dene."};
 case 14:if(arena)return {-1,"Antrenman","Yol seçimine dönersen bu tur sona erecek. Hikâye kaydın değişmez.","Hayır, geri dön.","Evet, yol seç."};
 return {-1,"Yeni yolculuk","Yeni oyuna başlarsan önceki kontrol noktanın yerini alacak. Başlamak istiyor musun?","Hayır, geri dön.","Evet, yeni oyuna başla."};
 case 15:if(Evac25::mission())return {0,"Eren Kün","Önce sağ kalanlara bir yol aç. Ayça su yolunda, Tülin boyacı geçidinde, İlter sedyenin yanında. Ben kuzeydeki sevk arabasını gözleyeceğim. Yalın’ın fişini bul.","Obalılara yardım et."};if(Raid24::s.seen)return {0,"Eren Kün",Raid24::s.ritualPlayed?"Davulun sesi ateşten ağır geldi. Kuzey kapısına git. Külün içinde yolunu unutma.":"Kuzey kapısına git. Sağ kalanları unutma. Dön.","Kuzey kapısına doğru yola çık."};return {0,"Eren Kün",story.ritual?"Herkes susuyor. Bir an için obanın tamamı aynı nefesi alıyor. Baban elini omzuna koyuyor. Tek kelime söylüyor. Dön.":"Eren Kün başını sallıyor. Sen yola döndüğünde arkanızdaki sessizliği tek bir kelime bozuyor. Dön.","Kuzey kapısına doğru yola çık."};
 case 17:return {1,"Kai   /   Takas",story.trust>=5?"Senden hoşlandım. Yolculuğundan bir anı ver, arşivimden bir eşya al. Her anı bir kez takas edilir.":"Vapora'da bir anın bir eşyaya denk. Elindeki üç anıyı da verirsen senden bir şey isteyeceğim.","Takas tezgâhını incele.","Şimdilik kalsın."};
 case 18:return {1,"Anı pazarı","Her anlaşmadan sonra bir kez daha konuşabilirsin. İşaretli bir anlaşmayı tekrar seçersen tezgâh kapanır.",story.trade&1?"Alındı   /   Çık":"İlk kar anısı   /   Beden tılsımı, +10 can",story.trade&2?"Alındı   /   Çık":"Kül kokusu   /   Bakır bilezik, +10 kalkan",story.trade&4?"Alındı   /   Çık":"Bozkır rüzgârı   /   Hücre, +8 güç enerjisi"};
 case 19:return {1,"Kai'nin borcu   /   YG-01","Üç anını da verdin. Şimdi sıra bende. Node Sector'de sağ kıyıdaki mühürde bir ses duydum. Kendi sesim. Onu benim için kaydeder misin?","Sesi bulacağım.","Borcun sende kalsın."};
 case 20:return {1,"Yankı kaydı   /   YG-01","Mühürden Kai'nin sesi geliyor. İki bardak. Biri sana, diğeri çoktan kaybettiğim kendime. Kayıt Vapora'ya geri iletiliyor.","İletimi tamamla.   Kai'nin güveni +20"};
 case 21:return {3,"Sarka'nın testi   /   NYG-01","Suyu dinle. İlk halka ayaklarından çıkıyor. İkincisi kıyıdan. Üçüncüsü hiç dağılmıyor. Hangisi Norm'un izi?","Kıyıdaki halka.","Dağılmayan halka.","Cihazı aç ve cevabı okut."};
 case 22:return {3,"Sarka Ü'ül",story.style==2?"Doğru. Altıncı kez içeri girdiğimde gölgem dışarıda kaldı. Onu da görmek ister misin?":story.style==3?"Cihazın doğruyu söylüyor. Peki ya sen? Altıncı girişimde ben de bir makineye güvendim. Dinleyecek misin?":"Su her kıyıda kırılır. Norm ise kırılmaz. Altıncı girişimde bunu öğrendim. Kalanını anlatayım mı?","Anıyı dinle.   Sonraki çatışmaya +10 Akım","Bu kadarı yeter."};
 case 23:return {4,"Sembolün çağrısı   /   KYG-01","Meclis seni duydu. Üç izden birini seç. İlk sembolün dövüş tarzını belirleyecek.", "Taş, Kün, Bitig   /   +15 kalkan","Böri, At, Ok   /   +5 fiziksel hasar","Kanat, Kün, At   /   Hızlı kaçınma"};
 case 24:return {4,"Künmelek","Sembol derine indiğinde onu taşımak da ağırlaşır. Bu gücü neden istiyorsun?","Birini korumak için.","Özgür kalabilmek için.","Kendi adımı hatırlamak için."};
 case 25:return {-1,"Sisteme giriş   /   OYG-01",has(EN3)?"Gizli arşiv açıldı. Kai seni kaydetmeden önce adına mühür basılmış. Tarih, yirmi yıl öncesi.":"Luxora uzak bağlantısı hazır. Hızlı aktarım sistemin kimliğine daha derin işlemesine izin verir.","Hızlı aktar.   +20 Veri, +10 Erozyon","Bağlantıyı adım adım kur.   +2 Erozyon"};
 case 26:return {-1,"Omnis","Sinyal alındı. Kişi ile kayıt arasındaki fark ölçülüyor. Şimdi bana söyle. Ne istiyorsun?","Gerçeği.","Kontrolü.","Sessizliği."};
 case 16:return {1,"Kai Valdimyr",story.clue?"Node Sector, doğu koridoru. Norm sızıyor. Primus susuyor. Techmenders örtbas ediyor. Sen artık bir adım öndesin.":"Çoğu kişi alırdı. Bedavaya güvenmemen hoşuma gitti. Dönersen bardağını saklarım.","Doğu kapısından sınıra ilerle."};
 default:return {-1,"","",""};
 }
}
bool overlay();
const char*goalText();
#include "scenes48.hpp"
#include "chronicle49.hpp"
#include "lore47.hpp"
#include "slice58.hpp"
#include "city59.hpp"
#include "frontier66.hpp"
#include "convergence90.hpp"
#include "border74.hpp"
#include "life75.hpp"
#include "world76.hpp"
#include "stealth77.hpp"
#include "age84_world.hpp"
#include "spirit85.hpp"
#include "realm86.hpp"
Speech speech(){if(page==Drill111::summary)return Drill111::result();if(Realm86::owns(page))return Realm86::line();if(Spirit85::owns(page))return Spirit85::line();if(Age84::owned(page))return Age84::line();if(page==Stealth77::lawPage)return Stealth77::line();if(World76::owned(page))return World76::line();if(Life75::owned(page))return Life75::line();if(page==Border74::pg)return Border74::line();if(Frontier66::pageOwned(page))return Frontier66::line();if(City59::pageOwned(page))return City59::line();if(Slice58::live()&&page>=158&&page<=160)return Slice58::line();if(page==Lore47::logPage)return {-1,"Hikâye günlüğü","","Kapat"};auto base=baseSpeech();if(Lore47::beat>=0){auto t=Lore47::talk(base.face);if(Lore47::document())t.face=-1;return t;}return base;}
int options(){auto s=speech();return s.d?4:s.c?3:s.b?2:1;}
bool examine=false;
float orbit=.49f,elevation=.085f,zoomFace=0;
bool liveDialogue(){
 if(Lore47::beat>=0&&Lore47::document())return false;
 return page==68||page==67|| (page==71&&Road::npc())||page==72||page==61||page==66||(page>=40&&page<=50)||page==31||page==32||page==1||page==2||page==15||page==3||page==4||(page>=16&&page<=19)||page==5||(page>=21&&page<=24);
}
bool distortion=true;
float wallLevel(){
 if(zone==3&&!Grove::field())return Grove::fade((hero.x-Grove::wallX+100)/98.5f);
 if(zone==2)return .58f*Grove::fade((13-hero.z)/16);
 if(zone==16)return .68f;
 if(zone==17)return .38f;
 if(zone==18)return .53f;
 if(zone==19)return Road::s.step==Road::GRID?.21f:.08f;
 return 0;
}
bool overlay(){return Raid24::active||Drum24::open||Relic::work.mode||Artisan::open||menu||page||tree.open||book||help||journal||examine||Kit::open;}
float wallView(){return lookout||!distortion||overlay()?0.f:wallLevel()*(inFight()?.48f:1.f);}
void wallAudio(){
 float v=lookout?0:wallLevel();
 Audio::listen(v*(menu?0:overlay()?.26f:1),zone==3?cosf(yaw):zone==2?sinf(yaw):0,zone==16);
}
bool portraitCamera(){
 if(Raid24::active&&!menu)return Raid24::cameraShot();
 if(page==Evac25::pConvoy&&!menu){eye={2.65f,2.08f,-5.08f};V d=norm(V{-.30f,1.48f,-8.57f}-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=49;return false;}
 if(Drum24::open&&!menu){
  V dir={sinf(bodyAngle),0,-cosf(bodyAngle)};eye=hero+dir*3.52f+Y*1.84f+norm(cross(dir,Y))*.83f;
  V d=norm(hero+Y*.98f-eye);yaw=turnTo(d);pitch=asinf(d.y);fov=45;return false;
 }
 if(lookout){
  // Survey from the last visited camp. Do not move the player or advance patrols.
  V start=Grove::camps[Grove::w.last];
  float t=flight*.23f;
  eye=start+V{15+12*sinf(t),21.1f+1.15f*sinf(t*.58f),7*cosf(t)};
  yaw=turnTo(V{201,0,start.z*.62f}-eye)+.084*sinf(.83f*t);
  pitch=.095f+.036f*cosf(t*.7f);fov=59;
  return false;
 }
 if(page==31&&!menu){
  V table=kai+Z*1.03f+Y*.943f;eye=table+V{-.52,.66,1.05};
  V d=norm(table-eye);d=norm(d+norm(cross(d,Y))*.37f);yaw=turnTo(d);pitch=asinf(d.y);fov=53;return true;
 }
 if(testimony()&&!menu){
  eye=foes[0].pos+V{1.31f,2.18f,6.52f};
  V look=norm(V{.166f,-.042f,-1});yaw=turnTo(look);pitch=asinf(look.y);fov=49;
  return true;
 }
 if(examine&&!menu){
  float back=lim(-cosf(orbit)*1.52f);
  V center=hero+Y*(Kit::open?1.034f:1.412f+.263f*zoomFace-.119f*back);
  V dir=flat(bodyAngle-PI*.5f+orbit)*cosf(elevation)+Y*sinf(elevation);
  if(Kit::open){
   float arm=Kit::tab==0&&Kit::ranged(Kit::row)?(Kit::row==6?3.72f:Kit::row==5?3.38f:2.76f):2.76f;
   if(Kit::tab==0&&Kit::row==6)center=center+Y*.22f;
   V offset=norm(cross(-dir,Y))*(-.501f*float(W)/H);
   eye=center+dir*arm+offset;
   yaw=turnTo(-dir);pitch=-elevation;fov=53;return true;
  }
  eye=center+dir*(1.29f+.29f*back-.089f*zoomFace);
  yaw=turnTo(-dir);pitch=-elevation;fov=55-23*zoomFace;
  return true;
 }
 if(!liveDialogue()||menu)return false;
 int face=speech().face;
 V target=page==67?Grove::floor(Grove::port[Grove::talker]):page==71?Road::focus():page==72?Road::whisper:(page==61||page==66||page==68)?Grove::master(Grove::talker):(page>=40&&page<=50&&face==4)?arbitrator:face==0?eren:face==1?kai:face==2?cog:teacher;
 float a=turnTo(hero-target)+(face==1?.31f:-.29f);
 V from=flat(a-PI*.5f),right=-flat(a);
 eye=target+from*1.047f+Y*1.72f;
 fov=39;
 float ar=float(W)/H;
 float turn=ar>=1.612f?lim(.254f*ar-.175f,.197f,.44f):.04f;
 V look=norm(-from+right*turn-Y*(ar>=1.612f?.105f:.163f));
 yaw=turnTo(look);pitch=asinf(look.y);
 return true;
}
void decide(int a){
 if(!page||a<0||a>=options())return;
 if(page==Lore47::logPage){openPage(0);return;}
 if(Realm86::choose(a)||Spirit85::choose(a)||Age84::choose(a))return;
 if(Stealth77::choose(a))return;
 if(World76::choose(a))return;
 if(Life75::choose(a))return;
 if(Border74::choose(a))return;
 if(Frontier66::choose(a))return;
 if(City59::select(a))return;
 if(Slice58::select(a))return;
 if(Lore47::advance(a))return;
 int oldPage=page;openPage(0);
 if(Chronicle49::owns(oldPage)){Chronicle49::apply(oldPage,a);return;}
 if(Scenes48::owns(oldPage)){Scenes48::apply(oldPage,a);return;}
 if(Evac25::pageOwned(oldPage)){Evac25::apply(oldPage,a);return;}
 if(oldPage==77||oldPage==78||oldPage==79){Polity23::apply(oldPage,a);return;}
 if(oldPage==Drill111::summary){int mode=Drill111::run.mode;practice();if(a!=1){openPage(0);Drill111::start(a==2,mode);}return;}
 if(oldPage>=70){Road::apply(oldPage,a);return;}
 if(zone==3&&oldPage>=60){Grove::resolve(oldPage,a);return;}
 switch(oldPage){
 case 1:story.origin=a;hp=hpMax();openPage(2);break;
 case 2:story.ritual=!a;hp=hpMax();if(!a&&Raid24::s.seen){Drum24::enter(true);break;}openPage(15);Audio::event(1);break;
 case 15:earn(0,2,5,1);story.stage=1;checkpoint();if(Evac25::task()){message("Üç tahliye hattı açıkta. J ile planı gör; en az bir grubu kurtar.",5);break;}message(story.ritual?"Outnodes +10    /    Çapa +1":"Eren Kün'ün sözü kaydedildi.");break;
 case 30:
  if(trained(STUDY))rpg.lead=1;
  if(!a){g.visited=1;message("Kai    /    Sağdaki iki bardaklı masa");}
  else if(a==1&&!g.book&&g.vk<bookPrice())message("Kitap için yeterli VK yok.");
  else if(a==1&&!g.book&&g.vk>=bookPrice()){g.vk-=bookPrice();g.book=1;earn(8,1,2);message("Beceri kitabı   /   +2 BP     P   Öğren");}
  checkpoint();break;
 case 31:g.cup=a+1;plus.prime=a?.54f:1.f;openPage(3);break;
 case 3:story.kaiReply=a;openPage(32);break;
 case 32:
  if(!a){openPage(4);break;}
  rpg.word=a==1?2:persuade()>=7?5:0;
  if(a==1)rpg.secret=1;
  openPage(48);break;
 case 48:openPage(4);break;
 case 40:if(!a){rpg.quest=1;checkpoint();openPage(41);}break;
 case 41:if(!a){if(mediation()>=8)finishDebt(2);else openPage(44);}else openPage(a==1?42:43);break;
 case 42:if(a==2)openPage(41);else if((a==0&&trained(BLUFF)&&bluff()>=8)||(a==1&&trained(THREATS)&&fear()>=9))finishDebt(3+a);else openPage(44);break;
 case 43:if(!a){if(proof())finishDebt(6);else openPage(50);}
  else if(a==1){if(rpg.bag[ENGINEER]){loseProduct(ENGINEER);finishDebt(5);}else openPage(50);}
  else message("U   Karakter      O   Meslekler      J   Denge Borcu");
  break;
 case 44:case 50:if(!a)openPage(41);break;
 case 47:message("Denge Borcu tamamlandı.   /   J   Günlük");break;
 case 49:rpg.pledge=1;g.gxp+=2;story.cogs=2;checkpoint();break;
 case 51:if(a){if(!g.receipt)openPage(33);else{story.stage=4;if(!Border74::early(2))arrive(2);checkpoint();}}break;
 case 33:if(a){g.receipt=4;story.stage=4;if(!Border74::early(2))arrive(2);checkpoint();}else message("Bakır aktarıcıyı bul.");break;
 case 34:
  if(a==indexOfRelay()||has(KS5)||trained(SLEUTH)||stat(INTEL)>=7){g.trace++;Audio::event(1);checkpoint();openPage(g.trace==3?35:34);}
  else{message("Frekans tutmadı.   /   E ile tekrar dinle");Audio::event(6);}break;
 case 35:{
  int gain=has(SY4)?10:8,loss=has(SY5)?gain/2:gain;
  if(a<2){g.vk+=has(SY3)?22:20;g.primus+=a?gain:-loss;g.obscura+=a?-loss:gain;}
  g.secret=g.receipt=a+1;earn(3,1,6,3);checkpoint();openPage(36);break;}
 case 36:message("Yankı çözüldü.   /   P   Yeni beceri puanları");break;
 case 38:g.voice=a+1;story.stage=9;checkpoint();openPage(13);break;
 case 4:{story.clue=!a;story.trust=trustFor(story.kaiReply,a)+speechGains();openPage(16);break;}
 case 16:story.stage=3;g.recipients=7;earn(2,2,8,2);checkpoint();message(story.clue?"İlk Temas   /   AHG-08 ipucu +1    +4 BP":"İlk Temas   /   Kai kararını hatırlıyor.    +4 BP",3);break;
 case 5:if(a==2&&trained(ORATOR)){openPage(49);break;}story.cogs=a+1;if(!a){story.pressure+=5;message("Çarkhalk +10   /   Kalkan +18   /   Basınç +5");}else message(a==1?"Kimliğini unutmaktan korkuyor.":"Karşılaşmayı geride bıraktın.");checkpoint();break;
 case 6:earn(4,2,5,1);story.approached=!a;story.pressure+=a?0:15;story.stage=5;flash=.22;checkpoint();openPage(7);break;
 case 7:pendingPath=a;openPage(8);break;
 case 8:if(a){openPage(7);break;}story.path=pendingPath;earn(5,2,7,18);if(!pendingPath)story.pressure+=10;story.stage=6;checkpoint();openPage(9);break;
 case 9:battle();break;
 case 11:story=phaseStart;if(boss())startTrial(story.phase);else battle();break;
 case 27:verdict(a);break;
 case 28:if(a==3){Drill111::start();break;}story.path=a;story.origin=a;story.stage=6;story.herb=1;story.clue=1;battle();break;
 case 29:if(a==0)practice();else if(a==1){int path=route();practice();decide(path);}else running=false;break;
 case 12:earn(13,1,4,6);story.perk=a+1;story.stage=8;checkpoint();message(lessons[route()]);if(Slice58::live())openPage(Slice58::endPage);break;
 case 17:if(!a)openPage(18);break;
 case 18:if(!(story.trade&(1<<a))){
   story.trade|=1<<a;hp=hpMax();checkpoint();Audio::event(1);
   if(story.trade==7)openPage(19);else message("Takas tamamlandı. E ile tekrar konuş.");
  }break;
 case 19:story.debt=a?-1:1;checkpoint();if(!a)message("Yan görev   /   Kai'nin borcu");break;
 case 20:story.debt=2;story.trust+=20+has(SY2);checkpoint();message("Kai'nin borcu   /   Tamamlandı");break;
 case 21:case 23:case 25:if(oldPage==25)g.erosion=std::min(100,g.erosion+(a?2:10));story.style=a+1;openPage(oldPage+1);if(Road::s.step==Road::LESSON)checkpoint();break;
 case 22:case 24:case 26:story.lesson=a+1;story.link=1;earn(17,1,5,6);if(Road::s.step==Road::LESSON){Road::start();break;}checkpoint();Audio::event(3);
  message(oldPage==22&&a==0?"Sarka'nın altıncı anısı kaydedildi.":oldPage==24?"Üç sembol bileğine işlendi.":oldPage==26?"Omnis kimlik kaydını tamamladı.":"Geçit seni çağırıyor.");break;
 case 13:if(a==0){Road::start();}else if(a==1){opened=0;battle();checkpoint();}else if(a==2){pageBeforeReset=13;openPage(14);}break;
 case 14:if(a){reset();if(!testing&&slot()==0&&!Polity23::preview)Scenes48::startOrResume();}else if(pageBeforeReset!=14)openPage(pageBeforeReset);pageBeforeReset=0;break;
 }
}
int closest(){
 int best=-1;float dist=1e5;
 for(int i=0;i<2;i++)if(foes[i].hp>0&&dxz(hero,foes[i].pos)<dist){best=i;dist=dxz(hero,foes[i].pos);}
 return best;
}
void energy(float gain){
 if(gain>0){
  if(!route()&&Road::s.cost)gain*=1.2;
  gain*=Spirit85::energyRegen();gain*=1+equipped(ENGINEER)*.01f;gain*=1+Artisan::bonus(Artisan::ENERJI)*.01f;
  if(has(AK1))gain*=1.2;
  if(has(EN2))gain*=1.2;
  if(has(PROTOCOL))gain*=1.3;
  if(has(IDENTITY)){plus.next+=mn(gain,energyCap()-charge);while(plus.next>=20){plus.next-=20;story.anchor-=2;}}
 }
 charge=lim(charge+gain,0,energyCap());
}
bool Artisan::drink(){
 if(s.quick<0){message("N / Çanta: İksiri Enter ile X tuşuna bağla.");return false;}
 int i=find(s.quick),q=s.quick%3;if(!s.inventory[i][q]){message("Hızlı iksir tükendi.");return false;}
 float mult=scaleGrade(q);int type=recipes[i].base;
 if((type<=1&&hp>=hpMax())||((type==2||type==3)&&charge>=energyCap())||(type==4&&stamina>=100)||(type==5&&guardBuff>=70)||(type>=6&&s.buff[type-6]>0)){message("Şu anda iksire gerek yok.");return false;}
 if(type<=1)hp=mn(hpMax(),hp+(type?70:35)*mult+bonus(SIFA));
 else if(type<=3)energy((type==3?50:30)*mult);
 else if(type==4)stamina=mn(100,stamina+45*mult);
 else if(type==5)guardBuff=mn(70,guardBuff+25*mult);
 else s.buff[type-6]=(type==6?25:35)*mult;
 s.inventory[i][q]--;Audio::event(3);CombatFX::cast(route(),3,hero,hero+Y*.6f);message(recipes[i].name,2);
 if(!inFight())checkpoint();
 return true;
}
#include "implant30.hpp"
namespace Defense22 {void weaponPoise(Foe&,int,bool,bool);}
void impact(Foe&e,float amount,float push=0,bool weapon=false){
 if(e.hp<=0)return;
 if(!weapon)amount*=1+Artisan::bonus(Artisan::GUC)*.01f;
 if(boss()){
  if(fight.seal||fight.spawn>0){Feel21::contact(e.pos+Y*1.62f,Feel21::Metal,Feel21::Blocked,true,false);message(fight.seal?"Önce altın mühre gidip E kullan.":"Bekçi beliriyor.",.8);return;}
  if(fight.exposed)amount*=1.19f;
  push=0;
 }
 if(has(HK5)&&hp<hpMax()*.1f)amount*=1.5;
 if(skill.focus>0)amount*=has(DN1)?1.65:1.35;
 if(has(BS1)&&story.pressure>=40)amount*=1.10;
 if(push==0){
  amount*=1+.05f*(stat(CURRENT)-5)+equipped(SEER)*.01f;
  if(has(BS5)&&story.pressure>=80)amount*=1.5;
  if(!route()&&plus.morph>0)amount*=2;
  if(has(KN3)&&g.erosion>=50)amount*=1.2;
  if(has(FK3)&&plus.boost>0)amount*=1.3;
 }
 if(skill.doubleScan){amount*=1.5;skill.doubleScan=false;}
 amount*=Implant30::multiplier(e);
 
 if(Realm86::hunting()){
  using namespace Realm86;
  if(e.delay>0||e.stun>0)amount*=route()==0?1.6f:1.3f;
  if(route()==1&&Age84::weak[0]>0)amount*=1.4f;
  if(phase87<3&&e.hp-amount<=150*(3-phase87)){
   amount=e.hp-150*(3-phase87);
   ++phase87;e.wind=0;e.delay=1.1f;
   V pc=phase87==2?Realm86Geo::violet:Realm86Geo::mint;
   CombatFX::wave(e.pos,pc,3.1f,.72f,1);
   CombatFX::emit(e.pos+Y*1.4f,pc,22,3.4f,.6f,1);
   Audio::combat(6,6,.82f,Feel21::pan(e.pos),phase87-1);
   message(phase87==2?"II / Gölge adımını izler":"III / İki halkadan da çık",2);
  }
 }
 amount=mn(e.hp,amount);e.hp=mx(0,e.hp-amount);e.hit=.30;
 damage=amount;lastHit=e.pos+Y*(boss()?2.24:1.79);hitTimer=.57;
 V d=norm(planar(e.pos-hero));shift(e.pos,d*push);
 int surface=zone==3&&Grove::encounter>=0&&Grove::shade(Grove::encounter)?Feel21::Spirit:Feel21::Armor;
 int kind=weapon?(Kit::ranged(Kit::weapon())?Feel21::Ranged:Feel21::Melee):Feel21::Magic;
 bool heavy=weapon?attackType!=0:Feel21::casting&&skill.fx==2;
 Feel21::react(e,d,heavy?1.f:.52f);
 Defense22::weaponPoise(e,kind,heavy,weapon&&kind==Feel21::Melee&&combo==3);
 Feel21::contact(lastHit,surface,kind,heavy,true,weapon&&!Kit::ranged(Kit::weapon())&&combo==3);
 // Preserve damage and boss balance; collision-safe momentum on ordinary enemies.
 if(weapon&&!boss()&&(!testing||Feel21::liveTest)){float extra=kind==Feel21::Melee?(heavy?.34f:combo==3?.21f:.065f):heavy?.17f:0.f;shift(e.pos,d*extra);}

 if(e.hp==0){e.death=1;e.wind=0;Mocap36::beginFall(int(&e-foes),d);}
 stepWave={e.pos.x,e.pos.z,.02};
}
#include "age84_combat.hpp"
#include "loadout.hpp"
namespace Relic {void onHurt();}
void hurt(float dmg,bool physical=false){
 dmg*=difficulty==0?.58f:difficulty==2?1.38f:1.f;
 if(iFrames>0){
  if(evade>0&&!didParry){didParry=true;if(trained(RIPOSTE))counterCut=2;if(trained(SHADOW))guardBuff+=12;if(!route())energy(22+(has(SIPHON)?50:0));message(!route()?"Kusursuz kaçış   +22":"Kusursuz kaçış",.78);}
  return;
 }
 dmg*=1-.01f*equipped(MECHANIC);dmg*=Artisan::resistance()*Age84::resist()*Spirit85::harm();
 if(physical){
  if(has(HK1))dmg*=.90;
  if(has(HK4)&&story.pressure>=50)dmg*=.85;
  if(plus.morph>0&&!route())dmg*=.5;
 }
 if(has(DN2)&&fight.loss<40)dmg=mx(0,dmg-1);
 if(has(BS4)&&story.pressure>=50)dmg*=.8;
 if(skill.shield>0){skill.shield=0;message("Veri Zırhı   /   Darbe engellendi",.95);iFrames=.42;return;}
 if(skill.armor>0){float block=mn(skill.absorb,dmg);skill.absorb-=block;dmg-=block;if(skill.absorb<=0)skill.armor=0;}
 if(dmg<=0){iFrames=.31;return;}
 skill.injury=.32;Feel21::cancel();Defense22::guard=false;Defense22::window=0;Feel21::cameraImpulse(.35f,1.1f);
 float soak=mn(guardBuff,dmg);guardBuff-=soak;
 hp=mx(0,hp-dmg+soak);if(dmg>soak){World76::injure(dmg-soak);Relic::onHurt();Artisan::armorWear();hp=mn(hp,hpMax());}redHit=dmg>soak?.65f:0.f;iFrames=.39;
 // Incoming attacks: shield/armor contact and exposed-body contact are separate audio/particle materials.
 if(physical){int mat=dmg>soak?Feel21::Flesh:Feel21::Armor;Audio::combat(1,mat,.63f,0,route());CombatFX::emit(hero+Y*1.22f,Feel21::color(mat),dmg>soak?12:18,2.4f,.32f,0);}
 else Audio::combat(6,Feel21::Spirit,.54f,0,route());
 if(!route()){energy(has(SIPHON)?26:13);pressure(4);}
 if(hp<=0&&Drill111::active())hp=hpMax();
 if(hp<=0&&(has(HK3)||rpg.background==3)&&!g.spentLife){g.spentLife=1;hp=hpMax()*.3f;message("Darbe Emici    /    Hayattasın",1.7);}
 if(hp<=0&&Realm86::active()){Realm86::defeat();return;}
 if(hp<=0){tact=false;slowFx=0;openPage(zone==3?65:11);}
}
bool shotClear(V,V,V&);
#include "relic_combat.hpp"
#include "mastery.hpp"
#include "hybrid90.hpp"
#include "warden.hpp"
void tactical(){
 if(!inFight()||page)return;
 if(Age84::rhythm){message("Önce ritmi 0 ile bitir.",2);return;}
 if(!tact&&signal<3){message("Yetersiz sinyal",1);return;}
 tact=!tact;if(tact){InputBuf102::clear();Defense22::stop();}
 if(tact){actionCount=0;if(route()==2&&signal>=8){energy(12);signal=mx(0,signal-8);}}
}
bool shotClear(V,V,V&);
V combatMuzzle(int weapon,V dir);
int surfaceAt(V p){
 if(p.y<=floorY(p)+.04f)return Feel21::Earth;
 if(zone==3){
  int x=Grove::bin(p.x),z=Grove::bin(p.z);
  for(int a=x-1;a<=x+1;a++)for(int b=z-1;b<=z+1;b++)for(int i=Grove::cell[a][b];i>=0;i=Grove::chain[i]){
   auto&o=Grove::objects[i];if(p.y>o.p.y+o.h||dxz(o.p,p)>=o.r+.12f)continue;
   if(o.type==0||o.type==4||o.type==17||(o.type>=10&&o.type<=14))return Feel21::Wood;
   if(o.type==5||o.type==16)return Feel21::Metal;
   return Feel21::Stone;
  }
  return Feel21::Stone;
 }
 if(zone==2){for(V q:pillars)if(fabsf(p.x-q.x)<.85&&fabsf(p.z-q.z)<.85)return Feel21::Stone;
  if(fabsf(p.z+4.65f)<1.0f&&fabsf(p.x)>1.6f)return Feel21::Metal;}
 return Feel21::Stone;
}
bool traceSurface(V from,V to,V&end,int&surface){
 float d=len(to-from);int n=std::max(1,int(ceilf(d/.10f)));
 for(int i=1;i<=n;i++){V p=mix(from,to,i/float(n));
  if(p.y<=floorY(p)+.035f||(zone==3?Grove::collide(p,.1f,true):!legal(p))){
   end=p;surface=surfaceAt(p);return false;
  }}
 end=to;surface=Feel21::Air;return true;
}
void practiceStrike(){
 int w=Kit::weapon();bool heavy=attackType==1;V dir=strikeDir;
 V from=Kit::ranged(w)?combatMuzzle(w,dir):hero+Y*1.17f;
 float range=Kit::arms[w].reach+Society::reachBonus(w);
 V to=from+(Kit::ranged(w)?norm(dir+Y*lim(tanf(pitch),-.8f,.55f)):dir)*range,end;
 int surface;traceSurface(from,to,end,surface);
 if(Kit::ranged(w)){Stealth77::sound(17.f);Feel21::shot(from,end,w,heavy,surface,false);}
 else if(surface!=Feel21::Air)Feel21::contact(end,surface,Feel21::Blocked,heavy,false);
}
#include "defense22.hpp"
void act(int kind,bool queued=false){
 if(Age84::rhythm&&(kind==0||kind==1||kind==3||kind>=5)){Age84::rhythm=false;Age84::showProp=0;}
 if(Stealth77::threat(kind))return;
 if(Evac25::carrying()){message("Sedye hattında silah kullanamazsın.",2);return;}
 if(!inFight()&&zone==3&&!Grove::field()&&story.path>=0&&!page&&!book&&!menu&&hp>0&&kind<=1&&(Kit::ranged(Kit::weapon())||Stealth77::enabled())
    &&Grove::campAt(hero)<0&&!(Road::s.step==Road::SORTIE&&Road::pact.battle==1)){
  int weapon=Kit::weapon(),site=-1;if(attackCD>.012f||stamina<Society::staminaCost(weapon,kind==1)||(weapon==6&&charge<Society::energyCost(weapon,kind==1)))return;float best=Kit::arms[weapon].reach+Society::reachBonus(weapon)+(kind?1.8f:0);
  V dir=flat(yaw-PI*.5f);
  for(int i=0;i<Grove::threatCount;i++)if(Grove::active(i)&&Grove::w.seconds-Grove::emerged(i)>.65f&&dxz(hero,Grove::lair[i])<(i<Grove::originalSites?15.f:18.f)){
   for(int j=0;j<2;j++){if(Stealth77::fraction(i,j)<=0)continue;V p=Stealth77::point(i,j),end;float d=dxz(hero,p);if(d<best&&dot(norm(planar(p-hero)),dir)>.68f&&shotClear(hero+Y*1.24f,p+Y*1.25f,end)){best=d;site=i;}}
  }
  if(site>=0)Grove::engage(site);
 }

 if(!inFight()&&zone==3&&story.path>=0&&!page&&!book&&!menu&&hp>0&&kind<=1){
  int w=Kit::weapon();bool heavy=kind==1;float cost=Society::staminaCost(w,heavy);
  if(attackCD>0||stamina<cost||(w==6&&charge<Society::energyCost(w,heavy)))return;
  stamina-=cost;if(w==6)energy(-Society::energyCost(w,heavy));
  practiceTime=1.5f;float drawDelay=Kit::ranged(w)?0.f:.24f*(1-Kit::draw);if(Kit::ranged(w))Kit::draw=1;attackType=kind;strikeDir=flat(yaw-PI*.5f);
  combo=comboTime>0?combo%3+1:1;comboTime=1.25f;
  swingTime=swing=(heavy?.64f:.38f)*Kit::arms[w].tempo*Society::speedFactor(w)*Artisan::tempo()*Implant30::tempo()+drawDelay;attackCD=swingTime+.08f;connecting=true;faceLock=swingTime*.53f;
  if(!Kit::ranged(w))Feel21::windup(heavy);
  message("Güvenli silah provası / NPC'ler zarar görmez.",1.4);return;
 }
 if(!inFight()||page||hp<=0||book||fight.spawn>0)return;
 if(tact&&!queued){
  if(actionCount<3)actions[actionCount++]=kind;
  else message("Plan dolu. Tab ile uygula.",.8);
  return;
 }
 if(kind==2){
  float cost=(story.perk==3?9:18)-3*trained(FLEET);
  if(dashCD>0){if(!queued)InputBuf102::push(2);return;}
  if(stamina<cost)return;
  InputBuf102::clear();
  Feel21::cancel();Defense22::guard=false;Defense22::window=0;Defense22::requiresRelease=Defense22::held;stamina-=cost;evade=.25;iFrames=.34;didParry=false;dashCD=story.origin==1||(story.link&&route()==1&&story.style==3)?.47:.66;
  dashCD*=(trained(FLEET)?.75f:1.f)*(1-.04f*(stat(REFLEXES)-5));
  evadeDir=len(moveDir)>.1?moveDir:-facing;skill.dodged=1.52;if(!route())energy(8);Audio::event(5);return;
 }
 if(kind==4){
  if(!potions||hp>=hpMax())return;
  if(has(FAST))plus.fast=3;
  potions--;float old=hp;hp=mn(hpMax(),hp+39+14*trained(FIRSTAID)+equipped(HEALER)+Artisan::bonus(Artisan::SIFA));char msg[84];snprintf(msg,sizeof(msg),"Şifa otu    /    +%.0f can",hp-old);message(msg,.86);Audio::event(1);return;
 }
 if(attackCD>.012||evade>0||Feel21::pending>=0||Defense22::guard||Defense22::breakTime>0){if(!queued&&kind<=1&&!Defense22::guard)InputBuf102::push(kind);return;}
 InputBuf102::clear();
 int id=Defense22::target(closest());if(id<0)return;
 V to=planar(foes[id].pos-hero);
 if(kind==3||kind>=5){strikeDir=norm(to);usePower(slotFor(kind),id);if(Feel21::pending>=0||castTimer>.0f)faceLock=.25f;return;}
 bool heavy=kind==1;
 int weapon=Kit::weapon();
 if(weapon==6&&charge<Society::energyCost(weapon,heavy)){message("Asa için enerji yetersiz. E ile yenile veya bekle.");return;}
 if(stamina<Society::staminaCost(weapon,heavy)){message("Nefeslen",.6);return;}
 stamina-=Society::staminaCost(weapon,heavy);
 if(weapon==6)energy(-Society::energyCost(weapon,heavy));
 combo=comboTime>0?combo%3+1:1;comboTime=1.25;
 attackType=kind;float tempo=Kit::arms[Kit::weapon()].tempo*Society::speedFactor(weapon)*Artisan::tempo()*Implant30::tempo();attackCD=tempo*(heavy?.85f:trained(FINESSE)?.404f:.493f)*(plus.fast>0?.7f:1);
 swingTime=swing=(heavy?.64f:.38f)*tempo;connecting=true;strikeDir=norm(to);faceLock=swingTime*.53f;
 if(!Kit::ranged(weapon)&&len(to)>1.27&&len(to)<3.4)shift(hero,strikeDir*mn(.46,len(to)-1.25));
 if(!Kit::ranged(weapon))Feel21::windup(heavy);
}
bool shotClear(V from,V to,V& end){
 float d=dxz(from,to);int n=std::max(1,int(d/.30f));
 for(int i=1;i<n;i++){V p=mix(from,to,i/float(n));bool blocked=zone==3?Grove::collide(p,.10f,true):!legal(p);
  if(blocked){end=p;return false;}}
 end=to;return true;
}
void rangedStrike(){
 int weapon=Kit::weapon();auto arm=Kit::arms[weapon];float range=arm.reach+Society::reachBonus(weapon)+(attackType?1.8f:0);
 V origin=hero+Y*1.24f+strikeDir*.54f,from=combatMuzzle(weapon,strikeDir), end=origin+strikeDir*range;int target=-1;float best=range+1;
 for(int i=0;i<2;i++)if(foes[i].hp>0){V d=planar(foes[i].pos-hero);float dist=len(d);if(dist<=range&&dist<best&&dot(norm(d),strikeDir)>.72f){best=dist;target=i;}}
 V to=target>=0?foes[target].pos+Y*1.25f:end;
 bool hit=shotClear(origin,to,end)&&target>=0;int surface=Feel21::Air;
 if(!hit){V resolved;int mat;if(!traceSurface(origin,to,resolved,mat)){end=resolved;surface=mat;}}
 Stealth77::sound(17.f);Feel21::shot(from,end,weapon,attackType,surface,hit);
 if(!hit){message(target<0?"Hedef atış menzilinde değil.":"Atış engellendi.",.85);return;}
 auto &e=foes[target];
 float dmg=(attackType?35:19)+arm.hit+Society::damageBonus(weapon)+Artisan::bonus(Artisan::HASAR)+(stat(weapon==6?CURRENT:REFLEXES)-5)*3;
 if(weapon==5&&attackType&&!boss()){e.stun=mx(e.stun,1.1f);e.wind=0;}
 if(weapon==6&&attackType){for(int i=0;i<2;i++)if(i!=target&&foes[i].hp>0&&dxz(e.pos,foes[i].pos)<3.3f){V stop;if(shotClear(e.pos+Y,foes[i].pos+Y,stop))impact(foes[i],dmg*.62f,0,true);}}
 float before=e.hp;Kit::fire(e,dmg);impact(e,dmg+Hybrid90::finish(e,true),0,true);if(e.hp<before){Relic::onHit(e,attackType!=0);Artisan::hitWear();}if(Society::s.mod[weapon]==3&&e.hp<before)energy(attackType?6:3);
 if(!route()&&weapon!=6)energy(attackType?15:10);
}
#include "boss87.hpp"
void combat(float dt){
 Age84::tick(dt);if(page)return;
 Chain105::tick(dt);
 // A cooldown may end inside the last frame of the buffer. Compare against
 // the remaining time at frame start, before subtracting the entire frame.
 float wait103=InputBuf102::kind==2?dashCD:mx(attackCD-.012f,evade);
 if(Defense22::guard||tact||actionCount)InputBuf102::clear();
 attackCD-=dt;dashCD-=dt;iFrames-=dt;evade-=dt;
 castTimer-=dt;hitTimer-=dt;comboTime-=dt;
 counterCut-=dt;if(!Defense22::guard&&Defense22::breakTime<=0)stamina=mn(100,stamina+dt*(trained(TRAVEL)?27.6:23)*(1+Artisan::bonus(Artisan::NEFES)*.01f)*Implant30::regen());
 tickEffects(dt);
 if(Feel21::pending>=0){
  using namespace Feel21;
  if(!inFight()||page||Feel21::target<0||foes[Feel21::target].hp<=0||evade>0)cancel();
  else{
   wind=mx(0,wind-dt);float u=1-wind/windTotal;chargeStep+=dt;
   if(chargeStep>.045f){chargeStep=0;chargeTicks++;CombatFX::emit(hero+Y*1.31f,pathGlow()*(.65f+u),3+int(u*8),.65f+u*1.9f,.32f,route()==2?2:1);
    light(hero+Y*1.42f,pathGlow()*(.5f+u*1.3f),.095f);}
   if(wind<=0){int k=pending,id=Feel21::target;cancel();casting=true;usePower(k,id);casting=false;}
  }
 }
 for(auto&r:Feel21::reactions)r.drag=mx(0,r.drag-dt);
 if(!route())energy(dt*(2.5f+float(__builtin_popcount((unsigned)story.stones))*1.6f));
 if(zone==3||Realm86::active())energy(dt*(route()?4.0f:2.4f));
 if(swing>0){
  swing-=dt;
  if(connecting&&swing<swingTime*.52f){
   connecting=false;
   if(Kit::ranged(Kit::weapon())){Chain105::clear();rangedStrike();}
   else {bool drillCounter=false;unsigned contacts=0;bool touched=false;for(auto&e:foes)if(e.hp>0&&dxz(hero,e.pos)<(Kit::arms[Kit::weapon()].reach+Society::reachBonus(Kit::weapon())+(attackType?.32f:0))&&dot(norm(planar(e.pos-hero)),strikeDir)>(Kit::weapon()==3?.58f:-.14f)){
    V stop;int mat;if(!traceSurface(hero+Y*1.17f,e.pos+Y*1.17f,stop,mat)){if(!touched)Feel21::contact(stop,mat,Feel21::Blocked,attackType,false);touched=true;continue;}
    touched=true;float dmg=(attackType?30:16)+(story.origin==2?5:0)+(combo==3?10:0);
    if(story.link&&route()==1&&story.style==2)dmg+=5;
    dmg+=(stat(BODY)-6)*3+3*trained(SWORD)+equipped(CARVER);
    if(trained(CRUSH)&&attackType)dmg*=1.2f;
    if(trained(DUEL)&&(foes[0].hp<=0||foes[1].hp<=0))dmg*=1.18f;
    if(counterCut>0){dmg+=25;counterCut=0;}
    bool counter=Defense22::canRiposte(int(&e-foes));
    if(counter)dmg+=18;
    if(trained(VETERAN)&&combo==3){dmg+=20;stamina=mn(100,stamina+14);}
    if(g.tradeoff)dmg+=15;
    if(has(BS2)&&story.pressure>=30)dmg*=1.1;
    if(story.perk==1)dmg*=1.25;
    if(!boss()&&attackType&&e.wind>.17&&e.wind<.62){e.stun=.63;e.wind=0;}
    if(attackType&&skill.armor>0)dmg*=1.6;
    if(attackType&&boss()&&story.phase==3&&fight.pattern==4&&fight.clock>0){
     fight.clock=0;fight.pattern=0;fight.wait=2.5;e.stun=1.48;dmg+=42;
     message("Silinme kesildi   /   +42 hasar",1.4);Audio::event(3);
    }
    if(!attackType){skill.quick=1.72;plus.light=plus.streak>0?plus.light+1:1;plus.streak=3;if(has(READ))skill.focus=2.75;}
    dmg=mx(1,dmg+stat(ROOT)-7+Kit::arms[Kit::weapon()].hit+Society::damageBonus(Kit::weapon())+Artisan::bonus(Artisan::HASAR));
    Kit::fire(e,dmg);
    float before=e.hp;impact(e,dmg+Hybrid90::finish(e,false),.137,true);if(e.hp<before){
     if(counter){drillCounter=true;Defense22::cancelRiposte();message("Karşı saldırı / +18 temel hasar",.95f);}
     contacts|=1u<<int(&e-foes);Relic::onHit(e,attackType!=0);Artisan::hitWear();}if(Society::s.mod[Kit::weapon()]==3&&e.hp<before)energy(attackType?6:3);if(route()==0)energy(attackType?19:14);
   }
   Chain105::resolve(contacts);
   Drill111::contact(drillCounter);
   if(!touched){V from=hero+Y*1.16f,stop;int mat;float reach=Kit::arms[Kit::weapon()].reach+Society::reachBonus(Kit::weapon());if(!traceSurface(from,from+strikeDir*reach,stop,mat))Feel21::contact(stop,mat,Feel21::Blocked,attackType,false);}
   }
  }
 }
 if(!tact&&InputBuf102::kind>=0&&Feel21::pending<0&&!Defense22::guard&&Defense22::breakTime<=0){
  int k=InputBuf102::kind;
  bool ready=(k==2)?(dashCD<=0):(attackCD<=.012f&&evade<=0);
  if(ready&&wait103<=InputBuf102::timer+.000001f){
   InputBuf102::clear();act(k,true);
  }
 }
 InputBuf102::tick(dt);
 if(!tact&&actionCount&&attackCD<=0&&evade<=0&&Feel21::pending<0){
  int kind=actions[0];actions[0]=actions[1];actions[1]=actions[2];actionCount--;act(kind,true);
 }
 if(Drill111::active()){
  Drill111::run.seconds+=dt;
  if(Drill111::run.step==3&&(Drill111::run.mode==1||Chain105::best==3)){Drill111::finish();return;}
  if(foes[0].hp<=0){
   foes[0].hp=foes[0].maxHP;foes[0].death=0;foes[0].delay=1;
   Defense22::cancelRiposte();
  }
  Defense22::enemyTick(0,dt);
  return;
 }
 if(Realm86::hunting()){Realm86::hunt(dt);return;}
 if(boss()){trialAI(dt);if(page)return;}
 else for(int j=0;j<2;j++){Defense22::enemyTick(j,dt);if(page||!inFight())return;}
 if(Realm86::active()){if(closest()<0)Realm86::finish();return;}
 if(zone==3){if(closest()<0)Grove::leave(1);return;}
 if(closest()<0){
  if(!story.phase&&!rpg.salvage){rpg.salvage=1;rpg.material[1]+=2+2*trained(LOOT);rpg.material[2]+=2;}
  if(story.phase<3){earn(14+story.phase,1,4,5);startTrial(story.phase+1);return;}
  story.phase=0;plus=CombatPlus{};
  story.stock=potions;story.stage=story.perk?8:7;tact=false;slowFx=0;combo=actionCount=0;attackCD=evade=swing=castTimer=0;
  fight=Trial{};skill=Effects{};opened=.16;Audio::event(3);flash=.17;checkpoint();if(arena)openPage(29);else if(!story.perk)openPage(12);else message("Bekçi çekildi. Geçide dön.");
 }
}
void startWalk(){
 prologue=0;sceneTitle=4;camera();message("W A S D    Yürü     /     Fare    Bak     /     E    Konuş     /     F1    Tuşlar",6);
}
void update(float dt,const u8*k){
 if(Raid24::active){elapsed+=dt;Raid24::advance(dt);return;}
 if(Drum24::open){elapsed+=dt;Drum24::tick(dt);return;}
 if(Relic::work.mode&&!menu){Relic::advance(dt);return;}
 if(Artisan::open&&!menu){elapsed+=dt;return;}
 if(prologue>0){elapsed+=dt;prologue-=dt;if(prologue<=0)startWalk();return;}
 Feel21::realTick(dt);
 if(hitPause>0){hitPause=mx(0,hitPause-dt);CombatFX::tick(dt*.25f);return;}
 if(lookout){elapsed+=dt;flight+=dt;return;}
 if(!menu&&!tree.open&&!journal&&!book&&!help){
  if(page){Kit::draw=mx(0,Kit::draw-dt/.44f);Kit::gesture=mx(0,Kit::gesture-dt);speedMix=mx(0,speedMix-dt*6);}
  else if(!examine)Kit::tick(dt*(tact?.1f:Drill111::pace()),k[225]||k[229]);
 }
 if(tree.open&&!menu){tree.time+=dt;return;}
 if(examine&&!menu){
  elapsed+=dt;speedMix=0;noticeTime-=dt;
  orbit+=dt*(float(k[79])-k[80]+float(k[7])-k[4])*1.8f;
  elevation=lim(elevation+dt*(float(k[82])-k[81]),-.42,.48);
  zoomFace=lerp(zoomFace,k[29]?1.f:0.f,lim(dt*13));
  return;
 }
 if(page==31&&!menu){elapsed+=dt;plus.prime=mn(1,plus.prime+dt*1.12);return;}
 if(liveDialogue()&&!menu){elapsed+=dt;return;}
 if(testimony()&&!menu){elapsed+=dt;return;}
 if(page||menu||journal||help||book)return;
 if(zone>=4&&!Border74::active()&&!Realm86::active()){
  bool still=Road::s.silence>0;Road::tick(dt);
  if(still){elapsed+=dt;noticeTime-=dt;return;}
 }
 Road::pact.seconds+=dt;Weather30::advance(zone,weatherClock(),dt);Implant30::tick(dt);playTime+=dt;redHit=mx(0,redHit-2.2f*dt);noticeTime-=dt;sceneTitle-=dt;
 slowFx=lerp(slowFx,tact?1:0,lim(dt*12));
 if(inFight()){
  if(tact){signal-=dt*(trained(SAGE)?.75f:1.f)*(1-.01f*equipped(SCRIBE))*(story.perk==2?2.5f:5.f)*(has(TACT)?.8f:1);if(signal<=0){signal=0;tact=false;}}
  else signal=mn(100,signal+dt*.6);
 }
 float real=dt;
 if(tact&&Drill111::active())Drill111::run.assisted=true;
 dt*=tact?.1f:Drill111::pace();faceLock=mx(0,faceLock-dt);Artisan::tick(dt);Relic::tick(dt);CombatFX::tick(dt);elapsed+=dt;flash=mx(0,flash-dt);stepWave.z+=dt;
 if(story.stage>=7)opened=mn(1,opened+dt*.71);
 for(int i=0;i<3;i++)if(story.stones&(1<<i))seal[i]=mn(1,seal[i]+dt*1.67);
 yaw+=(float(k[79])-k[80])*real*1.91;
 if(cameraMode!=1)pitch=lim(pitch+(float(k[82])-k[81])*real*1.35,cameraMode==2?-1.42:-.87,cameraMode==2?1.42:.49);
 fov=lerp(fov,k[29]?35.f:cameraMode==2?64.f:inFight()&&!Feel21::reduced?64.f:55.f,lim(real*12));
 if(tracking&&inFight()&&closest()>=0){
  V target=(boss()&&fight.seal?links[fight.rune]:foes[Defense22::target(closest())].pos)-hero;
  float angle=len(planar(target))<.62f?yaw:turnTo(target);
  yaw+=atan2f(sinf(angle-yaw),cosf(angle-yaw))*lim(real*7.4f);
  if(cameraMode!=1)pitch=lerp(pitch,cameraMode==2?(boss()?.12f:-.16f):(boss()?-.133f:-.247f),lim(8*real));
 }
 float x=float(k[7])-k[4],z=float(k[26])-k[22];
 facing=flat(yaw-PI*.5f);moveDir=norm(flat(yaw)*x+facing*z);
 Defense22::input(k[224]||k[228],dt);
 if(zone==3)Grove::pulse(dt);else if(Realm86::active())Realm86::tick(dt);
 if(inFight())combat(dt);
 if(!inFight()&&!page){
  Age84::tick(dt);
  if(zone==3||Realm86::active()){energy(dt*10);castTimer=mx(0,castTimer-dt);practiceTime=mx(0,practiceTime-dt);attackCD=mx(0,attackCD-dt);swing=mx(0,swing-dt);comboTime=mx(0,comboTime-dt);if(connecting&&swing<swingTime*.52f){connecting=false;practiceStrike();}stamina=mn(100,stamina+dt*23*(1+Artisan::bonus(Artisan::NEFES)*.01f)*Implant30::regen());}
  if(plus.stand<5)plus.stand=(len(moveDir)<.02)?plus.stand+dt:0;
  if(hp<hpMax()*World76::recoveryCap())hp=mn(hpMax()*World76::recoveryCap(),hp+dt*(has(HK2)?2.5f:2));
  if(has(EN4)&&(plus.scan+=dt)>=30){plus.scan=0;charge=mn(energyCap(),charge+12);message("Omnis    /    Silinmiş paket bulundu.  +12 Veri");}
 }
 Polity23::crouch=(k[226]||k[230])&&!inFight();Polity23::crouchMix=lerp(Polity23::crouchMix,Polity23::crouch?1.f:0.f,lim(real*10));
 float speed=(1+Artisan::bonus(Artisan::HIZ)*.01f)*(1+.01f*equipped(RANGER))*((k[225]||k[229])&&trained(SHADOW)?1.15f:1.f)*(!inFight()&&has(KS2)?1.2f:1.f)*(wet(hero)?1.64f:1.98f)*(k[225]||k[229]?2.12f:1.f)*(story.origin==1?1.1f:1);
 if(zone==3&&(Grove::w.bonds&2))speed*=1.2f;
 if(Kit::coat()==2&&(k[225]||k[229]))speed*=1.13f;
 if(story.stage==4&&dxz(hero,border)<3.91)speed*=.72;
 if(Polity23::crouch)speed*=.47f;
 speed*=Implant30::speed()*World76::speed()*Spirit85::speed();
 if(Evac25::carrying())speed=mn(speed,1.25f);
 if(!page){
  float target=len(moveDir)>.2f?turnTo(moveDir):yaw;
  bool locked=(faceLock>0&&connecting&&swing>0)||Feel21::pending>=0;
  if(inFight()&&closest()>=0&&len(moveDir)<.1f)target=turnTo(foes[Defense22::target(closest())].pos-hero);
  if(locked&&len(strikeDir)>.1f)target=turnTo(strikeDir);
  if(Defense22::guard){target=yaw;locked=true;}
  if(evade>0){target=turnTo(evadeDir);locked=true;}
  Motion26::turn(target,dt,locked,len(moveDir)>.1f);
  // A body pivot uses short steps even if the player is standing still.
  if(len(moveDir)<.1f&&Motion26::turnBlend>.12f&&len(Motion26::velocity)<.10f&&swing<=0)
    gaitPhase=fmodf(gaitPhase+fabsf(Motion26::turnRate)*dt*1.26f,TAU);
  float pace=speed*(swing>0?.5f:1)*(Defense22::guard?.49f:Defense22::breakTime>0?.65f:1.f);
  Anim35::beginMove(k[225]||k[229],Polity23::crouch,evade>0);
  move(Motion26::request(evade>0?evadeDir:moveDir,evade>0?9.24f:pace,dt,evade>0),dt);
  Anim35::driving=false;Anim35::feet(dt);
 }
 if(!Realm86::active()){Polity23::tick(real);World76::advance();Stealth77::clock(real);Age84::advance();Spirit85::tick(real);if(Border74::active())Border74::tick(real);else{Evac25::tick(real);Scenes48::tick(real);}}
 camera();
}
void switchFull(){
 if(!SDL_SetWindowFullscreen(win,fullscreen?0:0x1001))fullscreen=!fullscreen;
 else message("Tam ekran açılamadı.");
}
const char*qualityName[]={"Hafif","Dengeli","Yüksek"};
const char*label[]={"Görüntü kalitesi","Yüzey dokuları","Gölgeler","Normal haritası","Yüzey altı saçılımı","Düzlemsel yansıma","FPS göstergesi","Ortam sesi","Tam ekran","Devam et","Yuvayı baştan başlat","Ana menü","Oyundan çık"};
constexpr int menuItems=13;
bool*flags[]={nullptr,&showColor,&showShadow,&showMap,&showSSS,&showMirror,&showFPS,&audioOn,&fullscreen};
void selectOption(int id,int direction=1){
 if(id==0){quality=(quality+3+direction)%3;resize();}
 if(id>=1&&id<=6){*flags[id]=!*flags[id];shadowDirty=true;}
 if(id==7)Audio::event(4);
 if(id==8)switchFull();
 if(id==9)pauseGame(false);
 if(id==10){examine=false;pauseGame(false);pageBeforeReset=page;openPage(14);}
 if(id==11){Hub::home();return;}
 if(id==12)running=false;
 if(!menu&&id<=8){
  char s[136];
  if(id==0)snprintf(s,sizeof(s),"%s  /  %d x %d",qualityName[quality],mainView.w,mainView.h);
  else snprintf(s,sizeof(s),"%s  /  %s",label[id],*flags[id]?"Açık":"Kapalı");
  message(s,1.5);
 }
}
void keyDown(int code){
 if(code==17&&Drill111::active()&&!overlay()){
  Drill111::start(Drill111::run.slow,(Drill111::run.mode+1)%3);
  return;
 }
 if(code==61&&!overlay()&&!lookout&&Defense22::warningAvailable()){
  Defense22::warnings=!Defense22::warnings;
  message(Defense22::warnings?"Saldırı uyarıları açık":"Saldırı uyarıları kapalı",1);
  return;
 }
 if(code==61&&Drill111::active()&&!overlay()){Drill111::toggle();return;}
 if(code==42&&Drill111::active()&&!overlay()){practice();return;}
 if(Realm86::active()&&!menu){if(code==62||code==66){message("Kayıt eşiğe güvenli dönüş konumuyla işlenir.");return;}if(journal&&code!=13&&code!=41)return;if(!overlay()&&!inFight()&&(code==39||code==69||code==67||code==17||code==38||code==63||code==64)){message("Bu işlem fiziksel dünyada yapılabilir.");return;}}
 if(!menu&&page==Lore47::logPage){Lore47::logKey(code);return;}
 if(code==67&&!overlay()&&!inFight()){Lore47::openLog();return;}
 if(code==41&&(Evac25::pageOwned(page)||Scenes48::owns(page)||Chronicle49::owns(page))){openPage(0);return;}
 if(Raid24::active&&!menu){if(code==40||code==44||code==8||code==41)Raid24::finish();return;}
 if(Drum24::open){Drum24::key(code);return;}
 if(code==39&&!overlay()&&!lookout&&inFight()){Age84::start();return;}
 if(!overlay()&&!inFight()&&!lookout&&code==37){Age84::open(Age84::ritualPage);return;}
 if(!overlay()&&!inFight()&&!lookout&&code==38){Age84::open(Age84::worldPage);return;}
 if(code==39&&!overlay()&&!lookout&&!inFight()&&Road::s.silence<=0){if(zone==3&&Grove::campAt(hero)<0){if(Age84::s.selected>0)Age84::start();else message("Ritüel davulunu güvenli kampta, savaş davulunu çatışmada çal.");return;}Drum24::enter(false);return;}
 if(code==69&&!overlay()&&!inFight()&&!lookout){int f=Polity23::localFaction();Polity23::selection=f<0?Polity23::Primus:f;openPage(78);return;}
 if(code==41&&(page==77||page==78||page==79)){openPage(0);return;}
 if(code==65&&!overlay()&&!inFight()&&story.path>=0&&Spirit85::enabled()&&!(SDL_GetKeyboardState(nullptr)[225]||SDL_GetKeyboardState(nullptr)[229])){Spirit85::open();return;}
 if(code==65&&!overlay()){Feel21::reduced=!Feel21::reduced;message(Feel21::reduced?"Düşük kamera hareketi":"Tam darbe kamerası",1.5);return;}
 if(Relic::work.mode){if(code==41)Relic::cancel(true);return;}
 if(prologue>0&&!menu){if(code==40||code==8||code==44||code==41)startWalk();return;}
 if((code==62||code==66)&&!overlay()&&!lookout&&!arena){
  if(inFight()||Road::s.silence>0||(story.path<0&&zone>=3)){message("Önce bu sahneyi bitir.");return;}
  if(code==62){
   if(writeGame(true))message("F5    /    Kontrol noktası sabitlendi. F9 ile geri dön.");
  }else{
   char pin[4110];snprintf(pin,sizeof(pin),"%s.pin",saveFile);
   if(!readGame(pin,false))message("Bu yuvada geçerli bir F5 kaydı yok.");
   else{Grove::encounter=-1;fight=Trial{};skill=Effects{};plus=CombatPlus{};tracking=false;foes[0]=foes[1]=Foe{};
    resumeGame();checkpoint();message("Sabit kontrol noktasına dönüldü.");}
  }
  return;
 }
 if(lookout){
  if(code==61||code==41){lookout=false;shadowDirty=true;}
  if(code==11)showHUD=!showHUD;
  if(code==16)selectOption(7);
  return;
 }
 if(code==61&&zone==3&&!Grove::field()&&!overlay()&&!inFight()&&story.path>=0){
  lookout=true;flight=0;shadowDirty=true;return;
 }
 if(Road::s.silence>0&&!menu&&!journal&&code!=41&&code!=13)return;
 if(!menu&&Artisan::open){Artisan::key(code);return;}
 if(code==17&&!overlay()&&!inFight()&&(story.path>=0||City59::station()>=0)){Artisan::show(Artisan::station()>=0?0:1);return;}
 if(code==27&&!overlay()&&story.path>=0){Artisan::drink();return;}
 if(!menu&&Kit::open){Kit::key(code);return;}
 if(code==12&&!inFight()&&!page&&!menu&&!tree.open&&!book&&!journal&&!help&&!examine){Kit::key(code);return;}
 if((code==19||code==24||code==18)&&!page&&!menu&&!examine&&!journal&&!help){
  folioMode(code==24?1:code==18?2:0);return;
 }
 if(tree.open){if(folio.mode)folioKey(code);else treeKey(code);return;}
 
 if(code==60){distortion=!distortion;message(distortion?"Kara Duvar   /   Görüntü paraziti açık":"Kara Duvar   /   Görüntü paraziti kapalı");return;}
 if(code==64){const u8* k=SDL_GetKeyboardState(nullptr);if(!overlay()&&!inFight()&&!(k[225]||k[229]))World76::open();else showBaked20=!showBaked20;return;}
 if(code==63){const u8* k=SDL_GetKeyboardState(nullptr);if(!overlay()&&!inFight()&&!(k[225]||k[229]))Life75::openJournal();else showWire20=!showWire20;return;}
 if(code==59){const u8* k=SDL_GetKeyboardState(nullptr);if(!overlay()&&!inFight()&&!(k[225]||k[229]))Stealth77::open();else showBones=!showBones;return;}
 if(book){if(code==41||code==5){book=false;cursorMode();}return;}
 if(code==5&&!page&&!menu&&!journal&&!help&&!examine&&story.path>=0){book=true;cursorMode();return;}
 if(!menu&&!page&&!journal&&!help&&(code==6||(code==41&&examine))){
  if(inFight()){message("Çatışmadan sonra C ile zırhı incele.");return;}
  examine=!examine;noticeTime=0;orbit=.49f;elevation=.085f;zoomFace=0;
  shadowDirty=true;return;
 }
 if(code==41&&(page==69||Realm86::owns(page)||Spirit85::owns(page)||Age84::owned(page)||page==Stealth77::lawPage||World76::owned(page)||Life75::owned(page)||page==Border74::pg||City59::pageOwned(page)||Frontier66::pageOwned(page))&&!menu){openPage(0);return;}
 if(code==41){if(help||journal){help=journal=false;cursorMode();}else pauseGame(!menu);return;}
 if(code==68){switchFull();return;}
 if(menu){
  if(code==67){Hub::home();return;}
  if(code==82||code==26)choice=(choice+menuItems-1)%menuItems;
  if(code==81||code==22)choice=(choice+1)%menuItems;
  if(code==40||code==44)selectOption(choice);
  if((code==79||code==80)&&choice<9)selectOption(choice,code==79?1:-1);
  return;
 }
 if(page){
  if(code==82||code==26)answer=(answer+options()-1)%options();
  if(code==81||code==22)answer=(answer+1)%options();
  if(code==8||code==40||code==44)decide(answer);
  if(code>=30&&code<=33)decide(code-30);
  return;
 }
 if(examine&&code!=11&&code!=20&&code!=9&&(code<30||code>34))return;
 if(code==58){help=!help;journal=false;cursorMode();return;}
 if(journal&&code==23&&zone==3){Grove::crossBorder();return;}
 if(journal&&code==9&&zone>=3){if(!Grove::field())Road::travel();return;}
 if(zone==3&&journal){
  int &i=Grove::chosen;int places=Grove::field()?6:Grove::mapCount;
  if(code==79||code==81||code==22||code==7)i=(i+1)%places;
  if(code==80||code==82||code==26||code==4)i=(i+places-1)%places;
  if(code==17){int best=-1;float d=1e6;for(int j=0;j<6;j++)if(Living::eventActive(j)&&dxz(hero,Living::eventPos(j))<d){d=dxz(hero,Living::eventPos(j));best=j;}if(best>=0){Society::s.tracked[Grove::field()?1:0]=best;journal=false;cursorMode();checkpoint();message(Living::eventName(best),3);}else message("Etkin yol olayı yok.");return;}
  if(code==40||code==8){Society::s.tracked[Grove::field()?1:0]=-1;Grove::mark(i);journal=false;cursorMode();checkpoint();return;}
 }
 if(code==13){journal=!journal;help=false;cursorMode();return;}
 if(help||journal||Road::s.silence>0)return;
 if(code==35){Implant30::activate();return;}
 if(code==36){Weather30::preset=(Weather30::preset+2)%4-1;const char* w[]={"Otomatik iklim","Açık hava","Yağmur","Fırtına"};message(w[Weather30::preset+1],2);return;}
 if(inFight()&&Age84::rhythm&&code>=30&&code<=33){Age84::strike(code-30);return;}
 if(inFight()&&code>=30&&code<=32){act(5+code-30);return;}
 if(code==8){if(inFight())invokeSeal();else activate();}
 if(code==25){cameraMode=(cameraMode+1)%3;pitch=cameraMode==2?.028:-.171;camera();message(cameraMode==0?"Omuz kamerası":cameraMode==1?"Yüksek açı":"Birinci şahıs",1.4);}
 if(code==11)showHUD=!showHUD;
 if(code==9)selectOption(6);
 if(code>=30&&code<=34)selectOption(code-29);
 if(code==20)selectOption(0);
 if(code==16)selectOption(7);
 if(code==23||code==28)master(code);
 if(code==43)tactical();
 if(code==15&&!inFight()&&story.path>=0&&!Evac25::carrying()){
  Motion26::manualDraw=!Motion26::manualDraw;
  if(!Motion26::manualDraw&&swing<=0)practiceTime=0;
  message(Motion26::manualDraw?"Silah elde / L ile kınına koy":"Silah kınına dönüyor",1.6f);return;
 }
 if(code==15&&inFight()){tracking=!tracking;Defense22::selected=tracking?closest():-1;message(tracking?"Hedef kilitlendi":"Hedef kilidi kapalı",.8);}
 if(code==67&&inFight()){Defense22::selectNext(closest());message("Hedef değiştirildi",.72f);}
 if(code==44)act(2);
 if(code==21&&zone==19&&Road::s.step==Road::GRID){Road::signalPower();return;}
 if(code==21&&!inFight()&&zone==3&&story.path>=0){
  if(charge>=18){energy(-18);CombatFX::cast(route(),3,hero,hero+facing*3.5f);castTimer=.69;Audio::event(2);message("Güç provası / Düşman yok.",1.8);}
  else message("Enerji yenileniyor.",1.3);
  return;
 }
 if(code==21)act(3);
 if(code==10)act(4);
 if(code==14)act(1);
 if(code==12)act(0);
}

#include "raid24.hpp"

#include "evac25.hpp"
