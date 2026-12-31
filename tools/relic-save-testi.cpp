#include <vector>
#define main old_main
#include "main.cpp"
#undef main
std::vector<u8> bytes18(const char*p){FILE*f=fopen(p,"rb");expect(f,"open");fseek(f,0,SEEK_END);std::vector<u8>b(ftell(f));rewind(f);expect(fread(b.data(),1,b.size(),f)==b.size(),"read");fclose(f);return b;}
int main(){
 namespace A=Artisan;namespace R=Relic;
 woodland=true;storage();expect(*saveFile,"save path");char old[4096];snprintf(old,sizeof(old),"%s",saveFile);strcpy(strrchr(old,'/')+1,"vardun-v17.dat");
 Memory m{};m.origin=0;m.stage=5;m.path=1;m.g.vk=234;Grove::Record r{};r.seconds=123;r.location={0,.57f,177};Society::s.tick=4;
 A::s.stockTick=4;A::s.inventory[21][2]=1;A::s.condition[21][2]=84;A::s.worn[0]=A::code(21,2);A::s.xp[1]=27;A::s.known[21]=1;A::s.material[2]=33;Kit::bag.own[0]|=1<<5;Kit::bag.wear[0]=5;Grove::frontier.clears[5]=1;
 FILE*f=fopen(old,"w+b");expect(f,"old fixture");expect(fwrite(&m,sizeof(m),1,f)==1&&fwrite(&Kit::bag,sizeof(Kit::bag),1,f)==1&&fwrite(&Grove::ex,sizeof(Grove::ex),1,f)==1&&fwrite(&r,sizeof(r),1,f)==1&&fwrite(&Grove::frontier,sizeof(Grove::frontier),1,f)==1&&fwrite(&Society::s,sizeof(Society::s),1,f)==1&&fwrite(&A::s,sizeof(A::s),1,f)==1&&fwrite(&Road::data,sizeof(Road::data),1,f)==1&&fwrite(&Road::pact,sizeof(Road::pact),1,f)==1,"legacy fields");
 u32 crc=0;expect(fileCRC(f,crc),"CRC");crc=crc32(crc,(const u8*)&Road::s,sizeof(Road::s));expect(fwrite(&crc,4,1,f)==1&&fwrite(&Road::s,sizeof(Road::s),1,f)==1&&!fclose(f),"tail");
 auto original=bytes18(old);auto prev=A::s;expect(canContinue()&&g.vk==234&&!memcmp(&A::s,&prev,sizeof(prev))&&R::s.valid(A::s)&&R::s.earned[2]==0&&R::s.town[2].treasury==90,"V17 migration");expect(access(saveFile,F_OK)!=0,"old isolated");
 zone=3;hero=Grove::w.location;page=0;R::s.earned[2]=1;R::s.socket[21][2][0]=1;R::s.socket[21][2][1]=4;auto&t=R::s.town[2];t.treasury=134;t.gathered=17;t.refined=10;t.consumed=7;t.sent=8;t.received=6;t.demand=4;t.amount=3;t.orders=2;t.ready=8;t.cargo={3,2,0,7};t.used[0]={A::code(10,0),74,9};
 expect(R::s.valid(A::s),"rich valid");auto expected=R::s;expect(writeGame(),"write");R::s=R::State{};expect(canContinue()&&!memcmp(&R::s,&expected,sizeof(expected)),"roundtrip");g.vk=500;expect(writeGame(),"backup");
 f=fopen(saveFile,"r+b");expect(f,"corrupt");fseek(f,sizeof(Memory)+sizeof(Kit::bag)+sizeof(Grove::ex)+sizeof(Grove::w)+sizeof(Grove::frontier)+sizeof(Society::s)+sizeof(A::s)+8,SEEK_SET);fputc(255,f);fclose(f);
 expect(canContinue()&&restoredBackup&&g.vk==234&&!memcmp(&R::s,&expected,sizeof(expected)),"CRC backup");expect(bytes18(old)==original,"old unchanged");puts("PASS | genuine V17 migration, new relic/socket/economy fields, CRC recovery, legacy unchanged");
}
