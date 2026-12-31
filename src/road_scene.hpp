// The pool, ridge, underground ward, deep archive, plaza, foundry, camp and integration annex.
namespace District {
const V brass={.90,.76,.54},porphyry={.175,.091,.258},onyx={.064,.068,.128},ivory={.988,.875,.791};
const V mint={.051,2.36,1.833},lilac={1.75,.425,3.68};
void loop(V p,V a,V b,float radius,float thickness,int m,V c,int n=48,int skip=0){
 V prev=p+a*radius;
 for(int j=1;j<=n;j++){
  float t=TAU*j/n; V next=p+(a*cosf(t)+b*sinf(t))*radius;
  if(!skip||j%skip)rod(prev,next,thickness,m,c);
  prev=next;
 }
}
void pier(V p,float h,float r,V glow){
 if(zone==8||zone==11){
  // Angular load-bearing stacks with insulated vertical service slots, not historical columns.
  Tech29::block(p+Y*(h*.5f),X,Y,Z,r*1.68f,h,r*1.68f,Tech29::Facade,Tech29::offwhite,.07f);
  for(int k:{-1,1}){
   V f=Z*float(k);
   Tech29::block(p+Y*(h*.53f)+f*(r*.86f),X,Y,f,r*.92f,h*.76f,.085f,Tech28::Vent,Tech29::graphite,.012f);
   Tech28::strip(p+Y*(h*.16f)+f*(r*.93f),p+Y*(h*.88f)+f*(r*.93f),.018f,glow*.38f);
  }
  for(float y:{h*.075f,h*.84f,h*.96f})Tech29::block(p+Y*y,X,Y,Z,r*1.98f,.19f,r*1.98f,Tech29::Armor,Tech29::graphite,.04f);
  Tech29::block(p+Y*(h+.38f),X,Y,Z,r*.93f,.76f,r*.93f,Tech29::Armor,Tech29::graphite,.048f);
  Tech29::inset(p+Y*(h+.38f)+Z*(r*.48f),X,Y,Z,r*.70f,.19f,glow);
  return;
 }
 tube(p,p+Y*h,r,r*.68,Tech28::Concrete,Tech28::shell,16);
 for(float f:{.035f,.095f,.847f,.94f,.992f}){
  float k=r*(1.3f-.31f*f);
  tube(p+Y*(h*f),p+Y*(h*f+.146),k,k,1,brass,20);
 }
 for(int i=0;i<8;i++){
  V f=flat(i*PI/4);rod(p+f*r+Y*(h*.145),p+f*r*.758+Y*(h*.848),.035,1,brass);
 }
 tube(p+Y*h,p+Y*(h+1.4),r*.77,.021,1,brass,12);
 oval(p+Y*(h+1.35),{.093,.16,.093},33,glow,X,8,5);
}
void line(V p,float w,float h,V col){
 box(p,{w,h,.041},33,col,0);
}
void tower(V p,float r,float h,bool temple){
 const V col=temple?lilac:amber;
 if(zone==8||zone==11){
  // Data-priest transmission facilities: stacked monolith and server fins.
  Tech29::block(p+Y*(h*.46f),X,Y,Z,r*1.78f,h*.92f,r*1.68f,Tech29::Facade,Tech29::offwhite,.22f);
  Tech29::block(p+Y*(h*1.015f),X,Y,Z,r*1.26f,h*.19f,r*1.29f,Tech29::Armor,Tech29::graphite,.19f);
  for(int s:{-1,1}){
   V f=Z*float(s);
   Tech29::block(p+Y*(h*.46f)+f*r*.85f,X,Y,f,r*1.40f,h*.79f,.10f,Tech29::SmartGlass,Tech29::offwhite,.01f);
   for(int j:{-1,1}){
    V q=p+X*(j*r*.78f)+f*r*.92f+Y*(h*.46f);
    Tech29::block(q,X,Y,f,r*.14f,h*.87f,.30f,Tech28::Vent,Tech29::graphite,.018f);
    Tech28::strip(q-Y*(h*.36f)+f*.18f,q+Y*(h*.36f)+f*.18f,.037f,col*.51f);
   }
   for(int j=1;j<6;j++)Tech29::block(p+Y*(h*j/6.f)+f*r*.94f,X,Y,f,r*1.46f,.14f,.15f,Tech28::Steel,Tech29::graphite,.01f);
  }
  Tech29::block(p+Y*(h*1.19f),X,Y,Z,r*.56f,h*.20f,r*.56f,Tech29::Armor,Tech29::graphite,.075f);
  Tech28::strip(p+Y*(h*1.29f),p+Y*(h*1.29f+1.05f),.065f,col);
  finish();return;
 }
 tube(p,p+Y*h,r,r*.916,Tech28::Concrete,Tech28::shell,24);
 for(int j=0;j<24;j++){
  V f=flat(j*TAU/24);
  V start=p+f*r,end=p+f*(r*.925)+Y*h;
  tube(start,end,r*.056,r*.042,1,brass,8);
  V left=p+flat((j+.5)*TAU/24)*r;
  for(int k=0;k<6;k++){
   float t=k/6.f;
   V v=left+(Y*h-(left-p)*.08)*t;
   rod(v+Y*.83,v+Y*(h/6-.42),r*.018,33,col*(.27+.28*(k%2)));
  }
 }
 for(int i=0;i<=6;i++){
  float s=i/6.f,w=r*(1.09-.083*s);
  tube(p+Y*(h*s),p+Y*(h*s+.25),w,w*.991,1,brass,32);
  tube(p+Y*(h*s+.31),p+Y*(h*s+.363),w,w,33,col*.43,32);
 }
 V a=p+Y*h;
 if(temple){
  oval(a,{r*.992f,r*.974f,r*.992f},Tech28::Concrete,Tech28::shell,X,32,18);
  for(int j=0;j<16;j++){
   V f=flat(TAU*j/16);
   for(int i=0;i<12;i++){
    float x=i*PI/24,y=(i+1)*PI/24;
    rod(a+(f*cosf(x)+Y*sinf(x))*r,a+(f*cosf(y)+Y*sinf(y))*r,.072,1,brass);
   }
  }
  a=a+Y*r;
 }else{
  tube(a,a+Y*3,r*.85,r*.62,1,brass,12);a=a+Y*3;
 }
 tube(a,a+Y*5,.49,.031,1,brass);
 loop(a+Y*2.5,X,Y,1.47,.069,33,col);
 finish();
}
void luxora(){
 sun=norm({-.58,.73,-.48});
 paving(-8.96,8.96,-12.5,14,14,21);
 for(int s:{-1,1}){
  for(float n:{1.78f,1.88f,7.86f})box({s*n,.35,1},{.034,.019,25},1,brass,.003);
  for(int k=0;k<6;k++){
   V p={s*9.f,.1f,13.f-4.85f*k};
   pier(p,8.15,.58,lilac);
   if(k==5)continue;
   V center=p-Z*2.425+Y*4.38;
   if(zone==8||zone==11){
    V a=center-Z*2.4f,b=center+Z*2.4f;
    V u=center-Z*1.58f+Y*1.88f,v=center+Z*1.58f+Y*1.88f;
    for(auto e:{std::pair<V,V>{a,u},{u,v},{v,b}}){
     V d=norm(e.second-e.first),n=norm(cross(X,d));
     Tech29::block((e.first+e.second)*.5f,X,d,n,.36f,len(e.second-e.first),.24f,Tech29::Armor,Tech29::graphite,.04f);
     Tech28::strip(e.first-X*.19f,e.second-X*.19f,.017f,lilac*.46f);
    }
   }else for(int j=0;j<18;j++){
    float a=j*PI/18,b=(j+1)*PI/18;
    rod(center+(Z*cosf(a)+Y*sinf(a))*2.4,center+(Z*cosf(b)+Y*sinf(b))*2.4,.17,Tech28::Steel,Tech28::gun);
   }
   lampion(center+Y*1.75,1.52,lilac);
   box(p+X*(s*.58)+Y*.45-Z*2.4,{.68,1,5},Tech28::Ceramic,Tech28::shell);
  }
  for(int j=0;j<9;j++)spire({s*R(15,29),-.64f,17-j*4.f},R(7,26),R(.95,2.13),j);
 }
 tower({-8.82,0,-17.3},4.6,11.57,true);tower({8.82,0,-17.3},3.6,22,false);
 for(int j=0;j<30;j++)spire({R(-42,42),-2,R(-56,-32)},R(7,31),R(.8,2.6),j);
 box({0,7.9,-15},{18,.92,3.6},Tech28::Ceramic,Tech28::shell,.14);
 for(int s:{-1,1}){
  for(float h:{7.45f,7.62f,8.26f,9.44f})box({0,h,-15+s*1.83f},{18,.083,.12},1,brass);
  for(int j=-15;j<=15;j++)box({j*.55f,8.88f,-15+s*1.83f},{.047,1.09,.084},1,brass,.004);
  box({s*6.69f,3.76f,-12.79f},{8.2,7.5,1.15},Tech28::Concrete,Tech28::shell,.027);
  for(int j=0;j<5;j++){
   V p={s*(3.f+j*1.48f),0,-12.04f};pier(p,6.91,.317,amber);
   if(j<4)rune(p+X*(s*.73)+Y*3.88,X*.71,Y*1.26,j,33,amber*.56,.025);
  }
 }
 for(int s:{-1,1})for(int j=0;j<4;j++){
  V a={s*(3.58f+.18f*j),.344f,0};
  for(int k=0;k<10;k++){
   V q=a+Z*(11-k*2.42);rod(q,q-X*(s*.98)+Z*.936,.018,1,brass);
   rod(q-X*(s*.98)+Z*.936,q+Z*1.87,.018,1,brass);
  }
 }
 for(float f:{1.74f,2.52f,2.65f})loop({0,.36,-3},X,Z,f,.027,1,brass,72);
 for(int k=0;k<16;k++){V d=flat(k*TAU/16);rune(d*2.131+V{0,.361,-3},cross(d,Y)*.33,d*.318,k,1,brass,.018);}
 if(zone==8){
  // Fortified original Primus checkpoint: layered steel, geometric brass, low service channels.
  V dark={.047,.061,.079}, panel={.14,.128,.145}, warning={2.8,.41,.13};
  for(int side:{-1,1}){
   float x=side*3.64f;
   box({x,1.37,3.3},{4.12,2.12,.52},Tech28::Steel,Tech28::gun,.032);
   box({side*7.99f,1.37,3.3},{1.02,2.12,.56},Tech28::Steel,Tech28::gun,.03);
   for(float j:{.57f,2.20f,2.42f})box({x,j,3.61},{4.12,.065,.084},1,brass,.009);
   for(int j=0;j<6;j++){
    float u=side*(1.86f+j*.64f);
    box({u,1.38,3.62},{.56,1.32,.085},Tech28::Steel,Tech28::gun,.016);
    box({u,1.9,3.69},{.36,.026,.03},33,lilac*.23f);
    for(float h:{.86f,1.91f})oval({u-side*.23f,h,3.70},{.035,.035,.017},1,brass,X,8,4);
    if(j%2==0)rune({u,1.4,3.684},X*.26,Y*.46,j+2,33,lilac*.38f,.018);
   }
   for(float u:{1.61f,5.65f,7.57f}){
    V p={side*u,.32,3.3};pier(p,3.14f,.235f,warning);
    box(p+Y*2.65,{.47,.46,.72},Tech28::Steel,Tech28::gun,.025);
    box(p+Y*2.7+Z*.375,{.28,.16,.03},33,warning*.53f);
   }
   // Vaulted security crown and slotted industrial service door.
   box({side*6.63f,2.10,3.3},{1.68,.25,.81},Tech28::Steel,Tech28::gun,.03);
   box({side*6.63f,2.25,3.7},{1.50,.065,.055},33,side<0?mint*.66f:amber*.75f);
   box({side*6.63f,.35,3.3},{1.54,.09,.94},Tech28::Steel,Tech28::gun,.014);
   for(int j=0;j<7;j++)box({side*6.63f,.41,2.93f+j*.125f},{1.42,.025,.033},1,brass*.69f);
   V station={side<0?-6.65f:6.65f,.323,4.65};
   box(station+X*(side*.78f)+Y*.60,{.42,1.2,.54},Tech28::Steel,Tech28::gun,.025);
   box(station+X*(side*.78f)+Y*.92+Z*.283,{.27,.28,.038},33,side<0?mint*.48f:amber*.6f);
   for(float zz:{.85f,-3.45f}){
    V b={side*4.05f,.32,zz};
    box(b+Y*.56,{1.27,1.12,1.13},Tech28::Steel,Tech28::gun,.04);
    box(b+Y*1.13,{1.35,.12,1.19},1,brass*.72f,.025);
    for(int k=0;k<4;k++)box(b+Y*(.24f+.21f*k)+Z*.57,{1.06,.052,.063},1,dark);
   }
  }
  box({0,3.26,3.3},{3.81,.42,.86},Tech28::Ceramic,Tech28::shell,.05);
  box({0,3.26,3.746},{3.18,.13,.044},33,lilac*.68f);
  loop({0,3.87,3.37},X,Y,.51,.045,1,brass,36);
  rune({0,3.87,3.42},X*.58,Y*.71,2,33,lilac,.03);
  for(int j=-3;j<=3;j++)if(j)rod({j*.53f,3.44,3.31},{j*.53f,3.78,3.31},.027,1,brass);
  // Identity terminal, its recessed display, and etched cables in paving.
  V desk={2.45,.32,4.43};
  box(desk+Y*.61,{.59,1.22,.52},Tech28::Ceramic,Tech28::shell,.046);
  box(desk+Y*1.1+Z*.28,{.43,.35,.055},33,mint*.48f);
  rune(desk+Y*1.1+Z*.318,X*.25,Y*.25,4,33,amber*.66f,.012);
  for(int j=0;j<6;j++)box({1.0f+j*.21f,.357,4.5},{.10,.028,.38},33,lilac*.17f);
 }
 if(zone==11){
  // A shaded colonnade surrounds the upper chamber. Its windows face the city.
  for(int j=0;j<=7;j++){
   float z=-12.65f+3.69f*j;
   for(int side:{-1,1}){
    V base={side*9.f,.3,z};
    tube(base+Y*7.76,base+Y*10-X*(side*8.88),.14,.07,1,brass,10);
    box(base+Y*8.86-X*(side*4.5f),{9.17,.28,3.13},Tech28::Concrete,Tech28::shell,.01);
    if(j<7)box(base+Y*2.04+Z*1.79,{.17,4.21,3.61},Tech28::Concrete,Tech28::shell);
   }
  }
  for(int i=0;i<3;i++)loop({0,6.13,-.4},X,Z,2.78+i*.52,.049,i==1?33:1,i==1?mint:brass,72);
  for(float s:{-1.f,1.f})for(int j=0;j<7;j++){
   V v={s*(1.23f+j*1.12f),.35,-12.03};
   rod(v,v+Y*8.51,.069,1,brass);
   rod(v+Y*4.12,v+Y*6.73,.12,33,mint*.6);
  }
  for(V p:{V{2.71,.32,-3.1},V{4.83,.32,3.9}}){
   tube(p,p+Y,.625,.321,Tech28::Concrete,Tech28::shell,18);
   tube(p+Y*.91,p+Y*1.11,.48,.53,1,brass,18);
   loop(p+Y*1.72,X,Y,.523,.044,33,mint);
  }
  for(int i=0;i<26;i++){
   float f=TAU*i/26;V p={cosf(f)*14,0,sinf(f)*17};rod(p,p+Y*16,.032,33,lilac*.64);
  }
 }
 finish();
}
void valley(){
 bool pool=zone==4,night=zone==10;
 sun=norm(night?V{.44,.31,-.9}:V{-.41,.72,-.71});
 quad({-120,.291,-120},{-120,.291,120},{120,.291,120},{120,.291,-120},35,slate,1,Y);
 for(int i=0;i<72;i++){
  float a=i*2.4;V p={cosf(a)*R(17,42),-.44f,sinf(a)*R(19,43)};
  rock(p,{R(2,8),R(2,zone==5?5:13),R(3,7)},slate,8,5);
  if(i%4==0)finish();
 }
 for(int i=0;i<42;i++){
  float x=i%2?-1:1;V p={x*R(9.78,15),0,R(-15,15)};
  if(!night&&i%7==0)maple(p,R(4,8),{.747,.251,.028});
  else if(i%3==0)pine(p,R(5,10));
  rock(p,{R(.63,1.33),R(.46,1.57),R(.87,1.45)},dark,9,5);
 }
 for(int i=0;i<1800;i++){
  V p={R(-11,11),.297f,R(-12,15)};float r=Grove::dist(p,{0,0,-3});
  if((pool&&r<4.8)||fabsf(p.x)<1.82f||(night&&Grove::dist(p,{.4,0,1.5})<2))continue;
  if(i%5==0)rock(p,{.18,.145,.116},slate,6,3);else tuft(p,R(.125,.59),7);
  if(i%45==0)finish();
 }
 if(pool){
  V p={0,.315,-3};
  for(int j=0;j<96;j++){
   V u=flat(j*TAU/96),v=flat((j+1)*TAU/96);
   tri(p,p+v*4.74,p+u*4.74,49,amber,1,Y);
   if(j%6==0){V a=p+u*5.34;
    if(a.z<1.59){
     float h=2.47f+1.11f*cosf(j);
     tube(a,a+Y*h,.32,.197,0,dark,7);tube(a+Y*h,a+Y*(h+.189),.269,.259,1,brass);
     rune(a+Y*h*.66-u*.294,cross(u,Y)*.26,Y*.42,j,33,amber,.026);
    }
   }
  }
  for(float r:{1.52f,4.51f,4.76f})loop(p+Y*.017,X,Z,r,.027,33,amber,80);
 }
 if(night){
  V q={.4,.34,1.5};
  for(int j=0;j<18;j++){
   V a=flat(j*2.4);rock(q+a*.91,{.22,.26,.22},slate,6,3);
   rod(q+a*.76,q-a*.19+Y*.56,.094,2,rust);
  }
  for(int i=-1;i<=1;i++)tent({i*6.72f,0,-14.5f},2.58f,i?V{.23,.113,.3}:V{.49,.164,.084});
  for(int s:{-1,1}){
   V p={s*8.88f,0,-7};rod(p,p+Y*6,.088,2,slate);cord(p+Y*5.79,p+Z*14+Y*5.28,.94,23,true);
  }
 }
 if(zone==5)for(int j=0;j<2;j++){
  V q={j?5.f:-5.f,.2,-7};tube(q,q+Y*6,.19,.083,2,rust);cord(q+Y*6,q+Y*5+Z*11,1.77,24,true);
 }
 finish();
}
void station(V q,int i,V color){
 tube(q,q+Y*.98,.566,.368,Tech28::Ceramic,Tech28::shell,16);
 for(float a:{.14f,.81f,1.f})tube(q+Y*a,q+Y*(a+.061),.5,.5,1,brass,20);
 V p=q+Y*1.766;
 loop(p,X,Y,.607,.033,33,color);rune(p,X*.416,Y*.372,i,33,color,.028);
}
void interior(){
 bool deep=zone==7,foundry=zone==9;
 V col=deep?V{1.83,1.83,1.83}:foundry?amber:mint;
 sun=norm({.27,.47,-.82});paving(-9.7,9.7,-13,15,16,21);
 for(int s:{-1,1}){
  if(!deep)box({s*10.31f,5,0},{.99,13,35},Tech28::Ceramic,Tech28::shell);
  for(int j=0;j<8;j++){
   V p={s*9.1f,.28f,j*3.71f-12.6f};
   if(!deep){
    box(p+Y*4.6,{1.18,9.7,1.27},1,dark);
    for(float h:{.55f,1.01f,4.8f,6.31f})tube(p-Z*1.92+Y*h-X*(s*.61),p+Z*1.92+Y*h-X*(s*.61),.155,.155,1,brass,10);
    for(float x:{-.47f,.47f})rod(p+Z*x+Y*1.45-X*(s*.645),p+Z*x+Y*4.6-X*(s*.645),.039,33,col);
    box(p+Y*7.72-X*(s*4.49),{9.08,.51,.67},Tech28::Ceramic,Tech28::shell);box(p+Y*7.43-X*(s*3.91),{6.35,.07,.074},33,col);
   }else{
    for(int k=0;k<5;k++){
     V v=p+Z*R(-1,1)+X*(s*k*1.15);float h=R(9,26);
     box(v+Y*6,{.51f,h,.61f},31,ivory*R(.35,.89),.05);
     rod(v-Y*3,v+Y*22,.03,33,col);
     for(int row=0;row<17;row++)box(v-X*(s*.32)+Y*(row*.53f),{.04,.083f,R(.12,.61)},33,col*R(.8,1.6),0);
    }
   }
  }
  for(int k=0;k<4;k++){V p={s*(1.4f+k*.13f),.36,0};rod(p-Z*12,p+Z*13,.014,33,col*(k? .32:.82));}
  finish();
 }
 if(foundry){
  for(int side:{-1,1})for(int i=0;i<5;i++){
   V p={side*8.81f,2.9f,i*5.3f-10};
   for(float r:{.38f,1.76f})loop(p,Z,Y,r,.156,1,brass);
   for(int j=0;j<16;j++){
    V a=Z*cosf(j*PI/8)+Y*sinf(j*PI/8);
    rod(p+a*.25,p+a*1.96,.074,1,brass);
   }
  }
 }
 if(!deep){
  for(int j=0;j<35;j++){
   V p={R(-9.34,9.34),R(8.21,9.83),-15};
   tube(p,p+Z*32,.158,.158,1,dark,10);
  }
  box({0,4.1,-13.56},{21,9,1.2},Tech28::Ceramic,Tech28::shell);
  for(int i=0;i<6;i++)loop({0,3.46,-12.72},X,Y,1.26+.28*i,.069,i%2?1:33,i%2?brass:col*.73,48,6);
  rune({0,3.46,-12.48},X*1.2,Y*1.15,2,33,col,.087);
 }
 for(int j=0;j<3;j++){
  V p={j==1?4.66f:-4.66f,.323f,5-5.625f*j};
  if(deep||foundry){
   p=deep?V{j==0?-4.3f:j==1?4.29f:0,.323f,j==0?4.3f:j==1?-1.1f:-8}:V{j==1?4.3f:-4.3f,.323f,5.5f-j*6};
   station(p,j,col);
  }else{
   if(j==1)p.z=-.22;
   V back=p-Z*.42;
   for(float r:{.896f,1.f,1.12f})loop(back+Y*1.35,X,Y,r,.031,1,brass,36);
   for(int side:{-1,1}){
    V v=back+X*(side*1.04);tube(v,v+Y*3,.112,.112,Tech28::Ceramic,Tech28::shell);rod(v+Z*.13+Y*.72,v+Z*.13+Y*2.76,.032,33,col);
   }
   loop(p+Y*.014,X,Z,.792,.041,33,col);
   for(int i=0;i<3;i++)rod(back+Y*2.53+X*(.21*i),back+Y*6+X*(.34*i),.046,1,dark);
  }
 }
 finish();
}
#include "fault_scene.hpp"
#include "archive.hpp"
void build(){if(zone==19)vault();else if(zone>=13)faultScene();else if(zone==8||zone==11)luxora();else if(zone==4||zone==5||zone==10)valley();else interior();}
}
