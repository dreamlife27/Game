// Original VERAXIS art direction. Styles are social/cultural profiles,
// not a costume copy or region from another game.
namespace Style31 {
enum Kind{Broken,Market,Discipline,Pure,Cogs};
int forced=-1;
int district(int z){
 if(Art50::enabled&&(z==9||z==13||z==14))return Cogs;
 if(z==1)return Market;
 if(z==8||z==19)return Discipline;
 if(z==11||z==7)return Pure;
 return Broken;
}
int actor(int role,int suit,int area,int job){
 if(forced>=0)return forced;
 if(role==5||role==7)return Discipline;
 if(role==6){static const int bySuit[]={Broken,Broken,Market,Pure,Discipline};return bySuit[std::max(0,std::min(suit,4))];}
 if(job==Living::CARRY||job==Living::FORGE||job==Living::REPAIR||role==2)return Art50::enabled&&district(area)==Cogs?Cogs:Broken;
 return district(area);
}
struct Look {V cloth,leather,metal,signal,trim;int fabric,hard;};
const Look looks[]={
 {{.075,.104,.115},{.067,.041,.027},{.44,.54,.57},{.12,1.26,1.11},{.48,.31,.17},59,6018},
 {{.052,.31,.23},{.12,.030,.046},{.89,.56,.19},{1.9,.16,.65},{1.03,.69,.22},61,6020},
 {{.073,.085,.103},{.037,.047,.057},{.40,.47,.57},{2.2,.15,.10},{.57,.63,.70},59,6016},
 {{.78,.73,.59},{.16,.13,.11},{.78,.77,.67},{.37,1.03,1.42},{.84,.65,.31},61,6019},
 {{.21,.12,.051},{.087,.061,.037},{.68,.72,.75},{2.2,.58,.075},{.96,.52,.13},59,6000}
};
const Look redesigned[]={
 {{.065,.17,.145},{.075,.039,.022},{.72,.69,.39},{.055,1.85,1.30},{.95,.59,.16},59,6025},
 {{.12,.34,.30},{.15,.027,.084},{.77,.65,.25},{2.1,.075,.68},{1.20,.51,.20},61,6025},
 {{.037,.053,.081},{.024,.031,.049},{.58,.65,.77},{2.4,.085,.045},{.46,.55,.69},59,6016},
 {{.80,.77,.66},{.10,.08,.07},{.94,.89,.72},{.23,1.29,2.08},{.91,.68,.24},61,6026},
 {{.23,.13,.055},{.078,.049,.026},{.70,.73,.74},{2.4,.65,.085},{.96,.49,.10},59,6000}
};
const Look& get(int k){return Art50::enabled?redesigned[k]:looks[k];}
// Low-profile flexible laminate following a curved body segment. Elliptic
// rings, rounded perimeter, continuous computed normals, attached to pose.
void shell(V p,V x,V y,V f,float w,float h,float depth,int mat,V tint,int rings=7,int sides=24,float bias=0,int profile=0){
 x=norm(x);y=norm(y);f=norm(f);
 auto point=[&](float a,float r){
  float cx=cosf(a),sy=sinf(a);
  float xx=profile?copysignf(powf(fabsf(cx),.64f),cx)*r:cx*r,yy=profile?copysignf(powf(fabsf(sy),.76f),sy)*r:sy*r;
  float taper=1-(profile?.26f:.12f)*(1-yy)*.5f;
  float z=depth*(1-r*r)-.014f*r*r+ .004f*sinf(a*2)*r;
  return p+x*(xx*w*taper*.5f+bias*yy)+y*(yy*h*.5f)+f*z;
 };
 auto emit=[&](float a,float r){
  V c=point(a,r);
  V da=point(a+.002f,mx(.002f,r))-point(a-.002f,mx(.002f,r));
  V dr=point(a,r+.002f)-point(a,mx(0.f,r-.002f));
  V n=norm(cross(dr*1000.f,da*1000.f));if(len(n)<.95f)n=f;if(dot(n,f)<0)n=-n;
  vertex(c,n,tint,.5f+cosf(a)*r*.5f,.5f+sinf(a)*r*.5f,mat);
 };
 for(int j=0;j<rings;j++)for(int i=0;i<sides;i++){
  float a=i*TAU/sides,b=(i+1)*TAU/sides,r=float(j)/rings,t=float(j+1)/rings;
  emit(a,r);emit(a,t);emit(b,t);if(j){emit(a,r);emit(b,t);emit(b,r);}
 }
}
// Thin, softly shaped circumferential bracer with rounded edge, smooth normals.
// Unlike old rectangular blocks, wraps forearm surface.
void cuff(V p,V axis,V front,float radius,float length,int mat,V c,int detail){
 axis=norm(axis);front=norm(front-axis*dot(axis,front));V right=norm(cross(axis,front));
 int sides=detail?28:14,rows=detail?8:4;
 auto vertexAt=[&](float u,float t){float a=u*TAU;
  V d=front*cosf(a)+right*sinf(a);
  float r=radius*(.89f+.11f*sinf(t*PI))*(.98f+.025f*cosf(a*2));
  V n=norm(d-axis*(.11f*cosf(t*PI)));
  vertex(p+axis*((t-.5f)*length)+d*r,n,c,u,t,mat);
 };
 for(int j=0;j<rows;j++)for(int i=0;i<sides;i++){float u=float(i)/sides,v=float(i+1)/sides,a=float(j)/rows,b=float(j+1)/rows;
  vertexAt(u,a);vertexAt(v,a);vertexAt(v,b);vertexAt(u,a);vertexAt(v,b);vertexAt(u,b);}
}
void garment(Rig::Pose& b,int role,int suit,int k,V mark,bool detail){
 const Look &look=get(k);bool main=role==6,guard=role==5||role==7;
 auto c=b.j[Rig::Chest].world;V p=b.pt(Rig::Chest),x=c.x,y=c.y,f=c.z;
 int rr=detail?8:4,nn=detail?32:16;
 if(main||guard){
  // One low profile chest piece with sculpted camber, raised seam and narrower lower plates.
  float w=guard?.365f:k==Market?.173f:k==Pure?.205f:k==Discipline?.305f:.28f,h=guard?.297f:k==Market?.194f:k==Pure?.228f:.265f;
  V q=p+f*.171f+y*.006f+x*(guard?0.f:k==Market?.068f:-.033f);
  shell(q,x,y,f,w,h,.032f,look.hard,look.metal,rr,nn,.013f,1);
  if(guard){
    shell(q-y*.139f+f*.006f,x,y,f,.248f,.115f,.026f,look.hard,look.metal*.79f,4,nn);
    for(int s:{-1,1}){V z=q+x*(s*.11f)+y*.055f+f*.04f;Tech28::strip(z-y*.023f,z+y*.023f,.003f,look.signal*.72f);}
  }else{
    // Articulated talisman conduit, deliberately asymmetric and flat.
    V z=q+x*(w*.20f)+y*.045f+f*.039f;
    Tech28::strip(z-y*.038f,z+y*.031f,.0038f,mark*.61f);
    Tech28::block(z-y*.05f,x,y,f,.048f,.022f,.005f,Tech28::Display,mark*.32f,.002f);
    // Small decorative seams instead of two floating chest cuboids.
    for(int j=0;j<5;j++){float v=j*.014f;V a=q+x*(-w*.30f+v)+y*(-.085f+v*.26f)+f*.034f;Tech28::strip(a,a+x*.022f,.0019f,look.trim*.42f);}
  }
  for(int s:{-1,1}){
    int arm=s<0?Rig::LShoulder:Rig::RShoulder;V a=b.pt(arm),e=b.pt(arm+1);
    V d=norm(a-e),sf=norm(f-d*dot(f,d));V sx=norm(cross(d,sf));
    if(guard||k==Discipline||(k==Broken&&s<0))shell(mix(a,e,.25f)+sf*.092f,sx,d,sf,guard?.16f:.125f,.15f,.025f,look.hard,look.metal,rr,nn,0,1);
    int kn=s<0?Rig::LKnee:Rig::RKnee;V knee=b.pt(kn),ank=b.pt(kn+1);d=norm(knee-ank);sf=norm(f-d*dot(f,d));sx=norm(cross(d,sf));
    if(guard||k==Discipline||(k==Broken&&s==1))shell(mix(knee,ank,.34f)+sf*.055f,sx,d,sf,.094f,.179f,.020f,look.hard,look.metal*.8f,rr,nn,0,1);
  }
 }
 if(Art50::enabled){
  V q=p+f*.148f+y*.104f+x*.095f;
  if(k==Broken){
   // Ritual circuit seal, bronze mounting and cyan inlay.
   shell(q,x,y,f,.065f,.084f,.019f,6025,look.metal,4,detail?24:12);
   Tech28::strip(q+f*.024f-y*.026f,q+f*.024f+y*.026f,.0033f,look.signal*.74f);
   Tech28::strip(q+f*.024f-x*.018f-y*.007f,q+f*.024f+x*.018f+y*.007f,.0022f,look.signal*.55f);
  }else if(k==Market){
   shell(q,x,y,f,.078f,.058f,.014f,6025,look.trim,4,detail?24:12);
   Tech28::strip(q+f*.02f-x*.027f,q+f*.02f+x*.027f,.003f,look.signal*.70f);
  }else if(k==Cogs){
   shell(q,x,y,f,.10f,.072f,.018f,6000,look.metal,4,detail?24:12);
   for(int j=0;j<3;j++){V a=q+f*.023f+x*(-.028f+.027f*j);Tech28::strip(a-y*.017f,a+y*.012f,.003f,look.signal*.62f);}
  }else if(k==Pure){
   shell(q,x,y,f,.076f,.106f,.017f,6026,look.metal,4,detail?24:12);
   Tech28::strip(q+f*.021f-y*.032f,q+f*.021f+y*.032f,.0032f,look.signal*.78f);
  }else {
   for(int j=0;j<3;j++){V a=q+f*.043f+y*(j*.012f);Tech28::strip(a-x*.022f,a+x*.012f,.0028f,look.signal*.80f);}
  }
 }
 // A wrist wearable is flush, slim and small (instead of hand-sized cubes).
 if(main||guard||detail&&role==2){
  for(int s:{-1,1}){
   if(main&&s>0)continue;
   int e=s<0?Rig::LElbow:Rig::RElbow;
   V el=b.pt(e),w=b.pt(e+1),d=norm(el-w),sf=norm(f-d*dot(f,d)),r=norm(cross(d,sf));
   V q=mix(w,el,.34f);
   cuff(q,d,sf,.057f,.112f,look.hard,look.metal,detail);
   shell(q+sf*.055f,r,d,sf,.057f,.076f,.011f,6016,look.metal,4,16);
   Tech28::block(q+sf*.068f,r,d,sf,.040f,.029f,.006f,Tech28::Display,main?mark*.39f:look.signal*.56f,.002f);
  }
 }
 if(!main&&!guard&&k==Market){
  // Adornment over tailored silk, never the same plate as military.
  for(int s:{-1,1}){
   V q=p+f*.143f+x*(.083f*s)-y*.069f;
   tube(q-Y*.063f,q+Y*.03f,.0028f,.0028f,6020,look.trim,8);
   shell(q-Y*.073f,x,y,f,.042f,.055f,.013f,6020,look.metal,5,20);
  }
 }
 if(!main&&!guard&&k==Pure){
  V q=p+f*.166f+x*.071f+y*.045f;
  shell(q,x,y,f,.079f,.116f,.012f,6019,look.metal,6,24);
  Tech28::strip(q-y*.029f+f*.015f,q+y*.029f+f*.015f,.002f,look.signal*.45f);
 }
}
// Curved fitted respirator, not a giant rectangular helmet.
void mask(Rig::Pose& b,V light){
 auto g=b.j[Rig::Head].world;V p=b.pt(Rig::Head),x=g.x,y=g.y,f=g.z;
 shell(p+f*.121f-y*.024f,x,y,f,.188f,.175f,.047f,6016,{.34,.40,.49},10,34);
 shell(p+f*.161f-y*.076f,x,y,f,.103f,.068f,.019f,6017,{.41,.48,.54},5,24);
 V q=p+f*.166f+y*.018f;
 V rim={1.33f,.88f,.47f};
 for(int s:{1,-1}){
  V a=q+x*(s*.097f)-f*.055f;
  V b=a+y*.128f+x*(s*.034f)-f*.053f;
  tube(a,b,.022f,.011f,54,rim,8);
  tube(b,b+y*.058f-x*(s*.016f),.012f,.001f,54,rim,7);
  tube(a,a-x*(s*.094f)+y*.037f+f*.049f,.012f,.008f,54,rim,7);
  shell(a-y*.079f,x,y,f,.048f,.094f,.022f,6025,rim,5,16);
 }
 for(int k=-2;k<=2;k++){
  V a=q+x*(k*.013f)-y*.091f+f*.016f;
  Tech28::strip(a-y*.014f,a+y*.014f,.0023f,light*.33f);
 }
 for(int s:{-1,1}){
  V v=q+x*(s*.041f);shell(v,x,y,f,.063f,.027f,.009f,6007,{.27,.46,.57},4,20);
  Tech28::strip(v-x*.023f+f*.011f,v+x*.023f+f*.011f,.0028f,light*.45f);
 }
}
}
