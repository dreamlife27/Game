// Reusable local meshes. One template per profile and LOD, appended outside
// the static MultiDraw ranges. Offset, yaw and scale arrive per instance.
struct Model{int first,size;};
Model groveModels[20];
void templates(){
 finish();int last=nb;
 for(int i=0;i<20;i++){
  int a=nv;
  if(i<16){
   V p={0,0,(i%4==0?-38.f:i%4==1?38.f:0.f)};
   oak(p,13.2,.71,i<8?1:0);
   for(int j=a;j<nv;j++){
    auto& v=verts[j];v.p=v.p-p;
    if(v.mat==48&&ex.fields)v.c=v.c*V{1.54,1,.74};
    if(v.p.y<0&&v.mat!=48)v.p.y-=.17f;
   }
  }else rock({0,-.16f,0},{1,1.22,1},slate,9,4);
  groveModels[i]={a,nv-a};nb=last;beginBatch=nv;
 }
}
// Vapora silhouettes: paired watch towers, awnings and caravan gates
void market(){
 sun=norm({.56,.78,-.47});
 for(int i=0;i<6;i++){
  V c=floor(port[i]),tone=dye[i%3]*1.8f;
  for(int k:{-1,1}){
   V tower=c+X*(k*4.4f)-Z*7.5;
   float h=6.3f+(i%3)*1.45f;
   taper(tower-Y*.2,tower+Y*h,2.61,2.61,2.11,2.11,Tech28::Concrete,Tech28::gun,16);
   for(float t:{.4f,h*.66f,h-.78f,h}){
    tube(tower+Y*t,tower+Y*(t+.21),2.69,2.65,1,gold,16);
   }
   for(int j=0;j<12;j++){
    V q=tower+flat(j*TAU/12)*2.16;
    tube(q+Y*(h-.79),q+Y*h,.142,.142,33,amber,6);
    tube(q+Y*h,q+Y*(h+1.96),.108,.084,2,rust,6);
   }
   tube(tower+Y*(h+1.92),tower+Y*(h+4.41),3.16,.17,Tech28::Ceramic,Tech28::shell,16);
   tube(tower+Y*(h+4.38),tower+Y*(h+5.7),.151,.024,1,gold,9);
   V a=c+X*(k*3.4f)+Z*9.5;
   tube(a,a+Y*5.87,.277,.208,2,rust,12);
   lampion(a+Y*5.89,1.21,amber);
   pennant(a+Y*5.2+X*.56,1.14,2.78);
   for(int row=0;row<2;row++){
    V q=c+X*(k*(row?8.1f:7.55f))+Z*(row?5.7f:-2.4f);
    box(q+Y*.62,{3.15,1.24,3.4},Tech28::Steel,Tech28::gun,.05);
    for(int u:{-1,1})for(int v:{-1,1}){
     V col=q+X*(u*1.47)+Z*(v*1.63);
     tube(col,col+Y*(3.18+u*k*.42),.076,.059,2,rust,8);
    }
    for(int j=-4;j<=4;j++){
     V u=q+Y*3.18+Z*((j-.5)*.48),v=u+Z*.48,l=(X+Y*(k*.286))*2.03;
     V dye=j%2?tone:V{.94,.77,.47};
     quad(u-l,u+l,v+l,v-l,Tech28::Textile,mix(Tech28::carbon,dye,.28f));
     quad(u-l*k,v-l*k,v-l*k-Y*.39,u-l*k-Y*.39,Tech28::Ceramic,Tech28::shell);
     V b=q-X*(k*.87)+Y*1.24+Z*(j*.34);
     tube(b,b+Y*R(.21,.65),.18,.105,1,j%3?gold:slate,9);
    }
    Tech28::marketKit(q,k,i+row);
   }
   finish();
  }
  cord(c-X*3.4+Z*9.5+Y*5.4,c+X*3.4+Z*9.5+Y*5.4,.86,15,true);
  cord(c-X*4.4-Z*7.5+Y*5.1,c+X*4.4-Z*7.5+Y*5.1,1.31,20,true);
  finish();
 }
 for(int i=0;i<236;i++){
  V p=flat(TAU*i/236);p=p*(R(210,223)/mx(fabsf(p.x),fabsf(p.z)));
  rock(p-Y*1.8,{R(4,11),R(5,20),R(5,10)},slate,7,4);finish();
 }
 for(auto l:silk){
  V d=norm(l.b-l.a),s=cross(Y,d);
  for(float k=23;k<dist(l.a,l.b)-14;k+=25){
   V p=floor(l.a+d*k+s*3.4);tube(p-Y*.33,p+Y*2.8,.094,.048,2,rust,8);
   lampion(p+Y*2.92,.66,amber);pennant(p+Y*2.51+X*.54,1,1.53);
   finish();
  }
 }
}
