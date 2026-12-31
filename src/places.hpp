// Lathed, smooth surfaces shared by shelters, tools and articulated characters.
void taper(V a,V b,float x,float z,float x1,float z1,int m,V color,int n=16,V ref=X){
 V f=norm(b-a);if(fabsf(dot(f,ref))>.95)ref=Z;
 V right=norm(ref-f*dot(f,ref)),back=cross(right,f);
 float dy=mx(.0001,len(b-a));
 auto edge=[&](int i,bool top){
  float t=TAU*i/n,ca=cosf(t),sa=sinf(t);
  V dir=right*(ca*(z+z1))+back*(sa*(x+x1));
  V normal=norm(norm(dir)+f*((x-x1)*ca*ca+(z-z1)*sa*sa)/dy);
  V p=top?b+right*(ca*x1)+back*(sa*z1):a+right*(ca*x)+back*(sa*z);
  vertex(p,normal,color,float(i)/n*mx(1,3*(x+x1)),top?dy:0,m);
 };
 for(int i=0;i<n;i++){
  edge(i,0);edge(i,1);edge(i+1,1);edge(i,0);edge(i+1,1);edge(i+1,0);
 }
}
void oval(V p,V dim,int m,V col,V axis=X,int n=12,int rows=8){
 V back=cross(axis,Y);
 constexpr int segments=48; n=std::clamp(n,3,segments);rows=std::max(2,rows);
 Vertex prev[segments+1],now[segments+1];
 for(int j=0;j<=rows;j++){
  float b=PI*(float(j)/rows-.5f),y=sinf(b),r=cosf(b);
  for(int i=0;i<=n;i++){
   float a=i*TAU/n;V z=axis*cosf(a),w=back*sinf(a);
   V v=p+z*(r*dim.x)+w*(r*dim.z)+Y*(y*dim.y);
   V normal=norm(z*(r/dim.x)+w*(r/dim.z)+Y*(y/dim.y));
   now[i]={v,normal,col,float(i)/n,float(j)/rows,float(m)};
   if(i&&j)for(Vertex vtx:{prev[i-1],now[i-1],now[i],prev[i-1],now[i],prev[i]})verts[nv++]=vtx;
  }
  memcpy(prev,now,sizeof(Vertex)*(n+1));
 }
}
void lampion(V p,float s,V color){
 // Retrofitted ceramic lamp: amber ritual light at the Oba, colder LED
 // in industrial districts. The heat source is an inset powered tube.
 if(zone==0||zone==1||zone==3||zone>=4){
  V glow28=zone==0||zone==3?mix(Tech28::amber28,color*.48f,.45f):zone==8||zone==11?V{.62f,.31f,1.05f}:V{.38f,1.02f,1.19f};
  V x=X*s,y=Y*s,z=Z*s;
  Tech28::block(p+Y*.194f*s,X,Y,Z,.31f*s,.10f*s,.27f*s,Tech28::Steel,Tech28::gun,.015f*s);
  Tech28::block(p-Y*.194f*s,X,Y,Z,.31f*s,.10f*s,.27f*s,Tech28::Ceramic,Tech28::shell,.013f*s);
  Tech28::block(p,X,Y,Z,.213f*s,.31f*s,.213f*s,Tech28::Display,glow28,.009f*s);
  for(int a:{-1,1})for(int b:{-1,1}){
   V q=p+X*(a*.135f*s)+Z*(b*.112f*s);
   Tech28::block(q,X,Y,Z,.024f*s,.34f*s,.024f*s,Tech28::Steel,Tech28::gun,.003f*s);
  }
  Tech28::strip(p+Y*.258f*s,p+Y*.316f*s,.038f*s,glow28*.68f);
  return;
 }
 // Ribbed brass oil lantern with an amber paper core.
 V brass={1.38,1.19,.79};
 oval(p,V{.151,.226,.151}*s,14,color,X,15);
 for(int k:{-1,1}){
  V a=p+Y*(k*s*.143),b=p+Y*(k*s*.234);
  taper(a,b,.153*s,.153*s,.064*s,.064*s,54,brass,12);
  tube(b,b+Y*(s*k*.039),s*.064,s*.044,54,brass,10);
  tube(a,a-Y*(k*.021*s),.155*s,.155*s,2,white,12);
 }
 for(int i=0;i<6;i++){
  V q=flat(i*TAU/6)*s;
  tube(p+q*.15-Y*(s*.142),p+q*.159,.011*s,.014*s,54,brass,5);
  tube(p+q*.159,p+q*.15+Y*(s*.142),.014*s,.009*s,54,brass,5);
 }
 V base=p-Y*(s*.272);
 tube(base,base-Y*(s*.083),.017*s,.012*s,54,brass,7);
 tube(base-Y*(s*.081),base-Y*(s*.212),.024*s,.048*s,52,white,8);
}
#include "verandah.hpp"
void cord(V a,V b,float slack,int count,bool flags){
 V prev=a;
 for(int i=1;i<=count;i++){
  float t=float(i)/count;
  V p=mix(a,b,t)-Y*(4*t*(1-t)*slack);
  rod(prev,p,.012,2,slate);
  if(flags&&i%3){
   V col=i%2?V{.92,.72,.59}:V{.29,.73,.92};
   V lo=Y*R(.4,.82)-Z*.07f;
   auto cloth=[&](V q,float a,float b){vertex(q,Z,col,a,b,6206);};
   cloth(prev,0,1);cloth(p,1,1);cloth(p-lo,1,0);cloth(prev,0,1);cloth(p-lo,1,0);cloth(prev-lo,0,0);
  }
  if(i%3==0)lampion(p-Y*.18,.79,{3.65,1.04,.15});
  prev=p;
 }
}
void spire(V p,float h,float w,int k){
 // Keep deterministic RNG consumption from V28, preserving subsequent scenery placement.
 for(int j:{-1,1})for(float y=2;y<h-.4;y+=1.29f){if(rnd()<.3)continue;R(.65,1.57);R(.07,.19);R(.31,1.77);}
 Tech29::skyline(p,h,w,k);finish();
}
void tent(V p,float r,V tone){
 p=p+Y*.2;
 for(int j=0;j<7;j++){
  float y=j*.31;
  taper(p+Y*y,p+Y*(y+.306),r,r,r,r,j<5?Tech28::Ceramic:Tech28::Textile,j<5?Tech28::shell*tone*1.5f:Tech28::carbon,48);
  taper(p+Y*y,p+Y*(y+.027),r+.026,r+.026,r+.026,r+.026,Tech28::Steel,Tech28::gun,48);
 }
 V q=p+Y*2.16;
 for(int i=0;i<10;i++){
  float a=r*(1-.081*i),b=r*(1-.081*(i+1));
  taper(q+Y*(i*.118),q+Y*((i+1)*.118),a+.053,a+.053,b+.058,b+.058,i==1||i==8?52:Tech28::Textile,i==1||i==8?white:Tech28::shell*tone*1.3f,48);
 }
 for(int i=0;i<24;i++){
  V axis=flat(i*TAU/24);
  rod(q+axis*(r+.067),q+axis*(r*.189)+Y*1.19,.026,Tech28::Steel,Tech28::gun);
  rod(p+axis*(r+.034),q+axis*(r+.05),.026,2,white);
  if(i%4==0)rod(p+axis*r*1.24,q+axis*(r+.047),.014,2,rust);
 }
 taper(q+Y*1.15,q+Y*1.34,.56,.56,.57,.57,Tech28::Steel,Tech28::gun,32);
 tube(q+Y*1.3,q+Y*2.3,.08,.075,1,rust);
 pennant(q+Y*2.29+X*.52,1,1.12);
 float d=p.x>0?1:-1;
 V a=p-X*(d*r);
 box(a+Y, {.13,2.04,1.14},2,rust,.04);
 for(int j:{-1,1}){
  V post=a-X*(d*.096)+Z*(j*.483);
  tube(post,post+Y*2.17,.056,.061,2,gold,10);
  for(float y:{.2f,.48f,1.76f,2.06f})taper(post+Y*y,post+Y*(y+.044),.072,.072,.074,.074,1,gold,12);
 }
 V lintel=a+Y*2.056-X*(d*.09);
 oriented(lintel,X*.091,Y*.083,Z*.77,2,white,.032);
 for(int j=-3;j<=3;j++){
  V boss=lintel+Z*(j*.18)-X*(d*.097);
  oriented(boss,X*.014,(Y+Z)*.046,(Y-Z)*.046,1,gold,.007);
 }
 // The drum insignia above each door is cut from the same hide as the son's.
 V f=-X*d,side=Z*d,roundel=lintel+Y*.289+f*.851;
 auto edge=[&](float h){return side*cosf(h)+Y*sinf(h);};
 auto point=[&](float h,float s){vertex(roundel+edge(h)*(.307*s),f,white,.5+.53*s*cosf(h),.5-.53*s*sinf(h),55);};
 for(int i=0;i<24;i++){
  float a=i*TAU/24,b=(i+1)*TAU/24;
  point(0,0);point(a,1);point(b,1);
  tube(roundel+edge(a)*.31,roundel+edge(b)*.31,.028,.028,54,white,5);
  if(i%3==0)tube(roundel+edge(a)*.33,roundel+edge(a)*.265+f*.014,.014,.014,38,{.27,.118,.038},5);
 }
 tube(lintel+Y*.157,roundel-f*.062,.068,.043,2,white,8);
 for(int s:{-1,1}){
  V start=lintel+side*(s*.534)+f*.089;
  for(int i=0;i<6;i++){
   V q=start+side*(s*(i*.043-.079));
   float drop=.732+.563*sq(cosf(i*2.43));
   for(int j=0;j<6;j++){
    auto fold=[&](float u,float v){
     float w=(j+v)/6.f;
     return q+side*(u*.063+w*w*(.073*s+.055*sinf(i*4.29)))+f*(.047*w+.048*sinf(w*8+.7*i+u)) -Y*(drop*w);
    };
    quad(fold(0,0),fold(1,0),fold(1,1),fold(0,1),i%3==0?43:i%2?52:44,i%3==0?V{1.49,1.15,.62}:i%2?white:V{.043,.189,.201},2,f);
   }
  }
 }
 // Draped woven door. Taper towards an off-centre slit.
 box(a+Y-X*(d*.08),{.02,1.79,.81},30,{.04,.018,.01},.01);
 auto screen=[&](float u,float v){
  float off=.031*cosf(25*u+v*1.5)+.016*sinf(12*u+v*2);
  vertex(a+Y*(1.953-1.836*v+.023*sinf(u*20)*v)+f*(.147+off)+side*((u-.5)*.811),norm(f+side*(.56*sinf(25*u+v*1.5))),white,u,v,52);
 };
 for(int i=0;i<20;i++)for(int j=0;j<8;j++){
  float u=i*.05,v=j*.125;
  screen(u,v);screen(u+.05,v);screen(u,v+.125);screen(u+.05,v);screen(u+.05,v+.125);screen(u,v+.125);
 }
 screenHouse(a,f,side,tone);
 Tech28::dwelling(p,r,f,side); // Original electromechanical retrofit on the nomad dwelling. The copper
 // braid is an actual conduit between ceramic power node and door receiver.
 V panel=a+side*.88f+Y*.91f+f*.12f;
 oriented(panel,f*.091f,side*.179f,Y*.245f,39,V{.11,.19,.21},.023f);
 oriented(panel+f*.102f,side*.132f,Y*.177f,f*.011f,47,V{.038,.058,.067},.012f);
 rune(panel+f*.119f+Y*.073f,side*.047f,Y*.063f,1,33,V{.035,1.02,.89},.005f);
 for(int j=0;j<3;j++)rod(panel+f*.118f+side*(j*.06f-.06f)-Y*.117f,panel+f*.118f+side*(j*.06f-.06f)-Y*.079f,.008f,33,V{.08,.67,.74});
 V top=panel+Y*.25f;
 tube(top,top+Y*.56f,.022f,.022f,38,V{.09,.076,.062},8);
 tube(top+Y*.56f,lintel+side*.64f+f*.11f,.022f,.022f,38,V{.09,.076,.062},8);
 oriented(lintel+side*.64f+f*.11f,side*.106f,Y*.045f,f*.045f,39,V{.16,.24,.25},.009f);
 rod(lintel+side*.545f+f*.16f,lintel+side*.72f+f*.16f,.008f,33,V{.035,.82,.77});

 finish();
}
void bazaar(V p,int s,int id){
 V color=id%2?V{.039,.34,.325}:V{.706,.076,.033};
 for(int i:{-1,1})for(int j:{-1,1}){
  V a=p+X*(i*1.34)+Z*(j*1.91);
  tube(a,a+Y*3.48,.069,.068,Tech28::Steel,Tech28::gun);
  lampion(a+Y*2.67,.88,{3.4,1.1,.22});
 }
 Tech29::roof(p,s,id);
 box(p+Y*.64,{2.23,1.23,3.6},Tech28::Steel,Tech28::gun,.062);
 box(p+Y*1.24,{2.54,.15,3.85},Tech28::Ceramic,Tech28::shell,.036);
 for(int k=0;k<3;k++){
  V x=p+Z*(k*1.17-1.17)-X*(s*.68)+Y*1.36;
  box(x,{.76,.13,1.04},Tech29::Armor,Tech29::graphite);
  for(int i=0;i<15;i++){
   V q=x+X*R(-.32,.32)+Z*R(-.4,.4)+Y*R(.095,.28);
   if(id%5==0)oval(q,{.12,.114,.104},30,k==0?V{.58,.083,.014}:k==1?V{.76,.338,.053}:V{.17,.352,.076},X,7,4);
  }
  if(id%5!=0)Tech29::inventory(x+Y*.15f,Z*float(s),Y,-X*float(s),id%4);
 }
 Tech28::marketKit(p,s,id);
 finish();
}
V eren={1.38,.315,4.65},kai={1.78,.318,1.94},cog={-2.17,.307,10.27},exitPoint={0,.32,-8.48},ash={.1,.325,4.17};
void settlement(){
 bool camp=zone==0;
 if(camp){
  box({0,-.09,2},{21,.763,30},35,white,.12);
  for(int i=0;i<130;i++){
   float z=R(-11,14),x=R(-9.7,9.7);if(fabsf(x)<2.74&&rnd()<.82)continue;
   for(int j=0;j<10;j++)tuft({x+R(-.6,.6),.27f,z+R(-.7,.7)},R(.08,.39),9);
   rock({x,.241f,z},{R(.041,.34),R(.076,.25),R(.075,.29)},slate,5,2);
  }
  for(int i=0;i<20;i++){
   V p=ash+flat(i*TAU/20)*.82;
   rock(p-Y*.13,{.2f,R(.19,.33),.21f},slate,6,2);
   V t=flat(i*1.73);
   tube(ash+t*.52,ash-t*.23+Y*R(.08,.32),.062,.049,2,dark,6);
  }
  oval(ash,{.69,.055,.65},33,{1.25,.211,.026});
  finish();
 }else{
  for(int i=0;i<64;i++)spire(flat(TAU*i/64)*R(16,39),R(12,48),R(1.12,3.44),i);
  V p=kai+Z*1.03;
  Tech29::block(p+Y*.42f,X,Y,Z,.63f,.83f,.47f,Tech29::Armor,Tech29::graphite,.055f);
  Tech29::block(p+Y*.82f,X,Y,Z,1.52f,.11f,1.24f,Tech29::Facade,Tech29::offwhite,.035f);
  for(int s:{-1}){
   V q=p+Y*.88+Z*(s*.381);
   taper(q,q+Y*.152,.073,.073,.094,.094,1,gold);
   oval(q+Y*.149,{.089,.01,.089},s==1?30:1,s==1?V{.076,.025,.006}:rust);
  }
 }
 for(int j:{-1,1}){
  float s=float(j);
  if(camp)for(int i=0;i<3;i++)tent({s*7.77f,0,9.6f-8.27f*i},2.8f,i%2?V{.54,.357,.212}:V{.68,.586,.434});
  else continue;
  for(int i=0;i<3;i++){
   maple({s*(camp?6.6f:8.27f),0,5.61f-8.25f*i},camp?7.28:5.65,camp?V{.76,.198,.033}:V{.35,.125,.165});
   V p={s*4.25f,.29f,6.48f-7.82f*i};
   tube(p,p+Y*4.92,.095,.058,camp?2:Tech28::Steel,camp?white:Tech28::gun);
   for(float h:{.34f,1.04f,2.73f,3.21f,4.78f})tube(p+Y*h,p+Y*(h+.086),.119,.109,54,white,10);
   tube(p+Y*3.19,p+Y*3.19-X*(s*.39),.045,.036,2,white,9);
   tube(p+Y*3.19-X*(s*.24),p+Y*2.89-X*(s*.24),.012,.012,54,white,7);
   lampion(p+Y*2.7-X*(s*.24),1.03,{4,1.2,.23});
   if(j==1&&camp)cord(p+Y*4.89,p+Y*4.89-X*8.5,.97,16,true);
  }
  V p=exitPoint+X*(s*2.39);
  tube(p,p+Y*4.11,.19,.15,2,white);
  if(camp)pennant(p+Y*3.86+X*(s*.62),1.07,2.61);
  lampion(p+Y*3.23-X*(s*.39),1.24,{3.7,1.43,.18});
 }
 if(camp)rod(exitPoint+V{-3.42,4,0},exitPoint+V{3.42,4,0},.124,2,white);
 if(camp){range();Tech28::walkLines(-9,14,.318f,3.13f,Tech28::cyan*.69f);}
 finish();
}
