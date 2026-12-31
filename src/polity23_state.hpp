// Persistent political economy. No mutation of older save structures.
struct Speech;
namespace Polity23 {
enum Faction{Primus,Techmenders,Cogs,Synaptics,Outnodes,Vapora,Obscura,Nodr,Derin,Count};
const char* names[Count]={"Primus","Techmenders","Cogs","Synaptikler","Outnodes","Vapora","Obscura","Nodr Secter","Derin Ağ"};
const char* aims[Count]={"Gözetim ve kayıt","Altyapı ve imalat","Kapsül halkının hakları","Bellek ve inanç","Özgür oba ve şamanlar","Liman ve kervanlar","Kayıt dışı özgürlük","Künbit ve semboller","Gizli veri ağları"};
int bounded(int v,int lo,int hi){return std::max(lo,std::min(hi,v));}
struct State {
 int magic=230129,cycle=0,rep[Count]={},power[Count]={85,62,32,67,45,58,24,39,29};
 int supply[Count]={65,80,35,48,53,77,30,43,46},cash[Count]={102,84,32,71,43,88,30,48,40};
 int diplomacy[Count][Count]={},pledge[Count]={},ready[Count]={},permit=0,heat=0,west=0,east=0,arrests=0;
 int exports=0,blocked=0,aid=0,contracts=0;
 float elapsed=0,heatTime=0;
 State(){
  auto bond=[&](int a,int b,int n){diplomacy[a][b]=diplomacy[b][a]=n;};
  bond(Primus,Synaptics,34);bond(Primus,Techmenders,20);bond(Primus,Obscura,-65);
  bond(Primus,Outnodes,-24);bond(Primus,Cogs,-15);bond(Primus,Nodr,-30);bond(Primus,Derin,-37);
  bond(Techmenders,Cogs,16);bond(Vapora,Outnodes,24);bond(Vapora,Techmenders,27);
  bond(Obscura,Derin,39);bond(Obscura,Cogs,24);bond(Nodr,Outnodes,33);bond(Synaptics,Nodr,-21);
 }
 bool valid() const {
  if(magic!=230129||cycle<0||cycle>100000000||permit<0||permit>2||heat<0||heat>100||west<0||west>2||east<0||east>1||arrests<0||exports<0||blocked<0||aid<0||contracts<0||!std::isfinite(elapsed)||elapsed<0||elapsed>=30.01f||!std::isfinite(heatTime)||heatTime<0||heatTime>25.01f)return false;
  int p=0;
  for(int i=0;i<Count;i++){
   p+=pledge[i];
   if(rep[i]< -100||rep[i]>100||power[i]<0||power[i]>100||supply[i]<0||supply[i]>100||cash[i]<0||cash[i]>240||pledge[i]<0||pledge[i]>1||ready[i]<0||ready[i]>100000004)return false;
   for(int j=0;j<Count;j++)if(diplomacy[i][j]< -100||diplomacy[i][j]>100||diplomacy[i][j]!=diplomacy[j][i]||(i==j&&diplomacy[i][j]))return false;
  }
  return p<=3;
 }
} s;
bool crouch=false,liveTest=false,preview=false;
int selection=Primus,partner=Obscura,routeDesk=0;
float suspicion[2]={},alertTime=0,scan=0,crouchMix=0;
void runtime(){crouch=false;selection=Primus;partner=Obscura;routeDesk=0;suspicion[0]=suspicion[1]=alertTime=scan=crouchMix=0;}
void reset(){s=State{};runtime();}
int townFaction(int t){static const int f[]={Outnodes,Outnodes,Nodr,Vapora,Techmenders,Cogs,Primus,Techmenders,Obscura};return f[bounded(t,0,8)];}
int reputation(int f);void change(int f,int n);
bool restricted();
bool permit();
bool pass(V p);
int near();
const char* prompt();
void registration(int opt);
void tick(float dt);
void interact();
Speech talk();
void apply(int pg,int opt);
bool tradeAllowed(int town);
int tariff(int town);
bool routeAllowed(int from,int to){return s.diplomacy[townFaction(from)][townFaction(to)]> -45;}
}
