// Independent spirit-plane scene, shared coordinates for geometry and collision.
namespace Realm86Geo {
constexpr int area=21;
const V arrival={0,.323f,11.15f},exitAt={0,.323f,12.6f},first={-3.2f,.323f,6.4f},battleAt={0,.323f,.7f},second={3.5f,.323f,-8.2f},altar={0,.323f,-13.05f};
const V posts[]={{-2.8f,.323f,-2.7f},{2.8f,.323f,-2.7f},{-5.9f,.323f,4.1f},{5.9f,.323f,4.1f},{-5.9f,.323f,-10.f},{5.9f,.323f,-10.f}};
const V mint={.12f,1.9f,1.64f},violet={1.24f,.24f,2.65f},golden={2.9f,1.42f,.36f},basalt={.105f,.16f,.21f};
void build(){
 // Elevated stone platform, deliberately no invisible gaps in the traversable paths.
 box({0,.07f,-.55f},{8.15f,.25f,15.25f},1,basalt,.09f);
 for(int x=-3;x<=3;x++)for(int z=-7;z<=7;z++){
  V p={x*2.17f,.308f,z*2.04f-.5f};
  box(p,{1.055f,.015f,.99f},0,basalt*R(.82f,1.25f),.014f);
 }
 for(int side:{-1,1}){
  float x=side*7.75f;
  box({x,.43f,-.5f},{.15f,.15f,15.1f},1,basalt*1.1f,.04f);
  box({x,.61f,-.5f},{.052f,.025f,14.9f},33,mint*.42f,.01f);
  for(int j=0;j<9;j++){
   float z=-13.8f+j*3.3f;
   V p={x,.35f,z};box(p+Y*.28f,{.31f,.28f,.30f},1,basalt,.05f);
   rod(p+Y*.55f,p+Y*1.45f,.065f,9,basalt*1.3f);
   box(p+Y*1.5f,{.17f,.10f,.17f},33,j%2?violet*.42f:mint*.55f,.02f);
  }
  // Floating, fragmented rock forms outside the collision platform.
  for(int j=0;j<15;j++){
   V p={side*R(10.2f,25.f),R(-5.f,4.f),R(-25.f,18.f)};
   rock(p,{R(.8f,2.8f),R(2.f,6.f),R(.8f,2.8f)},basalt*R(.75f,1.3f),7,3);
   rod(p+Y*1.7f,p+Y*3.8f,.037f,33,violet*.5f);
   finish();
  }
  for(int z=-12;z<=12;z+=3){
   box({side*.96f,.348f,float(z)},{.027f,.009f,1.32f},33,mint*.35f,.002f);
   box({side*2.1f,.347f,float(z)},{1.12f,.008f,.022f},33,golden*.30f,.002f);
  }
 }
 for(int i=0;i<6;i++){
  V p=posts[i];box(p+Y*.19f,{.86f,.19f,.79f},1,basalt,.08f);
  taper(p+Y*.37f,p+Y*3.6f,.53f,.49f,.34f,.37f,1,basalt*1.25f,6);
  box(p+Y*3.68f,{.34f,.12f,.34f},9,basalt*1.5f,.035f);
  rod(p+X*.39f+Y*.51f,p+X*.28f+Y*3.46f,.038f,33,i<2?violet:mint);
  rune(p+Z*.52f+Y*1.85f,X*.28f,Y*.55f,i%3,33,golden*.47f,.025f);finish();
 }
 // Paired segmented arches at each physical transition.
 for(V at:{exitAt,altar}){
  for(int k=0;k<10;k++){
   float a=PI*k/10.f,b=PI*(k+1)/10.f;
   V p=at+X*(cosf(a)*2.f)+Y*(sinf(a)*3.2f),q=at+X*(cosf(b)*2.f)+Y*(sinf(b)*3.2f);
   rod(p,q,.17f,1,basalt*1.4f);rod(p+Z*.12f,q+Z*.12f,.05f,33,at.z>0?mint:golden);
  }finish();
 }
 for(V p:{first,battleAt,second}){
  box(p+Y*.045f,{.73f,.045f,.73f},9,basalt*1.2f,.035f);
  for(int k=0;k<4;k++)rod(p+flat(k*PI*.5f)*.65f+Y*.09f,p+flat((k+1)*PI*.5f)*.65f+Y*.09f,.024f,33,mint*.52f);
 }
 // Distant silhouettes and a floor well below the platform emphasize depth.
 quad({-55,-7,-55},{-55,-7,55},{55,-7,55},{55,-7,-55},1,{.022f,.025f,.075f},1,Y);
 for(int j=0;j<22;j++){V p={R(-42,42),-7,R(-39,-21)};rock(p,{R(1,4),R(4,11),R(1,3)},basalt*.62f,6,3);finish();}
 finish();
}
}
