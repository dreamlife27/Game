#include <vector>
#define main old_main
#include "main.cpp"
#undef main
std::vector<u8> readBytes29(const char*p){
 FILE*f=fopen(p,"rb");expect(f,"V29 fixture read");fseek(f,0,SEEK_END);std::vector<u8>b(ftell(f));rewind(f);
 expect(fread(b.data(),1,b.size(),f)==b.size(),"V29 complete fixture");fclose(f);return b;
}
int main(){
 // V28/V29 serialization is identical; create a V28-format fixture in an isolated slot.
 woodland=true;storage();char next[4096],old[4096];strcpy(next,saveFile);strcpy(old,saveFile);
 strcpy(strrchr(old,'/')+1,"vardun-v28.dat");strcpy(saveFile,old);
 story=Memory{};story.origin=0;story.stage=5;story.path=1;g.vk=234;zone=3;hero={0,.57f,177};Grove::w.location=hero;Grove::w.seconds=123;
 expect(writeGame(),"V28 format fixture");auto bytes=readBytes29(old);
 strcpy(saveFile,next);expect(access(next,F_OK)!=0,"V29 initially absent");g.vk=0;
 expect(canContinue()&&g.vk==234&&Grove::w.seconds==123,"V28 to V29 fallback");
 expect(writeGame(),"V29 save");expect(readBytes29(old)==bytes,"V28 original unchanged");
 expect(access(next,F_OK)==0,"V29 separate slot");puts("PASS | V28 format migrated, old bytes unchanged, V29 separate slot");
}
