#include <vector>
#define main old_main
#include "main.cpp"
#undef main
std::vector<u8> readBytes29(const char*p){
 FILE*f=fopen(p,"rb");expect(f,"V30 fixture read");fseek(f,0,SEEK_END);std::vector<u8>b(ftell(f));rewind(f);
 expect(fread(b.data(),1,b.size(),f)==b.size(),"V30 complete fixture");fclose(f);return b;
}
int main(){
 // V29/V30 serialization is identical; create a V29-format fixture in an isolated slot.
 woodland=true;storage();char next[4096],old[4096];strcpy(next,saveFile);strcpy(old,saveFile);
 strcpy(strrchr(old,'/')+1,"vardun-v29.dat");strcpy(saveFile,old);
 story=Memory{};story.origin=0;story.stage=5;story.path=1;g.vk=234;zone=3;hero={0,.57f,177};Grove::w.location=hero;Grove::w.seconds=123;
 expect(writeGame(),"V29 format fixture");auto bytes=readBytes29(old);
 strcpy(saveFile,next);expect(access(next,F_OK)!=0,"V30 initially absent");g.vk=0;
 expect(canContinue()&&g.vk==234&&Grove::w.seconds==123,"V29 to V30 fallback");
 expect(writeGame(),"V30 save");expect(readBytes29(old)==bytes,"V29 original unchanged");
 expect(access(next,F_OK)==0,"V30 separate slot");puts("PASS | V29 format migrated, old bytes unchanged, V30 separate slot");
}
