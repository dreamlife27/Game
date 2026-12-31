namespace Scenes48Draw {
using namespace Scenes48;
const V teal={.07f,.64f,.62f}, light={.12f,2.1f,1.66f}, alert={2.3f,.32f,.12f};
void crate(V p,int kind,bool seen){
 V c=kind?V{.12f,.18f,.2f}:V{.30f,.26f,.16f};
 box(p+Y*.32,{.46,.32,.36},31,c,.025);
 for(float x:{-.36f,.36f})box(p+V{x,.32,0},{.055,.33,.37},1,iron,.01);
 box(p+V{0,.4,.365},{.16,.12,.024},1,gold,.008);
 rune(p+V{0,.4,.395},X*.10,Y*.08,kind?2:1,33,seen?light:alert,.012);
 if(!kind)for(int i=0;i<5;i++)box(p+V{-.28f+i*.13f,.655f,.10f},{.063,.012,.12},30,{.66f,.61f,.49f},.006);
 else for(int i=0;i<3;i++)box(p+V{-.22f+i*.22f,.66f,.02f},{.075,.017,.21},30,black,.008);
}
void draw(){
 if(!enabled())return;
 if(morning()){
  person(morningYalin,turnTo(hero-morningYalin),3,0,0,2);
  // A small movable work scene; all interaction points remain beside rather than inside props.
  V b=bench+X*(-.38f);
  box(b+Y*.69,{.52,.10,.43},31,leather,.035);
  for(float x:{-.37f,.37f})for(float z:{-.28f,.28f})box(b+V{x,.31,z},{.055,.31,.055},1,iron,.014);
  V a=b+Y*.93;
  tube(a-Y*.15,a,.11,.11,1,gold,14);
  meridian(a+Y*.22,X,Y,.23,.026,s.intro>=2?light:alert,36,elapsed*.31f,6);
  oval(a+Y*.22,{.082,.082,.082},33,s.intro>=2?light:alert,X,10,7);
  crate(supply+X*.36f,1,s.provision>0);
  // Two villagers make a short, purposeful circuit around the work areas.
  float t=(1+sinf(clock*.55f))*.5f;
  V p=mix(V{-2.72f,.296f,-1.7f},V{-2.72f,.296f,2.4f},t);
  person(p,cosf(clock*.55f)>0?PI:0,2,clock*4.2f,.28f,3);
 }
 if(zone==1&&story.stage==3){
  crate(cargo[0]+X*(-.37f),0,s.market&1);crate(cargo[1]+X*.36f,1,s.market&2);
  V p=ledgerAt+X*(-.35f);
  box(p+Y*.45,{.38,.45,.28},31,teal,.04);
  box(p+Y*.96,{.35,.055,.26},1,iron,.01);
  box(p+Y*1.025,{.27,.017,.19},33,s.ledger?light*.6f:alert*.5f,.005);
  for(int i=0;i<3;i++)box(p+V{0,1.047f,-.10f+i*.10f},{.18,.005,.013},1,black);
 }
 if(zone==2&&story.stage>=4&&story.stage<=5){
  V p=tag+X*.38f;
  tube(p,p+Y*.83,.075,.075,1,iron,9);box(p+Y*.92,{.18,.13,.047},31,teal,.008);
  rune(p+Y*.92+Z*.06,X*.12,Y*.08,1,33,s.rescue?light:alert,.012);
  V q=panel+X*.4f;
  box(q+Y*.52,{.24,.52,.25},31,black,.025);
  box(q+Y*.95,{.22,.13,.26},1,iron,.012);
  box(q+Y*1.085,{.16,.014,.18},33,s.rescue>=2?light:alert,.002);
  V h=holding+X*.48f;
  // Open-sided maintenance capsule, its latch switches colour when released.
  for(float z:{-.45f,.45f})box(h+V{0,.88,z},{.10,.88,.06},1,iron,.015);
  box(h+Y*1.76,{.15,.075,.50},1,teal,.01);
  box(h+Y*.055,{.37,.055,.47},1,black,.01);
  tube(h+V{-.10f,.21f,-.44f},h+V{-.10f,1.69f,-.44f},.035,.035,33,s.rescue>=2?light:alert,9);
  if(s.rescue<3)person(holding,turnTo(hero-holding),4,0,0,2);
  else {int i=std::min(2,int(s.progress));person(ilkin(),s.rescue==4?turnTo(hero-ilkin()):turnTo(Scenes48::route[i+1]-Scenes48::route[i]),4,walkPhase,moving?.55f:0,2);}
  if(s.rescue<4){
   V g=patrol();person(g,patrolYaw(),5,clock*4,.42f,1);
   V f={sinf(patrolYaw()),0,-cosf(patrolYaw())};
   for(int i=0;i<4;i++)rod(g+Y*.025f+f*(.45f+i*.31f)+X*.16f,g+Y*.025f+f*(.45f+i*.31f)-X*.16f,.012,33,suspicion>.1f?alert:light*.27f);
  }
  if(s.rescue==4){V safe=Scenes48::route[3]+X*.5f;box(safe+Y*.075,{.33,.075,.34},1,teal,.01);oval(safe+Y*.22,{.08,.08,.08},33,light,X,8,5);}
 }
}
}
