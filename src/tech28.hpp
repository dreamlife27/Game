// VERAXIS: original retrofuturist nomad technology. IDs deliberately outside
// baked normal encodings (old rig materials use <= 64*64) and 56/57 fire sprites.
namespace Tech28 {
constexpr int Steel=6000, Ceramic=6001, Textile=6002, Circuit=6003, Concrete=6004, Vent=6005, Deck=6006, Glass=6007, Display=6008;
const V gun={.79,.91,1.04},shell={.55,.78,.89},carbon={.68,.83,.95},cyan={.035,1.98,2.24},pink={1.96,.095,.64},warn={2.4,.69,.08},amber28={1.71,.65,.13};
void block(V p,V x,V y,V f,float w,float h,float d,int mat,V c,float bevel=.012f){
 int start=nv;
 x=norm(x);y=norm(y);f=norm(f);
 oriented(p,x*(w*.5f),y*(h*.5f),f*(d*.5f),mat,c,bevel);
 // Per-face local UVs, stable on moving hardware; larger panels tile at
 // roughly one meter. Small devices use one detailed tile, not world sliding.
 for(int i=start;i<nv;i++){
  V q=verts[i].p-p,n=verts[i].n;
  float a=fabsf(dot(n,x)),b=fabsf(dot(n,y)),z=fabsf(dot(n,f));
  if(z>=a&&z>=b){verts[i].u=(dot(q,x)/w+.5f)*mx(1.f,w*.82f);verts[i].v=(dot(q,y)/h+.5f)*mx(1.f,h*.82f);}
  else if(a>=b){verts[i].u=(dot(q,f)/d+.5f)*mx(1.f,d*.82f);verts[i].v=(dot(q,y)/h+.5f)*mx(1.f,h*.82f);}
  else{verts[i].u=(dot(q,x)/w+.5f)*mx(1.f,w*.82f);verts[i].v=(dot(q,f)/d+.5f)*mx(1.f,d*.82f);}
 }
}
void strip(V a,V b,float size,V c){rod(a,b,size,33,c);}
void plate(V p,V x,V y,V f,float w,float h,V c){
 block(p,x,y,f,w,h,.083,Steel,c,.018);
 block(p+f*.049f,x,y,f,w*.88f,h*.77f,.025,Ceramic,c*.87f,.01);
 for(int j:{-1,1})for(int k:{-1,1})block(p+f*.065f+x*(j*w*.414f)+y*(k*h*.34f),x,y,f,.024,.024,.012,Steel,gun,.004);
}
void terminal(V p,V x,V y,V f,float scale,V accent,int variant){
 block(p,x,y,f,.62f*scale,.78f*scale,.24f*scale,Steel,gun,.025f*scale);
 V q=p+f*(.138f*scale);
 block(q+y*.08f*scale,x,y,f,.51f*scale,.43f*scale,.035f*scale,Display,accent,.012f*scale);
 // Signal graph, indicator and connectors are geometry anchored in the device.
 for(int j=0;j<5;j++){
   float h=.034f+.016f*((j+variant*2)%4);
   block(q+f*.025f*scale+x*((j-2)*.073f*scale)-y*.10f*scale+y*(h*.5f*scale),x,y,f,.039f*scale,h*scale,.01f*scale,33,accent*.45f,0);
 }
 block(q-y*.235f*scale,x,y,f,.42f*scale,.097f*scale,.035f*scale,Vent,gun,.007);
 for(int j:{-1,1})strip(q+x*(j*.223f*scale)-y*.31f*scale,q+x*(j*.223f*scale)-y*.26f*scale,.013f*scale,accent*.64f);
}
static constexpr const char* alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-";
static constexpr unsigned char glyphs[][7]={
 {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},{30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
 {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{31,4,4,4,4,4,31},{7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
 {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},{30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
 {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},{17,17,17,17,17,10,4},{17,17,17,21,21,27,17},{17,17,10,4,10,17,17},
 {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},{14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},{30,1,1,14,1,1,30},
 {2,6,10,18,31,2,2},{31,16,16,30,1,1,30},{14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},{14,17,17,15,1,1,14},{0,0,0,31,0,0,0}};
void lettering(V center,V x,V y,V f,const char* text,float cell,V c){
 int count=int(strlen(text)); float width=(count*6-1)*cell;
 for(int k=0;k<count;k++){
  const char* g=strchr(alphabet,text[k]);if(!g)continue;
  for(int r=0;r<7;r++)for(int j=0;j<5;j++)if(glyphs[g-alphabet][r]&(1<<(4-j))){
   V p=center+x*((k*6+j+.5f)*cell-width*.5f)+y*((3-r)*cell);
   V a=x*(cell*.43f),b=y*(cell*.43f);
   quad(p-a-b,p+a-b,p+a+b,p-a+b,33,c,1,f);
  }
 }
}
void sign(V p,V x,V f,const char* name,float width,float height,V accent){
 block(p,x,Y,f,width,height,.115f,Steel,gun,.025f);
 block(p+f*.069f,x,Y,f,width*.95f,height*.83f,.028f,Ceramic,carbon,.008f);
 float cell=mn(width*.85f/(6.f*strlen(name)),height*.66f/7.f);
 lettering(p+f*.091f,x,Y,f,name,cell,accent);
 for(float h:{-.42f,.42f}) strip(p+f*.086f+x*(-width*.465f)+Y*(h*height),p+f*.086f+x*(width*.465f)+Y*(h*height),.013f,accent*.38f);
}
void conduit(V a,V b,V accent){
 tube(a,b,.048,.048,Steel,gun,8);
 V d=norm(b-a);
 for(float t:{.12f,.45f,.78f})tube(mix(a,b,t)-d*.041f,mix(a,b,t)+d*.041f,.067f,.067f,Ceramic,gun,8);
 strip(a+Y*.042f,b+Y*.042f,.012f,accent*.63f);
}
void dwelling(V p,float r,V f,V side){
 V accent=cyan;
 // Capsule base plating and photovoltaic crown; silhouette stays nomadic.
 for(int i=0;i<12;i++){
  V dir=flat(i*TAU/12),t=cross(Y,dir);
  if(dot(dir,f)>.81f)continue;
  plate(p+dir*(r+.063f)+Y*.48f,t,Y,dir,r*.48f,.58f,gun);
  if(i%3==0)block(p+dir*(r+.13f)+Y*.70f,t,Y,dir,r*.15f,.04f,.026f,33,accent*.36f,0);
 }
 V a=p+f*(r+.22f);
 terminal(a+side*.91f+Y*1.14f,side,Y,f,.72f,accent,1);
 sign(a+f*.29f+Y*2.79f,side,f,"OBA-NODE",1.57f,.32f,accent*.78f);
 V q=p+Y*3.5f;
 block(q,side,Y,f,.68f,.26f,.56f,Steel,gun,.025f);
 tube(q+Y*.12f,q+Y*1.19f,.046,.024,Steel,gun,8);
 block(q+Y*.74f,side,Y,f,.57f,.11f,.22f,Ceramic,gun,.006);
 strip(q+Y*1.19f,q+Y*1.29f,.036f,warn);
}
void marketKit(V p,int s,int id){
 V f=-X*float(s),x=Z*float(s),accent=id%3==0?cyan:id%3==1?pink:warn;
 const char* names[]={"GIDA","TAKAS","VAPORA","TEDARIK","KERVAN"};
 // Canopy front fascia, barcode-like vents and integrated service kiosk.
 V top=p+f*1.88f+Y*3.35f;
 sign(top,x,f,names[id%5],3.76f,.54f,accent);
 block(top-f*.14f,x,Y,f,3.88f,.22f,.23f,Vent,gun,.023f);
 for(int i:{-1,1}){
  V q=p+f*1.34f+x*(i*1.78f);
  block(q+Y*1.74f,x,Y,f,.13f,3.42f,.14f,Steel,gun,.012);
  strip(q+Y*.63f+f*.085f,q+Y*2.97f+f*.085f,.012f,accent*.46f);
 }
 terminal(p+f*1.205f+x*1.39f+Y*1.53f,x,Y,f,.51f,accent,id);
 block(p+f*1.16f+Y*.57f,x,Y,f,3.43f,.74f,.13f,Ceramic,shell,.02f);
 for(int j=-2;j<=2;j++){
  V q=p+f*1.24f+x*(j*.61f)+Y*.57f;
  block(q,x,Y,f,.49f,.43f,.033f,j%2==0?Vent:Steel,gun,.008);
 }
 strip(p+f*1.25f-x*1.69f+Y*1.19f,p+f*1.25f+x*1.69f+Y*1.19f,.018f,accent*.6f);
}
void powerPole(V p,V accent){
 block(p+Y*1.58f,X,Y,Z,.28f,3.16f,.35f,Steel,gun,.022f);
 for(float y:{.28f,1.55f,2.89f})block(p+Y*y,X,Y,Z,.36f,.16f,.43f,Ceramic,shell,.013f);
 terminal(p+Y*1.39f+Z*.20f,X,Y,Z,.59f,accent,4);
 strip(p+Y*2.06f+Z*.215f,p+Y*2.74f+Z*.215f,.02f,accent*.76f);
}
void walkLines(int z0,int z1,float floor,float side,V accent){
 for(int j=z0;j<z1;j+=2)for(int s:{-1,1}){
  V p={s*side,floor,float(j)};
  quad(p-X*.032f-Z*.51f,p+X*.032f-Z*.51f,p+X*.032f+Z*.51f,p-X*.032f+Z*.51f,33,accent*.29f,1,Y);
 }
}
void cityOverhead(){
 // Outside the travel envelope. Cables never intersect the player/camera lane.
 for(float z:{-6.6f,3.7f,10.4f}){
  for(int s:{-1,1}){V p={s*4.25f,.29f,z};powerPole(p,s<0?cyan:pink);}
  V a={-4.25f,4.26f,z},prev=a;
  for(int j=1;j<=16;j++){
   float t=j/16.f;V q={-4.25f+8.5f*t,4.26f-.45f*sinf(t*PI),z};
   conduit(prev,q,cyan*.38f);prev=q;
  }
  finish();
 }
 sign({0,4.72f,-8.48f},X,Z,"VAPORA-01",4.85f,.71f,cyan);
 walkLines(-8,15,.35f,2.75f,cyan);finish();
}
}
