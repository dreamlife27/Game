// Original V29 regional industrial design, rigid modules use stable local UVs.
namespace Tech29 {
constexpr int Armor=6009,Ripstop=6010,Facade=6011,SmartGlass=6012;
const V graphite={.61,.72,.82},offwhite={1.05,1.09,1.11},teal={.11,1.58,1.68},red={2.26,.18,.08},violet={1.3,.28,2.15};
using Tech28::block;using Tech28::strip;
void shell(V p,V x,V y,V f,float w,float h,float depth,V color,float taper=.16f){
 // Chamfered, tapered armor plate with bevel faces rather than rectangular slabs.
 x=norm(x);y=norm(y);f=norm(f);
 V q[8]; const float xx[]={-.5f,-.32f,.32f,.5f,.44f,.27f,-.27f,-.44f};
 const float yy[]={.28f,.5f,.5f,.28f,-.31f,-.5f,-.5f,-.31f};
 for(int i=0;i<8;i++)q[i]=p+x*(xx[i]*w*(1-taper*(.5f-yy[i])))+y*(yy[i]*h);
 for(int i=0;i<8;i++){
  int j=(i+1)%8;V a=q[i],b=q[j],c=mix(p,b,.86f)+f*depth,d=mix(p,a,.86f)+f*depth;
  quad(a,b,c,d,Armor,color*.72f,4,norm(cross(b-a,d-a)));
  auto emit=[&](V z){vertex(z,f,color,.5f+dot(z-p,x)/w,.5f+dot(z-p,y)/h,Armor);};
  emit(p+f*depth);emit(d);emit(c);
 }
}
void inset(V p,V x,V y,V f,float w,float h,V accent){
 block(p,x,y,f,w,h,.023f,Tech28::Steel,graphite,.005f);
 block(p+f*.015f,x,y,f,w*.87f,h*.56f,.009f,Tech28::Display,accent*.54f,.003f);
}
void inventory(V p,V x,V y,V f,int kind){
 // Four visibly distinct prop classes contained inside current merchant collision footprint.
 V c=kind==1?teal:kind==2?red:kind==3?violet:Tech28::amber28;
 for(int j=0;j<3;j++){
  V q=p+x*((j-1)*.25f)+y*.07f;
  if(kind==1){ // sealed battery packs
   block(q,x,y,f,.19f,.23f,.23f,Armor,graphite,.018f);
   block(q+y*.132f,x,y,f,.12f,.034f,.11f,Tech28::Circuit,offwhite,.005f);
   inset(q+f*.13f,x,y,f,.132f,.062f,c);
  }else if(kind==2){ // tool and spare-part cases
   block(q,x,y,f,.24f,.15f,.25f,Facade,offwhite,.014f);
   for(int k:{-1,1})block(q+x*(k*.092f)+y*.083f,x,y,f,.025f,.035f,.18f,Tech28::Steel,graphite,.005f);
   strip(q+f*.139f-x*.06f,q+f*.139f+x*.06f,.008f,c*.5f);
  }else if(kind==3){ // reagent cartridges
   tube(q-y*.08f,q+y*.18f,.061f,.061f,SmartGlass,offwhite,12);
   tube(q+y*.16f,q+y*.21f,.070f,.070f,Armor,graphite,12);
   tube(q-y*.10f,q-y*.05f,.070f,.070f,Armor,graphite,12);
   tube(q-y*.028f,q+y*.13f,.037f,.037f,33,c*.55f,8);
  }else{
   block(q,x,y,f,.21f,.14f,.25f,Ripstop,offwhite*.77f,.008f);
   block(q+y*.077f,x,y,f,.13f,.013f,.057f,Tech28::Display,c*.35f,0);
  }
 }
}
void roof(V p,int side,int id){
 V f=-X*float(side),x=Z*float(side),c=id%3==0?teal:id%3==1?red:violet;
 // Metal retractable kiosk canopy, inside the old 3.94 x 4.36 roof.
 block(p+Y*3.43f,x,Y,f,4.36f,.27f,3.94f,Facade,offwhite,.075f);
 block(p+Y*3.236f,x,Y,f,4.0f,.14f,3.57f,Armor,graphite,.036f);
 for(int j=-2;j<=2;j++){
  V q=p+Y*3.135f+x*(.73f*j);
  block(q,x,Y,f,.11f,.044f,3.48f,Tech28::Vent,graphite,.008f);
 }
 for(int s:{-1,1}){
  V q=p+Y*3.395f+x*(s*2.08f);
  block(q,x,Y,f,.115f,.22f,3.76f,Tech28::Steel,graphite,.014f);
 }
 strip(p+f*1.89f+Y*3.196f-x*1.94f,p+f*1.89f+Y*3.196f+x*1.94f,.024f,c*.72f);
 V rear=p-f*1.79f+Y*2.39f;
 block(rear,x,Y,f,3.98f,1.66f,.18f,Facade,graphite,.025f);
 block(rear+f*.10f,x,Y,f,3.78f,1.41f,.045f,Tech28::Vent,graphite,.012f);
}
void skyline(V p,float h,float w,int k){
 // Distinct skyline types; no additional RNG calls. Same original footprint/height envelope.
 V c=k%3==0?teal:k%3==1?V{1.82,.69,.19}:violet;
 int type=k%4;
 float a=type==0?.68f:type==1?.79f:type==2?.58f:.86f;
 block(p+Y*(h*a*.5f),X,Y,Z,w*2,h*a,w*1.68f,Facade,offwhite,.13f);
 float b=1-a;
 V q=p+Y*(h*(a+b*.5f))+X*(type==1?.27f*w:type==2?-.27f*w:0);
 block(q,X,Y,Z,w*(type==2?1.36f:1.65f),h*b,w*(type==3?1.16f:1.49f),type==3?SmartGlass:Facade,offwhite,.095f);
 for(int s:{-1,1}){
  V f=Z*float(s);block(p+Y*(h*a*.50f)+f*(w*.853f),X,Y,f,w*(type==1?1.08f:1.70f),h*a*.84f,.065f,SmartGlass,offwhite,.006f);
  for(int j=1;j<=6;j++){
   V z=p+Y*(h*a*j/7.f)+f*(w*.899f);
   block(z,X,Y,f,w*1.84f,.12f,.117f,Tech28::Steel,graphite,.006f);
   if((j+type)%3==0)strip(z-X*w*.82f+f*.07f,z+X*w*.82f+f*.07f,.023f,c*.53f);
  }
  if(type==1||type==2){
   for(int j:{-1,1})block(p+Y*(h*a*.51f)+X*(j*w*.79f)+f*w*.90f,X,Y,f,w*.18f,h*a*.89f,.19f,Tech28::Vent,graphite,.02f);
  }
  if(type==3){V z=p+Y*(h*.88f)+f*w*.62f;
   block(z,X,Y,f,w*1.38f,h*.12f,.06f,Tech28::Vent,graphite,.018f);
  }
 }
 if(type==0||type==2){
  V top=p+Y*h;
  for(int j:{-1,1})block(top+X*(j*w*.58f)+Y*.16f,X,Y,Z,w*.41f,.32f,w*.62f,Armor,graphite,.06f);
 }
 if(type==1)tube(p+Y*h,p+Y*(h*1.23f),.12f,.028f,Tech28::Steel,graphite,8);
 strip(p+Y*(h*1.04f),p+Y*(h*1.04f+.16f),.043f,c);
}
void primus(){
 // Security portal augmentation follows existing posts/door and scanner volumes.
 for(int s:{-1,1}){
  V p={s*1.62f,2.64f,3.64f};
  shell(p,X,Y,Z,.52f,.68f,.14f,graphite);
  inset(p+Z*.17f,X,Y,Z,.30f,.16f,red);
  for(float z:{3.74f,3.94f})strip({s*1.64f,.68f,z},{s*1.64f,2.40f,z},.017f,violet*.63f);
  for(float x:{3.65f,7.97f}){
   V q={s*x,2.53f,3.67f};
   block(q,X,Y,Z,.72f,.38f,.28f,Armor,graphite,.03f);
   inset(q+Z*.16f,X,Y,Z,.53f,.14f,red);
  }
 }
 Tech28::sign({0,4.65f,3.69f},X,Z,"KIMLIK-08",3.22f,.42f,violet);
 // Overhead surveillance devices stay above walk and portal volume.
 for(int s:{-1,1}){
  V p={s*3.52f,3.25f,3.66f};
  block(p,X,Y,Z,.52f,.31f,.54f,Armor,offwhite,.034f);
  tube(p+Z*.25f,p+Z*.37f,.091f,.081f,Tech28::Steel,graphite,12);
  tube(p+Z*.37f,p+Z*.40f,.057f,.057f,Tech28::Display,red*.52f,12);
 }
 finish();
}
}
