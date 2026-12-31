// V78–84 additive campaign ledger; no change to old save blocks.
namespace Age84 {
constexpr int instruments=10, ritualPage=200, worldPage=201, missionPage=202, developPage=203;
struct Contract {int town=-1,kind=0,item=0,qty=0,due=0,witness=-1,proof=0;};
struct State {
 int magic=840108,last=0,rumors=0,completed=0,expired=0,smuggled=0,selected=0,mastery[3]={},branch[3]={-1,-1,-1},implant=0;
 signed char memory[108]={},rumor[108]={};
 unsigned char grade[instruments]={1},tension[9]={},influence[9]={};
 int ready[9]={},owner[9]={4,4,7,5,1,2,0,1,6},rival[9]={},conflict[9]={};
 Contract job;
 bool valid()const{
  if(magic!=840108||last<0||last>100000000||rumors<0||completed<0||expired<0||smuggled<0||selected<0||selected>=instruments||implant<0||implant>3)return false;
  for(int i=0;i<3;i++)if(mastery[i]<0||mastery[i]>3||branch[i]<-1||branch[i]>1||(mastery[i]>0&&branch[i]<0))return false;
  for(int i=0;i<108;i++)if(memory[i]<-10||memory[i]>10||rumor[i]<-10||rumor[i]>10)return false;
  for(auto q:grade)if(q>3)return false;
  if(!grade[0]||!grade[selected])return false;
  for(int i=0;i<9;i++)if(tension[i]>100||influence[i]>100||owner[i]<0||owner[i]>=9||rival[i]<0||rival[i]>=9||conflict[i]<0||ready[i]<0||ready[i]>100000020)return false;
  auto c=job;if(c.town==-1)return c.qty==0&&c.witness==-1&&c.proof==0;
  return c.town>=0&&c.town<9&&c.kind>=0&&c.kind<=2&&c.item>=0&&c.item<4&&c.qty>=1&&c.qty<=4&&c.due>=0&&c.due<=100000020&&c.witness>=-1&&c.witness<108&&c.proof>=0&&c.proof<=1;
 }
} s;
bool testMode=false,preview=false;
bool enabled(){return !testing||testMode;}
bool owned(int p){return p>=ritualPage&&p<=developPage;}
int selection=0,region=0;
float linkTime[2]={};
float cooldown[instruments]={},weak[2]={},confuse[2]={},ward=0,focus=0,allyTime=0,allyPulse=0,showProp=0,beat=0,ritualClock=0;
int noteIndex=0,combo=0,lastNote=-1,activeProp=-1,combatZone=-1;bool rhythm=false;
V allyPos={};
void runtime(){linkTime[0]=linkTime[1]=0;for(float &n:cooldown)n=0;for(float &n:weak)n=0;for(float &n:confuse)n=0;ward=focus=allyTime=allyPulse=showProp=beat=ritualClock=0;noteIndex=combo=0;lastNote=activeProp=combatZone=-1;rhythm=false;}
void advance();void remember(int,int);void witnessed(int);void onTalk(int);void open(int);bool choose(int);Speech line();void start();void strike(int);void tick(float);void finishFight();
int risk(int f);int tariff(int t);float damageScale();float resist();float implantScale();float implantCooldown();bool confused(int j);float enemyScale(int j);
const char* memoryLabel(int id);
}
