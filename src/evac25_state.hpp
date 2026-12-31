// V25 — Küllerden Doğan. Separate persistent mission block.
struct Speech;
namespace Evac25 {
constexpr int first=810,routeCode=811,evidenceCode=814,convoyCode=815,trailCode=816,reliefCode=817,cacheCode=818,travelCode=821;
constexpr int pRoute=80,pEvidence=81,pConvoy=82,pRelief=83,pAid=84,pTravel=85;
struct State{
 int magic=250129,enabled=0,departed=0,active=-1,visit=0;
 int route[3]={},method[3]={},choice=0,convoy=0,trail=0,alarm=0,aid=0,cache=0;
 int project[3]={};float build[3]={},progress[3]={},prep=0;
 int positionValid=0;V position={0,.3f,11.4f};float view=0;
 bool valid()const{
  if(magic!=250129||!(enabled==0||enabled==1)||departed<0||departed>enabled||visit<0||visit>departed||active< -1||active>2||choice<0||choice>3||convoy<0||convoy>3||trail<0||trail>1||alarm<0||alarm>100||aid<0||aid>3||cache<0||cache>7||positionValid<0||positionValid>1)return false;
  if(!std::isfinite(prep)||prep<0||prep>8.01f||!std::isfinite(position.x)||!std::isfinite(position.y)||!std::isfinite(position.z)||!std::isfinite(view)||fabsf(position.x)>5||fabsf(position.z)>14||fabsf(position.y)>2)return false;
  int running=0;
  for(int i=0;i<3;i++){
   if(route[i]<0||route[i]>3||method[i]<0||method[i]>2||!std::isfinite(progress[i])||progress[i]<0||progress[i]>4.01f||project[i]<0||project[i]>2||!std::isfinite(build[i])||build[i]<0||build[i]>40.01f)return false;
   if(route[i]==1||route[i]==2){running++;if(active!=i)return false;}
   if(route[i]&&method[i]==0)return false;
   if(route[i]==3&&progress[i]<3.99f)return false;
  }
  if(running!=(active>=0?1:0)||(trail&&!convoy)||(convoy&&!choice)||(departed&&(!trail||active>=0)))return false;
  return true;
 }
} s;
bool liveTest=false;int selected=0;float watchTime=0,watch=0,alert=0,drive=0,gesture=0;
const char* routes[]={"Kuru su yolu","Boyacı geçidi","Tahliye kolu"};
const char* survivors[]={"Ayça ve yaralı","Tülin ve yükçü","İlter ve sedye"};
const char* projects[]={"Su pompası","Sahra reviri","Barınak"};
const V control[3]={{-3.65f,.32f,2.24f},{3.50f,.32f,.25f},{-.86f,.32f,-2.40f}};
const V path[3][5]={
 {{-3.65f,.32f,1.85f},{-3.70f,.32f,4.35f},{-3.10f,.32f,6.20f},{-3.60f,.32f,8.20f},{-3.68f,.32f,10.25f}},
 {{3.50f,.32f,.05f},{3.70f,.32f,2.60f},{3.18f,.32f,5.10f},{3.62f,.32f,7.20f},{3.48f,.32f,10.25f}},
 {{-.86f,.32f,-2.60f},{-1.65f,.32f,-.15f},{-1.75f,.32f,3.13f},{-1.73f,.32f,6.75f},{-.70f,.32f,10.65f}}
};
const V debris[3]={{-3.62f,.32f,1.0f},{3.72f,.32f,-.95f},{-.85f,.32f,-3.38f}};
const V clue={2.65f,.32f,-8.91f},reliefOba={-2.70f,.32f,7.45f},reliefMarket={-3.10f,.32f,7.50f},returnMarket={.55f,.32f,12.28f};
const V salvageAt[3]={{-3.73f,.32f,-5.9f},{3.66f,.32f,-5.2f},{-3.78f,.32f,11.65f}};
const int cost[3][4]={{0,3,2,0},{3,0,2,0},{4,3,0,1}};
const float duration[3]={18,24,30};
int rescued(){int n=0;for(int i:s.route)n+=i==3;return n;}
int restored(){int n=0;for(int i:s.project)n+=i==2;return n;}
bool mission(){return s.enabled&&!s.departed&&zone==0&&Raid24::s.seen;}
bool task(){return mission()&&story.stage==1;}
bool visiting(){return s.enabled&&s.visit&&zone==0;}
bool travelAvailable(){return s.enabled&&s.departed&&(story.stage==2||story.stage==3)&&(zone==1||visiting());}
bool carrying(){return task()&&s.active==2&&s.route[2]==2;}
bool ready(){return s.active<0&&rescued()>0&&s.choice&&s.convoy&&s.trail;}
V routeAt(int i){int j=std::min(3,int(s.progress[i]));return mix(path[i][j],path[i][j+1],lim(s.progress[i]-j));}
V routeDir(int i){int j=std::min(3,int(s.progress[i]));return norm(planar(path[i][j+1]-path[i][j]));}
void runtime();void begin();void migrate();void remember();void restorePosition();bool pass(V);bool cameraBlocked(V);V projectAt(int);
void tick(float);bool watchable();V guardAt();float guardYaw();
bool pageOwned(int);int near();const char* prompt(int);void interact(int);Speech talk();void apply(int,int);
V goal();const char* goalText();V reliefAt();bool hasRelief();float fireScale();
void depart();
}
