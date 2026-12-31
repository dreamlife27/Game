// Additive save block. Visits load safely at the physical entrance, not mid-combat.
namespace Realm86 {
constexpr int gatePage=205,choicePage=206,gateObject=949;
struct State {
 int magic=860401,progress=0,choice=0,visits=0,retreats=0,falls=0;
 bool valid()const{return magic==860401&&progress>=0&&progress<=5&&choice>=0&&choice<=2&&((progress>=4)==(choice>0))&&visits>=0&&retreats>=0&&falls>=0;}
} s;
bool testMode=false,preview=false;
V anchor={};float view=0,exposure=0,warning=0;
bool enabled(){return !testing||testMode;}
bool active(){return zone==Realm86Geo::area;}
bool owns(int p){return p==gatePage||p==choicePage;}
int phase87=0;
bool hunting(){return active()&&phase87!=0;}
float radius(){return phase87==1?1.9f:phase87==2?2.65f:2.3f;}
float tell87(){return (phase87==1?1.1f:phase87==2?1.35f:.95f)+(route()==2?.3f:0);}
void runtime(){phase87=0;anchor={};view=exposure=warning=0;}
bool legal(V);bool gateNear();V gate();int near();const char* prompt();void interact();Speech line();bool choose(int);
void tick(float);void finish();void defeat();void restoreAnchor();void returnWorld(bool,bool=false);
V target();const char* goal();const char* foeName(int);
}
