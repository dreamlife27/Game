#include <string>
#include <vector>
#define main old_main
#include "main.cpp"
#undef main
std::vector<u8> loadBytes(const char*p){FILE*f=fopen(p,"rb");expect(f,"file open");fseek(f,0,SEEK_END);std::vector<u8>b(ftell(f));rewind(f);expect(fread(b.data(),1,b.size(),f)==b.size(),"file read");fclose(f);return b;}
int main(){
 woodland=true;storage();expect(*saveFile,"save path");
 char legacy[4096];snprintf(legacy,sizeof(legacy),"%s",saveFile);strcpy(strrchr(legacy,'/')+1,"vardun-v16.dat");
 Memory m{};m.origin=0;m.stage=5;m.path=1;m.g.vk=321;
 Grove::Record r{};r.seconds=123;r.location={0,.57f,177};Society::s.tick=4;Society::s.town[2].stock[2]=9;Society::s.trust[42]=3;
 Grove::frontier.clears[4]=2;
 FILE*f=fopen(legacy,"w+b");expect(f,"V16 fixture");
 expect(fwrite(&m,sizeof(m),1,f)==1&&fwrite(&Kit::bag,sizeof(Kit::bag),1,f)==1&&fwrite(&Grove::ex,sizeof(Grove::ex),1,f)==1&&fwrite(&r,sizeof(r),1,f)==1&&fwrite(&Grove::frontier,sizeof(Grove::frontier),1,f)==1&&fwrite(&Society::s,sizeof(Society::s),1,f)==1&&fwrite(&Road::data,sizeof(Road::data),1,f)==1&&fwrite(&Road::pact,sizeof(Road::pact),1,f)==1,"V16 fields");
 u32 crc=0;expect(fileCRC(f,crc),"V16 CRC");crc=crc32(crc,(const u8*)&Road::s,sizeof(Road::s));expect(fwrite(&crc,4,1,f)==1&&fwrite(&Road::s,sizeof(Road::s),1,f)==1&&!fclose(f),"V16 fixture end");
 auto original=loadBytes(legacy);
 expect(canContinue()&&g.vk==321&&Society::s.town[2].stock[2]==9&&Society::s.trust[42]==3&&Artisan::s.stockTick==4&&Artisan::s.xp[0]==0,"V16 genuine migration preserves world systems");
 expect(access(saveFile,F_OK)!=0,"V16 not overwritten");
 zone=3;hero=Grove::w.location;page=0;
 using namespace Artisan;namespace A=Artisan;
 // Rich valid craft state (owned gear, quality, wear, tiers, blueprint, quick item, material and restock).
 int weapon=10,potion=-1;for(int i=0;i<count;i++)if(recipes[i].kind==2){potion=i;break;}
 A::s.inventory[weapon][2]=1;A::s.condition[weapon][2]=43;A::s.worn[0]=code(weapon,2);
 A::s.inventory[potion][1]=4;A::s.quick=code(potion,1);A::s.material[2]=33;A::s.xp[1]=22;A::s.known[11]=1;A::s.crafted[weapon]=3;A::s.ready[0][1]=225;A::s.stock[1][4]=11;A::s.buff[0]=12;
 expect(A::s.valid(),"Rich craft state valid");
 auto expected=A::s;expect(writeGame(),"V17 save write");
 A::s=State{};expect(canContinue()&&!memcmp(&A::s,&expected,sizeof(expected)),"V17 craft state roundtrip");
 g.vk=400;expect(writeGame(),"V17 backup created");
 // Corrupt inside the new state; CRC must restore exact previous valid craft block.
 f=fopen(saveFile,"r+b");expect(f,"corrupt fixture");fseek(f,sizeof(Memory)+sizeof(Kit::bag)+sizeof(Grove::ex)+sizeof(Grove::w)+sizeof(Grove::frontier)+sizeof(Society::s)+8,SEEK_SET);fputc(255,f);fclose(f);
 expect(canContinue()&&restoredBackup&&g.vk==321&&!memcmp(&A::s,&expected,sizeof(expected)),"V17 CRC recovery");
 expect(loadBytes(legacy)==original,"V16 old bytes unchanged");
 puts("PASS | Genuine V16 migration / V17 slot / materials, quality, durability, slots, quick consumable, blueprint, XP, stocks and resource clocks / CRC rollback");
}
