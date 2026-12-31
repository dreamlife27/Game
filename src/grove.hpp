// One continuous height field. The collision sampler, map and mesh use the same routes.
bool woodland=false,lookout=false;
float flight=0;
namespace Grove {
constexpr float bound=200,wallX=201.44f;
const V fracture={199.4f,0,0};
struct Expedition {
 int fields=0,selected=0,seen=0,cargo=-1,delivered=0;
 V forestAt={0,.57,177},marketAt={0,.57,175};
 float forestView=0,marketView=0;
} ex;
const V camps[]={{0,0,-172},{-170,0,0},{0,0,172}};
const V port[]={{0,0,168},{155,0,90},{141,0,-120},{-32,0,-174},{-165,0,-68},{-104,0,67}};
const char* portName[]={"Batı Pazarı","Bakır İskelesi","Node Kervanı","Kuzey Tartısı","Ferrum Hanı","Göl Pazarı"};
const char* carrier[]={"İpek","Tan","Ayla","Oruç","Ata","Solmaz"};
const char* freight[]={"Filtre bezi","Enerji hücresi","Kapsül parçası","Kırmızı cevher","İşlenmiş demir","Göl tuzu"};
const int nextPort[]={1,2,3,4,5,0};
const V lake={-14,0,5};
const float bridgeZ=80;
const V obelisk[]={{-39,0,-72},{-43,0,78},{99,0,-80},{103,0,80},{-149,0,76},{-151,0,-75}};
bool field(){return zone==3&&ex.fields;}

const char* campName[]={"Kuzey Vardün","Orta Vardün","Güney Vardün"};
const V dye[]={{.096,.464,.402},{.396,.149,.522},{.67,.146,.037}};
const V glint[]={{.091,2.25,1.47},{1.27,.36,2.66},{3.27,.88,.107}};
const V shrine={-20,0,0};
// Original four sites keep stable IDs for quests and legacy saves.
constexpr int originalSites=4,threatCount=16,extraCount=threatCount-originalSites;
const V lair[threatCount]={
 {-92,0,-88},{-92,0,88},{193,0,-80},{193,0,80},
 {-46,0,-130},{-46,0,130},{-131,0,-44},{-131,0,44},
 {192.5f,0,-160},{192.5f,0,-120},{192.5f,0,-48},{192.5f,0,-24},
 {192.5f,0,24},{192.5f,0,48},{192.5f,0,120},{192.5f,0,160}
};
bool shade(int i){return i==2||i==3||i>=8;}
const V nest[]={{-152,0,-144},{-148,0,144},{16,0,36}};
const char* site[threatCount]={"Suskun Taşlar","Yitik Sunak","Kuzey Yarığı","Güney Yarığı",
 "Kuzey Patikası","Güney Patikası","Batı Sırtı","Batı Geçidi",
 "Kuzey Uç","Kuzey Çatlağı","Kül Yarığı","Sessiz Çatlak",
 "Kırık İz","Gölge Yarığı","Güney Çatlağı","Güney Uç"};
const char* beast[]={"Böri","Kır At","Gök Kartal"};
struct Lane{V a,b;};
const Lane road[]={
 {camps[0],lair[0]},{lair[0],camps[1]},{camps[1],lair[1]},{lair[1],camps[2]},
 {camps[0],nest[0]},{nest[0],camps[1]},{camps[1],nest[1]},{nest[1],camps[2]},
 {camps[0],{-36,0,-80}},{{-36,0,-80},shrine},{camps[1],shrine},{shrine,nest[2]},
 {nest[2],{-24,0,96}},{{-24,0,96},camps[2]},{{-36,0,-80},lair[2]},{{-24,0,96},{20,0,80}},{{20,0,80},lair[3]},
 {lair[2],{128,0,0}},{{128,0,0},lair[3]},{{128,0,0},shrine},
 {lair[0],shrine},{lair[1],shrine},{{128,0,0},fracture}
};
const Lane silk[]={
 {port[0],port[1]},{port[1],port[2]},{port[2],port[3]},{port[3],port[4]},{port[4],port[5]},{port[5],port[0]},
 {port[1],{22,0,54}},{{22,0,54},port[5]},{{22,0,54},port[3]},{{22,0,54},port[0]},
 {port[4],{-62,0,-31}},{{-62,0,-31},port[2]},{{-62,0,-31},port[5]}};
float dist(V a,V b){return sqrtf((a.x-b.x)*(a.x-b.x)+(a.z-b.z)*(a.z-b.z));}
float roadDist(V p){
 float best=500000;p.y=0;
 for(int i=0;i<int(ex.fields?sizeof(silk)/sizeof(Lane):sizeof(road)/sizeof(Lane));i++){
  auto path=ex.fields?silk[i]:road[i];
  V d=path.b-path.a,v=p-path.a;
  V e=v-d*lim(dot(v,d)/dot(d,d));best=mn(best,dot(e,e));
 }
 return sqrtf(best)+.32*sinf(p.z*.6+p.x*.44)+.18*cosf(p.z*1.27-p.x*.71);
}
float river(float z){return 60+12*sinf(z*.031f);}
float fade(float a){a=lim(a);return a*a*(3-2*a);}
float ground(float x,float z){
 float d=fabsf(x-river(z));
 V p={x,0,z};
 if(ex.fields){
  float h=.92f+.33f*sinf(.046*x+.13*z)+.27f*cosf(.092*z-.069*x)+1.25f*sq(sinf(.025f*x-.034f*z));
  for(auto q:port)h=lerp(.57f,h,fade((dist(p,q)-12)*.13f));
  return lerp(-.34f,h,fade((dist(p,lake)-29)/7));
 }
 float plain=.78f+.28f*sinf(.16f*x+.12f*z)+.12f*cosf(.36f*z-.1f*x);
 float height=plain+4.9f*expf(-.00061f*(sq(x+119)+sq(z-27)))+5.3f*expf(-.0007f*(sq(x+32)+sq(z+93)))+3.4f*expf(-.00072f*(sq(x-120)+sq(z)))+2.5f*sq(sinf(.029f*x+.031f*z))*sq(cosf(z*.021f-x*.035f));
 float gap=mn(dist(p,fracture)-8,mn(dist(p,shrine)-5,dist(p,nest[2])-4));
 for(V q:obelisk)gap=mn(gap,dist(p,q)-4);
 for(V q:camps)gap=mn(gap,dist(p,q)-10);
 for(V q:lair)gap=mn(gap,dist(p,q)-7.9f);
 height=lerp(.57f,height,fade(gap/5.6f));
 height=lerp(-.32f,height,fade((d-1.14f)/3.23f));
 if(fabsf(fabsf(z)-bridgeZ)<6)height=lerp(height,.57f,fade((d-2.8f)*.48f)*fade((6-fabsf(fabsf(z)-bridgeZ))*.34f)*fade((14-d)*.18f));
 return height;
}
bool onBridge(V p){return !ex.fields&&fabsf(fabsf(p.z)-bridgeZ)<1.72f&&fabsf(p.x-river(p.z>0?bridgeZ:-bridgeZ))<5.8f;}
float level(V p){
 float y=ground(p.x,p.z);
 if(onBridge(p))y=mx(y,.64f+.34f*cosf((p.x-river(p.z>0?bridgeZ:-bridgeZ))*.269f));
 return y;
}
V floor(V p){p.y=level(p);return p;}
V fire(int i){return floor(camps[i]-X*1.7f);}
V masterXZ(int i){return camps[i/2]+X*(i%2?3.4:-3.5)+Z*(i%2?1.24:-2.7);}
V master(int i){return floor(masterXZ(i));}
V portal(int i){
 if(i>=8)return floor({wallX-2.0f,0,lair[i].z});
 return floor(lair[i]+(shade(i)?X*5.4f:V{}));
}
struct Obstacle{V p;float r,h;int type;};
// Broad phase, one linked list per 10 metre cell. All solid radii < 4 m.
Obstacle objects[5800];int count=0;
int cell[44][44],chain[5800];
int bin(float x){return int(lim((x+220)*.1f,1,42));}
void add(V p,float r,float h,int type){if(count>=5800)fail("forest objects");
 int& first=cell[bin(p.x)][bin(p.z)];chain[count]=first;first=count;
 objects[count++]={floor(p),r,h,type};}
bool collide(V p,float pad,bool cam=false){
 int x=bin(p.x),z=bin(p.z);
 for(int a=x-1;a<=x+1;a++)for(int b=z-1;b<=z+1;b++)for(int i=cell[a][b];i>=0;i=chain[i]){
  auto &o=objects[i];float r=o.r+pad;
  if(fabsf(o.p.x-p.x)>r||fabsf(o.p.z-p.z)>r)continue;
  if(cam&&p.y>o.p.y+o.h)continue;
  if(dist(o.p,p)<r)return true;
 }
 return false;
}
bool pass(V p){
 if(fabsf(p.x)>bound||fabsf(p.z)>bound||collide(p,.26))return false;
 if(ex.fields){for(V c:port)if(dist(p,c)<.52)return false;return true;}
 for(int i=0;i<6;i++){
  V m=masterXZ(i);
  if(dist(p,m)<.51)return false;
  if(fabsf(p.x-m.x-(i%2?1.04:-1.04))<.61&&fabsf(p.z-m.z)<.81)return false;
 }
 return true;
}
const V caches[]={{-32,0,-144},{-140,0,28},{-32,0,148},{-36,0,24},{-128,0,-136},{-168,0,-52},{-132,0,124},{52,0,24},{104,0,-88},{116,0,88},{-76,0,8},{-72,0,-160},{-184,0,116},{-156,0,-104},{128,0,24},{-52,0,80}};
}
#include "living_layout.hpp"
namespace Grove {
void layout(){
 u32 old=seed;seed=ex.fields?121325:8791123;count=0;Living::revision++;
 memset(cell,-1,sizeof(cell));
 if(ex.fields){
  for(auto c:port){
   for(int k:{-1,1}){
    add(c+X*(k*7.55f)-Z*2.4,2.21,4.6,14);
    add(c+X*(k*8.1f)+Z*5.7,1.84,4.5,14);
    add(c+X*(k*4.4f)-Z*7.5,2.68,8,15);
    add(c+X*(k*3.4f)+Z*9.5,.42,5,16);
   }
  }
 }else{
 for(auto c:obelisk)for(int k:{-1,1})add(c+X*(k*2.86),.5,5.1,7);
 for(int i=0;i<3;i++){
  V c=camps[i];add(c+X*6.8f+Z*2,2.42,3.68,10+i);add(c-X*6.68f-Z*3.24,2.36,3.68,10+i);
  add(c+X*5.7f-Z*4.8,2.04,3.68,10+i);
  add(c-X*6.2f+Z*4.46,2,3.68,10+i);
  add(fire(i),.69,.8,3);
 }
 add(shrine,2.28,24,4);
 for(int i=0;i<4;i++){
  V p=portal(i);
  for(int s:{-1,1})add(p+(i>1?Z:X)*(s*2.64f),.61,5.6,5);
 }
 }
 for(int i=0;i<Living::settlements();i++)add(Living::bench(i),.69f,1.2f,17);
 for(int k=0;k<16000&&count<(ex.fields?930:3470);k++){
  V p={R(-205,199),0,R(-205,205)};
  float r=R(.36,1.05);
  if(roadDist(p)<1.45+r||(ex.fields?dist(p,lake)<36:fabsf(p.x-river(p.z))<4.1f)||collide(p,r+2.04f))continue;
  bool skip=!ex.fields&&p.x>118&&(fabsf(p.z)<4.75f+r+mx(0,p.x-170)*.185f||p.x>196);
  if(ex.fields){for(auto q:port)if(dist(q,p)<14)skip=true;}
  for(auto q:obelisk)if(dist(q,p)<5)skip=true;
  for(auto c:camps)if(dist(p,c)<10.3)skip=true;
  for(int j=0;j<(ex.fields?originalSites:threatCount);j++)if(dist(p,lair[j])<8.15)skip=true;
  for(auto c:nest)if(dist(p,c)<5.3)skip=true;
  for(auto c:caches)if(dist(p,c)<1.65)skip=true;
  if(!skip&&!Living::clearing(p))add(p,r,R(8.7,16.9),0);
 }
 for(int k=0;k<2000&&count<(ex.fields?1500:4340);k++){
  V p={R(-199,199),0,R(-199,199)};
  float r=R(.59,1.88);
  if(roadDist(p)<1.3f+r||collide(p,r+.41)||(ex.fields?dist(p,lake)<35:fabsf(p.x-river(p.z))<4))continue;
  bool skip=!ex.fields&&p.x>118&&(fabsf(p.z)<4.75f+r+mx(0,p.x-170)*.185f||p.x>196);
  if(ex.fields){for(auto q:port)if(dist(q,p)<14)skip=true;}
  for(auto q:obelisk)if(dist(q,p)<5)skip=true;
  for(auto c:camps)if(dist(p,c)<9.6)skip=true;
  for(int j=0;j<(ex.fields?originalSites:threatCount);j++)if(dist(p,lair[j])<8.25)skip=true;
  for(auto c:nest)if(dist(p,c)<5.3)skip=true;
  for(auto c:caches)if(dist(p,c)<2.7)skip=true;
  if(!skip&&!Living::clearing(p))add(p,r,r*R(.73,1.86),1);
 }
 seed=old;
}
// Four independent patches per bough. The leaf silhouettes are cut by the same
// procedural foliage atlas in the light and camera passes.
void spray(V p,V x,V y,V c){
 V n=norm(cross(x,y));if(n.y<0)n=-n;n=norm(n+Y*.48f);
 auto v=[&](float a,float b){vertex(p+x*a+y*b,n,c*(.72+.28*b),a*.5+.5,b,48);};
 v(-1,0);v(1,0);v(1,1);v(-1,0);v(-1,1);v(1,1);
}
void oak(V p,float h,float r,int grade){
 bool giant=grade==2;
 V bark=giant?V{.54,.39,.25}:V{.38,.33,.252}*R(.56,1.29);
 V leaves=giant?V{1.2,.285,.038}:p.z<-17?V{.149,.52,.383}:p.z>18?V{.667,.751,.25}:V{.23,.513,.143};
 if(rnd()<.18&&!giant)leaves=p.x>31?V{.355,.149,.371}:V{.929,.446,.058};
 V lean=flat(R(0,TAU))*R(.6,1.74);V a=p-Y*.24;
 for(int k=0;k<4;k++){
  V b=p+Y*(h*(k+1)*.227)+lean*((k+1)*.27f)+flat(k*3.6f)*r*.28f;
  taper(a,b,r*(k?1-k*.17:1.25),r*(k?1-k*.17:1.22),r*(.83-k*.17),r*(.83-k*.17),2,bark,grade?11:6);
  a=b;
 }
 if(grade)for(int i=0;i<(giant?18:6);i++){
  V f=flat(i*2.4),v=p+f*r*1.09+Y*(r*.43f);
  V end=p+f*r*R(1.9,3.4);if(giant)end=floor(end);end.y-=.21;
  taper(p+Y*r*R(1.5,3),v,.38*r,.6*r,r*.3,r*.41,2,bark,6);
  taper(v,end,r*.34,r*.41,.03,.02,2,bark,6);
  if(i%2==0)taper(v+Y*r*.28,end,r*.19,r*.22,.02,.02,7,{.3,.49,.2},6);
 }
 int arms=grade==2?19:grade?7:5;
 for(int k=0;k<arms;k++){
  float t=R(.43,.93);V f=flat(k*2.41+R(-.27,.27));
  V base=p+Y*(h*t)+lean*t;
  float spread=R(.21,.42)*h;
  V mid=base+f*spread*.57f+Y*(R(.055,.18)*h),end=mid+f*spread*.43f+Y*(R(-.03,.16)*h);
  taper(base,mid,.29*r,.31*r,.17*r,.18*r,2,bark,6);
  taper(mid,end,.182*r,.182*r,.041,.048,2,bark,5);
  if(giant||k%3==0){
   float drop=R(.96,3.74);V v=end;
   for(int i=1;i<6;i++){V b=end-Y*(drop*i*.2)+f*(.08*sinf(i*.9));tube(v,b,giant?.037:.024,.021,7,{.317,.459,.129},4);v=b;}
   if(giant)oval(v,{.095,.19,.095},33,k%2?amber:glint[0],X,6,4);
  }
  for(int j=0;j<(grade?5:3);j++){
   V b=flat(k*3.12+j*2.27);V leaf=leaves*R(.72,1.25);
   V d=b*R(1.36,2.78)+Y*R(-1.36,2.15);
   if(giant)d=d*1.87f;
   V loc=j%2?end:mid;
   spray(loc,cross(b,Y)*(giant?4.4f:2.9f),d*1.68,leaf);
   if(j<2&&grade)spray(loc+Y*.21,b*2.59,Y*2.98+b*.84,leaf);
  }
 }
 finish();
}
void terrain(){
 const int N=384;const float step=1.125f;
 static Vertex samples[N+1][N+1];
 for(int i=0;i<=N;i++)for(int j=0;j<=N;j++){
  float x=(i-N/2)*step,z=(j-N/2)*step;V p={x,ground(x,z),z};
  V normal=norm({ground(x-.2,z)-ground(x+.2,z),.4f,ground(x,z-.2)-ground(x,z+.2)});
  float d=roadDist(p);
  if(ex.fields){for(auto c:port)d=mn(d,dist(c,p)-7.3f);}
  else for(auto c:camps)d=mn(d,dist(c,p)-4.8f);
  float f=fade((d-.78f)*.86f);
  samples[i][j]={p,normal,{f,rnd(),ex.fields?fade((dist(p,lake)-30)*.23f):fade((fabsf(x-river(z))-2)*.6f)},x*.243f,z*.243f,35};
 }
 for(int a=0;a<N;a+=16)for(int b=0;b<N;b+=16){
  for(int i=a;i<a+16;i++)for(int j=b;j<b+16;j++){
   auto &v=samples[i][j],&u=samples[i+1][j],&z=samples[i][j+1],&t=samples[i+1][j+1];
   for(auto q:{v,z,u,u,z,t})verts[nv++]=q;
  }
  finish();
 }
 for(int a=-20;a<20;a++)for(int b=-20;b<20;b++){
  for(int j=0;j<31;j++){
   V p={a*10+R(0,10),0,b*10+R(0,10)};p.y=ground(p.x,p.z)-.024;
   if(p.y<0||roadDist(p)<1.19)continue;
   bool clear=false;for(auto c:camps)if(dist(p,c)<6.34)clear=true;
   if(clear)continue;
   float s=R(.137,.54);
   tuft(p,s,4);
   if(j==5){
    V c=j%3?V{.39,.64,.22}:V{.784,.517,.127};
    for(int k=0;k<6;k++){V v=flat(k*1.06);spray(p,cross(v,Y)*.27,v*s+Y*s*.9,c);}
   }
   if(j==1&&(a+b)%4==0)for(int k=0;k<2;k++){
    V v=p+flat(k*2.32)*.15+Y*R(.1,.29);
    tube(v-Y*.32,v,.024,.018,2,rust,4);oval(v,{.123,.091,.123},30,k%2?V{.732,.118,.014}:V{.971,.521,.056},X,6,3);
   }
  }
  finish();
 }
}
void bridge(float z){
 V start={river(z),0,z};
 for(int i=-14;i<=14;i++){
  V c=floor(start+X*(.391*i));c.y-=.092;
  box(c,{.375,.174,3.38},2,{.659,.425,.24},.02);
  for(int s:{-1,1}){
   V v=c+Z*(s*1.58);
   if(i%4==0){
    tube(v-Y*1.25,v+Y*1.07,.112,.081,2,rust,7);
    if(i%12==0)lampion(v+Y*1.16,.8,amber);
   }
   if(i<14)tube(v+Y*.86,v+X*.4+Y*(.86-.03*sinf(i*.14)),.033,.033,2,gold,5);
  }
 }
 finish();
}
#include "vista.hpp"
void make(){
 layout();terrain();templates();
 if(ex.fields){market();return;}
 for(int i=0;i<count;i++){
  auto o=objects[i];V p=o.p;
  if(o.type==0||o.type==1||o.type==17)continue;
  if(o.type==7){
   box(p+Y*2.24,{.79,4.91,.89},Tech28::Concrete,Tech28::gun,.09);
   for(int side:{-1,1}){
    Tech28::block(p+Y*2.65f+Z*(side*.46f),X,Y,Z*float(side),.53f,1.8f,.065f,Tech28::Vent,Tech28::shell,.02f);
    Tech28::strip(p+Z*(side*.51f)+Y*.65f,p+Z*(side*.51f)+Y*3.99f,.025f,Tech28::cyan*.72f);
   }
   for(float t:{.13f,1.21f,4.19f})box(p+Y*t,{.86,.107,.96},1,gold,.013);
   finish();
  }else if(o.type>=10){
   int start=nv;tent(p-Y*.235,o.r,dye[o.type-10]*1.53);
   // Move the decorated entrance to the fire-facing side on the western plateau.
   int camp=o.type-10;
   if(camp==1&&p.x>camps[1].x){
    for(int j=start;j<nv;j++){verts[j].p.x=2*p.x-verts[j].p.x;verts[j].n.x*=-1;}
   }
  }else if(o.type==0||o.type==4)oak(p,o.h,o.r,o.type==4?2:1);
  else if(o.type==1){rock(p-Y*.18,{o.r,o.h,o.r},slate,9,4);finish();}
  else if(o.type==3){
   for(int j=0;j<13;j++){V b=flat(j*TAU/13);rock(p+b*.83,{.27,.25,.27},slate,6,3);if(j%2)tube(p-b*.6+Y*.21,p+b*.6+Y*.21,.1,.08,2,rust,6);}
   finish();
  }else{
   box(p+Y*2.34,{1.09,5.1,1.15},Tech28::Concrete,Tech28::gun,.15);
   for(int side:{-1,1}){V f=Z*float(side);Tech28::terminal(p+Y*1.17f+f*.61f,X*float(side),Y,f,.82f,Tech28::warn,2);}
   Tech28::strip(p+X*.56f+Y*.60f,p+X*.56f+Y*4.37f,.026f,Tech28::pink*.67f);
   for(float k:{.6f,1.1f,3.7f,4.7f})box(p+Y*k,{1.24,.18,1.29},1,gold,.021);
   V a=p.x>0?-X:Z;for(int s:{-1,1})rune(p+Y*2.44+a*(s*.6),cross(a,Y)*.44,Y*.96,2,33,p.x>0?glint[1]:amber,.032);
   finish();
  }
 }
 for(int i=0;i<3;i++){
  V c=floor(camps[i]);
  for(int s:{-1,1}){
   V a=c+X*(s*4.61)+Z*(s*6.73),b=c-X*(s*4.61)+Z*(s*6.73);
   for(V v:{a,b}){
    tube(v,v+Y*4.7,.11,.068,2,white);tube(v+Y*4.6,v+Y*5.1,.179,.01,1,gold);
    for(float l:{1.f,3.8f,4.3f})tube(v+Y*l,v+Y*(l+.12),.129,.129,1,gold);
   }
   cord(a+Y*4.28,b+Y*4.28,.86,16,true);
   V m=master(i*2+(s>0));V q=m+X*(s*1.04);
   box(q+Y*.63,{.86,1.23,1.39},Tech28::Steel,Tech28::gun,.045);box(q+Y*1.25,{.94,.105,1.45},Tech28::Ceramic,Tech28::shell);Tech28::terminal(q+Y*.86f-X*(s*.45f),Z*float(s),Y,-X*float(s),.40f,Tech28::cyan,i*2+(s>0));
   // Tools corresponding to the six trades.
   int job=i*2+(s>0);V top=q+Y*1.31;
   if(job==0){
    for(int k=-3;k<=3;k++){
     V f=top+Z*(k*.15);float ht=.49f+.088f*k;
     tube(f,f+Y*ht,.064,.058,1,gold,12);tube(f+Y*ht,f+Y*(ht+.03),.063,.057,33,glint[i]);
    }
    for(float h:{.08f,.16f})box(top+Y*h,{.18,.04,1.1},2,dark,.005);
   }else if(job==1){
    tube(top,top+Y*.52,.186,.04,1,gold);
    V o=top+Y*.53;oval(o,{.116,.116,.116},33,glint[i],X,16,10);
    for(V v:{Z,X})for(int k=0;k<24;k++){
     float a=TAU*k/24,b=TAU*(k+1)/24;
     rod(o+(Y*sinf(a)+v*cosf(a))*.365,o+(Y*sinf(b)+v*cosf(b))*.365,.019,1,gold);
    }
   }else if(job==2){
    box(top+Y*.085,{.54,.17,.83},1,slate);
    box(top+Y*.24,{.42,.16,.51},1,dark);
    box(top+Y*.393,{.57,.15,1.02},1,slate);
    tube(top+Y*.514-Z*.38,top+Y*.514+Z*.37,.046,.046,2,rust);
    box(top+Z*.27+Y*.556,{.44,.194,.164},1,gold);
   }else if(job==3){
    for(int k=-1;k<=1;k++){
     V f=top+Z*(k*.376);
     tube(f,f+Y*.213,.153,.127,2,slate,12);
     for(int n=-2;n<=2;n++){
      V a=f+Y*.15+X*(n*.04),b=a+Y*(.41+.052*k-.047*n)+X*(n*.094);
      tube(a,b,.02,.014,2,dark);tube(b,b+Y*.12+X*(n*.038),.054,.004,1,gold);
     }
    }
   }else for(int k=-1;k<=1;k++){
    V f=top+Z*(k*.408);
    tube(f,f+Y*.229,.14,.181,job==4?1:2,slate,12);
    if(job==4){
     tube(f+Y*.229,f+Y*.329,.181,.061,1,gold);
     oval(f+Y*.373,{.067,.118,.067},33,glint[i],X,9,6);
    }else for(int n=0;n<8;n++){
     V p=f+Y*.19,b=p+flat(n*2.4f)*.183+Y*(.36+.12*cosf(n));
     tube(p,b,.044,.009,30,{.119,.417,.089},6);
     oval(b,{.037,.061,.037},33,glint[0]*.56f,X,7,4);
    }
   }
  }
  finish();
 }
 for(int j=0;j<4;j++){
  V p=portal(j);
  if(j<2){
   box(p+Y*5.06,{7.05,.68,1.36},Tech28::Steel,Tech28::gun,.13);
   for(int k=0;k<3;k++)rune(p+Y*5.02+X*((k-1)*1.5)+Z*.707,X*.28,Y*.28,k,33,amber,.026);
   cord(p-X*2.6+Y*4.7,p+X*2.6+Y*4.7,.637,9,true);
  }else{
   for(int s:{-1,1})for(int k=0;k<6;k++){
    V a=p+Z*(s*(2.1-.325*k))+Y*(k*.8);
    tube(a,a+V{-.77f,1.8f,.3f*s},.74,.09,6,dark,7);
   }
  }
  finish();
 }
 for(int n=0;n<6;n++){
  V c=floor(obelisk[n]);box(c+Y*4.68,{7.5,.64,1.09},Tech28::Steel,Tech28::gun,.08);
  cord(c-X*2.7+Y*4.47,c+X*2.7+Y*4.47,.9,12,true);
  for(int k:{-1,1})rune(c+Z*(k*.56)+Y*4.68,X*.25,Y*.26,n%3,33,glint[n%3],.026);
  finish();
 }
 // Quiet, low roadside markers. They distinguish the four roaming Synaptik groups
 // from the large legacy temples without introducing collision barriers.
 for(int j=4;j<8;j++){
  V p=portal(j);
  for(int s:{-1,1}){
   V a=floor(p+X*(s*.8f));
   rock(a-Y*.05,{.34,.47,.31},slate,7,3);
   rune(a+Y*.25+Z*.3,X*.17,Y*.22,j%3,33,amber*.58f,.018);
  }
  finish();
 }
 // Low power cable follows the eastern strip. It is below foot clearance,
 // no navigation/collision or encounter state is modified.
 for(int j=128;j<196;j+=4){
  V a=floor({float(j),0,3.9f}),b=floor({float(j+4),0,3.9f});
  a.y+=.045f;b.y+=.045f;Tech28::conduit(a,b,Tech28::cyan*.37f);
 }
 finish();
 for(int j=-8;j<=8;j++){
  if(j==0)continue;
  float z=float(j*12)+5.6f; V p={200.82f,level({199.f,0,z}),z};
  Tech28::block(p+Y*4.15f,Z,Y,-X,.77f,8.3f,.46f,Tech28::Concrete,Tech28::gun,.06f);
  Tech28::block(p+Y*3.65f-X*.27f,Z,Y,-X,.56f,4.2f,.11f,Tech28::Vent,Tech28::shell,.02f);
  Tech28::strip(p+Y*.59f-X*.34f,p+Y*7.73f-X*.34f,.052f,Tech28::warn*.85f);
  if(j%2==0)Tech28::sign(p+Y*3.14f-X*.34f,Z,-X,"SINIR-07",2.39f,.47f,Tech28::warn);
  finish();
 }
 // A continuous fault. Keep the surface beyond the playable bounds, including its ribs.
 for(int k=-56;k<56;k++){
  V p={wallX,-4,k*6.f};
  float h=116.f;
  quad(p,p+Z*6,p+Z*6+Y*h,p+Y*h,34,white);
  for(int j=0;j<3;j++){
   float z=R(.07,5.95),height=R(13,102);
   box(p+Z*z+Y*(height*.5f+R(0,13))-X*.21,{R(.5,.98),height,R(.08,1.36)},34,white,.027);
  }
  if(k%2==0)box(p+Z*2.64+Y*116,{1.81,R(1,5),4.14},34,white,.04);
  for(int j=0;j<6;j++){
   V v=p+Z*R(0,6)+Y*R(8,86)-X*R(.8,4.45);
   box(v,{R(.11,.62),R(.31,3.3),R(.18,.63)},34,white,0);
  }
  finish();
 }
 bridge(-bridgeZ);bridge(bridgeZ);
 for(int i=0;i<172;i++){
  int s=i%3;V p=s==0?V{-R(205,219),0,R(-215,215)}:V{R(-211,201),0,(s==1?-1:1)*R(205,219)};
  rock(p-Y*1.76,{R(3,9),R(3,14),R(4,9)},slate,6,3);
  pine(p+Y*4,R(11,24));finish();
 }
 for(int j=0;j<4;j++){
  V p=floor(shrine)+flat(j*PI*.5)*2.5f;
  rune(p+Y*2.21,cross(flat(j*PI*.5),Y)*.56,Y*1.14,j%3,33,glint[0],.032);
 }
 finish();
}
}
