// Elevated local dispatch loops. The cargo display mirrors the economic manifest;
// this visual layer never generates, removes or delivers inventory.
namespace Transit30 {
bool present(int area){return area==1||area==8||area==11;}
int town(int area){return area==1?3:6;}
float phase(float t,int lane){return fmodf(mx(0,t)+lane*16,32.f);}
float route(float t,int lane){
 float p=phase(t,lane);
 float u=p<4?0:p<16?lim((p-4)/12):p<20?1:1-lim((p-20)/12);
 u=u*u*(3-2*u);return lerp(-13.f,14.f,u);
}
float xx(int lane){return lane?2.85f:-2.85f;}
void track(){
 using namespace Tech28;
 for(int lane=0;lane<2;lane++){
  float x=xx(lane),y=6.45f+lane*.45f;
  block({x,y,0.5f},X,Y,Z,1.56f,.20f,29.f,Steel,gun*.48f);
  for(float k:{-.54f,.54f}){
   block({x+k,y+.14f,.5f},X,Y,Z,.08f,.15f,29.f,Steel,gun);
   strip({x+k,y-.13f,-14},{x+k,y-.13f,15},.027f,lane?pink:cyan);
  }
  for(int i=0;i<7;i++){
   float z=-12.5f+i*4.3f;
   block({x,y-.25f,z},X,Y,Z,1.85f,.15f,.22f,Steel,gun*.73f);
   rod({x,y-.33f,z},{x+(lane?1.75f:-1.75f),y+1.1f,z},.08,Steel,gun*.52f);
  }
  for(float z:{-13.f,14.f}){
   block({x,y+.05f,z},X,Y,Z,2.14f,.26f,2.5f,Ceramic,shell*.5f);
   block({x,y+1.2f,z+(z>0?1.1f:-1.1f)},X,Y,Z,1.75f,.28, .3f,Steel,gun);
  }
 }
 finish();
}
void vehicle(int area,float t,int lane,int cargo,int item,bool blocked){
 using namespace Tech28;
 V p={xx(lane),5.79f+lane*.45f,(lane&&blocked?-13.f:route(t,lane))};
 V lamp=blocked?warn:area==1?cyan:pink;
 block(p,X,Y,Z,1.14f,.82f,2.38f,Steel,gun*.88f,.08f);
 block(p+Y*.48f,X,Y,Z,1.02f,.18f,1.92f,Vent,carbon,.03f);
 for(int end:{-1,1}){V a=p+Y*.57f+Z*(end*.71f);block(a,X,Y,Z,.74f,.22f,.32f,Steel,gun*.75f);rod(a,a+Y*.18f,.078f,Steel,gun);}
 for(int side:{-1,1}){
  V f=p+X*(side*.59f)+Y*.11f;
  block(f,X,Y,Z,.025f,.43f,1.42f,Glass,{.22f,.49f,.65f},.006);
  strip(f-Y*.29f-Z*.93f,f-Y*.29f+Z*.93f,.022f,lamp);
  for(int j=0;j<2;j++)block(p+X*(side*.43f)+Z*(j?-.69f:.69f)+Y*.57f,X,Y,Z,.30f,.17f,.29f,Steel,gun*.6f);
 }
 for(int end:{-1,1}){
  V f=p+Z*(end*1.21f);
  block(f+Y*.1f,X,Y,Z,.78f,.34f,.025f,Glass,{.18f,.38f,.53f});
  strip(f-X*.39f-Y*.23f,f+X*.39f-Y*.23f,.035f,lamp);
 }
 if(lane&&cargo>0){
  for(int i=0;i<std::min(cargo,4);i++){
   V c=p-Y*.56f+V{(i%2-.5f)*.48f,0,(i/2-.5f)*.65f};
   block(c,X,Y,Z,.43f,.28f,.55f,Ceramic,item%2?shell:carbon,.025f);
   strip(c-X*.19f+Y*.13f,c+X*.19f+Y*.13f,.016f,lamp);
  }
 }
}
}
