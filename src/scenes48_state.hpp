// Persistent, versioned playable narrative. No pointers or transient page IDs stored.
namespace Scenes48 {
struct State {
 int magic=480247, intro=0, provision=0, market=0, ledger=0, rescue=0, method=0, alarm=0;
 float progress=0; int positionZone=-1; V position={}; float view=0;
 bool valid() const {
  return magic==480247&&intro>=0&&intro<=5&&provision>=0&&provision<=2&&
   (intro<3||provision>0)&&market>=0&&market<=3&&ledger>=0&&ledger<=1&&(!ledger||market==3)&&
   rescue>=0&&rescue<=4&&method>=0&&method<=2&&(rescue<3||method>0)&&alarm>=0&&alarm<=1&&
   std::isfinite(progress)&&progress>=0&&progress<=3.001f&&(rescue>=3||progress==0)&&(rescue!=4||progress>=2.999f)&&
   positionZone>=-1&&positionZone<=2&&std::isfinite(position.x)&&std::isfinite(position.y)&&std::isfinite(position.z)&&std::isfinite(view)&&fabsf(position.x)<=7&&fabsf(position.y)<=2&&fabsf(position.z)<=15;
 }
} s;
bool testMode=false;float suspicion=0,walkPhase=0,clock=0;bool moving=false;
const V morningYalin={-3.35f,.296f,4.7f},bench={-3.5f,.296f,1.5f},supply={3.45f,.296f,-1.4f};
const V cargo[2]={{-3.12f,.323f,-4.4f},{3.05f,.323f,-6.5f}}, ledgerAt={-3.05f,.323f,-7.8f};
const V tag={5.15f,.323f,11.1f},panel={5.6f,.323f,7.8f},holding={5.55f,.323f,5.3f};
const V route[4]={holding,{5.57f,.323f,7.3f},{5.24f,.323f,9.55f},{4.85f,.323f,11.95f}};
bool enabled();bool morning();bool marketTask();bool rescueTask();bool objective();V target();const char* goal();const char* label();
int near();const char* prompt(int);void interact(int);bool owns(int);Speech talk();void apply(int,int);
void startOrResume();void tick(float);void remember();void restorePosition();void runtime();
V ilkin();V patrol();float patrolYaw();bool danger();
}
