// V16: additive, CRC-protected save extension. No older record fields are resized.
namespace Convoy89 {int raid(int,int,int);void arrived(int,int,int,bool);}
namespace Society {
constexpr int towns=9,individuals=102,posts=12;
struct Town{
 int stock[4]={12,12,12,12},arms[3]={2,2,2},rep=0,produced=0,received=0;
};
struct Cargo{int item=-1,amount=0,dest=-1,eta=0;};
struct State{
 int magic=160921,tick=0;
 Town town[towns];Cargo cargo[towns];
 int trust[individuals]={},orderReady[individuals]={},orders[individuals]={};
 int tier[7]={},mod[7]={};
 int eventReady[posts]={},eventDone[posts]={},tracked[2]={-1,-1};
 State(){
  for(int i=0;i<towns;i++){
   town[i].stock[(i+2)%4]=17;town[i].stock[(i+3)%4]=7;
  }
  for(int i=0;i<posts;i++)eventReady[i]=(i%3)*2;
 }
 bool valid()const{
  if(magic!=160921||tick<0||tick>100000000)return false;
  for(int i=0;i<towns;i++){
   auto &t=town[i];auto &c=cargo[i];
   for(int n:t.stock)if(n<0||n>30)return false;
   for(int n:t.arms)if(n<0||n>3)return false;
   if(t.rep< -20||t.rep>20||t.produced<0||t.received<0)return false;
   if(c.item< -1||c.item>=4||c.amount<0||c.amount>5||c.dest< -1||c.dest>=towns||c.eta<0||c.eta>100000005)return false;
   if(c.item<0?(c.amount!=0||c.dest!=-1):(c.amount<1||c.dest<0||c.dest==i))return false;
  }
  for(int i=0;i<individuals;i++)if(trust[i]<0||trust[i]>10||orderReady[i]<0||orderReady[i]>100000005||orders[i]<0)return false;
  for(int i=0;i<7;i++)if(tier[i]<0||tier[i]>3||mod[i]<0||mod[i]>3)return false;
  for(int n:tracked)if(n< -1||n>=6)return false;
  for(int i=0;i<posts;i++)if(eventReady[i]<0||eventReady[i]>100000020||eventDone[i]<0)return false;
  return true;
 }
} s;
int townID(bool field,int local){return (field?3:0)+local;}
int residentID(bool field,int local){return (field?42:0)+local;}
int postID(bool field,int local){return (field?6:0)+local;}
int clock(float seconds){return int(lim(seconds/30.f,0.f,100000000.f));}
float hour(float seconds){return fmodf(mx(0,seconds)/30.f+7.f,24.f);}
float night(float seconds){
 float h=hour(seconds);
 return h<6?lim((6-h)/1.5f):h>18?lim((h-18)/2.5f):0.f;
}
void reputation(int id,int change){s.town[id].rep=std::max(-20,std::min(20,s.town[id].rep+change));}
void addStock(int town,int item,int amount){int &n=s.town[town].stock[item];n=std::max(0,std::min(30,n+amount));}
int price(int town,int item,bool sell){
 static const int base[]={3,4,5,6};
 auto &t=s.town[town];int n=t.stock[item];
 int buy=base[item]+(n<=4?4:n<=9?2:n>=22?-1:0)-(t.rep>=6?1:0)+(t.rep< -5?1:0);
 buy=std::max(2,buy+Polity23::tariff(town)+World76::surcharge(town));return sell?std::max(1,buy/2):buy;
}
int armPrice(int town,int base,int item){
 auto &t=s.town[town];return std::max(1,base+2*Polity23::tariff(town)+World76::surcharge(town)+(t.arms[item]==1?5:0)-(t.rep>=6?4:0)+(t.rep< -5?4:0));
}
void simulate(int tick){
 // Arriving cargo is transferred, never generated at destination for free.
 for(int i=0;i<towns;i++){auto &c=s.cargo[i];if(c.item>=0&&tick>=c.eta){
  if(!Polity23::routeAllowed(i,c.dest)){c.eta=tick+1;continue;}
  c.amount-=Convoy89::raid(i,c.dest,c.amount);
  int accepted=std::min(c.amount,30-s.town[c.dest].stock[c.item]);
  addStock(c.dest,c.item,accepted);addStock(i,c.item,c.amount-accepted);s.town[c.dest].received+=accepted;
  Convoy89::arrived(i,c.dest,accepted,false);c=Cargo{};
 }}
 for(int i=0;i<towns;i++){
  auto &t=s.town[i];int main=(i+2)%4,second=(i*3+1)%4;
  // Daily labor: gather/repair, household and workshop consumption, bounded inventories.
  addStock(i,main,3);addStock(i,second,1);
  addStock(i,(main+1)%4,-1);if((tick+i)%2==0)addStock(i,(main+2)%4,-1);
  int item=(tick+i)%3;
  static const int inputs[3][4]={{1,2,2,1},{1,4,3,2},{3,1,2,3}};
  bool can=t.arms[item]<3;
  for(int j=0;j<4;j++)if(t.stock[j]<inputs[item][j]+2)can=false;
  if(can){for(int j=0;j<4;j++)addStock(i,j,-inputs[item][j]);t.arms[item]++;t.produced++;}
  // Each region has a shipping ring. Cargo spends at least one tick in transit.
  int dest=i<3?(i+1)%3:3+(i-3+1)%6;
  if(i==6&&tick%3==0)dest=8; // disputed Primus–Obscura convoy
  if(s.cargo[i].item<0&&(tick+i)%2==0){
   int chosen=-1,gap=0;
   for(int j=0;j<4;j++){int diff=t.stock[j]-s.town[dest].stock[j];if(t.stock[j]>=12&&diff>gap&&diff>=5){gap=diff;chosen=j;}}
   if(chosen>=0&&!Polity23::routeAllowed(i,dest)){Polity23::s.blocked++;continue;}
   if(chosen>=0){int n=std::min(4,gap/2);addStock(i,chosen,-n);s.cargo[i]={chosen,n,dest,tick+2};}
  }
 }
}
void advance(float seconds){
 int next=clock(seconds);
 // Old saves start at their stored clock; long offline gaps never freeze the game.
 int start=std::max(s.tick+1,next-1200);
 for(int t=start;t<=next;t++)simulate(t);
 if(next>s.tick)s.tick=next;
}
int damageBonus(int weapon){return s.tier[weapon]*4+(s.mod[weapon]==1?3:0);}
float speedFactor(int weapon){return s.mod[weapon]==2?.85f:1.f;}
float reachBonus(int weapon){return s.tier[weapon]*(weapon>=4?.65f:.12f);}
int staminaCost(int weapon,bool heavy){return (heavy?23:9)-(s.mod[weapon]==2?3:0);}
int energyCost(int weapon,bool heavy){return (heavy?20:8)-(s.mod[weapon]==2?3:0);}
}
