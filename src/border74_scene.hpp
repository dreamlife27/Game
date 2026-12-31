namespace Border74Scene {
void build(){
 using namespace Tech28;
 sun=norm({-.58f,.64f,-.48f});
 paving(-7.5f,7.5f,-33,14,12,38);
 for(int s:{-1,1}){
  block({s*7.25f,1.25f,-9.5f},X,Y,Z,.7f,2.5f,47,Steel,gun*.65f,.06f);
  for(int i=0;i<10;i++){
   float z=12-i*4.8f;
   block({s*7.0f,1.9f,z},X,Y,Z,.45f,3.8f,.50f,Steel,gun);
   strip({s*6.65f,.4f,z},{s*6.65f,2.7f,z},.035f,i%2?cyan:warn);
   block({s*(10.0f+i%3),2.8f,z},X,Y,Z,3.4f,5.6f,3.2f,Concrete,shell*.57f,.08f);
   for(int j=0;j<4;j++){float h=1.25f+j*1.12f;V p={s*(8.38f+i%3),h,z};block(p,X,Y,Z,.05f,.81f,2.65f,Vent,carbon,.01f);for(int k=0;k<5;k++)block(p-X*(s*.07f)+Z*((k-2)*.47f),X,Y,Z,.07f,.72f,.052f,Steel,gun);}
   if(i%2==0)block({float(s*10),5.7f,z},X,Y,Z,2.8f,.45f,2.8f,Vent,carbon);
  }
 }
 for(int i=0;i<8;i++){float z=11-i*5.8f;for(int side:{-1,1}){
   V p={side*6.6f,3.3f,z};rod(p,p+Y*1.4f,.065f,Steel,gun);rod(p+Y*1.35f,p+Y*1.35f-X*(side*.82f),.07f,Steel,gun);
   block(p+Y*1.35f-X*(side*.81f),X,Y,Z,.44f,.16f,.53f,Display,side==1?cyan:amber28,.03f);
   if(i<7)rod(p+Y*.8f,p+Y*.8f-Z*5.8f,.037f,Steel,gun);
  }}
 for(int i=0;i<12;i++){float z=11-i*3.6f;for(float x:{-3.5f,3.5f})strip({x,.346f,z},{x,.346f,z-1.4f},.04f,amber28*.7f);}
 // Static central gate and low maintenance aperture.
 for(float x:{-6.65f,-3.0f,4.48f}){float w=x==-3?3.2f:x>0?5.65f:.7f;block({x,1.55f,0},X,Y,Z,w,3.1f,.42f,Steel,gun,.04f);}
 block({0,3.25f,0},X,Y,Z,14.0f,.65f,.62f,Steel,gun,.05f);
 block({-5.22f,2.18f,0},X,Y,Z,2.25f,1.75f,.45f,Steel,gun,.05f);
 sign({0,3.35f,.36f},X,Z,"SINIR / KIMLIK",3.4f,.37f,cyan);
 sign({-5.18f,2.25f,.28f},X,Z,"BAKIM",1.25f,.22f,amber28);
 for(float x:{-3.3f,3.3f}){
  block({x,1.08f,2.7f},X,Y,Z,1.2f,1.45f,1.4f,Ceramic,shell,.08f);
  block({x,1.77f,2.75f},X,Y,Z,.95f,.42f,.36f,Display,cyan,.02f);
 }
 for(float z:{-7.f,-12.f,-29.f}){
  for(int j=0;j<14;j++){float x=-6.5f+j;strip({x,.35f,z},{x+.60f,.35f,z},.075f,z==-7?amber28:warn);}
 }
 for(int i=0;i<5;i++){
  float z=-15-i*2.1f;
  block({4.75f,.93f,z},X,Y,Z,1.5f,1.2f,1.5f,Steel,gun,.06f);
  strip({4.05f,1.48f,z+.76f},{5.45f,1.48f,z+.76f},.04f,amber28);
 }
 for(int k:{-1,1}){
  block({k*4.4f,2.5f,-30},X,Y,Z,4.4f,5,1.1f,Concrete,shell*.7f,.08f);
  strip({k*2.1f,.35f,-29.37f},{k*2.1f,4.8f,-29.37f},.054f,cyan);
 }
 block({0,5.0f,-30},X,Y,Z,13.2f,.6f,1.0f,Steel,gun);
 sign({0,5.05f,-29.4f},X,Z,"VARIS KAPISI",3.1f,.36f,cyan);
 finish();
}
}
