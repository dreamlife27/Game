// V76: persistent, bounded world pressure and a single physical courier manifest.
namespace World76 {
constexpr int board=196,detail=197,care=198,relief=207,supplyPage=209,comparePage=210;
struct Cargo {int from=-1,to=-1,item=-1,qty=0,pay=0,due=0;};
struct State {
 int magic=760326,last=0,delivered=0,returned=0;
 int stress[9]={};unsigned char favor[108]={};
 float strain=0;
 Cargo cargo;
 bool valid()const{
  if(magic!=760326||last<0||last>100000000||delivered<0||returned<0||!std::isfinite(strain)||strain<0||strain>100)return false;
  for(int n:stress)if(n<0||n>100)return false;
  for(auto f:favor)if(f>1)return false;
  const auto &c=cargo;
  if(c.from<0)return c.from==-1&&c.to==-1&&c.item==-1&&c.qty==0&&c.pay==0&&c.due==0;
  return c.from<9&&c.to>=0&&c.to<9&&c.to!=c.from&&c.item>=0&&c.item<4&&c.qty>=1&&c.qty<=4&&c.pay>=4&&c.pay<=30&&c.due>=0&&c.due<=100000020;
 }
} s;
bool preview=false;int selectedTown=-1,selectedDest=-1;
bool owned(int p){return p==board||p==detail||p==care||p==relief||p==supplyPage||p==comparePage;}
int surcharge(int t){return s.stress[t]>=75?2:s.stress[t]>=50?1:0;}
int factionRisk(int f);
void advance();void open();bool choose(int);Speech line();void resolved(int,bool);void rest();void injure(float);
bool marker(V&);const char* targetLabel();
float speed(){return s.cargo.from>=0?.88f:1.f;}
float recoveryCap(){return 1.f-.0035f*s.strain;}
}
