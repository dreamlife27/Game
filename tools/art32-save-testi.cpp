#include <vector>
#define main old_main
#include "main.cpp"
#undef main
std::vector<u8> readBytes29(const char*p){
 FILE*f=fopen(p,"rb");expect(f,"V32 fixture read");fseek(f,0,SEEK_END);std::vector<u8>b(ftell(f));rewind(f);
 expect(fread(b.data(),1,b.size(),f)==b.size(),"V32 complete fixture");fclose(f);return b;
}
int main(){
 // V31/V32 serialization is identical; create a V31-format fixture in an isolated slot.
 woodland=true;storage();char next[4096],old[4096];strcpy(next,saveFile);strcpy(old,saveFile);
 strcpy(strrchr(old,'/')+1,"vardun-v31.dat");strcpy(saveFile,old);
 story=Memory{};story.origin=0;story.stage=5;story.path=1;g.vk=234;zone=3;hero={0,.57f,177};Grove::w.location=hero;Grove::w.seconds=123;
 expect(writeGame(),"V31 format fixture");auto bytes=readBytes29(old);
 strcpy(saveFile,next);expect(access(next,F_OK)!=0,"V32 initially absent");g.vk=0;
 expect(canContinue()&&g.vk==234&&Grove::w.seconds==123,"V31 to V32 fallback");
 expect(writeGame(),"V32 save");expect(readBytes29(old)==bytes,"V31 original unchanged");
 expect(access(next,F_OK)==0,"V32 separate slot");puts("PASS | V31 format migrated, old bytes unchanged, V32 separate slot");
}
