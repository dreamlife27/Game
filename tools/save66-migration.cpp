// Compile with -DOLD59 and -I<path to V59/src> for exact V59 fixture, otherwise V66/src.
#define main game_main
#include "main.cpp"
#undef main
int main(){
 directMarket=true;storage();
#ifdef OLD59
 expect(strstr(saveFile,"-v49lore.dat")!=nullptr,"V59 source fixture path");
 story=Memory{};story.origin=0;story.stage=3;g.vk=137;zone=1;Society::s.tick=7;Grove::w.seconds=220;
 expect(writeGame(),"V59 write fixture");puts("V59 fixture saved");
#else
 expect(strstr(saveFile,"-v66lore.dat")!=nullptr,"V66 separate save path");
 expect(canContinue()&&g.vk==137&&Grove::w.seconds==210&&Frontier66::s.stage==0,"V59 exact migration");
 Frontier66::s.stage=2;Grove::w.seconds=224;expect(writeGame(),"V66 migrated save");
 Frontier66::s=Frontier66::State{};expect(canContinue()&&Frontier66::s.stage==2&&Grove::w.seconds==224,"V66 restored new state");
 puts("PASS exact V59 migration, separate path, recovered economy clock, additive quest");
#endif
}
