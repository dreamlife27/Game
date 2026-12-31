#include <vector>
#define main old_main
#include "main.cpp"
#undef main
std::vector<u8> bytes35(const char*p){
 FILE*f=fopen(p,"rb");expect(f,"V35 file read");fseek(f,0,SEEK_END);std::vector<u8>b(ftell(f));rewind(f);
 expect(fread(b.data(),1,b.size(),f)==b.size(),"V35 complete file");fclose(f);return b;
}
int main(){
 woodland=true;storage();char next[4096],old[4096];strcpy(next,saveFile);strcpy(old,saveFile);
 expect(strstr(next,"-v35.dat"),"V35 isolated storage name");
 strcpy(strrchr(old,'/')+1,"vardun-v34.dat");strcpy(saveFile,old);
 story=Memory{};story.origin=0;story.stage=5;story.path=1;g.vk=234;zone=3;hero={0,.57f,177};Grove::w.location=hero;Grove::w.seconds=123;
 expect(writeGame(),"V34 format fixture");auto original=bytes35(old);
 strcpy(saveFile,next);g.vk=0;
 expect(canContinue()&&g.vk==234&&Grove::w.seconds==123,"V34 to V35 migration");
 expect(writeGame(),"V35 first save");auto first=bytes35(next);
 g.vk=345;expect(writeGame(),"V35 second save");auto second=bytes35(next);
 char backup[4120],pin[4120];snprintf(backup,sizeof(backup),"%s.bak",next);snprintf(pin,sizeof(pin),"%s.pin",next);
 expect(first==bytes35(backup)&&first!=second,"V35 previous good generation");
 {
  Save33::Lock lock(next);expect(lock.fd>=0,"V35 lock acquired");g.vk=456;
  expect(!writeGame()&&bytes35(next)==second,"V35 concurrent writer rejected");
 }
 g.vk=567;expect(writeGame(true)&&access(pin,F_OK)==0&&bytes35(next)==second,"V35 pin independent");
 FILE*f=fopen(next,"wb");expect(f,"V35 corrupt fixture");fputs("broken",f);fclose(f);
 expect(canContinue()&&restoredBackup&&g.vk==234,"V35 corrupt current recovered");
 expect(writeGame()&&bytes35(backup)==first,"V35 good backup not replaced by corrupt current");
 expect(unlink(next)==0&&canContinue()&&restoredBackup&&g.vk==234,"V35 missing current prefers backup");
 expect(readGame(pin,false)&&g.vk==567&&bytes35(old)==original,"V35 pin and legacy unaffected");
 Hub::readPrefs();Hub::scan();expect(Hub::info[3].status==35,"V35 menu sees V35 backup");
 Hub::pref.last=3;Hub::latest=3;Hub::savePrefs();Hub::latest=0;Hub::readPrefs();
 expect(Hub::latest==3,"V35 durable settings");
 puts("PASS | V34 migration, generation backup, lock, pin, corruption recovery, missing-primary recovery, legacy bytes");
}
