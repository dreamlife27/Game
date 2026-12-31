// Shared index for the chapter picker and save migration, newest first.
namespace Slots94 {
constexpr int versions[]={96,93,90,87,86,85,84,77,76,75,74,66,49,48,47,36,35,34,33,32,31,30,29,28,27,26,25,24,23,18,17,16,15,14,11,10,9,8,7,6,5,4,2};
constexpr int current=versions[0];
const char* tag(int rev){
 return rev>=75?"life":rev==74?"road":rev>=47?"lore":"";
}
void path(char *out,size_t size,const char *dir,const char *slot,int rev){
 snprintf(out,size,"%s%s-v%d%s.dat",dir,slot,rev,tag(rev));
}
FILE *open(const char *name,int rev,bool &backup){
 backup=false;
 FILE *f=fopen(name,"rb");
 if(f||rev<36)return f;
 char other[4160];snprintf(other,sizeof(other),"%s.bak",name);
 f=fopen(other,"rb");backup=f!=nullptr;
 return f;
}
}
