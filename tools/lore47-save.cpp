#define main old_main
#include "main.cpp"
#undef main
int main(){
 woodland=true;
 storage();
 story=Memory{};story.origin=0;story.stage=5;story.path=1;g.vk=234;zone=3;hero={0,.57f,177};Grove::w.location=hero;Grove::w.seconds=123;
#ifdef OLD36
 expect(strstr(saveFile,"-v36.dat")&&writeGame(),"pristine V36 fixture");
 puts("V36 original save written");
#else
 expect(strstr(saveFile,"-v47lore.dat"),"V47 separate path");
 expect(canContinue()&&g.vk==234&&Grove::w.seconds==123&&Lore47::s.seen==0,"real V36 migration");
 char next[4096],old[4096];strcpy(next,saveFile);strcpy(old,saveFile);strcpy(strrchr(old,'/')+1,"vardun-v36.dat");
 auto bytes=[](const char*p){FILE*f=fopen(p,"rb");expect(f,"read");fseek(f,0,SEEK_END);std::vector<u8>b(ftell(f));rewind(f);expect(fread(b.data(),1,b.size(),f)==b.size(),"read all");fclose(f);return b;};
 const auto original=bytes(old);
 Lore47::s.seen|=1u<<Lore47::MEM_HOME;
 expect(writeGame(),"V47 first save");auto first=bytes(next);
 g.vk=345;expect(writeGame(),"V47 second save");auto second=bytes(next);
 char backup[4120],pin[4120];snprintf(backup,sizeof(backup),"%s.bak",next);snprintf(pin,sizeof(pin),"%s.pin",next);
 expect(first==bytes(backup)&&first!=second,"generation backup");
 {Save33::Lock lock(next);expect(lock.fd>=0,"lock");g.vk=456;expect(!writeGame()&&bytes(next)==second,"reject concurrent writer");}
 g.vk=567;expect(writeGame(true)&&bytes(next)==second,"pin independent");
 FILE*f=fopen(next,"wb");expect(f,"corrupt fixture");fputs("broken",f);fclose(f);
 expect(canContinue()&&restoredBackup&&g.vk==234&&Lore47::seen(Lore47::MEM_HOME),"V47 backup recovers story state");
 expect(writeGame()&&bytes(backup)==first,"good backup remains");
 expect(unlink(next)==0&&canContinue()&&restoredBackup&&g.vk==234,"missing current prefers backup");
 expect(readGame(pin,false)&&g.vk==567&&bytes(old)==original,"pin and real V36 unchanged");
 Hub::readPrefs();Hub::scan();expect(Hub::info[3].status==47,"hub locates preview backup");
 puts("PASS | real V36 migration, isolated V47 slot, backup, lock, pin, corruption recovery, menu scan, unchanged original");
#endif
}
