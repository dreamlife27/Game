#include "api.hpp"
#include "scene.hpp"
#include "renderer.hpp"
#include "sound.hpp"
#include "game.hpp"
#include "hub.hpp"
#include "actors.hpp"
#include "ui.hpp"
#include "tests.hpp"

void events(){
 Event ev;
 while(SDL_PollEvent(&ev)){
  if(ev.type==0x100||(ev.type==0x200&&ev.window.action==14)){running=false;continue;}
  if(Hub::open){
   if(ev.type==0x300&&!ev.key.repeat)Hub::key(ev.key.code);
   if(ev.type==0x400)UI::hubPointer(ev.motion.x,ev.motion.y,false);
   if(ev.type==0x401&&ev.click.button==1)UI::hubPointer(ev.click.x,ev.click.y,true);
   continue;
  }
  if(ev.type==0x200&&ev.window.action==13&&!menu)pauseGame(true);
  if(ev.type==0x301&&(ev.key.code==224||ev.key.code==228))Defense22::stop();
  if(ev.type==0x300&&!ev.key.repeat)keyDown(ev.key.code);
  if(Drum24::open||lookout||Relic::work.mode||(prologue>0&&!menu))continue;
  if(Artisan::open){if(ev.type==0x403){Artisan::row-=ev.wheel.y*3;Artisan::normalize();}if(ev.type==0x401&&ev.click.button==1)UI::craftClick(ev.click.x,ev.click.y);continue;}
  if(ev.type==0x400){
   if(tree.open){if(folio.mode)UI::Life::pointer(ev.motion.x,ev.motion.y,false);else UI::treePoint(ev.motion.x,ev.motion.y,false);}
   else if(menu){int i=UI::hit(ev.motion.x,ev.motion.y);if(i>=0)choice=i;}
   else if(page==Lore47::logPage){}
   else if(page){int i=UI::answerHit(ev.motion.x,ev.motion.y);if(i>=0)answer=i;}
   else if(Kit::open){}
   else if(examine){orbit-=ev.motion.dx*.006f;elevation=lim(elevation+ev.motion.dy*.004f,-.42,.48);}
   else if(!book&&!help&&!journal){yaw+=ev.motion.dx*.00255f*(.5f+.25f*Hub::sensitivity);if(cameraMode!=1)pitch=lim(pitch-ev.motion.dy*.00255f*(.5f+.25f*Hub::sensitivity),cameraMode==2?-1.42:-.87,cameraMode==2?1.42:.49);}
  }
  if(ev.type==0x401&&ev.click.button==2&&!overlay()&&inFight())keyDown(67);
  if(ev.type==0x401&&ev.click.button==3&&!tree.open&&!examine&&!menu&&!page&&!book&&!journal&&!help)act(1);
  if(ev.type==0x401&&ev.click.button==1){
   if(Kit::open){UI::kitClick(ev.click.x,ev.click.y);}
   else if(tree.open){if(folio.mode)UI::Life::pointer(ev.click.x,ev.click.y,true);else UI::treePoint(ev.click.x,ev.click.y,true);}
   else if(menu){int i=UI::hit(ev.click.x,ev.click.y);if(i>=0){choice=i;selectOption(i);}}
   else if(page==Lore47::logPage){UI::lorePointer(ev.click.x,ev.click.y,true);}
   else if(page){int i=UI::answerHit(ev.click.x,ev.click.y);if(i>=0)decide(i);}
   else if(journal&&zone==3){int k=UI::forestHit(ev.click.x,ev.click.y);if(k>=100){Society::s.tracked[Grove::field()?1:0]=k-100;journal=false;cursorMode();checkpoint();message(Living::eventName(k-100),3);}else if(k>=0){Grove::chosen=k;keyDown(40);}}
   else if(!book&&!help&&!journal&&!examine&&Road::s.silence<=0){if(inFight())act(0);else if(nearObject()>=0)activate();else if(zone==3)act(0);}
  }
 }
}
int main(int argc,char**argv){
 char path[4096];long l=readlink("/proc/self/exe",path,sizeof(path)-1);
 if(l>0){path[l]=0;char*ptr=strrchr(path,'/');if(ptr){*ptr=0;if(chdir(path))fail("Oyun dizini açılamadı.");}}
 bool v126=false,v123=false,v120=false,v117=false,v114=false,v111=false,v108=false,v105=false,v102=false,v101=false,v100=false,v99=false,v98=false,v97=false,v96=false,v93=false,v90=false,v87=false,v86=false,v85=false,v84=false,v77=false,v76=false,v75=false,v74=false,v72=false,v67=false,v66=false;bool city59=false;bool art58=false;bool art50Only=false;bool chronicle49Only=false;bool scenes48Only=false;bool lore47Only=false;bool motion36Only=false,film36Only=false;bool motion35Only=false,film35Only=false;bool tech34Only=false,bench34=false;bool tech33Only=false,benchmark33=false;bool art32Only=false;bool art31Only=false;bool weatherOnly=false;bool designOnly=false;bool cyberOnly=false;bool polishOnly=false;bool motionOnly=false,motionFilm=false;bool evacPreview=false,evacOnly=false,raidOnly=false,politicsOnly=false,defenseOnly=false,feelOnly=false;bool exportBind=false;bool test=false,save=false,silent=false,startFull=false,frontierOnly=false,livingOnly=false,societyOnly=false,artisanOnly=false,relicOnly=false,visualOnly=false,visualFilm=false;
 for(int i=1;i<argc;i++){if(!strcmp(argv[i],"--test-126")||!strcmp(argv[i],"--capture-126")){v126=test=true;save=strcmp(argv[i],"--test-126")!=0;}if(!strcmp(argv[i],"--test-123")||!strcmp(argv[i],"--capture-123")){v123=test=true;save=strcmp(argv[i],"--test-123")!=0;}if(!strcmp(argv[i],"--test-120")||!strcmp(argv[i],"--capture-120")){v120=test=true;save=strcmp(argv[i],"--test-120")!=0;}if(!strcmp(argv[i],"--test-117")||!strcmp(argv[i],"--capture-117")){v117=test=true;save=strcmp(argv[i],"--test-117")!=0;}if(!strcmp(argv[i],"--test-114")||!strcmp(argv[i],"--capture-114")){v114=test=true;save=strcmp(argv[i],"--test-114")!=0;}if(!strcmp(argv[i],"--test-111")||!strcmp(argv[i],"--capture-111")){v111=test=true;save=strcmp(argv[i],"--test-111")!=0;}if(!strcmp(argv[i],"--test-108")||!strcmp(argv[i],"--capture-108")){v108=test=true;save=strcmp(argv[i],"--test-108")!=0;}if(!strcmp(argv[i],"--test-105")||!strcmp(argv[i],"--capture-105")){v105=test=true;save=strcmp(argv[i],"--test-105")!=0;}if(!strcmp(argv[i],"--test-102")||!strcmp(argv[i],"--capture-102")){v102=test=true;save=strcmp(argv[i],"--test-102")!=0;}if(!strcmp(argv[i],"--test-101")||!strcmp(argv[i],"--capture-101")){v101=test=true;save=strcmp(argv[i],"--test-101")!=0;}if(!strcmp(argv[i],"--test-100")||!strcmp(argv[i],"--capture-100")){v100=test=true;save=strcmp(argv[i],"--test-100")!=0;}if(!strcmp(argv[i],"--test-99")||!strcmp(argv[i],"--capture-99")){v99=test=true;save=strcmp(argv[i],"--test-99")!=0;}if(!strcmp(argv[i],"--test-98")||!strcmp(argv[i],"--capture-98")){v98=test=true;save=strcmp(argv[i],"--test-98")!=0;}if(!strcmp(argv[i],"--test-97")||!strcmp(argv[i],"--capture-97")){v97=test=true;save=strcmp(argv[i],"--test-97")!=0;}if(!strcmp(argv[i],"--test-96"))v96=test=true;if(!strcmp(argv[i],"--test-93"))v93=test=true;if(!strcmp(argv[i],"--test-90"))v90=test=true;if(!strcmp(argv[i],"--test-87"))v87=test=true;if(!strcmp(argv[i],"--test-86")||!strcmp(argv[i],"--capture-86")){v86=test=true;save=strcmp(argv[i],"--test-86")!=0;}if(!strcmp(argv[i],"--test-85")||!strcmp(argv[i],"--capture-85")){v85=test=true;save=strcmp(argv[i],"--test-85")!=0;}if(!strcmp(argv[i],"--test-84")||!strcmp(argv[i],"--capture-84")){v84=test=true;save=strcmp(argv[i],"--test-84")!=0;}if(!strcmp(argv[i],"--test-77")||!strcmp(argv[i],"--capture-77")){v77=test=true;save=strcmp(argv[i],"--test-77")!=0;}if(!strcmp(argv[i],"--test-76")||!strcmp(argv[i],"--capture-76")){v76=test=true;save=strcmp(argv[i],"--test-76")!=0;}if(!strcmp(argv[i],"--test-75")||!strcmp(argv[i],"--capture-75")){v75=test=true;save=strcmp(argv[i],"--test-75")!=0;}if(!strcmp(argv[i],"--test-74")||!strcmp(argv[i],"--capture-74")){v74=test=true;save=strcmp(argv[i],"--test-74")!=0;}if(!strcmp(argv[i],"--test-72")||!strcmp(argv[i],"--capture-72")){v72=test=true;save=strcmp(argv[i],"--test-72")!=0;}if(!strcmp(argv[i],"--test-67")||!strcmp(argv[i],"--capture-67")){v67=test=true;save=strcmp(argv[i],"--test-67")!=0;}if(!strcmp(argv[i],"--test-66")||!strcmp(argv[i],"--capture-66")){v66=test=true;save=strcmp(argv[i],"--test-66")!=0;}if(!strcmp(argv[i],"--test-59")||!strcmp(argv[i],"--capture-59")){city59=test=true;save=strcmp(argv[i],"--test-59")!=0;}if(!strcmp(argv[i],"--demo58"))Slice58::active=true;if(!strcmp(argv[i],"--test-58")||!strcmp(argv[i],"--capture-58")){art58=test=true;save=strcmp(argv[i],"--test-58")!=0;}}
 for(int i=1;i<argc;i++)if(!strcmp(argv[i],"--test-art50")||!strcmp(argv[i],"--capture-art50")||!strcmp(argv[i],"--test-chronicle49")||!strcmp(argv[i],"--capture-chronicle49")||!strcmp(argv[i],"--test-scenes48")||!strcmp(argv[i],"--capture-scenes48")||!strcmp(argv[i],"--test-lore47")||!strcmp(argv[i],"--capture-lore47")||!strcmp(argv[i],"--test-motion36")||!strcmp(argv[i],"--film-motion36")||!strcmp(argv[i],"--test-motion35")||!strcmp(argv[i],"--film-motion35")||!strcmp(argv[i],"--test-tech34")||!strcmp(argv[i],"--capture-tech34")||!strcmp(argv[i],"--benchmark34")||!strcmp(argv[i],"--test-tech33")||!strcmp(argv[i],"--benchmark")||!strcmp(argv[i],"--test-art32")||!strcmp(argv[i],"--capture-art32")||!strcmp(argv[i],"--test-art31")||!strcmp(argv[i],"--capture-art31")||!strcmp(argv[i],"--test-weather")||!strcmp(argv[i],"--capture-weather")||!strcmp(argv[i],"--test-design")||!strcmp(argv[i],"--capture-design")||!strcmp(argv[i],"--test-cyber")||!strcmp(argv[i],"--capture-cyber")||!strcmp(argv[i],"--test-polish")||!strcmp(argv[i],"--capture-polish")||!strcmp(argv[i],"--test-motion")||!strcmp(argv[i],"--capture-motion")||!strcmp(argv[i],"--film-motion")||!strcmp(argv[i],"--test-evac")||!strcmp(argv[i],"--capture-evac")||!strcmp(argv[i],"--test-raid")||!strcmp(argv[i],"--capture-raid")||!strcmp(argv[i],"--test-politics")||!strcmp(argv[i],"--capture-politics")||!strcmp(argv[i],"--test-defense")||!strcmp(argv[i],"--capture-defense")||!strcmp(argv[i],"--test-feel")||!strcmp(argv[i],"--capture-feel")||!strcmp(argv[i],"--export-bind")||!strcmp(argv[i],"--test-visual")||!strcmp(argv[i],"--capture-visual")||!strcmp(argv[i],"--film-visual")||!strcmp(argv[i],"--test")||!strcmp(argv[i],"--capture")||!strcmp(argv[i],"--test-frontier")||!strcmp(argv[i],"--capture-frontier")||!strcmp(argv[i],"--test-living")||!strcmp(argv[i],"--capture-living")||!strcmp(argv[i],"--test-society")||!strcmp(argv[i],"--capture-society")||!strcmp(argv[i],"--test-artisan")||!strcmp(argv[i],"--capture-artisan")||!strcmp(argv[i],"--test-relic")||!strcmp(argv[i],"--capture-relic"))test=true;
 if(SDL_Init(0x20))fail(SDL_GetError());
 if(!test){Hub::readPrefs();startFull=Hub::pref.full;W=quality==0?960:quality==1?1280:1600;H=W*9/16;}
 bool direct=false;
 for(int i=1;i<argc;i++){
  if(!strcmp(argv[i],"--test-art50")||!strcmp(argv[i],"--capture-art50")){art50Only=test=true;save=!strcmp(argv[i],"--capture-art50");}
  if(!strcmp(argv[i],"--legacy-art"))Art50::enabled=false;
  if(!strcmp(argv[i],"--art-gunduz"))Art50::forced=0;
  if(!strcmp(argv[i],"--art-aksam"))Art50::forced=1;
  if(!strcmp(argv[i],"--art-gece"))Art50::forced=2;
  if(!strcmp(argv[i],"--test-chronicle49")||!strcmp(argv[i],"--capture-chronicle49")){chronicle49Only=test=true;save=!strcmp(argv[i],"--capture-chronicle49");}
  if(!strcmp(argv[i],"--test-scenes48")||!strcmp(argv[i],"--capture-scenes48")){scenes48Only=test=true;save=!strcmp(argv[i],"--capture-scenes48");}
  if(!strcmp(argv[i],"--test-lore47")||!strcmp(argv[i],"--capture-lore47")){lore47Only=test=true;save=!strcmp(argv[i],"--capture-lore47");}
  if(!strcmp(argv[i],"--test-motion36"))motion36Only=test=true;
  if(!strcmp(argv[i],"--film-motion36"))film36Only=test=true;
  if(!strcmp(argv[i],"--no-mocap"))Mocap36::enabled=false;
  if(!strcmp(argv[i],"--no-secondary"))Mocap36::secondary=false;
  if(!strcmp(argv[i],"--no-m2m-actions"))M2MActions::enabled=false;
  if(!strcmp(argv[i],"--test-motion35"))motion35Only=test=true;
  if(!strcmp(argv[i],"--film-motion35"))film35Only=test=true;
  if(!strcmp(argv[i],"--test-tech34")||!strcmp(argv[i],"--capture-tech34")){tech34Only=test=true;save=!strcmp(argv[i],"--capture-tech34");}
  if(!strcmp(argv[i],"--benchmark34"))bench34=test=true;
  if(!strcmp(argv[i],"--legacy-motion"))Anim35::enabled=false;
  if(!strcmp(argv[i],"--no-interpolation"))Anim35::interpolation=false;
  if(!strcmp(argv[i],"--cpu-skin"))Skin20::GPU34::enabled=false;
  if(!strcmp(argv[i],"--test-tech33"))tech33Only=test=true;
  if(!strcmp(argv[i],"--benchmark"))benchmark33=test=true;
  if(!strcmp(argv[i],"--profil"))Tech33::profile=showFPS=true;
  if(!strcmp(argv[i],"--otomatik-kalite"))Tech33::adaptive=true;
  if(!strcmp(argv[i],"--sabit-cozunurluk"))Renderer99::forceFixed=true;
  if(!strcmp(argv[i],"--sikistirmasiz"))Renderer100::useCompression=false;
  if(!strcmp(argv[i],"--hedef-60"))Tech33::targetFPS=60;
  if(!strcmp(argv[i],"--test-art32")||!strcmp(argv[i],"--capture-art32")){art32Only=test=true;save=!strcmp(argv[i],"--capture-art32");}
  if(!strcmp(argv[i],"--test-art31")||!strcmp(argv[i],"--capture-art31")){art31Only=test=true;save=!strcmp(argv[i],"--capture-art31");}
  if(!strcmp(argv[i],"--test-weather")||!strcmp(argv[i],"--capture-weather")){weatherOnly=test=true;save=!strcmp(argv[i],"--capture-weather");}
  if(!strcmp(argv[i],"--test-design")||!strcmp(argv[i],"--capture-design")){designOnly=test=true;save=!strcmp(argv[i],"--capture-design");}
  if(!strcmp(argv[i],"--test-cyber")||!strcmp(argv[i],"--capture-cyber")){cyberOnly=test=true;save=!strcmp(argv[i],"--capture-cyber");}
  if(!strcmp(argv[i],"--test-polish")||!strcmp(argv[i],"--capture-polish")){polishOnly=test=true;save=!strcmp(argv[i],"--capture-polish");}
  if(!strcmp(argv[i],"--test-motion")||!strcmp(argv[i],"--capture-motion")||!strcmp(argv[i],"--film-motion")){motionOnly=test=true;motionFilm=!strcmp(argv[i],"--film-motion");save=strcmp(argv[i],"--test-motion")!=0;}
  if(!strcmp(argv[i],"--test-evac")||!strcmp(argv[i],"--capture-evac")){evacOnly=test=true;save=!strcmp(argv[i],"--capture-evac");}
  if(!strcmp(argv[i],"--hareket")){Motion26::preview=true;woodland=true;direct=true;}
  if(!strcmp(argv[i],"--tahliye")){evacPreview=true;Raid24::preview=true;direct=true;}
  if(!strcmp(argv[i],"--test-raid")||!strcmp(argv[i],"--capture-raid")){raidOnly=test=true;save=!strcmp(argv[i],"--capture-raid");}
  if(!strcmp(argv[i],"--raid")){Raid24::preview=true;direct=true;}
  if(!strcmp(argv[i],"--test-politics")||!strcmp(argv[i],"--capture-politics")){politicsOnly=test=true;save=!strcmp(argv[i],"--capture-politics");}
  if(!strcmp(argv[i],"--export-bind"))exportBind=test=true;
  if(!strcmp(argv[i],"--test-defense")||!strcmp(argv[i],"--capture-defense")){defenseOnly=test=true;save=!strcmp(argv[i],"--capture-defense");}
  if(!strcmp(argv[i],"--test-feel")||!strcmp(argv[i],"--capture-feel")){feelOnly=test=true;save=!strcmp(argv[i],"--capture-feel");}
  if(!strcmp(argv[i],"--ruh")){Spirit85::preview=true;woodland=true;direct=true;}
  if(!strcmp(argv[i],"--rituel")){Age84::preview=true;woodland=true;direct=true;}
  if(!strcmp(argv[i],"--gizlilik")){Stealth77::preview=true;woodland=true;direct=true;}
  if(!strcmp(argv[i],"--mekanik")){World76::preview=true;woodland=true;direct=true;}
  if(!strcmp(argv[i],"--hayatlar")){Life75::preview=true;direct=true;}
  if(!strcmp(argv[i],"--sinir")){Border74::preview=true;direct=true;}
  if(!strcmp(argv[i],"--oyna"))direct=true;
  if(!strcmp(argv[i],"--luxora")){Polity23::preview=true;direct=true;}
  if(!strcmp(argv[i],"--final")){Road::jump=3;Road::shortcut=true;}
  if(!strcmp(argv[i],"--duvar")){Road::jump=2;Road::shortcut=true;}
  if(!strcmp(argv[i],"--ferrum")){Road::jump=1;Road::shortcut=true;}
  if(!strcmp(argv[i],"--devam"))Road::shortcut=true;
  if(!strcmp(argv[i],"--parazitsiz"))distortion=false;
  if(!strcmp(argv[i],"--oba"))woodland=true;
  if(!strcmp(argv[i],"--rpg"))directRPG=true;
  if(!strcmp(argv[i],"--ilk-temas"))directMarket=true;
  if(!strcmp(argv[i],"--arena"))arena=true;
  if(!strcmp(argv[i],"--test"))test=true;
  if(!strcmp(argv[i],"--capture")){test=true;save=true;}
  if(!strcmp(argv[i],"--test-frontier")||!strcmp(argv[i],"--capture-frontier")){frontierOnly=test=true;save=!strcmp(argv[i],"--capture-frontier");}
  if(!strcmp(argv[i],"--test-living")||!strcmp(argv[i],"--capture-living")){livingOnly=test=true;save=!strcmp(argv[i],"--capture-living");}
  if(!strcmp(argv[i],"--test-society")||!strcmp(argv[i],"--capture-society")){societyOnly=test=true;save=!strcmp(argv[i],"--capture-society");}
  if(!strcmp(argv[i],"--test-artisan")||!strcmp(argv[i],"--capture-artisan")){artisanOnly=test=true;save=!strcmp(argv[i],"--capture-artisan");}
  if(!strcmp(argv[i],"--test-relic")||!strcmp(argv[i],"--capture-relic")){relicOnly=test=true;save=!strcmp(argv[i],"--capture-relic");}
  if(!strcmp(argv[i],"--test-visual")||!strcmp(argv[i],"--capture-visual")||!strcmp(argv[i],"--film-visual")){visualOnly=test=true;visualFilm=!strcmp(argv[i],"--film-visual");save=strcmp(argv[i],"--test-visual")!=0;}
  if(!strcmp(argv[i],"--hafif")){quality=0;W=960;H=540;}
  if(!strcmp(argv[i],"--yuksek")){quality=2;W=1600;H=900;}
  if(!strcmp(argv[i],"--sessiz"))silent=true;
  if(!strcmp(argv[i],"--tam-ekran"))startFull=true;
  if(!strcmp(argv[i],"--az-parlama"))softFlash=true;
  if(!strcmp(argv[i],"--az-sarsinti"))Feel21::reduced=true;
  if(!strcmp(argv[i],"--fps"))showFPS=true;
 }
 SDL_GL_SetAttribute(17,3);SDL_GL_SetAttribute(18,3);SDL_GL_SetAttribute(21,1);
 SDL_GL_SetAttribute(5,1);SDL_GL_SetAttribute(6,24);
 win=SDL_CreateWindow("VERAXIS    /    Kara Duvar     -     V126",0x2fff0000,0x2fff0000,W,H,0x22);
 if(!win)fail(SDL_GetError());
 auto ctx=SDL_GL_CreateContext(win);
 if(!ctx)fail(SDL_GetError());
 if(startFull)switchFull();
 SDL_GL_SetSwapInterval(1);
 SDL_GL_GetDrawableSize(win,&W,&H);
 testing=test;if(woodland)arena=directMarket=directRPG=false;
 if(Road::shortcut)arena=directMarket=directRPG=woodland=false;
 if(test)Road::jump=0;
 if(test)arena=directMarket=directRPG=woodland=Road::shortcut=false;
 bool startHub=!test&&!direct&&!slot();
 arrive(0);
 Renderer99::allowAutoAdaptive=!test;
 makeScene();initRenderer();UI::init();UI::layout();
 Hub::mutedCLI=silent;
 if(!silent&&!test)Audio::init();else audioOn=false;
 if(test){Weather30::preset=0;if(v126)checks126(save);else if(v123)checks123(save);else if(v120)checks120(save);else if(v117)checks117(save);else if(v114)checks114(save);else if(v111)checks111(save);else if(v108)checks108(save);else if(v105)checks105(save);else if(v102)checks102(save);else if(v101)checks101(save);else if(v100)checks100(save);else if(v99)checks99(save);else if(v98)checks98(save);else if(v97)checks97(save);else if(v96)checks96();else if(v93)checks93();else if(v90)checks90();else if(v87)checks87();else if(v86)checks86(save);else if(v85)checks85(save);else if(v84)checks84(save);else if(v77)checks77(save);else if(v76)checks76(save);else if(v75)checks75(save);else if(v74)checks74(save);else if(v72)checks72(save);else if(v67)checks67(save);else if(v66)checks66(save);else if(city59)checks59(save);else if(art58)checks58(save);else if(art50Only)art50Checks(save);else if(chronicle49Only)chronicle49Checks(save);else if(scenes48Only)scenes48Checks(save);else if(lore47Only)lore47Checks(save);else if(motion36Only)motion36Checks();else if(film36Only)film36();else if(motion35Only)graph35Checks();else if(film35Only)film35();else if(tech34Only)tech34Checks(save);else if(bench34)benchmarkTech34();else if(tech33Only)tech33Checks();else if(benchmark33)benchmarkTech33();else if(art32Only)art32Checks(save);else if(art31Only)art31Checks(save);else if(weatherOnly)weatherChecks(save);else if(designOnly)designChecks(save);else if(cyberOnly)cyberChecks(save);else if(polishOnly)polishChecks(save);else if(motionOnly)motionChecks(save,motionFilm);else if(evacOnly)evacChecks(save);else if(raidOnly)raidChecks(save);else if(politicsOnly)politicsChecks(save);else if(defenseOnly)defenseChecks(save);else if(feelOnly)feelChecks(save);else if(exportBind)exportBind20();else if(visualOnly)visualChecks(save,visualFilm);else if(frontierOnly)frontierChecks(save);else if(livingOnly)livingChecks(save);else if(societyOnly)societyChecks(save);else if(artisanOnly)artisanChecks(save);else if(relicOnly)relicChecks(save);else tests(save);}
 else{
  if(Spirit85::preview){Hub::open=false;Hub::playing=false;reset();decide(1);menu=false;Grove::clean();Living::ensure();for(auto &q:rpg.material)q=20;for(auto &q:Age84::s.grade)q=1;Grove::w.bonds=7;positionAt(Grove::floor(Grove::nest[1]+Z*1.2f));message("F8 / Ruh yemini. Kayıtsız prova; yeminler henüz tamamlanmadı.",6);pauseGame(false);}
  else if(Age84::preview){Hub::open=false;Hub::playing=false;reset();decide(0);menu=false;Grove::clean();Living::ensure();positionAt(Living::bench(0)+Z*1.1f);for(auto &q:Age84::s.grade)q=1;for(auto &q:rpg.material)q=20;for(auto &q:g.yp)q=30;g.vk=100;message("8 / Ritüel çantası, 9 / Dünya defteri, savaşta 0. Kayıtsız prova.",6);pauseGame(false);}
  if(Stealth77::preview){Hub::open=false;Hub::playing=false;reset();decide(0);menu=false;Grove::clean();Grove::w.seconds=45;for(float d:{12.f,15.f,18.f}){V p=Grove::floor(Grove::lair[0]+Z*d);if(Grove::pass(p)){positionAt(p);break;}}message("Alt / çömel, Shift / koş, F2 / güvenlik kaydı. Kayıtsız prova.",6);pauseGame(false);}
  if(World76::preview){Hub::open=false;Hub::playing=false;reset();decide(0);menu=false;Grove::clean();Living::ensure();positionAt(Living::bench(0)+Z*1.1f);for(int t=0;t<9;t++)Relic::s.town[t].treasury=90;Society::s.town[0].stock[0]=24;Society::s.town[3].stock[0]=4;World76::s.strain=45;hp=hpMax()*.65f;message("F7 / Kervan ve şifa defteri. Kayıtsız prova.",6);pauseGame(false);}
  else if(Life75::preview){Hub::open=false;Hub::playing=false;reset();menu=false;story.origin=0;story.stage=3;arrive(1);g.receipt=1;Scenes48::s=Scenes48::State{};Evac25::s.enabled=0;Grove::w.seconds=0;g.vk=60;for(int i=0;i<4;i++)rpg.material[i]=4;positionAt(City59::sample(0,0).p);message("E / kişisel sohbet · F6 / insanlar günlüğü",6);pauseGame(false);}
  else if(Border74::preview){Hub::open=false;Hub::playing=false;menu=false;reset();story.origin=0;story.path=0;story.stage=9;story.link=1;g.vk=70;rpg.material[1]=3;rpg.material[2]=3;Road::s.step=Road::PRICE_N;arrive(10);positionAt({0,.323f,7.2f});Polity23::bond(Polity23::Outnodes,Polity23::Primus,-35);Polity23::s.supply[Polity23::Primus]=23;Road::enter(Road::GATE,true);pauseGame(false);}
  else if(Motion26::preview){
   Hub::open=false;Hub::playing=false;menu=false;reset();decide(0);Grove::clean();
   positionAt({154,0,2.7f});Grove::w.seconds=18;Kit::bag.wear[0]=0;hp=hpMax();stamina=100;charge=100;
   message("Hareket provası / L Silah çek-kınına koy / WASD ve Shift / Sol-sağ tık",7);pauseGame(false);
  }
  else if(Raid24::preview){Hub::open=false;Hub::playing=false;menu=false;reset();Raid24::begin();if(evacPreview){Raid24::finish();story.origin=2;story.stage=1;message("Üç Geçit / J Tahliye günlüğü / E Etkileşim",5);}pauseGame(false);}
  else if(Polity23::preview){Hub::open=false;Hub::playing=false;menu=false;reset();pauseGame(false);}
  else if(Slice58::active)Hub::play(0);else if(startHub)Hub::home();else Hub::play(slot());
  if(Hub::open&&!menu)pauseGame(true);
  double freq=SDL_GetPerformanceFrequency();
  uint64_t last=SDL_GetPerformanceCounter(),measure=last;int count=0;
  Tech33::Clock simulation;double reportAt=Tech33::nowMs();
  while(running){
   uint64_t now=SDL_GetPerformanceCounter();double wall=(now-last)/freq;float dt=std::min(wall,.07);last=now;
   bool wasPaused=menu||Hub::open;
   events();if(!running)break;
   Audio::setPaused(menu||Hub::open);
   int ww,hh;SDL_GL_GetDrawableSize(win,&ww,&hh);
   if(ww<16||hh<16||(SDL_GetWindowFlags(win)&0x40)){simulation.pause();Anim35::invalidate();Tech33::governor.restart();SDL_Delay(80);last=SDL_GetPerformanceCounter();continue;}
   if(W!=ww||H!=hh){W=ww;H=hh;resize();UI::layout();}
   if(Hub::open){simulation.pause();Anim35::invalidate();elapsed+=dt;Hub::time+=dt;}
   else if(!menu){
    saveFlash=mx(0,saveFlash-dt);saveError=mx(0,saveError-dt);
    if(wasPaused){simulation.pause();Anim35::invalidate();}
    else{const u8*keys=SDL_GetKeyboardState(nullptr);simulation.advance(wall,[&](){Anim35::beforeTick();update(float(Tech33::step),keys);Anim35::afterTick();return running&&!menu&&!Hub::open;});}
   }else{simulation.pause();Anim35::invalidate();}
   Anim35::stage(float(simulation.carry/Tech33::step));
   wallAudio();
   bool drawn=!tree.open&&!Hub::open;
   if(drawn)render();
   else {glBindFramebuffer(FB,0);glViewport(0,0,W,H);}
   Anim35::staged=false;UI::draw();SDL_GL_SwapWindow(win);
   double finished=Tech33::nowMs();
   if(!menu&&!tree.open&&!Hub::open){
    if(Tech33::adaptive&&Tech33::governor.sample((SDL_GetPerformanceCounter()-now)*1000.0/freq,1000.0/Tech33::targetFPS))resize();
    if(drawn&&Tech33::profile&&finished-reportAt>=1000){
     const auto&p=Tech33::perf;
     printf("PROFIL | %.1f FPS | %dx%d | CPU %.2f ms (cast %.2f / shadow %.2f / mirror %.2f / main %.2f / post %.2f) | groups %llu/%llu -> %llu ranges | uniform %llu/%llu hit | actors %llu / skin %llu | %.2f MiB cast + %.2f KiB palette | GPU skin %llu / %llu draws | sim ticks %llu, drop %.3f s\n",
      fps,mainView.w,mainView.h,p.submitMs,p.castMs,p.shadowMs,p.mirrorMs,p.mainMs,p.postMs,
      (unsigned long long)p.groups,(unsigned long long)(p.groups+p.culled),(unsigned long long)p.ranges,
      (unsigned long long)p.cacheHits,(unsigned long long)(p.cacheHits+p.queries),(unsigned long long)p.actors,(unsigned long long)p.skinVertices,
      p.uploadBytes/1048576.0,Skin20::GPU34::stats.paletteBytes/1024.0,(unsigned long long)Skin20::GPU34::stats.gpuVertices,(unsigned long long)Skin20::GPU34::stats.draws,(unsigned long long)simulation.ticks,simulation.dropped);
     fflush(stdout);reportAt=finished;
    }
   }else Tech33::governor.restart();
   count++;
   if((now-measure)/freq>.55){fps=count*freq/(now-measure);measure=now;count=0;}
   float remaining=(menu||tree.open?1./30:1./90)-(SDL_GetPerformanceCounter()-now)/freq;
   if(remaining>.001)SDL_Delay(u32(remaining*1000));
  }
 }
 if(!test){
  if(Hub::playing&&(woodland||Road::s.step)&&story.path>=0&&!Hub::open)checkpoint();
  Hub::savePrefs();
 }
 if(audioDev)SDL_CloseAudioDevice(audioDev);
 SDL_GL_DeleteContext(ctx);SDL_DestroyWindow(win);SDL_Quit();return 0;
}
