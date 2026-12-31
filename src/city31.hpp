// Town-specific architecture, fixtures and signal graphics. Each new module is
// above the walking volume or in a former facade footprint (no new ground collision).
namespace City31 {
using Tech28::block;using Tech28::strip;
void arch(V p,V right,V forward,float width,float height,int m,V c,V light){
 // Smooth rounded portal outline: short horizontal sweep with continuous transitions.
 V last{};
 for(int i=0;i<=28;i++){
  float a=.13f+float(i)/28*(PI-.26f);
  V q=p+right*(cosf(a)*width*.5f)+Y*(sinf(a)*height);
  if(i){tube(last,q,.074f,.074f,m,c,12);tube(last+forward*.078f,q+forward*.078f,.012f,.012f,33,light,6);}last=q;
 }
}
void make(int z){
 if(z==0){
  // Scrapyard repair architecture: worn alloy, mismatched reused seams and hand-coded dispatch markers.
  for(int s:{-1,1})for(int i=0;i<3;i++){
   V p={s*7.77f,2.90f,9.6f-8.27f*i};V f=-X*float(s),x=Z*float(s);
   block(p+f*.92f,x,Y,f,1.96f,.26f,.09f,6018,{.80f,.74f,.54f},.012f);
   Tech28::lettering(p+f*.975f,x,Y,f,"KUN-ONARIM",.037f,{1.0f,.43f,.095f});
   for(int k=0;k<3;k++)block(p+f*(.60f+.15f*k)+x*(k*.49f-.49f)+Y*.45f,x,Y,f,.38f,.16f,.51f,6018,{.62f+.09f*k,.60f,.55f},.012f);
  }
 }
 if(z==1){
  // Market canopies and layered advertisement bands. Local economy identity:
  // jewelry, cyber-workshop, textile and ritual tech; own names.
  const char* brand[]={"TILSIM","KUN-DOKU","YANKI-SILA","GOZ-DEVRE","RUH-TUZU"};
  const V a[]={{2.3f,.56f,.07f},{.17f,1.95f,1.17f},{2.1f,.16f,.51f},{.43f,1.05f,2.2f},{1.5f,.7f,.14f}};
  for(int s:{-1,1})for(int i=0;i<5;i++){
   V p={s*6.29f,3.94f,11.2f-5.35f*i},f=-X*float(s),x=Z*float(s);V c=a[(i+(s>0?2:0))%5];
   // Deep but narrow illuminated awning, cylindrical edge cap, letter band.
   block(p+f*1.48f,x,Y,f,3.6f,.48f,.12f,6016,{.14f,.15f,.17f},.050f);
   tube(p+f*1.56f-x*1.64f,p+f*1.56f+x*1.64f,.061f,.061f,6020,{.74f,.55f,.28f},16);
   Tech28::lettering(p+f*1.58f+Y*.01f,x,Y,f,brand[i],.048f,c*.73f);
   for(int k:{-1,1})arch(p+x*(k*1.50f)+f*1.39f-Y*.09f,x,f,.43f,.28f,6020,{.72f,.52f,.25f},c*.56f);
   // Vertical ads float against the outer building, not along the walking space.
   V q=p+x*1.38f+Y*1.27f-f*.21f;
   block(q,x,Y,f,.57f,1.75f,.13f,6016,{.26f,.26f,.30f},.04f);
   strip(q+x*.285f+f*.077f-Y*.75f,q+x*.285f+f*.077f+Y*.75f,.017f,c*.76f);
   for(int j=0;j<4;j++){
    float r=.125f-.019f*j;V at=q+Y*(.50f-.26f*j)+f*.084f;
    for(int n=0;n<6;n++){V a1=x*(r*cosf(n*TAU/6))+Y*(r*sinf(n*TAU/6)),b=x*(r*cosf((n+1)*TAU/6))+Y*(r*sinf((n+1)*TAU/6));rod(at+a1,at+b,.008f,33,c*.42f);}
   }
  }
 }
 if(z==8){
  // Strict authoritarian identity: cold rails, one restrained red scanner,
  // numbered institutional signage and vertical security shutters.
  for(int s:{-1,1})for(float x:{3.8f,7.6f}){
   V q={s*x,5.12f,3.61f};
   block(q,X,Y,Z,.94f,2.06f,.11f,6016,{.42f,.48f,.56f},.038f);
   for(int j=-2;j<=2;j++)block(q+Y*(j*.34f)+Z*.07f,X,Y,Z,.73f,.093f,.032f,6017,{.72f,.79f,.88f},.008f);
   strip(q-X*.42f+Z*.08f-Y*.89f,q-X*.42f+Z*.08f+Y*.89f,.010f,{1.92f,.16f,.08f});
  }
  Tech28::sign({0,5.65f,3.75f},X,Z,"VERI-IZIN",3.8f,.46f,{.85f,.96f,1.16f});
 }
 if(z==11){
  // Privileged district: rounded ivory shell, gold seams and translucent canopy,
  // clean ceremonial symbol rather than overt military marking.
  for(int s:{-1,1})for(int i=0;i<5;i++){
   V p={s*8.70f,3.47f,10.58f-4.85f*i};
   arch(p,Z,-X*float(s),4.55f,2.08f,6019,{1.2f,1.12f,.91f},{.86f,.68f,.29f});
   V q=p+Y*2.30f;
   block(q,Z,Y,X,3.57f,.24f,.18f,6019,{1.09f,1.0f,.81f},.065f);
   strip(q+X*(-s*.115f)-Z*1.64f,q+X*(-s*.115f)+Z*1.64f,.012f,{1.5f,.92f,.33f});
  }
  Tech28::sign({0,5.65f,3.75f},X,Z,"SAF-KUN",3.6f,.44f,{1.17f,.86f,.47f});
 }
 finish();
}
void palette(int first,int last,int z){
 // Static engineered surfaces receive region-specific physically based
 // material substitutions, preserving water/collision/foliage.
 for(int i=first;i<last;i++){
  auto &v=verts[i];int mat=int(v.mat);
  if(z==0&&(mat==6000||mat==6009||mat==6011)){v.mat=6018;v.c=v.c*V{1.12f,.91f,.69f};}
  if(z==8&&(mat==6009||mat==6001||mat==6011)){v.mat=6016;v.c=v.c*V{.73f,.81f,.96f};}
  if(z==11&&(mat==6009||mat==6001||mat==6011)){v.mat=6019;v.c=v.c*V{1.23f,1.12f,.89f};}
  if(Art50::enabled){
   if(z==8){
    if(mat==33&&v.c.x>.35f&&v.c.z>.35f&&v.c.y<.79f*v.c.x)v.c=V{v.c.x*1.08f,v.c.x*.11f,v.c.x*.075f};
    if(mat==6000||mat==6016||mat==6017||int(v.mat)==6016)v.c=v.c*V{.72f,.79f,.90f};
   }else if(z==11){
    if(mat==33&&v.c.x>.35f&&v.c.z>.40f&&v.c.y<.85f*v.c.x)v.c=V{v.c.x*.22f,v.c.x*.82f,v.c.x*1.05f};
    if(int(v.mat)==6019)v.mat=6026;
   }else if(z==0&&int(v.mat)==6018){v.mat=6025;v.c=v.c*V{.74f,.95f,.91f};}
  }

 }
}
}
