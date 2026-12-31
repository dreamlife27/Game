// Additive V77 record. Patrol runtime is separate from the persistent legal/health ledger.
namespace Stealth77 {
constexpr int sites=16,lawPage=199;
struct State{
 int magic=770122,wanted[9]={},warnings[9]={},last=0,reports=0,fines=0;
 float wave[sites],health[sites][2];
 State(){for(int i=0;i<sites;i++){wave[i]=-1;health[i][0]=health[i][1]=-1;}}
 bool valid()const{
  if(magic!=770122||last<0||last>100000000||reports<0||fines<0)return false;
  for(int i=0;i<9;i++)if(wanted[i]<0||wanted[i]>100||warnings[i]<0||warnings[i]>1)return false;
  for(int i=0;i<sites;i++){
   if(!std::isfinite(wave[i])||wave[i]<-1)return false;
   for(float h:health[i])if(!std::isfinite(h)||h< -1||h>1||(h<0&&h!=-1))return false;
  }
  return true;
 }
} s;
enum Mode{Patrol,Alert,Investigate,Search,Combat};
struct Brain{V pos[2]={},lastSeen={};float yaw[2]={},score=0,timer=0,stamp=-2,lastTick=-1;int mode=Patrol;};
Brain brains[sites];
bool preview=false,testMode=false;
float noise=0,impulse=0,blind=0,threatCD=0,combatMemoryTime[2]={};V combatLast[2]={};
bool enabled(){return !testing||testMode;}
bool tactical(){return enabled()&&zone==3&&!arena&&Grove::encounter>=0&&!(Road::s.step==Road::SORTIE&&Road::pact.battle==1);}
int risk(int f){return f>=0&&f<9&&s.wanted[f]>=25?1:0;}
bool tradeLock(int f){return f>=0&&f<9&&s.wanted[f]>=40;}
bool permitLock(int f){return f>=0&&f<9&&s.wanted[f]>=40;}
void runtime(){for(auto &b:brains)b=Brain{};noise=impulse=blind=threatCD=0;for(int j=0;j<2;j++){combatMemoryTime[j]=0;combatLast[j]={};}}
void movement(float,bool);void sound(float);int tick(float);V point(int,int);float heading(int,int);const char* label(int);float suspicion(int);
void start(int);void finish(int,int);float fraction(int,int);bool combatLost(float);bool search(int,float,bool,V&);
void record(int,int);void clock(float);bool threat(int);int local();bool fine();void open();bool choose(int);Speech line();
}
