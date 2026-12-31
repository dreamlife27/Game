// 52 = madder wool, 53 = fur, 54 = beaten copper, 55 = painted hide.
// All attachments use the same local frames as the rig, including the shadow pass.
namespace Kam {
const V copper={1.33,1.04,.73},bone={.79,.49,.244},undyed={1,1,1},night={.022,.012,.012};
void disc(V p,V x,V y,V n,float rad,V tint,int m=54,int count=18){
 auto k=[&](float a,float s){
  float u=cosf(a)*s,v=sinf(a)*s;
  V out=x*u+y*v;
  vertex(p+out*rad+n*(rad*(m==55?.04:.21)*(1-s)),norm(n+out*(m==55?.03:.35)),tint,.5+(m==55?.53f:.50f)*u,.5-(m==55?.53f:.50f)*v,m);
 };
 for(int i=0;i<count;i++){
  k(0,0);k(TAU*i/count,1);k(TAU*(i+1)/count,1);
 }
}
void pendant(V a,V x,V y,V f,float rad,bool detail){
 disc(a,x,y,f,rad,copper);
 if(!detail)return;
 auto ed=[&](float t){return a+(x*cosf(t)+y*sinf(t))*rad;};
 for(int i=0;i<16;i++)tube(ed(i*TAU/16),ed((i+1)*TAU/16),.077*rad,.077*rad,1,{1.8,1.32,.7},4);
}
// Loose warps flex more towards their cut ends. The phase is continuous across LODs.
template<class Panel>void costume(Rig::Pose& b,int role,V dye,V braid,V mark,bool detail,float motion,float stride,Panel panel){
 bool son=role==6,old=role==0,veil=role==5||role==7,boss=role==7;
 bool kin=son||old;

 V chest=b.pt(Rig::Chest),head=b.pt(Rig::Head);
 auto torso=b.j[Rig::Chest].world,skull=b.j[Rig::Head].world;
 V x=torso.x,y=torso.y,f=torso.z,hx=skull.x,hy=skull.y,hf=skull.z;
 float t=elapsed*1.94f,step=motion*sinf(stride);
 V rustRed=son?mix(V{.39,.034,.017},dye,.59):V{.39,.034,.017},sea={.016,.134,.141};
 auto tail=[&](V start,V across,V d,float w,int j,V col,int mat=44){
  float ph=j*1.93f;
  panel(detail?3:1,detail?7:3,mat,col,[&](float u,float v){
   float s=v*v,flutter=.026*sinf(t+ph+v*3)+.034*step;
   V width=across*cosf(v*.71+ph*.16)+f*(.51*sinf(ph+2*v));
   return start+d*(v-.043*sq(2*u-1)*s)+width*((u-.5f)*w*(1.15-.25*v))
          +x*(flutter*s)+f*(s*(-.039*motion+.021*sinf(ph+t+v*2)));
  },.49,1);
 };
 auto ties=[&](V a,int j,float k){
  int i=(j+180)%5;
  V col=i==0?braid:i==1?sea:i==2?bone:rustRed;
  tail(a,x,-y*k+f*(-.043-.099*motion)+x*(.047*sinf(j*4)),j%2?.027:.046,j,col,i==0?43:44);
 };
 if(!veil){
  int headStart=nv;
  float r=(old?.125f:role==2?.108f:role==4?.125f:.116f);
  auto headband=[&](float u,float v){
   float a=(u-.5f)*TAU,q=cosf(a);
   float w=(old?.068f:son?.045f:.030f);
   float bulge=.004*sinf(v*PI)+.002*cosf(16*a+v*3);
   return head+hx*(sinf(a)*(r+bulge))+hy*(.045f+.008*sinf(3*a)+.014*q+w*(.81-v))
         +hf*(q*(r+.013+bulge)-.003);
  };
  panel(detail?42:20,5,son?60:43,son?V{.22f,.15f,.10f}:braid,headband,old?7:5,1);
  if(kin||detail){
   for(float edge:{.05f,.94f})panel(30,1,38,bone,[&](float u,float v){
     float a=TAU*(u-.5f);
     return headband(u,edge+.056*v)+(hx*sinf(a)+hf*cosf(a))*.002;
   },3,.3);
   for(int i=-2;i<=2;i++){
    float a=i*.537f;V n=hx*sinf(a)+hf*cosf(a);
    V p=headband(.5f+a/TAU,.5f)+n*.004;
    float size=i==0&&kin?.021f:i%2?.008f:.014f;
    pendant(p,hx*cosf(a)-hf*sinf(a),hy,n,size,kin&&detail);
    if(i==0&&kin)disc(p+n*.004,hx,hy,n,.005,{.021,.31,.24},44,9);
   }
  }
  if(old){
   // Soft felt crown with a folded tip and a tied fringe.
   auto cap=[&](float u,float v){
    float a=TAU*u,r=.133f*(1-.98f*powf(v,3))+.006*sinf(7*a+v*3);
    return head+hx*(r*sinf(a)-.061*v*v)+hf*(r*cosf(a)-.05*v)+hy*(.088+.164*v-.033*v*v*sinf(a));
   };
   panel(30,9,44,{.136,.079,.044},cap,2,1);
   V knot=cap(.5,1);
   for(int i=0;i<4;i++)tail(knot,hx,-hy*(.12f+.03f*i)-hx*.091,.018,i,i==2?rustRed:night);
  }
  if(son||role==3||role==4){
   // Three split vanes on one side, never a fan across the forehead.
   int s=role==3?-1:1;
   V base=headband(.5f+s*.197f,.39);
   for(int i=0;i<(son?3:1);i++){
    V d=(hx*(s*(.121+.037*i))+hy*(.184-.057*i+.008*sinf(t+2*i))-hf*(.107+.029*i))*(son?.79f:1.f);
    V span=norm(cross(d,hf));
    auto rib=[&](float u){return base+d*u+hy*(.034*sinf(u*PI))-hf*(u*u*.042);};
    auto quill=[&](float a,float u){
     float v=2*a-1,cut=powf(mx(0,sinf(39*u+4*v+i)),8.f);
     float w=.021*powf(mx(0,sinf(PI*u)),.67f)*(1-.34f*cut);
     return rib(u)+span*(v*w)-d*(.048*v*v)-hf*(v*v*.008);
    };
    panel(4,detail?21:9,son&&i==1?Tech28::Circuit:53,i==1?V{2.1,1.66,1.27}:V{.68,.57,.61},quill);
    for(int k=0;k<6;k++)tube(rib(k/6.f),rib((k+1)/6.f),.0026-.00036*k,.0023-.00036*k,38,bone,4);
    if(detail)for(int m=3;m<9;m+=2)for(float q:{0.f,1.f})tube(rib(m*.093)+hf*.002,quill(q,m*.093+.102),.0021,.0007,44,bone*.71,4);
   }
  }
  if(kin||detail){
   for(int s:{-1,1}){
    V base=head+hx*(s*.106)+hy*.042+hf*.038;
    auto plait=[&](float u){
      return base+hx*(s*(.013+.045*u+.006*sinf(t)*u*u))+hf*(.032*u+.139*u*u)+hy*(-u*(old?.394f:son?.345f:.243f));
    };
    int count=detail?13:6;
    for(int j=0;j<count;j++){
     float v=(float)j/count;
     V a=plait(v),z=plait(v+1.f/count);
     bool bind=j==count-2||j==count/2;
     float w=(old?.016f:.012f)*(1.2f-.34f*v);
     tube(a,z,w,w*.93,bind?54:42,bind?copper:old?V{.123,.090,.07}:night,7);
     if(detail&&!bind)for(int k:{-1,1}){
      float twist=k*w*s;
      V b=a+hx*(twist*.64)+hf*(w*.57);
      V q=mix(a,z,.59)+hf*(k>0?w:w*.67)+hx*(twist*.19);
      V e=z-hx*(twist*.59)+hf*(w*.76);
      V color=old?V{.146,.122,.093}:night*(k>0?2.4:1.67);
      tube(b,q,.67*w,.61*w,42,color,6);tube(q,e,.61*w,.33*w,42,color*.94,6);
     }
    }
    if(kin){
     V a=plait(1);pendant(a+hf*.013,hx,hy,hf,.016,detail);
     for(int j=0;j<3;j++)tail(a,hx,hx*(s*(.011+j*.01))-hy*(.054+j*.016)+hf*.013,.012,2*j,j?rustRed:bone);
    }
   }
  }
  for(int i=headStart;i<nv;i++)verts[i].p=head+(verts[i].p-head)*.88f;
 }else{
  // Synaptik: layered indigo shroud, broken vertical signal, no metal visor.
  V ink=boss?V{.089,.022,.113}:V{.018,.019,.046};
  oval(head,{.134,.171,.145},44,night,hx,18,12);
  auto hood=[&](float u,float v){
   float a=TAU*(u-.5),q=cosf(a),r=.144+.022*sinf(PI*v)+.007*cosf(7*a+v*4);
   float top=mx(0,(.21f-v)/.21f);r*=1-top*top;
   return head+hx*(r*sinf(a)-.064f*top)+hf*(r*q-.026f*top)+hy*(.212-v*(.441-.075*q)+.012*cosf(5*a+v));
  };
  panel(28,10,44,ink,hood,2,1);
  for(int k=-3;k<=3;k++){
   V a=head+hx*(.026*k)+hf*(.177-.006*abs(k))+hy*(.111-.017*abs(k));
   float l=.228-.023*abs(k);
   tail(a,hx,-hy*l+hf*.035,.041,k,k%2?night:ink);
   V sig=a+hf*.025-hy*(.079-.012*abs(k));
   tube(sig,sig-hy*(k==0?.133:.034),.004,.002,33,mark*.84,5);
   if(k%2==0)pendant(a+hf*.014,hx,hy,hf,.012,false);
  }
 }
 // Collar is open across the throat and sits outside the wool wrap.
 if(old||veil){
  V col=old?V{1.13,1.04,.78}:veil?V{.29,.33,.44}:V{.64,.58,.62};
  auto collar=[&](float u,float v){
   float a=.57+u*(TAU-1.14),q=cosf(a),sn=sinf(a);
   float tuft=.009*sinf(29*a+v*.87)+.008*cosf(17*a-.81*v);
   float r=.116f+(son?.112f:.184f)*sinf(v*1.59)+.009*sinf(a*8)+tuft*v*v;
   return chest+x*(sn*r)+f*(q*(.112+.119*sinf(v*1.52)+tuft*v*v))+y*(.167+.029*sinf(v*PI)-(son?.113f:.168f)*v*v+.025*sn-.145*mx(q,0)*v+tuft*v);
  };
  panel(detail?56:28,8,53,col,collar,3,1);
  if(detail)for(int i=0;i<41;i++){
   float u=i*.0244f;
   V a=collar(u,.76),z=collar(u,.998),drop=norm(z-a)*(.014+.009*cosf(i*1.785));
   tri(a,collar(u+.025,.85),z+drop,53,col*(.95+.22*cosf(i*4.63)),4);
  }
  for(int s:{-1,1}){
   for(int j=0;j<(son?2:kin?6:3);j++){
    float u=.037*j+.08f;
    V a=collar(s>0?u:1-u,.962);
    ties(a,12*s+j,.136+.135*sq(sinf(j*1.76+s)));
    if(j%2==0)pendant(a-y*.04+f*.021,x,y,f,.024-j*.001,false);
   }
  }
 }
 V clasp=chest+f*(son?.204f:.208f)+x*.033-y*.067;
 float rad=son?.027f:kin?.062f:.043f;
 pendant(clasp,x,y,f,rad,detail);
 if(kin){
  disc(clasp+f*.013,x,y,f,son?.017f:.039f,{.24,.31,.32},54);
  disc(clasp+f*.021,x,y,f,son?.009f:.021f,copper);
 }
 disc(clasp+f*(kin?.026:.011),x,y,f,kin?.012:.008,mark*.74,33);
 if(!kin||(son&&Drum24::open))return;
 // Rawhide hand drum carried high on crossed leather ties.
 V p=chest-x*(old?.021:.055)-y*.157-f*.309;
 float r=old?.312f:.244f;
 V h=norm(x+y*.092),up=norm(y-x*.092);
 auto hoop=[&](float a){return h*cosf(a)+up*sinf(a);};
 for(int s:{-1,1}){
  V a=chest+x*(s*.167)+y*.139-f*.086;
  V q=p+h*(s*.124)+up*(r*.63);
  tube(a,q,.024,.023,38,leather*1.58,7);
 }
 int count=detail?48:24;
 taper(p+f*.082,p,r*.97,r*.97,r,r,38,{.172,.082,.036},count,h);
 disc(p,h,up,-f,r,old?V{.74,.69,.61}:V{.655,.563,.501},55,count);
 disc(p+f*.082,h,up,f,r*.97,leather,38,count);
 for(int i=0;i<count;i++){
  V a=hoop(i*TAU/count),z=hoop((i+1)*TAU/count);
  tube(p+a*r,p+z*r,.012,.012,38,leather*2.93,6);
  tube(p+a*(r*.951)-f*.004,p+z*(r*.951)-f*.004,.0035,.0035,54,copper,4);
  if(i%(count/12)==0){
   V k=p+a*(r*.923)-f*.009;
   tube(k,p+a*(r+.013),.007,.007,44,bone,5);
   tube(p+a*(r+.013),p+hoop((i+1.32f)*TAU/count)*(r*.983)+f*.077,.007,.006,44,bone,5);
  }
 }
 V hub=p-f*(.04f*r+.0025f);
 int arcs=detail?36:18;
 for(int k=0;k<arcs;k++){
  float a=TAU*k/arcs,b=TAU*(k+1)/arcs;
  rod(hub+hoop(a)*(r*.72f),hub+hoop(b)*(r*.72f),.004f,38,night);
  if(k%3==0)rod(hub+hoop(a)*(r*.71f),hub+hoop(a)*(r*.83f),.0047f,54,copper);
 }
 District58::emblem(hub-f*.005f,h,up,r*.46f,{.126f,.036f,.013f});
 disc(hub-f*.012f,h,up,-f,.023f,copper,54,12);
 disc(hub-f*.019f,h,up,-f,.011f,{.018f,.74f,.68f},33,10);
 for(int j=-7;j<=7;j++){
  V a=p+hoop(-PI*.5+j*.176)*r+f*.026;
  ties(a,j,.298+.216*sq(sinf(1.76f*j+.8)));
  if(j%3==0)pendant(a-y*.037-f*.055,x,y,-f,.025,detail);
 }
}
}
