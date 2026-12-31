namespace Road {
#include "fault_actors.hpp"
#include "archive_actors.hpp"
void citizens(){
 if(s.step>DONE){lateActors();return;}
 if(zone>=13)faultActors();
 using District::mint;using District::lilac;
 auto actor=[&](int n,int model){V p=target(n);person(p,turnTo(hero-p),model);};
 if(zone==4){
  for(int i=0;i<5;i++)circle(basin+Y*.013,.18+fmodf(elapsed*.71+i*.883f,4.44),.028,amber*.68,64);
  if(s.step==ECHO){
   int start=nv;V p=focus()+Y*(.32+.12*sinf(elapsed*2));person(p,turnTo(hero-p),2);
   for(int i=start;i<nv;i++){auto &v=verts[i];v.mat=33;v.c=amber*(.16+.09*cosf(v.p.y*27+elapsed*3));}
   meridian(p+Y*1.42,X,Y,.79,.028,amber,60,elapsed,6);
  }
 }
 if(zone==5){
  actor(LISTEN,erenTrust()>=50?0:4);
  if(s.silence>0)for(int i=0;i<5;i++)circle(hero+Y*.05,.2+fmodf(i*1.3+elapsed,6.5),.022,mint,72);
 }
 if(zone==10){
  actor(s.step,s.step==PRICE_N?1:s.step==NYRA?3:4);
  for(int i=0;i<24;i++){
   float a=elapsed*5+i*1.7f;V p={.4,.58,1.5};p=p+flat(i*2.4f)*.41;
   tube(p,p+Y*(.81+.32*cosf(a))+X*.171,.169,.019,33,amber,6);
  }
  for(int t:{-1,1})person({t*5.9f,.32,-8.17f},t<0?2.2f:-2.2f,t<0?4:2);
 }
 if(zone==6){
  for(int i=0;i<3;i++){
   V p=target(ELDER+i);
   if(i<2)actor(ELDER+i,i?3:0);
   else{
    // A small, covered patient on a low treatment cot.
    box(p+Y*.409,{1.85,.65,.71},39,District::onyx);
    oval(p-X*.58+Y*.84,{.175,.174,.171},32,{.52,.29,.19},X,16,9);
    oval(p-X*.649+Y*.865,{.16,.164,.171},42,{.082,.041,.03},X,14,8);
    oval(p+X*.193+Y*(.713+.017*sinf(3*elapsed)),{.72,.264,.336},36,{.058,.397,.411},X,22,10);
   }
   if(s.saved<=i)for(int j=0;j<3;j++)meridian(p+Y*(.69+j*.39),X,Z,.66,.017,j==1?lilac:mint,36,elapsed*2+i,5);
  }
 }
 if(zone==7){
  for(int i=0;i<80;i++){
   float a=i*2.4f;V p={cosf(a)*(11+i%14),fmodf(elapsed*(.25+.061*(i%6))+i*.78f,17.f)-1,sinf(a)*(14+i%16)};
   streak(p,p+Y*(.46+.26*(i%7)),.033,white*2.21);
  }
  for(int j=0;j<3;j++){V p=target(MEMORY+j)+Y*2.02;meridian(p,X,Z,.8,.034,white*1.4,30,elapsed,5);}
 }
 if(zone==8||zone==11){
  actor(VERENA,3);
  if(zone==8){
   actor(GATE,1);actor(INVITE,4);person(whisper,turnTo(hero-whisper),2);
   if(s.side>0)actor(CIRCLE,0);
   for(int t:{-1,1})person({t*6.74f,.323,7.4},t*-.85f,4);
  }else{
   for(int i=0;i<3;i++)meridian(target(OFFER)+Y*1.79f,flat(elapsed*.5+i),Y,.62+.14*i,.017,lilac,44,elapsed*.4,6);
  }
  V p={0,4.1,-12.2};for(int i=0;i<5;i++)meridian(p,X,Y,1.13f+i*.194,.036,i%2?amber:lilac,66,elapsed*.16f*(i%2?1:-1),6);
  rune(p,X*.8,Y*.92,0,33,amber,.035);
 }
 if(zone==9)person({6.74,.323,6.1},-1.75,1);
 if(!npc()&&s.step!=END&&s.step!=HUNT&&s.step)circle(focus()+Y*.057,1.24,.028,zone==7?white*2:amber*.54,64);
}
}
