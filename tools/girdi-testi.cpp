#include <string>
#define main test_main
#include "main.cpp"
#undef main
extern "C" int SDL_PushEvent(Event*);
void inject(int code){Event e={};e.type=0x300;e.key.code=code;SDL_PushEvent(&e);events();}
void click(int x,int y){Event e={};e.type=0x401;e.click.button=1;e.click.x=x;e.click.y=y;SDL_PushEvent(&e);events();}
int main(){
 SDL_Init(0x20); SDL_GL_SetAttribute(17,3); SDL_GL_SetAttribute(18,3); SDL_GL_SetAttribute(21,1);
 win=SDL_CreateWindow("input",0,0,W,H,0x22); auto ctx=SDL_GL_CreateContext(win);
 if(!ctx)fail("GL context");
 storage();UI::layout();events();pauseGame(false);
 // A V5 story with no V6 file, in this test's isolated directory.
 char previous[4096];strcpy(previous,saveFile);strcpy(strrchr(previous,'/')+1,"esik-v5.dat");
 Memory v5{};v5.stage=3;v5.origin=1;v5.ritual=1;v5.g.vk=81;v5.g.bits[0]=1;v5.g.cup=1;v5.g.recipients=7;
 auto legacy=fopen(previous,"wb");expect(legacy,"v5 fixture");int size=(char*)&v5.heroBuild-(char*)&v5;fwrite(&v5,1,size,legacy);fclose(legacy);
 expect(canContinue()&&g.vk==81&&has(HK1)&&rpg.background==-1&&rpg.material[1]==5,"v5 import");
 // Hide the V5 test fixture while exercising V4 fallback.
 char copy[4110];snprintf(copy,sizeof(copy),"%s.fixture",previous);expect(!rename(previous,copy),"test fixture move");
 char old[4096];snprintf(old,sizeof(old),"%s",saveFile);strcpy(strrchr(old,'/')+1,"esik-v4.dat");
 Memory v4{};v4.origin=2;v4.path=1;v4.stage=6;v4.phase=2;v4.answers=1;
 auto f=fopen(old,"wb");expect(f,"v4 fixture");fwrite(&v4,1,(char*)&v4.g-(char*)&v4,f);fclose(f);
 expect(canContinue()&&story.phase==2&&story.path==1,"v4 import");
 resumeGame();expect(page==27&&story.phase==2,"v4 question");inject(31);inject(19);expect(tree.open&&tree.tab==2,"tree");
 UI::layout();click(137,99);expect(tree.tab==0,"Universal");
 click(310,327);click(992,550);expect(has(HK1),"mouse purchase");
 inject(32);inject(40);expect(has(SM1),"keyboard purchase");
 inject(19);story=Memory{};expect(canContinue(),"resume");resumeGame();
 expect(story.phase==2&&story.answers==1&&has(SM1)&&has(HK1)&&g.bp==12,"checkpoint saves unlocks without committing answer");
 directMarket=true;storage();expect(!canContinue(),"market isolated");newMarket();approach(kai);inject(8);expect(page==31,"cup");inject(30);inject(31);inject(30);inject(31);inject(30);
 expect(story.stage==3&&story.trust==5,"mission");
 approach(relayPoint);inject(8);inject(31);inject(32);
 story=Memory{};expect(canContinue()&&g.trace==2,"relay checkpoint");
 resumeGame();approach(relayPoint);inject(8);inject(30);inject(32);inject(30);expect(g.secret==3&&clues()==1,"resume trace");
 directMarket=false;storage();expect(canContinue()&&story.phase==2&&has(SM1)&&has(HK1),"story protected");
 f=fopen(old,"rb");fseek(f,0,SEEK_END);expect(ftell(f)==(char*)&v4.g-(char*)&v4,"old preserved");fclose(f);
 puts("PASS | native SDL keyboard + mouse, v4 import, tree cost, midphase, both saves, relay reload");
 directRPG=true;storage();expect(!canContinue(),"rpg isolated");reset();expect(zone==1&&g.level==4&&g.vk==50,"new market");
 makeScene();initRenderer();UI::init();UI::layout();
 inject(24);UI::draw();click(1056,569);expect(trained(SPEECH)&&skillPoints()==7,"U mouse");
 click(500,304);click(1056,569);expect(trained(PERSUADE)&&g.bp==8,"U second node");
 inject(34);inject(79);inject(9);inject(40);expect(rpg.background==1&&spare()==5,"U background");
 inject(18);UI::draw();click(269,126);UI::draw();click(122,280);UI::draw();click(566,484);click(932,353);
 expect(rpg.bag[ENGINEER]==1&&equipped(ENGINEER)==10&&workPoints()==6,"O mouse");
 inject(33);UI::draw();click(1090,625);expect(!equipped(ENGINEER),"inventory mouse");inject(10);
 inject(33);inject(58);expect(g.vk==45&&rpg.material[0]==7,"buy materials");inject(18);
 story=Memory{};expect(canContinue(),"rpg save exists");resumeGame();
 expect(zone==1&&trained(PERSUADE)&&equipped(ENGINEER)==10&&spare()==5&&g.vk==45&&workPoints()==6&&skillPoints()==6,"RPG reload");
 approach(arbitrator);inject(8);inject(30);inject(32);inject(31);expect(page==47&&rpg.quest==5,"RPG debt");
 story=Memory{};expect(canContinue()&&rpg.quest==5&&g.vk==79&&!equipped(ENGINEER)&&!rpg.bag[ENGINEER],"RPG reward persisted");
 resumeGame();approach(arbitrator);inject(8);inject(30);expect(g.vk==79,"no duplicate");
 directRPG=false;storage();expect(canContinue()&&story.phase==2&&rpg.learned==0,"main preserved");
 resumeGame();inject(30);inject(24);inject(30);inject(40);inject(24);printf("midfight learned=%d, page=%d, phase=%d, answers=%d\n",rpg.learned,page,story.phase,story.answers);
 story=Memory{};expect(canContinue()&&story.phase==2&&story.answers==1&&trained(SPEECH),"in-fight RPG save");
 directMarket=true;storage();expect(canContinue()&&g.trace==3&&g.secret==3&&rpg.quest==0,"market preserved");
 f=fopen(copy,"rb");fseek(f,0,SEEK_END);expect(ftell(f)==size,"v5 preserved");fclose(f);
 puts("PASS | V5 import, three independent saves, mouse and keyboard, in-fight purchases, Esma reward reload");
 directRPG=directMarket=arena=false;
 woodland=true;storage();expect(!canContinue(),"Vardün isolated");reset();inject(32);expect(story.path==2,"Omnis path");
 UI::layout();inject(13);expect(journal,"map keyboard");
 auto tap=[&](float x,float y){click((x+(UI::w-1000)*.5)*W/UI::w,(y+(UI::h-720)*.5)*H/UI::h);};
 tap(759,124+31*8+14);expect(!journal&&Grove::w.waypoint==8,"map sidebar");
 inject(13);tap(306+Grove::nest[0].x*1.27,367+Grove::nest[0].z*1.27);
 expect(!journal&&Grove::w.waypoint==3,"map click");
 positionAt(Grove::nest[0]);inject(8);inject(30);
 Grove::w.seconds=88.5;Grove::w.next[0]=109.5;Grove::w.emergence[0]=109.5;
 int savedMoney=g.vk;checkpoint();story=Memory{};Grove::w=Grove::Record{};
 expect(canContinue(),"Read Vardün");resumeGame();
 expect(story.path==2&&Grove::w.waypoint==3&&Grove::w.bonds==1&&Grove::left(0)==21&&g.vk==savedMoney&&dxz(hero,Grove::nest[0])<.1,"Vardun save");
 positionAt(Grove::lair[3]);Grove::pulse(.01);expect(inFight(),"Duvar");checkpoint();
 story=Memory{};Grove::w=Grove::Record{};expect(canContinue(),"encounter save");resumeGame();
 expect(!inFight()&&Grove::campAt(hero)==2&&Grove::w.bonds==1,"safe reload");
 woodland=false;storage();expect(canContinue()&&trained(SPEECH),"story preserved");
 char old6[4100];snprintf(old6,sizeof(old6),"%s",saveFile);strcpy(strrchr(old6,'/')+1,"esik-v6.dat");
 expect(!rename(saveFile,old6),"test v6 import preparation");story=Memory{};expect(canContinue()&&trained(SPEECH)&&story.phase==2,"v6 import");
 puts("PASS | V6 readback, Vardün save and restore, Omnis, J keyboard, map marker, mouse list, safe checkpoint");
 // Read actual V7 binary layouts with separate V8 paths.
 using namespace Road;
 auto oldFile=[](const char*oldname){
  static char src[4100];snprintf(src,sizeof(src),"%s",saveFile);strcpy(strrchr(src,'/')+1,oldname);return src;
 };
 Memory last{};last.stage=9;last.origin=1;last.link=1;last.ritual=1;last.path=1;last.g.vk=191;
 auto legacy7=fopen(oldFile("esik-v7.dat"),"wb");fwrite(&last,sizeof(last),1,legacy7);fclose(legacy7);
 expect(canContinue()&&g.vk==191,"v7 main import");resumeGame();expect(page==13,"v7 bridge");inject(30);
 auto reload=[](){story=Memory{};Grove::w=Grove::Record{};s=State{};expect(canContinue(),"load chapter");resumeGame();};
 auto commute=[](){inject(13);inject(9);};
 reload();expect(zone==6&&g.vk==191&&s.step==ELDER,"main bridge");
 approach(focus());inject(8);inject(30);reload();expect(s.sub==1&&page==71,"resume dialogue");inject(30);
 approach(focus());inject(8);inject(30);reload();expect(s.pair==1,"Su saved");V loc=hero;
 commute();expect(zone==3&&s.forest,"forest transfer");Grove::w.gift=19;checkpoint();reload();
 expect(s.forest&&zone==3&&Grove::w.gift==19,"forest persists");commute();reload();expect(!s.forest&&s.pair==1&&dxz(loc,hero)<.1,"back to ward");
 woodland=true;storage();char backup[4200];snprintf(backup,sizeof(backup),"%s._test",saveFile);expect(!rename(saveFile,backup),"move local fixture");
 last.stage=5;last.path=2;last.g.vk=231;Grove::Record v7w{};v7w.location={0,.57,48};v7w.bonds=5;v7w.wards=12;v7w.seconds=229;
 legacy7=fopen(oldFile("vardun-v7.dat"),"wb");fwrite(&last,sizeof(last),1,legacy7);fwrite(&v7w,sizeof(v7w),1,legacy7);fclose(legacy7);
 reload();expect(!s.step&&zone==3&&Grove::w.bonds==5&&Grove::w.wards==12&&g.vk==231,"v7 sandbox import");
 commute();inject(30);inject(30);reload();expect(page==26&&g.erosion==10,"no double erosion");inject(30);reload();
 expect(zone==11&&s.step==VERENA&&Grove::w.seconds==229,"forest to Verena");
 commute();reload();expect(Grove::w.bonds==5&&Grove::w.wards==12&&g.vk==231,"forest return");
 woodland=false;shortcut=true;storage();expect(!canContinue(),"independent shortcut");
 reset();inject(30);inject(31);inject(30);reload();expect(s.step==POOL,"shortcut travel");
 approach(focus());inject(8);inject(30);reload();expect(s.visits==1,"first visit");
 woodland=false;shortcut=false;storage();reload();expect(s.step==WOMAN&&s.pair==1,"main unaffected");
 puts("PASS | native V7 migration, V8 separate slots, in-dialogue saves, manual travel and restoration");
 // A native V8 wanderer with an active story. Keep the old slot byte-for-byte.
 woodland=true;storage();std::string path8=oldFile("vardun-v8.dat");
 expect(!rename(saveFile,backup),"move v9 sandbox");
 v7w.location={0,.57f,47.7f};last.g.vk=134;last.path=0;
 State road8{};road8.step=POOL;road8.forest=1;road8.visits=2;road8.place={.6f,.323f,4.4f};
 auto f8=fopen(path8.c_str(),"wb");
 fwrite(&last,sizeof(last),1,f8);fwrite(&v7w,sizeof(v7w),1,f8);fwrite(&road8,sizeof(road8),1,f8);fclose(f8);
 reload();expect(Grove::campAt(hero)==2&&fabsf(hero.z-176.7f)<.02&&s.visits==2&&g.vk==134,"V8 camp and quest");
 inject(12);expect(Kit::open,"I outside battle");UI::layout();
 click(109,244);click(197,611);expect(Kit::bag.wear[0]==1&&g.vk==112,"axe mouse");
 inject(31);inject(81);inject(40);inject(32);inject(81);inject(40);inject(41);
 expect(!Kit::open&&!examine&&g.vk==86,"buy and close");
 inject(13);inject(23);expect(Grove::field(),"J T");
 positionAt(Grove::port[0]+Z*1.37);inject(8);inject(30);expect(Grove::ex.cargo==0,"package acceptance");
 Kit::bag=Kit::Bag{};Grove::ex=Grove::Expedition{};reload();
 expect(Grove::field()&&Grove::ex.cargo==0&&Kit::coat()==1&&Kit::weapon()==1&&Kit::sign()==1&&g.vk==86&&Grove::ex.selected==1,"v9 loadout, fields, restoration");
 inject(13);inject(9);expect(journal&&Grove::field(),"return via Vardun");inject(23);
 expect(!Grove::field()&&Grove::campAt(hero)==2,"back to initial camp");commute();reload();
 expect(zone==4&&s.visits==2&&Kit::weapon()==1&&Grove::ex.cargo==0,"return to inherited story");
 Memory kept{};Grove::Record oldrec{};State oldroad{};
 auto in=fopen(path8.c_str(),"rb");expect(in&&fread(&kept,sizeof(kept),1,in)&&fread(&oldrec,sizeof(oldrec),1,in)&&fread(&oldroad,sizeof(oldroad),1,in)&&fgetc(in)==EOF,"archive exists");fclose(in);
 expect(!memcmp(&kept,&last,sizeof(last))&&!memcmp(&oldrec,&v7w,sizeof(v7w))&&!memcmp(&oldroad,&road8,sizeof(road8)),"archive untouched");
 puts("PASS | V8 forest and quest migration, unmodified V8, V9 purchase, cargo, travel, persistence");
 // Simulate closing V9 in Luxora with a real 400-metre map save and a delivery.
 std::string path9=oldFile("vardun-v9.dat");
 expect(!rename(saveFile,backup),"isolate V9 fixture");
 last.stage=9;last.path=0;last.g.vk=201;
 State road9{};road9.step=END;road9.place={0,.323,-9.4};road9.guest=1;
 v7w.location={155,.57,0};v7w.bonds=7;v7w.waypoint=8;
 auto old9=fopen(path9.c_str(),"wb");
 fwrite(&last,sizeof(last),1,old9);fwrite(&Kit::bag,sizeof(Kit::bag),1,old9);fwrite(&Grove::ex,sizeof(Grove::ex),1,old9);
 fwrite(&v7w,sizeof(v7w),1,old9);fwrite(&road9,sizeof(road9),1,old9);long oldBytes=ftell(old9);fclose(old9);
 reload();expect(zone==8&&s.step==END&&Grove::w.location.x==155&&Kit::coat()==1&&Grove::ex.cargo==0&&g.vk==201,"import V9 in Luxora");
 inject(8);inject(32);reload();expect(s.step==NORTH&&zone==13,"AHG-07");
 approach(secret);inject(8);inject(30);reload();expect(s.step==SARKA&&Road::data.access==3,"secret route");
 approach(desk);inject(8);inject(32);reload();expect(s.sub==1&&page==71&&Road::data.sarka==35,"V10 dialogue");
 inject(30);reload();expect(s.step==HUNT&&Grove::w.location.x==155,"restored hunt");
 auto prev9=fopen(path9.c_str(),"rb");expect(prev9!=nullptr,"preserve V9");fseek(prev9,0,SEEK_END);expect(ftell(prev9)==oldBytes,"unchanged length");rewind(prev9);
 Memory before9{};expect(fread(&before9,sizeof(before9),1,prev9)==1&&!memcmp(&last,&before9,sizeof(last)),"unchanged V9 fields");fclose(prev9);
 woodland=false;shortcut=true;jump=2;storage();expect(!canContinue(),"distinct AHG-09 shortcut");
 reset();inject(31);reload();expect(zone==3&&s.forest&&s.step==WAIT&&Grove::w.waypoint==11,"V10 approach");
 positionAt({199,0,0});inject(8);inject(30);reload();expect(zone==16&&s.step==SOUND,"first layer");
 positionAt({1,.323,-68});depthTick(17);checkpoint();reload();
 expect(hero.z==-68&&Road::data.hours[0]>.28,"long room save");
 inject(60);expect(!wallView()&&wallLevel()>0,"F3 only video");
 puts("PASS | V9 import, old file intact, V10 launchers, Sarka, 400 m, AHG-09 timer, F3");
#include "v11.inc"
 // Isolate delayed footsteps from all other sounds. Run the live callback at 48 kHz.
 audioOn=true;Audio::listen(0,0,true);Audio::step=0;Audio::pulse=9;
 static float ring[2*48000];Audio::fill(nullptr,(u8*)ring,sizeof(ring));
 for(auto f:ring)expect(f==0,"silence before 1s");
 Audio::fill(nullptr,(u8*)ring,sizeof(ring));float peak=0;
 for(auto f:ring)peak=mx(peak,fabsf(f));
 expect(peak>.035,"delayed footstep");
 Audio::listen(1,1,false);Audio::fill(nullptr,(u8*)ring,sizeof(ring));double l=0,r=0;
 for(int k=0;k<48000;k++){l+=sq(ring[2*k]);r+=sq(ring[2*k+1]);}
 expect(r>l*1.6,"right pan");audioOn=false;Audio::fill(nullptr,(u8*)ring,sizeof(ring));
 for(auto f:ring)expect(f==0,"master mute");
 puts("PASS | 48000 sample delay, spatial mix and mute");
 SDL_GL_DeleteContext(ctx);SDL_DestroyWindow(win);SDL_Quit();
}
