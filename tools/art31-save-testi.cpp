#include <vector>
#define main old_main
#include "main.cpp"
#undef main
std::vector<u8> readBytes29(const char*p){
 FILE*f=fopen(p,"rb");expect(f,"V31 fixture read");fseek(f,0,SEEK_END);std::vector<u8>b(ftell(f));rewind(f);
 expect(fread(b.data(),1,b.size(),f)==b.size(),"V31 complete fixture");fclose(f);return b;
}
int main(){
 // V30/V31 serialization is identical; create a V30-format fixture in an isolated slot.
 woodland=true;storage();char next[4096],old[4096];strcpy(next,saveFile);strcpy(old,saveFile);
 strcpy(strrchr(old,'/')+1,"vardun-v30.dat");strcpy(saveFile,old);
 story=Memory{};story.origin=0;story.stage=5;story.path=1;g.vk=234;zone=3;hero={0,.57f,177};Grove::w.location=hero;Grove::w.seconds=123;
 expect(writeGame(),"V30 format fixture");auto bytes=readBytes29(old);
 strcpy(saveFile,next);expect(access(next,F_OK)!=0,"V31 initially absent");g.vk=0;
 expect(canContinue()&&g.vk==234&&Grove::w.seconds==123,"V30 to V31 fallback");
 expect(writeGame(),"V31 save");expect(readBytes29(old)==bytes,"V30 original unchanged");
 expect(access(next,F_OK)==0,"V31 separate slot");puts("PASS | V30 format migrated, old bytes unchanged, V31 separate slot");
}
