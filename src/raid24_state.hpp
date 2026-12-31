// Persistent V24 opening / instrument state. Runtime clocks are not serialized.
namespace Raid24{
constexpr float duration=28.f;
struct State{
 int magic=240129,started=0,seen=0,rescued=0,evidence=0,ritualPlayed=0,best=0,tempo=84,loop[16]={};
 bool valid()const{
  if(magic!=240129||started<0||started>1||seen<0||seen>started||rescued<0||rescued>1||evidence<0||evidence>1||ritualPlayed<0||ritualPlayed>1||best<0||best>100||tempo<60||tempo>120)return false;
  for(int n:loop)if(n<0||n>15)return false;
  return true;
 }
} s;
bool active=false,preview=false;float t=0,lie=0,rise=0,fire=0;
const V bed={-2.35f,.325f,10.35f},fireA={-4.93f,.33f,.92f},fireB={4.95f,.33f,-5.95f},rescue={3.38f,.325f,-2.82f},evidence={-3.6f,.325f,-5.2f};
void begin();void finish();void advance(float);bool cameraShot();void resetRuntime();
bool burning(){return zone==0&&s.started&&(active?t>7.1f:s.seen);}
}
namespace Drum24{
bool open=false,storyRite=false,practice=false,record=false,playing=false,metronome=false;
float clock=0,lastHit=10,swing=0,feedback=0,phase=0;
int lane=0,hits=0,miss=0,combo=0,bestCombo=0,judged=0,step=-1,next=0,count=0;
int hitMask=0,quality=0;
float oldYaw=0,oldPitch=0,oldFov=0,oldBody=0;int oldCamera=0;V oldEye={};
constexpr int notes=16;
const int pattern[notes]={0,1,0,2,1,0,3,0,0,2,1,0,3,1,2,0};
const int slots[notes]={0,1,3,4,6,8,9,11,12,14,16,18,20,22,23,24};
bool scored[notes]={};
float interval(){return 30.f/Raid24::s.tempo;} // eighth note
float timeOf(int i){return 1.5f+slots[i]*interval();}
void enter(bool);void close();void key(int);void tick(float);void strike(int);
}
