// Urban infill. Principal bay shells are independent of close-view props.
namespace District58 {
using Tech28::block;using Tech28::strip;using Tech28::lettering;
constexpr int stall=6200,shrine=6201,hvac=6202,home=6203,road=6223,grate=6221,rug=6206,steel=6220;
const V ice={.036f,1.32f,1.86f}, plum={2.1f,.055f,.49f},fire={2.15f,.595f,.09f},brass={1.18f,.81f,.47f},coal={.43f,.54f,.63f};
void sheet(V p,V u,V v,float w,float h,int m,V c,float su=1,float sv=1){
 V n=norm(cross(u,v));
 auto pt=[&](float x,float y){vertex(p+u*((x-.5f)*w)+v*((y-.5f)*h),n,c,(.002f+.996f*x)*su,(.002f+.996f*y)*sv,m);};
 pt(0,0);pt(1,0);pt(1,1);pt(0,0);pt(1,1);pt(0,1);
}
void details(float d){if(nv>beginBatch){finish();batches[nb-1].maxDistance=d;}}
void wire(V a,V b,float sag,float radius,int m,V c){
 V last=a;
 for(int j=1;j<=18;j++){float t=j/18.f; V p=mix(a,b,t)-Y*(4*sag*t*(1-t));tube(last,p,radius,radius,m,c,5);last=p;}
}
void emblem(V p,V r,V up,float k,V tint){
 auto v=[&](float a,float b){return p+r*(a*k)+up*(b*k);};
 for(int s:{-1,1}){
  strip(v(0,-1),v(s*.69f,.25f),k*.050f,tint);strip(v(s*.69f,.25f),v(s*.69f,.96f),k*.050f,tint);
  strip(v(s*.69f,.25f),v(0,.64f),k*.05f,tint);
  strip(v(s*.39f,-.9f),v(s*.94f,.06f),k*.024f,tint);
 }strip(v(0,-.23f),v(0,1.17f),k*.055f,tint);
}
#include "market67.hpp"
void bay(int s,int i){
 V f=X*(-s),u=Z*s,p={s*5.53f,.32f,11.2f-5.35f*i};int j=(i+(s==1?2:0))%5;
 auto kind=Market67::kind(s,i);bool craft=kind==Market67::Ritual||kind==Market67::Armory, bunker=kind==Market67::Security;
 V glow=Market67::color(kind);Market67::Frame frame{p,u,f};
 auto pt=[&](float x,float y,float z){return p+u*x+Y*y+f*z;};
 auto boxAt=[&](float x,float y,float z,float w,float h,float d,int mat,V c){
  block(pt(x,y,z),u,Y,f,w,h,d,mat,c,.016f);
 };
 boxAt(0,2.1,-.46,5.35,4.25,.87,6224,white);
 Market67::shop(frame,kind);
 for(int t:{-1,1}){
  boxAt(t*2.49,2.03,.16,.32,4.1,.48,steel,white);
  tube(pt(t*2.325,.02,.35),pt(t*2.325,4,.35),.07,.07,Tech28::Steel,brass,9);
 }
 boxAt(0,3.62,.54,5.27,.53,1.62,6224,white);
 boxAt(0,3.35,1.22,5.31,.10,.32,Tech28::Steel,coal);
 strip(pt(-2.27,3.32,1.26),pt(2.27,3.32,1.26),.018,glow);
 if(!bunker){
  boxAt(0,.5,.40,3.93,1,.79,steel,white);
  boxAt(0,1.04,.44,4.12,.11,.93,Tech28::Steel,brass);
  sheet(pt(0,.51,.802),u,Y,3.87,.96,craft?rug:grate,white,craft?2.f:1.f);
 }else for(int t:{-1,1})boxAt(t*1.78,.59,.25,.58,1.18,.5,Tech28::Vent,coal);
 finish(); // individual stories have their own frustum bounds
 for(int k=0;k<4;k++){
  float y=5.99f+4.28f*k,z=(k%2?.11f:-.35f)+.09f*(i%3);
  Market67::facade(frame,y,z,k,i);
  boxAt(-2.59,y,.39,.158,4.3,1.59,steel,coal);
  boxAt(0,y-2.1,.18,5.35,.22,1.48,steel,white);
  if(k<2&&((i+k+s)%3)){
   boxAt(.62,y-.99,.32,3.81,.15,1.74,steel,white);
   for(int v=0;v<=8;v++)rod(pt(-1.23+v*.46,y-.98,1.14),pt(-1.23+v*.46,y-.18,1.14),.021,Tech28::Steel,coal);
   rod(pt(-1.33,y-.18,1.14),pt(2.51,y-.18,1.14),.042,Tech28::Steel,brass);
  }
  finish();
 }
 // Upper water filtration, cable risers, aerials; all above the street.
 float roof=20.66f;
 boxAt(.4f,roof+.45f,-.75f,4.4,1.12,2.18,6224,white);
 boxAt(-.58f,roof+1.6f,-.9f,2.45,1.18,1.7,6227,white);
 for(int t:{-1,1}){
  V p0=pt(t*1.98f,4.26f,.72f),p1=pt(t*1.98f,roof+.73f,.72f);
  rod(p0,p1,.055f,6224,white);
  for(int k=0;k<5;k++)boxAt(t*1.98f,5.1f+k*3.56f,.72f,.17,.10,.21,steel,coal);
 }
 float ant=roof+2.45f+(i%3)*.65f;
 rod(pt(.94f,roof+1.12f,-.1f),pt(.94f,ant,-.1f),.041,steel,white);
 strip(pt(.94f,ant-.23f,-.1f),pt(.94f,ant,-.1f),.016,fire);
 finish();
 if(j!=0){
  float h=4.6f+.48f*(i%3); V a=pt(-1.68,h,1.51);
  block(a,X,Y,Z,1.03,2.36,.212,steel,coal,.065);
  for(int t:{1,-1}){
   V b=a+Z*(t*.115);emblem(b+Y*.27,X,Y,.406,glow);
   lettering(b-Y*.61,X*t,Y,Z*t,Market67::label(kind),.034,glow);
   strip(b-X*.4+Y*1.02,b+X*.4+Y*1.02,.021,glow);
  }
  for(int t:{-1,1})rod(a+Y*t,a+Y*t-f*1.63,.052,Tech28::Steel,brass);
 }finish();
 if(!bunker){
  for(int l=0;l<5;l++)Market67::item(frame,kind,-1.13f+l*.46f,1.11f,.49f,l);
  boxAt(1.54,1.43,.78,.49,.36,.12,Tech28::Steel,coal);
  sheet(pt(1.54,1.43,.849),u,Y,.42,.29,Tech28::Display,ice);
  sheet(pt(-1.49,1.31,.846),u,Y,.62,.40,6222,white);
  for(int t:{1,-1}){
   V b=pt(t*1.94,2.62f-.22f*(j%2),1.02);
   rod(b,b+Y*.94,.014,Tech28::Steel,coal);
   tube(b-Y*.29,b+Y*.27,.105,.105,33,glow*.72,12);
   for(float q:{-.32f,-.19f,.18f,.29f})tube(b+Y*q,b+Y*(q+.044),.133,.133,Tech28::Steel,brass,12);
  }
  if(craft)sheet(pt(-1.64,2.36,1.19),u,Y,.62,1.86,rug,white);
 }
 for(int k=0;k<4;k++){
  float y=3.24f-.06f*k;
  wire(pt(-2.5,y,.84+.05*k),pt(2.52,y,.76+.04*k),.12+.038*k,.014,Tech28::Steel,coal);
 }
 for(int k=0;k<2;k++){
  boxAt(-1.86,4.56+k*1.34,.53,1.29,1.15,.52,steel,white);
  sheet(pt(-1.86,4.56+k*1.34,.803),u,Y,1.246,1.1,hvac,white);
 }
 details(16);
}
int infrastructure71=0;
void infrastructure(int s,int i){
 V p={s*5.48f,.32f,11.2f-i*5.35f},u=Z*s,f=X*(-s);
 Market67::Frame a{p,u,f};
 // Different local utility stations; all exterior to reachable walking lane.
 a.box(2.16f,1.27f,.33f,.44f,1.73f,.51f,6224,white);
 a.box(2.16f,1.40f,.608f,.34f,.68f,.025f,6222,white);
 a.light(2.16f,1.94f,.625f,.29f,i==3?fire:ice);
 tube(a.at(2.16f,2.12f,.38f),a.at(2.16f,3.45f,.38f),.032,.032,steel,coal,8);
 if(i==1||i==4){
  V q=a.at(.27f,4.37f,.75f);
  block(q,u,Y,f,2.79,.56,.18,6224,coal,.023);
  lettering(q+f*.102f,u,Y,f,i==1?(s<0?"KAYIT":"SEVK"):(s<0?"OMNIS":"IZIN"),.074f,i==1?ice:fire);
  strip(q+f*.11f-Y*.22f-u*1.26f,q+f*.11f-Y*.22f+u*1.26f,.012f,i==1?ice:fire);
 }
 ++infrastructure71;details(22);
}
void market(){
 Market67::goods=Market67::shelves=Market67::windows=0;infrastructure71=0;
 sheet({0,.319,1.5},X,-Z,20,30,road,white,5.8,8.7);
 for(int s:{1,-1}){
  sheet({3.81f*s,.325,1.5},X,-Z,1.43,30,grate,white,.5,10);
  for(int i=0;i<25;i++)sheet({3.04f*s,.328f,13.5f-1.05f*i},X,-Z,.061,.68,steel,{1.73,.96,.3});
  finish();
  for(int i=0;i<5;i++){bay(s,i);infrastructure(s,i);}
  V p=Z*(s==1?-12.83f:14.31f),f=Z*s;
  for(int k:{-1,1}){
   block(p+X*(k*4.26)+Y*3,X,Y,f,4.4,6.5,1.05,steel,white,.08);
   sheet(p+X*(k*4.26)+Y*2.89+f*.54,X*s,Y,4.14,4.96,hvac,white);
   strip(p+X*(k*2.14)+Y*.41+f*.58,p+X*(k*2.14)+Y*4.12+f*.58,.044,ice);
  }
  V door=p-f*.23+Y*2.16;
  sheet(door,X*s,Y,4.29,3.96,steel,white);
  for(int k:{-1,1}){
   V edge=door+X*(.076*k)+f*.04;
   strip(edge-Y*1.85,edge+Y*1.85,.016,fire);
   block(door+X*(k*1.42)+f*.085,X,Y,Z,.41,3.77,.152,Tech28::Vent,coal);
  }
  emblem(door+f*.14,X,Y,.81,ice);
  block(p+Y*5.07,X,Y,f,6.35,2.05,1.57,steel,coal,.11);
  lettering(p+Y*4.95+f*.816,X*s,Y,f,"VAPORA",.145,ice);
  for(int t:{1,-1})strip(p+Y*(4.98+t*.72)+f*.81-X*2.77,p+Y*(4.98+t*.72)+f*.81+X*2.77,.024,fire);
  for(int k=0;k<4;k++)sheet(p+Y*(8.6+k*5.1)-f*1.5,X*s,Y,14,5.12,home,white,2);
  finish();
 }
 for(int i=0;i<6;i++){
  float z=12.66f-4.7f*i,h=6.37f+.87f*(i%3);
  for(int k=0;k<4;k++)wire({-5.48f,h+.31f*k,z+.32f*k},{5.48f,h+.43f*k,z-1.42f},.56+.34*(k%2),k==0?.058:.022,Tech28::Steel,coal);
  if(i==1||i==4){
   block({0,9.49f,z},X,Y,Z,11.25,.55,2.13,steel,white,.047);
   for(int k=0;k<14;k++)rod({-5.2f+.8f*k,9.7f,z+1},{-5.2f+.8f*k,10.67f,z+1},.032,Tech28::Steel,coal);
   rod({-5.4f,10.67f,z+1},{5.4f,10.67f,z+1},.046,Tech28::Steel,brass);
   strip({-4.5f,9.18f,z+1},{4.5f,9.18f,z+1},.037,ice);
  }finish();batches[nb-1].overhang=true;
 }
}
void build(int z){
 if(z==1){market();return;}
 if(z==0){
  for(int s:{-1,1})for(int i=0;i<3;i++){
   V u=Z*s,f=X*(-s),p={s*4.79f,.319f,9.6f-i*8.27f};
   sheet(p+f*.32,u,-f,1.69,2.91,rug,white);
   for(int t:{-1,1}){
    V a=p+u*(1.39*t);
    tube(a,a+Y*3.41,.054,.042,Tech28::Steel,brass,9);
    sheet(a+Y*2.23f+f*.086f,u,Y,.53,2.04,rug,white);
    strip(a+Y*1.02,a+Y*.36,.018,fire);
    rod(a+Y*2.91,a+Y*2.91-f*1.2,.043,Tech28::Steel,brass);
   }
   V b=p+u*3.42-Y*.016;
   block(b+Y*.67,u,Y,f,1.65,1.32,1.07,steel,coal,.07);
   sheet(b+Y*.67+f*.551,u,Y,1.54,1.23,hvac,white);
   for(int t=0;t<3;t++)tube(b+Y*1.32+u*(t*.42-.53),b+Y*(1.9+.27*t)+u*(t*.42-.53),.09,.072,Tech28::Steel,brass,9);
   finish();
  }return;
 }
 bool primus=z==8||z==11;
 if(!primus&&z!=2&&z!=9&&z!=13&&z!=14)return;
 V accent=primus?(z==8?ice:fire):z==2?V{.18,1.54,.87}:plum;
 for(int s:{-1,1})for(int i=0;i<4;i++){
  V u=Z*s,f=X*(-s),p={s*(z==2?7.66f:9.32f),.31f,11.f-6.2f*i};float h=primus?8.2f:4.13f+1.28f*(i%3);
  block(p+Y*h*.5,u,Y,f,3.56,h,1.37,6227,primus?V{.79,.89,1}:white,.13);
  block(p+Y*(h-.55f)+f*.67f,u,Y,f,3.62,.50f,.23f,6224,white,.04);
  sheet(p+Y*1.92+f*.697,u,Y,3.21,3.59,hvac,white);
  if(primus)emblem(p+Y*5.76+f*.72,u,Y,1.12,accent);
  for(int k:{-1,1})strip(p+u*(k*1.56)+f*.74+Y*.36,p+u*(k*1.56)+f*.74+Y*(h-.33),.036,accent);
  finish();
 }
}
void steam(int z){
 if(z!=1&&z!=13&&z!=9)return;
 for(int s:{1,-1})for(int i=0;i<3;i++)for(int k=0;k<5;k++){
  V p={s*(z==1?3.87f:6.59f),1.17f,8.85f-i*8.55f+.11f*k};sheet(p,X,Y,1.37,1.93,6210,s>0?ice:fire);
 }
}
}
