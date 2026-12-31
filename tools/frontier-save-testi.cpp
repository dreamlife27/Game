#include <string>
#include <vector>
#define main old_main
#include "main.cpp"
#undef main
std::vector<u8> bytes(const char*name){
 FILE*f=fopen(name,"rb");expect(f,"file exists");fseek(f,0,SEEK_END);
 std::vector<u8> b(ftell(f));rewind(f);expect(fread(b.data(),1,b.size(),f)==b.size(),"file read");fclose(f);return b;
}
int main(){
 woodland=true;storage();expect(*saveFile,"save path");
 char old[4096];snprintf(old,sizeof(old),"%s",saveFile);strcpy(strrchr(old,'/')+1,"vardun-v11.dat");
 // Construct the exact V11-13 record shape (no Frontier) and checksum.
 Memory m{};m.origin=0;m.stage=5;m.path=1;m.g.vk=246;m.g.level=8;
 Grove::Record r{};r.seconds=93;r.bonds=5;r.wards=2;r.location={0,.57f,177};r.next[1]=r.emergence[1]=120;
 FILE*f=fopen(old,"w+b");expect(f,"V13 fixture");
 expect(fwrite(&m,sizeof(m),1,f)==1&&fwrite(&Kit::bag,sizeof(Kit::bag),1,f)==1&&
 fwrite(&Grove::ex,sizeof(Grove::ex),1,f)==1&&fwrite(&r,sizeof(r),1,f)==1&&
 fwrite(&Road::data,sizeof(Road::data),1,f)==1&&fwrite(&Road::pact,sizeof(Road::pact),1,f)==1,"V13 fixture content");
 u32 crc=0;expect(fileCRC(f,crc),"fixture checksum");
 crc=crc32(crc,(const u8*)&Road::s,sizeof(Road::s));
 expect(fwrite(&crc,4,1,f)==1&&fwrite(&Road::s,sizeof(Road::s),1,f)==1&&!fclose(f),"legacy fixture complete");
 auto original=bytes(old);
 expect(canContinue()&&story.path==1&&g.vk==246&&Grove::w.bonds==5&&Grove::left(1)==27&&Grove::dormant(8),"V13 import into V16");
 expect(access(saveFile,F_OK)!=0,"old slot isolated");
 zone=3;page=0;hero=Grove::w.location;
 Grove::w.waypoint=16;Grove::nextTime(8)=150;Grove::emerged(8)=-1;Grove::clearCount(8)=3;Grove::quieted(8)=1;
 // Construct a genuine V15 save (with frontier, without Society), then import it.
 char current[4096],v14[4096];snprintf(current,sizeof(current),"%s",saveFile);snprintf(v14,sizeof(v14),"%s",saveFile);
 strcpy(strrchr(v14,'/')+1,"vardun-v15.dat");snprintf(saveFile,sizeof(saveFile),"%s",v14);
 f=fopen(v14,"w+b");expect(f,"V15 fixture");
 expect(fwrite(&story,sizeof(story),1,f)==1&&fwrite(&Kit::bag,sizeof(Kit::bag),1,f)==1&&
 fwrite(&Grove::ex,sizeof(Grove::ex),1,f)==1&&fwrite(&Grove::w,sizeof(Grove::w),1,f)==1&&
 fwrite(&Grove::frontier,sizeof(Grove::frontier),1,f)==1&&fwrite(&Road::data,sizeof(Road::data),1,f)==1&&fwrite(&Road::pact,sizeof(Road::pact),1,f)==1,"V15 fixture fields");
 expect(fileCRC(f,crc),"V15 CRC");crc=crc32(crc,(const u8*)&Road::s,sizeof(Road::s));expect(fwrite(&crc,4,1,f)==1&&fwrite(&Road::s,sizeof(Road::s),1,f)==1&&!fclose(f),"V15 fixture complete");auto original14=bytes(v14);
 snprintf(saveFile,sizeof(saveFile),"%s",current);expect(canContinue()&&Grove::clearCount(8)==3&&Grove::w.seconds==93&&Society::s.tick==3&&Society::s.tier[4]==0,"V15 import with neutral economy");
 expect(access(saveFile,F_OK)!=0,"V16 slot isolated");
 for(auto &m:rpg.material)m=10;expect(Living::acquire(4,true),"Fabrication persisted");
 Society::s.town[2].stock[3]=5;Society::s.town[2].rep=6;Society::s.cargo[2]={1,3,0,5};Society::s.trust[7]=4;Society::s.orders[7]=2;Society::s.orderReady[7]=8;Society::s.tier[4]=2;Society::s.mod[4]=3;Society::s.eventReady[0]=11;Society::s.eventDone[0]=2;Society::s.tracked[0]=2;
 expect(writeGame(),"V16 society checkpoint");auto expected=Society::s;Society::s=Society::State{};
 Grove::frontier=Grove::Frontier{};
 expect(canContinue()&&Grove::clearCount(8)==3&&Grove::quieted(8)==1&&Grove::left(8)==57&&Grove::w.next[1]==120&&Grove::w.waypoint==16,"Frontier round trip");
 expect(!memcmp(&Society::s,&expected,sizeof(expected)),"Exact society state roundtrip");
 g.vk=300;expect(writeGame(),"new checkpoint");
 f=fopen(saveFile,"r+b");expect(f,"corruption fixture");
 fseek(f,sizeof(Memory)+sizeof(Kit::bag)+sizeof(Grove::ex)+sizeof(Grove::w)+sizeof(Grove::frontier)+8,SEEK_SET);fputc(255,f);fclose(f);
 expect(canContinue()&&restoredBackup&&g.vk==246&&Grove::clearCount(8)==3&&!memcmp(&Society::s,&expected,sizeof(expected)),"CRC protects new extension and restores backup");
 expect(bytes(old)==original&&bytes(v14)==original14,"Legacy bytes unchanged");
 expect(Kit::bag.wear[0]==4&&(Kit::bag.own[0]&16)&&Kit::bag.valid(),"Firearm persistence");
 puts("PASS | V13/V15 migration / V16 own slot / all society fields and firearms / frontier timers / CRC backup / legacy unchanged");
}
