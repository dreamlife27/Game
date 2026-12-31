// Original physical market modules. Local axes: horizontal, vertical, street-facing.
namespace Market67 {
enum Kind{Clinic,Ritual,Electronics,Armory,Security,Cargo,Supply};
int shelves=0,goods=0,windows=0;
Kind kind(int side,int i){
 static const Kind west[]={Clinic,Ritual,Electronics,Armory,Security};
 static const Kind east[]={Cargo,Cargo,Supply,Supply,Security};
 return (side<0?west:east)[i];
}
struct Frame{
 V p,u,f;
 V at(float x,float y,float z)const{return p+u*x+Y*y+f*z;}
 void box(float x,float y,float z,float w,float h,float d,int m,V c,float b=.012f)const{
  Tech28::block(at(x,y,z),u,Y,f,w,h,d,m,c,b);
 }
 void light(float x,float y,float z,float w,V c)const{
  strip(at(x-w*.5f,y,z),at(x+w*.5f,y,z),.013f,c);
 }
};
V color(Kind k){switch(k){case Clinic:return { .13f,1.8f,1.12f};case Ritual:return plum;case Electronics:return ice;case Armory:return fire;case Security:return ice;case Cargo:return {1.7f,.79f,.13f};default:return {1.5f,.32f,.55f};}}
const char* label(Kind k){static const char* labels[]={"SIFA","KAM","DEVRE","SILAH","NOBET","YUK","PAZAR"};return labels[k];}
void item(const Frame&a,Kind k,float x,float y,float z,int n){
 V glow=color(k), c=n%2?brass:coal;
 ++goods;
 switch(k){
 case Clinic:
  tube(a.at(x,y,z),a.at(x,y+.22,z),.069,.069,Tech28::Ceramic,{.85,.96,.92},10);
  tube(a.at(x,y+.22,z),a.at(x,y+.27,z),.058,.058,steel,coal,10);
  a.box(x,y+.111,z+.067,.074,.076,.013,33,glow*.65f,.003);break;
 case Ritual:
  oval(a.at(x,y+.10,z),{.082f,.104f,.076f},Tech28::Ceramic,c,a.u,12,7);
  tube(a.at(x,y+.17,z),a.at(x,y+.23,z),.046,.034,steel,brass,8);
  emblem(a.at(x,y+.11,z+.077),a.u,Y,.045,glow);break;
 case Electronics:
  a.box(x,y+.105,z,.26,.21,.19,6224,white);
  a.box(x,y+.105,z+.101,.20,.15,.018,6222,white);
  a.light(x,y+.19,z+.112,.19,glow);break;
 case Armory:
  // Fictional Kün energy cell grips and sealed emitter assemblies.
  a.box(x,y+.095,z,.28,.15,.20,6225,c);
  a.box(x,y+.205,z,.085,.11,.11,Tech28::Ceramic,coal);
  a.light(x,y+.117,z+.108,.19,glow);break;
 case Cargo: case Supply:
  a.box(x,y+.105,z,.29,.21,.25,k==Cargo?6224:6225,c);
  a.box(x,y+.105,z+.132,.12,.071,.012,Tech28::Display,white);
  a.light(x,y+.188,z+.135,.21,glow*.6f);
  if(n%3==1){a.box(x,y+.225,z,.13,.025,.073,steel,coal);a.box(x,y+.23,z,.071,.013,.040,6225,white);}
  else if(n%3==2){a.box(x-.10,y+.106,z+.141,.036,.16,.012,6224,white);}
  break;
 default:break;
 }
}
void shop(const Frame&a,Kind k){
 V glow=color(k);
 // Full-depth metal rails, recesses, and compartment dividers; no baked merchandise.
 a.box(0,2.15,.035,4.56,2.21,.12,6224,white*.80f);
 a.box(0,3.16,.26,4.55,.16,.52,steel,coal);
 a.box(0,3.03,.49,2.09,.23,.07,Tech28::Steel,coal);
 lettering(a.at(0,3.03,.536),a.u,Y,a.f,label(k),.041,glow);
 for(int s:{-1,1})a.box(s*2.19,2.08,.24,.15,1.94,.51,steel,white);
 if(k==Security){
  for(int j=-1;j<=1;j++){a.box(j*1.31,2.05,.14,1.19,1.76,.20,Tech28::Vent,coal);a.light(j*1.31,2.79,.26,1.09,glow);}
  return;
 }
 for(int row=0;row<3;row++){
  float y=1.31+row*.535f;
  a.box(0,y,.26,4.42,.09,.50,steel,white);
  a.light(0,y-.04,.514,4.12,glow*.43f);
  ++shelves;
  for(int i=0;i<9;i++)if((i+row+int(k))%5!=0)item(a,k,-1.94f+.484f*i,y+.047f,.225f,i+row);
 }
 for(int t:{-1,0,1})a.box(t*1.42,2.07,.22,.065,1.61,.43,steel,coal);
}
void facade(const Frame&a,float y,float z,int k,int i){
 // Opaque glass inserts sit behind projecting sills and mullions.
 a.box(0,y,z-.17,5.32,4.24,.38,6227,k%2?V{.90,.96,1}:white*.84f);
 for(int j:{-1,1}){
  float x=j*1.14f;
  a.box(x,y+.13,z+.08,1.89,2.35,.23,steel,coal);
  a.box(x,y+.15,z+.207,1.67,2.12,.038,6226,(i+k+j)%3?V{.64,.9,1}:V{1.09,.76,.47});
  a.box(x,y+.15,z+.25,.07,2.12,.075,6224,white);
  a.box(x,y+.34,z+.25,1.70,.082,.075,steel,coal);
  a.box(x,y-1.04,z+.34,1.95,.13,.53,steel,white);
  if((i+k+j+6)%3==0)a.light(x,y+.97,z+.253,1.49,V{1.15,.69,.25});
  ++windows;
 }
 a.box(0,y-1.65,z+.12,4.73,.24,.29,Tech28::Vent,coal);
}
}
