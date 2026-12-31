// Geometry is built once. Nearby meshes and distant scenery are culled in batches.
struct Vertex {V p,n,c;float u,v,mat;};
struct Batch{int offset,num;V mid;float radius;float maxDistance=0;bool overhang=false;};
Vertex*verts;int nv,beginBatch,nb;Batch batches[8192];
constexpr int cap=3000000;
V slate={.78,.8,.81},dark={.41,.44,.46},gold={1.16,1.17,1.17},rust={.68,.66,.66};
V sun=norm({-.57,.61,-.97}),centre={0,3.91,-4.65};
#include "art50.hpp"
V pillars[3]={{-4.37,0,6.4},{4.37,0,1.3},{0,0,-7.35}};
void finish(){
 if(beginBatch>=nv)return;
 V l={1e5,1e5,1e5},h=-l;
 for(int i=beginBatch;i<nv;i++){V a=verts[i].p;l={mn(l.x,a.x),mn(l.y,a.y),mn(l.z,a.z)};h={mx(h.x,a.x),mx(h.y,a.y),mx(h.z,a.z)};}
 if(nb>=8192)fail("batch count");
 batches[nb++]={beginBatch,nv-beginBatch,(l+h)*.5f,len(h-l)*.5f+.25f};
 beginBatch=nv;
}
void vertex(V p,V n,V c,float u,float v,int m){
 if(nv>=cap)fail("scene limit");
 verts[nv++]={p,n,c,u,v,(float)m};
}
void tri(V a,V b,V c,int m,V col,float t=1,V n={}){
 V u=norm(b-a);if(!dot(n,n))n=norm(cross(u,c-a));V v=cross(n,u);
 float s=dot(u,a)*t,r=dot(v,a)*t;
 vertex(a,n,col,s,r,m);vertex(b,n,col,s+len(b-a)*t,r,m);vertex(c,n,col,dot(c,u)*t,dot(c,v)*t,m);
}
void quad(V a,V b,V c,V d,int m,V col,float t=1,V n={}){
 V u=norm(b-a);if(!dot(n,n))n=norm(cross(u,d-a));V v=cross(n,u);
 auto f=[&](V p){vertex(p,n,col,dot(p,u)*t,dot(p,v)*t,m);};
 f(a);f(b);f(c);f(a);f(c);f(d);
}
void oriented(V p,V a,V b,V c,int m,V col,float e=0){
 V ax[3]={a,b,c},unit[3]={norm(a),norm(b),norm(c)};
 e=mn(e,.93f*mn(len(a),mn(len(b),len(c))));
 float t=(m==0||m==6)?.49f:1;
 for(int i=0;i<3;i++){
  int j=(i+1)%3,k=(i+2)%3;
  V x=ax[i]-unit[i]*e,y=ax[j]-unit[j]*e;
  for(int l=-1;l<=1;l+=2){
   V q=p+ax[k]*l;
   quad(q-x-y,q+x-y,q+x+y,q-x+y,m,col,t,unit[k]*l);
   if(e>0)for(int s=-1;s<=1;s+=2){
    V r=q+y*s,w=-unit[k]*(l*e)+unit[j]*(s*e);
    quad(r-x,r+x,r+x+w,r-x+w,m,col,t,norm(unit[k]*l+unit[j]*s));
   }
  }
 }
 if(e>0)for(int i=0;i<8;i++){
  V x=unit[0]*(i&1?1:-1),y=unit[1]*(i&2?1:-1),z=unit[2]*(i&4?1:-1);
  V q=p+x*(len(a)-e)+y*(len(b)-e)+z*(len(c)-e);
  tri(q+x*e,q+y*e,q+z*e,m,col,t,norm(x+y+z));
 }
}
void box(V p,V dim,int m=0,V col=slate,float e=.025,float angle=0){
 oriented(p,flat(angle)*(.5*dim.x),Y*(.5*dim.y),flat(angle+PI/2)*(.5*dim.z),m,col,e);
}
void rod(V a,V b,float r,int m,V col){
 V y=(b-a)*.5f,x=norm(cross(y,fabsf(norm(y).y)>.98?Z:Y))*r;
 oriented((a+b)*.5f,x,y,norm(cross(x,y))*r,m,col);
}
void tube(V a,V b,float s,float t,int m,V col,int sides=8){
 V d=norm(b-a),u=norm(cross(d,fabsf(d.y)>.93?Z:Y)),v=cross(d,u);
 auto axis=[&](float h){return u*cosf(h)+v*sinf(h);};
 for(int i=0;i<sides;i++){
  V x=axis(TAU*i/sides),y=axis(TAU*(i+1)/sides);
  V n=norm((x+y)*.5f+d*((s-t)/mx(.001f,len(b-a))));
  quad(a+x*s,a+y*s,b+y*t,b+x*t,m,col,m==2?.62f:1,n);
 }
}
void rockOld(V p,V dim,V col,int n=7,int rows=3,int m=6){
 V a[20],b[20];float off=R(0,6),sl=R(-.22,.22),sz=R(-.16,.16);
 for(int j=0;j<=rows;j++){
  float f=float(j)/rows,rad=(j==0?.77f:j==rows?.34f:1.f-.3f*f);
  for(int i=0;i<n;i++){
   V w=flat(off+TAU*(i+R(-.12,.12))/n)*rad*R(.78,1.23);
   b[i]=p+V{w.x+sl*f,f+R(-.14,.14)/rows,w.z+sz*f}*dim;
  }
  if(j)for(int i=0;i<n;i++){
   int k=(i+1)%n;
   V tone=col*R(.89,1.06);
   tri(a[i],b[i],b[k],m,tone,.25);tri(a[i],b[k],a[k],m,tone,.25);
   if(j==rows)tri(b[i],p+V{sl,1.055f,sz}*dim,b[k],m,tone,.31);
  }
  memcpy(a,b,sizeof(a));
 }
}
// Rounded sedimentary shapes with stable, continuously varying normals.
void rock(V p,V dim,V color,int n=7,int rows=3,int m=6){
 if(dim.y<.15){rockOld(p,dim,color,n,rows,m);return;}
 float off=R(0,6),ax=R(.65,1.42),lean=R(-.22,.22);
 int count=n+3,levels=rows+3;
 auto pt=[&](int i,int j){
  float a=TAU*i/count,b=j*PI/levels-PI*.5f;
  float f=sinf(b),r=cosf(b);
  float k=1+.116f*sinf(a*3+off+b)*r+.053f*cosf(a*7+off+b*3)*r+.07f*sinf(9*b+a*2)*r;
  V v={cosf(a)*r,f,sinf(a)*r};
  for(float*q:{&v.x,&v.z,&v.y})*q=copysignf(powf(fabsf(*q),.69f),*q);
  v.x+=lean*f;
  return p+(v*V{1,.52f,ax}*k+Y*.475)*dim;
 };
 Vertex last[32],next[32];
 for(int j=0;j<=levels;j++){
  for(int i=0;i<count;i++){
   V a=pt(i,j),n=j==0?-Y:j==levels?Y:norm(cross(pt(i,j+1)-pt(i,j-1),pt(i+1,j)-pt(i-1,j)));
   next[i]={a,n,color*(.56f+.44f*j/levels),a.x*.32f+a.z*.22f,a.y*.31f+a.z*.18f,float(m)};
  }
  if(j)for(int i=0;i<count;i++){
   int r=(i+1)%count;
   for(Vertex a:{last[i],next[i],next[r],last[i],next[r],last[r]})verts[nv++]=a;
  }
  memcpy(last,next,count*sizeof(Vertex));
 }
}
// A cut gemstone with two asymmetric girdles.
void crystal(V p,float s,int m){
 for(int i=0;i<7;i++){
  float a=TAU*i/7,b=TAU*(i+1)/7;
  V l=p+(flat(a)*.58-Y*.23)*s,r=p+(flat(b)*.58-Y*.23)*s;
  V h=p+(flat(a+.33)*.42+Y*.57)*s,k=p+(flat(b+.33)*.42+Y*.57)*s;
  V tint=white*R(.85,1.12);
  tri(p-Y*(1.31*s),l,r,m,tint);tri(l,h,r,m,tint);tri(r,h,k,m,tint);tri(h,p+Y*(1.34*s),k,m,tint);
 }
}
void arc(float r,float w,float depth,float z,int m,V color,int seg,float gap=0,float phase=0){
 for(int i=0;i<seg;i++){
  float a=TAU*i/seg+phase+gap,b=TAU*(i+1)/seg+phase-gap;
  V x=wheel(a),y=wheel(b),org=centre+Z*z,h=Z*(depth*.5f);
  V A=org+x*(r-w*.5f),B=org+x*(r+w*.5f),C=org+y*(r+w*.5f),D=org+y*(r-w*.5f);
  V tint=color*(gap>0?R(.82,1.11):1);
  quad(A+h,B+h,C+h,D+h,m,tint,.86);
  quad(D-h,C-h,B-h,A-h,m,tint,.86);
  quad(A-h,A+h,D+h,D-h,m,tint);
  quad(C-h,C+h,B+h,B-h,m,tint);
  if(gap>0){quad(A-h,B-h,B+h,A+h,m,tint);quad(D+h,C+h,C-h,D-h,m,tint);}
 }
}
void rune(V p,V x,V y,int k,int material,V c,float width){
 auto line=[&](float a,float b,float i,float j){rod(p+x*a+y*b,p+x*i+y*j,width,material,c);};
 line(0,-1,0,1);
 if(k%3==0){line(-.62,.55,0,-.15);line(0,-.15,.62,.55);line(-.43,-.68,0,-.16);line(0,-.16,.43,-.68);}
 if(k%3==1){line(0,1,.55,.3);line(.55,.3,0,-.42);line(0,-.42,-.55,.3);line(-.55,.3,0,1);}
 if(k%3==2){line(0,.38,.55,.85);line(0,-.5,-.55,0);line(0,.38,-.55,.85);line(0,-.5,.55,0);}
}
V amber={4.8,1.72,.28};
void gate(){
 arc(3.04,.64,.60,0,0,dark,36,.006f);
 arc(3.34,.092,.65,0,1,rust,72,.002);
 arc(2.74,.13,.70,0,1,gold,72,.002);
 arc(2.65,.038,.34,0,11,amber,128);
 arc(2.45,.058,.13,.08,1,gold,100);
 arc(2.39,.017,.1,.08,11,amber,100);
 arc(3.24,.036,.632,0,1,gold,96);
 arc(2.87,.055,.668,0,1,gold,96);
 arc(3.49,.065,.17,-.14,1,gold,96,.001);
 for(int i=0;i<36;i++){
  float h=TAU*(i+.5f)/36; V a=wheel(h),b=wheel(h+PI*.5f);
  for(int s=-1;s<=1;s+=2)rune(centre+a*3.05+Z*(.312*s),b*.16,a*.133,i,26,amber,.012);
  if(i%3==1){
   oriented(centre+a*3.42,a*.205,b*.123,Z*.265,1,rust,.026);
   oriented(centre+a*3.586,a*.16,b*.047,Z*.08,1,gold,.013);
   oriented(centre+a*3.42+Z*.272,a*.064,b*.052,Z*.012,11,amber);
  }
 }
 for(int i=0;i<160;i++){
  V u=wheel(TAU*i/160);rod(centre+u*2.48+Z*.16,centre+u*(i%5?2.52:2.57)+Z*.16,.009,1,gold);
 }
 crystal(centre,1.1,12);
 for(int i=0;i<100;i++)tri(centre-Z*.13,centre-Z*.13+wheel(TAU*i/100)*2.41,centre-Z*.13+wheel(TAU*(i+1)/100)*2.41,27,white);
 box({0,.23,-4.65},{3.95,.7,1.3},0,dark,.12);
 for(int s=-1;s<=1;s+=2){
  box({s*1.46f,.69,-4.65},{.74,.65,1.17},0,slate,.055);
  box({s*1.46f,.93,-4.65},{.82,.11,1.21},1,rust);
 }
 finish();
}
void pennant(V p,float w,float h){
 for(int i=0;i<10;i++)for(int j=0;j<22;j++){
  auto pt=[&](int a,int b){
   float u=a*.1f,v=b/22.f;
   return p+V{(u-.5f)*w,-v*h+v*v*(.44f*fabsf(u-.5f)+.1f*sinf(u*124)),sinf(u*16+.9f*v)*(.034f+.05f*v)+.11f*sinf(v*8)};
  };
  auto add=[&](int a,int b){
   float u=a*.1,v=b/22.f;V n=norm(cross(pt(a,b+1)-pt(a,b),pt(a+1,b)-pt(a,b)));
   vertex(pt(a,b),n,white,u,v,5);
  };
  add(i,j);add(i+1,j);add(i+1,j+1);add(i,j);add(i+1,j+1);add(i,j+1);
 }
}
void monument(V p,float h,float w,int k,bool banner){
 box(p+Y*.36,{1.72f*w,.94f,1.72f*w},0,dark,.09);
 box(p+Y*.89,{1.45f*w,.25f,1.45f*w},0,slate,.044);
 box(p+Y*(h*.5f),{w,h,w},0,slate,.09);
 for(float f:{.17f,.84f,.89f,.96f})box(p+Y*(h*f),{w*1.084f,.098f,w*1.084f},1,rust,.013);
 box(p+Y*(h-.06f),{w*1.18f,.3f,w*1.18f},0,dark,.045);
 for(int i=-1;i<=1;i+=2){
  V z=Z*(w*.5*i);
  box(p+z+Y*(h*.53),{.654f*w,h*.53f,.045f},0,dark*.65,.01);
  for(int s=-1;s<=1;s+=2)
   box(p+z+X*(s*.324*w)+Y*(h*.53),{.043f,h*.53f,.071f},1,gold,.008);
  for(int f=0;f<4;f++)rune(p+z*1.09f+Y*(h*(.342+.121*f)),X*(w*.284),Y*(h*.042),k+f,1,gold,.026);
 }
 if(banner){
  float a=p.x<0?-1:1;V q=p+Y*(h*.865)+Z*.23;
  rod(q,q+X*(a*2.26),.052,1,gold);
  pennant(q+X*(a*1.48),1.12,h*.61);
 }
 finish();
}
void beacon(V p,int k){
 box(p+Y*.43,{1.15,.28,1.08},0,dark,.047);
 box(p+Y*.61,{.87,.156,.81},1,rust,.024);
 box(p+Y*1.05,{.65,.86,.61},0,dark,.055);
 for(int i=-1;i<=1;i+=2){
  for(int j=-1;j<=1;j+=2)box(p+Y*1.05+V{i*.293f,0,j*.272f},{.04,.8,.04},1,gold,.009);
  rune(p+Y*1.055+Z*(i*.32),X*.24,Y*.258,k,20+k,white,.019);
  rune(p+Y*1.055+X*(i*.34),Z*.24,Y*.258,k,20+k,white,.019);
 }
 box(p+Y*1.51,{.85,.135,.8},1,gold,.03);
 box(p+Y*1.59,{.72,.061,.68},20+k,white);
 for(int i=0;i<4;i++){
  V a=flat(i*PI*.5+PI*.25);tube(p+Y*1.6+a*.35,p+Y*1.92+a*.413,.055,.01,1,gold,6);
 }
 crystal(p+Y*2.02,.27,23+k);
 finish();
}
void lamp(V p){
 box(p+Y*.39,{.62,.24,.62},0,dark,.047);
 box(p+Y*.635,{.37,.32,.37},0,slate,.03);
 box(p+Y*.78,{.56,.12,.56},1,rust);
 box(p+Y*1.01,{.352,.36,.352},14,{6,2,.41},.012);
 for(int i=-1;i<=1;i+=2)for(int j=-1;j<=1;j+=2)
  box(p+V{.179f*i,1.01f,.179f*j},{.042,.404,.042},1,dark,0);
 box(p+Y*1.22,{.58,.08,.58},1,rust,.012);
 tube(p+Y*1.25,p+Y*1.41,.41,.14,0,dark,8);
 tube(p+Y*1.4,p+Y*1.58,.103,.01,1,gold,8);
 finish();
}
void tuft(V p,float h,int n){
 V c=mix(V{.79,.639,.208},V{.219,.378,.121},rnd());
 for(int i=0;i<n;i++){
  V d=flat(R(0,6.28)),w=flat(R(0,6.28))*R(.008f,.036f);
  float k=R(.53,1.32);V a=p+d*R(0,.16),b=a+(d*R(.16,.89)+Y*k)*h;
  V N=norm(Y+flat(R(0,6.28))*.76);
  vertex(a-w,N,c*.25,0,0,9);vertex(a+w,N,c*.25,1,0,9);vertex(b,N,c,0,1,9);
 }
}
void foliage(V p,float sz,V color,int qty){
 for(int i=0;i<qty;i++){
  V q=V{R(-1,1),R(-1,1),R(-1,1)};
  if(dot(q,q)>1)continue;
  V a=p+q*V{sz,sz*.49f,sz},dx=flat(R(0,TAU))*R(.036,.091);
  V dy=norm(cross(dx,Y)+Y*R(-.21,.24))*R(.057,.124);
  V n=norm(cross(dy,dx));V co=color*R(.65f,1.27f)*(.8+.34*q.y);
  vertex(a-dx-dy,n,co,0,0,8);vertex(a+dx-dy,n,co,1,0,8);vertex(a+dy*1.5,n,co,.5,1.25,8);
 }
}
void branch(V a,V d,float r,int stage,V color){
 V b=a+d;
 tube(a,b,r,r*.62,2,white,stage>1?9:5);
 if(!stage){foliage(b,1.01,color,315);return;}
 int count=stage==3?5:3;
 float phase=R(0,TAU);
 for(int i=0;i<count;i++){
  V dir=flat(phase+TAU*i/count+R(-.5,.5));
  V next=norm(norm(d)*.77+dir*R(.74,1.87)+Y*R(-.61,.76));
  branch(b-d*R(0,.24),next*(len(d)*R(.63,.89)),r*R(.42,.65),stage-1,color*R(.76,1.19));
 }
}
void maple(V p,float h,V color){
 V a=p+V{R(-.7,.7)-p.x*.112f,h*.55f,R(-.39,.39)};
 tube(p,a,.426,.26,2,white,10);
 for(int i=0;i<7;i++)tube(p+Y*.6,p+flat(i*.899)*1.2,.23,.055,2,white,6);
 branch(a,(a-p)*.72,.289,3,color);
 finish();
}
void pine(V p,float h){
 V color=V{.106,.192,.165}*R(.64,1.46);
 tube(p,p+Y*(h*.945),h*.018,.024,2,white*.56,4);
 for(int k=0;k<10;k++){
  float f=.135+k*.084;
  V a=p+Y*(h*f);V b=p+Y*(h*mn(1,f+.138));
  for(int i=0;i<7;i++){
   V d=flat(TAU*i/7+k);
   V w=cross(d,Y)*(.067*h*(1-f));
   V base=a+(d+Y*R(-.33,.18))*(h*R(.105,.21)*(1-f));
   V n=norm(d+Y*.56f);
   for(int l=0;l<3;l++){
    V v=base+w*(l*.82f-.82f)+Y*R(-.34,.24);
    tri(v-w*.63,b,v+w*.63,10,color*R(.59,1.16),1,n);
   }
  }
 }
}
void range(){
 for(int layer=0;layer<3;layer++){
  const int n=264;
  V last[10];
  for(int i=0;i<=n;i++){
   float a=i*TAU/n;float d=51+layer*45+9*sinf(5*a+layer);
   float h=(.23+.09*layer+.095*sinf(a*9+layer*8)+.052*sinf(21*a+layer*20)+R(-.032,.035))*d;
   V b[10];for(int j=0;j<=8;j++){
    float f=j/8.f; b[j]=flat(a)*(d*(.65f+f*.35f+R(-.055,.055)))+Y*(h*f-3+R(-1,1));
    if(j&&i){
     auto face=[&](V v1,V v2,V v3){
      V N=norm(cross(v2-v1,v3-v1));if(dot(N,v1)>0)N=-N;
      bool snow=(layer>=1&&N.y>.44f&&v1.y/d>.246f+R(-.035,.035));
      tri(v1,v2,v3,6,snow?white*3.18f:V{.84,.91,1.02},.054,N);
     };
     face(last[j-1],b[j-1],b[j]);face(last[j-1],b[j],last[j]);
    }
   }
   memcpy(last,b,sizeof(last));if(i%19==0)finish();
  }
  finish();
 }
 for(int i=0;i<162;i++){
  float a=TAU*i/162;
  V p=flat(a)*R(21,45);
  pine(p-Y*1.5,R(3.0,12.5));if(i%12==0)finish();
 }
 for(int i=0;i<127;i++){
  V p=flat(i*TAU/127)*R(17,34);if(p.z>9&&fabsf(p.x)<14)p.z+=14;
  if(p.z<-8&&fabsf(p.x)<7)continue;
  float k=R(1,4.8);
  rock(p-Y*1.5,{k,R(3,14),k},white,8,4);if(i%4==0)finish();
 }
 finish();
}
// Industrial surfaces and original electromechanical architecture.
#include "tech28.hpp"
#include "tech29.hpp"
#include "transit30.hpp"
#include "city31.hpp"
void paving(float x0,float x1,float z0,float z1,int nx,int nz){
 box({(x1+x0)*.5f,-.17f,(z0+z1)*.5f},{x1-x0,.67f,z1-z0},6,dark);
 float w=(x1-x0)/nx,d=(z1-z0)/nz;
 for(int j=0;j<nz;j++){
  for(int i=-(j%2);i<nx;i++){
   float a=mx(x0,x0+w*(i+(j%2)*.5f)),b=mn(a+w,x1);
   if(i<0)b=a+w*.5f;
   V p={(a+b)*.5f,.186f+R(-.023,.023),z0+d*(j+.5f)};
   box(p,{b-a-R(.008,.033),.27f,d-R(.013,.043)},zone==1||zone>=4?Tech28::Deck:0,slate*R(.7,1.25),R(.021,.058),R(-.009,.009));
   if(rnd()<.33)tuft(p+X*((b-a)*.493)+Y*.12,R(.048,.17),9);
   for(int q=0;q<3;q++){
    V v=p+V{R(-.5,.5)*(b-a),.134f,R(-.5,.5)*d};
    if(rnd()<.51)rock(v,{R(.012,.077),R(.01,.052),R(.021,.06)},slate,4,1);
    else {
     V u=flat(R(0,TAU))*.062,w=cross(u,Y)*.42;
     quad(v-u,v-w,v+u,v+w,10,{.82f,R(.12,.43),.031f},1,Y);
    }
   }
  }
  if(j%3==0)finish();
 }
 finish();
}
int waterStart,particleStart;
#include "places.hpp"
#include "grove.hpp"
#include "road_scene.hpp"
#include "border74_scene.hpp"
#include "art50_world.hpp"
#include "district58.hpp"
#include "realm86_geo.hpp"
void makeScene(){
 nv=beginBatch=nb=0;seed=345677;loadedZone=zone;
 sun=norm(zone==0?V{-.41,.323,-1}:zone==1?V{.61,.55,-.16}:V{-.64,.46,-.9});
 verts=(Vertex*)malloc(sizeof(Vertex)*cap);
 if(!verts)fail("RAM");
 if(zone==Realm86Geo::area){sun=norm({-.46f,.45f,-.65f});Realm86Geo::build();}else if(zone==20){Border74Scene::build();}else if(zone>=4){District::build();}else if(zone==3){sun=norm({-.61,.681,-.69});Grove::make();}else if(zone<2) settlement(); else {
 gate();
 paving(-6.85,6.85,9,15,10,5);
 paving(-6.85,6.85,-10,-5.44,10,4);
 for(int s=-1;s<=1;s+=2){
  paving(s==-1?-6.85f:3.54f,s==-1?-3.54f:6.85f,-5.44f,9,3,12);
  monument({s*5.38f,0,-4.34f},7.95,1.24,s,true);
  monument({s*8.52f,0,-9.42f},R(5.5,8.9),1.63,s+2,false);
  monument({s*8.71f,0,4},R(4,6),1.35,s,false);
  monument({s*5.84f,0,13.54},5.83,1.12,s,true);
  lamp({s*3.48f,0,9.52});lamp({s*3.89f,0,3.7});lamp({s*4.07f,0,-2.44});lamp({s*5.84f,0,-8.97});
  for(int i=0;i<16;i++){
   V p={s*R(7.68,9.82),-.58f,-10+i*1.62f};
   rock(p,{R(1,2.15),R(.97,3.72),R(1,2.29)},white,9,5);
   for(int j=0;j<26;j++){
    V q={s*R(6.46,7.76),.246f,p.z+R(-1,1)};
    tuft(q,R(.18,.8),14);
   }
   finish();
  }
  for(float z:{-2.44f,3.7f,9.56f}){
   V p={s*3.37f,-.28f,z};
   for(int i=0;i<10;i++){
    float h=R(.4,.98);
    V q=p+V{R(-.56,.56),0,R(-.63,.56)};
    rock(q,{R(.19,.64),h,R(.27,.82)},white,6,2);
    for(int j=0;j<6;j++)tuft(q+V{R(-.24,.24),h*.79f,R(-.27,.27)},R(.21,.59),11);
   }finish();
  }
  for(int i=0;i<37;i++){
   V q={s*R(3,3.66),-.24f,R(-5,9)};
   rock(q,{R(.1,.35),R(.28,.51),R(.16,.43)},white,5,2);
   tuft(q+Y*.31,R(.16,.41),16);
  }
  finish();
  maple({s*7.43f,0,s<0?5.5f:4.6f},6.4,s<0?V{.78,.142,.024}:V{.89,.294,.043});
  maple({s*9.29f,0,-3.9},6.42,{.673,.124,.016});
  maple({s*8.31f,0,11.38},7.89,{.81,.202,.014});
  maple({s*6.69f,0,-12.44},6,{.89,.178,.021});
 }
 for(int i=0;i<3;i++)beacon(pillars[i],i);
 for(int j=0;j<22;j++){
  V p={R(-8,8),-.42f,j%2?-13.23f:24.21f};
  rock(p,{R(.64,1.68),R(.9,2.75),R(.72,2.14)},white);
  if(j%5==0)pine(p,R(5,10));
 }
 finish();range();
 for(int i=0;i<95;i++){
  V p={R(-3.53,3.53),.012f,R(-3,9)};
  V v=flat(R(0,6.28))*R(.052f,.109f),w=cross(v,Y)*.56;
  quad(p-v,p-w,p+v,p+w,10,{.89f,R(.15,.51),.035f},1,Y);
 }
 finish();
 for(int j=0;j<26;j++){
  float x=R(-38,38),z=R(-35,-19);
  if(fabsf(x)<5)continue;
  spire({x,-.6f,z},R(9,36),R(1,3),j);
 }
 quad({-125,-5,-42},{125,-5,-42},{125,95,-42},{-125,95,-42},34,white);
 finish();
 }
 // Ground apron below the play area, including the reverse camera.
 
 if(zone==8)Tech29::primus();
 if(zone==8||zone==11){Tech28::sign({0,4.06f,3.77f},X,Z,"PRIMUS",3.45f,.53f,Tech28::pink);Tech28::walkLines(-12,14,.36f,2.25f,Tech28::pink);finish();}
 if(zone<2){
  quad({-95,-.09f,-95},{-95,-.09f,95},{95,-.09f,95},{95,-.09f,-95},zone==1?Tech28::Deck:35,dark,.2,Y);
  finish();
 }
 if(Transit30::present(zone)){finish();Transit30::track();if(zone==1)batches[nb-1].overhang=true;}
 if(zone!=20&&zone!=Realm86Geo::area){City31::palette(0,nv,zone);if(zone!=1){City31::make(zone);Art50::architecture(zone);}District58::build(zone);}Art50::baseSun=sun;
 waterStart=nv;
 quad({-222,0,-222},{-222,0,222},{222,0,222},{222,0,-222},4,white,1,Y);
 particleStart=nv;District58::steam(zone);
 for(int i=0;i<(zone==3?11000:620);i++){
  V p={R(-7.5,7.5),R(.22,7.2),R(-7.5,13.4)};
  if(zone==3)p={R(-199,199),R(.42,8.4),R(-199,199)};
  float d=R(.004,zone==3?.038:.016);
  quad(p-X*d-Y*d,p+X*d-Y*d,p+X*d+Y*d,p-X*d+Y*d,15,amber);
  for(int j=nv-6;j<nv;j++){if(zone==3&&i%3)verts[j].c={.12,3.25,1.8};verts[j].u=(verts[j].p.x-p.x)/d;verts[j].v=(verts[j].p.y-p.y)/d;}
 }
 printf("Sahne | %d üçgen, %d grup\n",nv/3,nb);
}
