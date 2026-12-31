// V85: fixed-size additive campaign record. Runtime counters are not saved.
namespace Spirit85 {
constexpr int ledger=204, count=4;
struct State {
 int magic=850401,active=-1,track=-1,rites=0,cleanses=0,broken=0;
 float resonance=0;
 unsigned char stage[count]={},favor[count]={};
 unsigned int proof[count]={};
 bool valid()const{
  if(magic!=850401||active< -1||active>=count||track< -1||track>=count||rites<0||cleanses<0||broken<0||!std::isfinite(resonance)||resonance<0||resonance>100)return false;
  for(int i=0;i<count;i++)if(stage[i]>2||favor[i]>100||proof[i]>65535u||(stage[i]==0&&(proof[i]||favor[i]))||(stage[i]==1&&favor[i])||(stage[i]==2&&__builtin_popcount(proof[i])<2))return false;
  return active<0||stage[active]==2;
 }
} s;
int selection=0;
float period=0,calm=0;
bool testMode=false,preview=false;
bool enabled(){return !testing||testMode;}
void runtime(){period=calm=0;selection=0;}
bool owns(int p){return p==ledger;}
void rite(int,int=0);void deed(int,int);void tick(float);void open();bool choose(int);Speech line();
float power(),cost(),duration(),summonTime(),allyDamage(),energyRegen(),speed(),harm(),sight(bool),sound(bool);
int risk(int);
bool marker(V&);const char* targetLabel();
}
