// Local-space sculpt in millimetres. +Z points out of the face.
// Every feature uses the same bony landmarks as the skin surface.
namespace Sculpt {
struct Section {float y,half,front,back;};
const Section skull[]={
 {-145,1,78,77},{-141,34,100,21},{-131,53,110,-9},{-120,68,111,-37},
 {-107,79,106,-52},{-97,87,103,-61},{-80,94,108,-78},{-62,96,107,-99},
 {-38,98,104,-116},{-23,101,103,-123},{-5,100,99,-129},{9,98,100,-132},
 {19,97,107,-133},{36,99,107,-133},{66,99,103,-128},{88,97,96,-119},
 {108,89,79,-109},{124,77,59,-94},{137,57,40,-76},{146,32,12,-51},{150,1,-18,-19}};
Section cut(float y,bool fem){
 y=lim(y,-145,150);
 int i=1;while(skull[i].y<y)i++;
 auto a=skull[i-1],b=skull[i];
 float t=(y-a.y)/(b.y-a.y);
 float slim=fem?1-.17*lim(-y/100):1;
 auto c=skull[i>1?i-2:i-1],d=skull[i<20?i+1:i];
 auto cubic=[&](float Section::*field){
  float pa=a.*field,pb=b.*field,pc=c.*field,pd=d.*field,L=b.y-a.y;
  float m=(pb-pa)/L,m0=(pb-pc)/(b.y-c.y),m1=(pd-pa)/(d.y-a.y);
  if(m*m0<=0)m0=0;if(m*m1<=0)m1=0;
  m0=lim(m0,-3*fabsf(m),3*fabsf(m));m1=lim(m1,-3*fabsf(m),3*fabsf(m));
  return lim((2*t*t*t-3*t*t+1)*pa+(t*t*t-2*t*t+t)*L*m0+(-2*t*t*t+3*t*t)*pb+(t*t*t-t*t)*L*m1,mn(pa,pb),mx(pa,pb));
 };
 return {y,cubic(&Section::half)*slim,cubic(&Section::front),cubic(&Section::back)};
}
float bell(float x,float w){return expf(-sq(x/w));}
float g(float x,float y,float w,float h){return bell(x,w)*bell(y,h);}
float soft(float v){float t=lim(v);return t*t*(3-2*t);}
struct Head {
 int variant=0,personality=0;int role;bool near,fem,old,kai,eren,young;
 V skin,hair;
 
 float depth(float x,float y,Section r){
  float a=fabsf(x),s=lim(a/r.half),c=sqrtf(mx(0,1-s*s));
  float z=(r.front+r.back)*.5f+(r.front-r.back)*.5f*c;
  float muscle=soft((y+145)/25)*soft((139-y)/55);
  float shape=(11*sq(s)*c+9*sq(s)*c*soft((-y-30)/70))*muscle;
  float plane=role==2?.81:role==3?.61:kai?.79:1;
  if(personality)plane*=.92f+.075f*personality;
  shape+=plane*(7.28f*g(a-55,y+29,29,20)-(old?8:4)*g(a-67,y+64,24,25));
  shape+=6*g(a-24,y+74,30,24)+(role==2?4:young?9:6)*g(a,y+119,31,14);
  if(role==3)shape+=6*g(a-49,y+49,26,26)-7*g(a,y+120,45,19);
  if(kai)shape+=4*g(a-55,y+50,20,25)-4*g(a,y+112,31,20);
  if(old)shape-=2.8f*g(a-34,y+21,19,4)+3*g(a-39,y+69,5,19);
  // orbital rim, brow ridge, temporal hollow, eye trough
  shape+=plane*(7.4f*g(a-38,y-21-3*(a-38)/28,37,10)-7.42f*g(a-37,y-1,27,13)
    -6*g(a-89,y-11,15,29)-4*g(a-44,y+14,26,9));
  shape+=3*g(a-10,y-28,8,18)-4*g(a,y-33,4,17);
  shape-=3.5*bell(a-(31-.49*(y+52)),3.4)*bell(y+61,19);
  float tip=variant==8?32:variant==9?27:(role==2?34:role==3?24:role==4?38:eren?35:kai?31:29);
  float nose=17*g(a,y+10,14.5,38)+(tip+(personality-1)*1.8f)*g(a,y+35,17,19)+12*g(a-17,y+43,10,10);
  nose+=8*g(a,y-14,12,19)-2*g(a-12,y+51,6,5);
  shape+=nose*(fem?.85f:.98f)+4*g(a-6,y+60,4,8);
  shape-=5*g(a,y+97,26,5);
  // Soft planes under cheek, across the nose and under the great brow arch.
  float edge=y+34-.37f*(a-58);
  float ang=young?.81f:kai?.74f:old?.88f:.54f;
  float ridgeline=soft((edge+6)/10)*bell(edge,23)-.57f*soft((-edge-2)/11)*bell(edge+15,26);
  shape+=ang*(4.29f*ridgeline*bell(a-54,30)+4.15f*g(a-34,y-18,29,8));
  shape-=ang*(2.86f*g(a-64,y+66,25,24)+3.79f*g(a-44,y+6,22,13));
  float bridge=fabsf(x+(young?1.92f:old?-2.6f:.22f)*bell(y+11,24));
  shape+=ang*(6.86f*mx(0,1-bridge/14)*bell(y+12,37)+5.4f*g(a,y+33,16,20));
  if(young)shape+=3.47f*g(a,y+113,23,15)-2.9f*g(a-23,y+96,16,9);
  if(eren)shape+=7.1f*g(a,y+28,14,27)-3.3f*g(a-76,y+45,26,26);
  if(Art50::enabled){
   // Submillimetre landmark refinement in sculpt model units: soften angular cheek cut,
   // distinguish the philtrum, lower orbital rim and chin pad.
   shape+=2.8f*g(a-44,y+12,24,6)-1.65f*g(a-17,y+61,7,10);
   shape+=3.2f*g(a-51,y+44,22,20)-2.2f*g(a-72,y+93,18,23);
   shape+=1.8f*g(a-17,y+100,17,9)+1.4f*g(a-9,y+67,5,8);
   shape+=1.7f*g(a-25,y+109,19,12)-1.8f*g(a-77,y+73,17,23);
   shape+=1.4f*g(a-15,y+37,11,17)-.7f*g(a-58,y+27,25,17);
  }
  return z+shape*.86f*soft((1-s)*6)*soft((y+145)/18);
 }
 float z(float x,float y){return depth(x,y,cut(y,fem));}
 V at(float x,float y,float add=0){return {x,y,z(x,y)+add};}
 V chroma(float x,float y){
  float a=fabsf(x);
  float warm=g(a-61,y+32,27,21)+.81*g(a,y+39,26,19)+.42*g(a,y+82,31,19);
  V c=skin*V{1+.14f*warm,1-.175f*warm,1-.14f*warm};
  c=mix(c,c*V{.39,.29,.39},g(a-42,y,36,19));
  c=c*(1-.39f*g(a-42,y+13,30,6)-.37f*g(a,y+51,27,7)-.26f*g(a,y+94,32,8));
  c=c*(1-.3f*g(a-71,y+67,24,24)+.24f*g(a-56,y+27,38,9)+.18f*g(a-20,y-42,30,20));
  if(!fem){
   float stubble=soft((-y-(eren?64:76)+54*soft((a-37)/49))/23)*(1-.97*g(a,y+76,38,13));
   if(kai||young)stubble=mx(stubble,.54f*g(a,y+67,39,9));
   c=mix(c,V{.053,.043,.042},stubble*(eren?.98:kai?.77:.57));
  }
  if(young){
   c=mix(c,V{.045,.033,.029},.55f*g(a,y+123,16,16)+.16f*g(a-56,y+81,21,21));
   c=c*(1-.29f*soft((y-21)/30)-.23f*g(a-82,y+52,12,39)-.18f*g(a-52,y+15,31,9));
   c=c*(1+.28f*g(a-58,y+31,24,9)+.17f*g(a,y+23,8,28));
   c=mix(c,hair,.52*g(a-16,y+61+sq(a/11),18,6)+.28*g(a,y+105,24,24));
  }
  // Tint the individual planes of the face in object space.
  float planeY=y+35-.39f*(a-58);
  float shelf=bell(a-52,30)*soft((planeY+4)/7)*bell(planeY,12);
  float hollow=bell(a-56,27)*soft((-planeY-4)/16)*bell(planeY+19,25);
  float lid=g(a-44,y+9,30,11)+.42f*g(a-38,y-8,31,9);
  c=c*(1-.22f*lid)+V{.09f,.067f,.048f}*shelf;
  c=mix(c,c*V{.52,.63,.78},hollow);
  c=mix(c,c*V{.68,.76,.787},.86f*g(a-11,y+24,5.3,19));
  c=c*(1+.23f*g(x+3,y+17,5.7,26)-.31f*g(a-13,y+48,16,5));
  if(role==2)c=c*(1-.75*g(a,y-111,179,42));
  if(old){
   c=c*(1-.21f*g(a-61,y+66,15,22)-.26f*g(a-88,y-18,19,39)-.46f*g(a-8,y-29,2.7,15));
   c=c*(1-.36f*g(a-57,y+30+16*sq((a-57)/28),29,3.2));
   c=c*(1+.19f*g(a-57,y+35+16*sq((a-57)/28),27,3.6));
  }
  if(old)for(int k=0;k<3;k++){
   float d=y-(41+10*k+.003*sq(a-23)+2*sinf(x/19+k*2));
   c=c*(1-.36*bell(d,1.7)*bell(a,58)+.18*bell(d-2,1.75)*bell(a,58));
  }
  return c;
 }
 // Shared-lattice surface. Evaluate derivatives on the mesh, then blend them across edges.
 template<class Func>void sheet(int cols,int rows,int mat,Func f,bool loop=false){
  std::vector<Vertex> grid(size_t(cols+1)*(rows+1)); if(nv+6*cols*rows>cap)fail("Face mesh capacity");
  int stride=cols+1;
  auto get=[&](int i,int j)->Vertex&{return grid[j*stride+i];};
  for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
   float u=float(i)/cols,v=float(j)/rows;
   auto q=f(u,v);
   get(i,j)={q.p,{},q.c,q.u,q.v,float(mat)};
  }
  for(int j=0;j<=rows;j++)for(int i=0;i<=cols;i++){
   auto& q=get(i,j);
   V a=get(i==cols?(loop?1:i):i+1,j).p-get(i==0?(loop?cols-1:0):i-1,j).p;
   V b=get(i,j==rows?j:j+1).p-get(i,j==0?0:j-1).p;
   q.n=norm(cross(a,b));if(len(q.n)<.2)q.n=Z;
   if(i&&j)for(auto v:{get(i-1,j-1),get(i,j-1),q,get(i-1,j-1),q,get(i-1,j)})verts[nv++]=v;
  }
 }
 struct Dot{V p,c;float u,v;};
 // A sweep along a quadratic curve, with a continuously changing radius.
 void lock(V a,V b,V c,float r0,float rm,float r1,V tint,int mat=42,int rings=6,float ratio=.58){
  V d=norm(c-a),anchor=fabsf(d.z)>.9?Y:Z;
  if(fabsf(d.y)>.88&&fabsf(a.x)>78)anchor=norm(V{a.x*.01f,0,.34f});
  V axis=norm(cross(d,anchor));
  if(!near)rings=std::max(2,rings/2);
  sheet(near?7:4,rings,mat,[&](float u,float t){
   V start=mix(a,b,t),end=mix(b,c,t);
   V p=mix(start,end,t),n=norm(cross(axis,norm(end-start)));
   V w=norm(cross(n,end-start));
   float r=lerp(r0,r1,t)+4*t*(1-t)*(rm-(r0+r1)*.5f);
   float h=TAU*u;
   return Dot{p+(w*cosf(h)+n*(sinf(h)*ratio))*mx(.11,r),tint*(.78+.22*sinf(t*PI)),u*.45f,t};
  },true);
 }
 template<class Point>void stroke(Point point,float radius,V col,int mat=46,int pieces=12){
  if(!near&&radius<1.9)return;
  if(!near)pieces=std::max(3,pieces/2);
  sheet(pieces,1,mat,[&](float t,float v){
   V p=point(t),d=point(t+.01)-point(t-.01);
   float width=radius*(.13+.87*sqrtf(mx(0,sinf(t*PI))));
   V a=p+norm(V{-d.y,d.x,0})*((2*v-1)*width);
   a.z+=z(a.x,a.y)-z(p.x,p.y);
   return Dot{a,col,t,v};
  });
 }
 void line(float x,float y,float x1,float y1,float thick,V c,int mat=46){
  stroke([&](float t){return at(lerp(x,x1,t),lerp(y,y1,t),1.42);},thick,c,mat);
 }
 void headBase(){
  // Dense sampling on the facial side, less geometry behind the ears.
  sheet(near?(Art50::enabled?104:86):36,near?(Art50::enabled?104:86):36,40,[&](float u,float v){
   float t=(u-.5)*2;t=PI*t*(.46+.54*t*t);
   float y=-145+295*v;
   Section r=cut(y,fem);
   float x=r.half*sinf(t),c=cosf(t);
   float d=c<0?.5f*(r.front+r.back+(r.front-r.back)*c):depth(x,y,r);
   V base=c<0?skin*.89:mix(skin,chroma(x,y),.43f);
   return Dot{{x,y,d},base,u*1.26f,1-v};
  },true);
 }
 void eyes(float s){
  float width=role==3?22.4:role==2?19.3:21,open=old?4.94:role==3?7.1:role==2?6.25:young?5.45:5.8;
  width*=.84f;open*=.96f;
  if(personality){width*=.95f+.035f*personality;open*=.91f+.05f*personality;}
  float slant=kai&&s<0?3.25:role==3?5.35:role==2?.42:young?2.1:1.42;
  V lash={.019,.009,.008},upper=skin*V{.71,.44,.44};
  auto corner=[&](float t){return slant*t-1.3*t*t+(old?-1:0);};
  auto curve=[](float t){return mx(0,1-t*t);};
  auto eyeZ=[&](float t,float y){return z(s*(36.8f+width*t),y)+1.8f+curve(t)*mx(0,5.92f-y*y*.055f);};
  V iris=role==7?V{.053,.251,.187}:role==3?V{.04,.473,.376}:role==2?V{.099,.221,.24}:kai?V{.26,.127,.032}:V{.124,.066,.025};
  sheet(near?24:10,near?9:4,45,[&](float u,float v){
   float t=2*u-1,y=corner(t)+curve(t)*open*(v*1.87f-.78f);
   return Dot{{s*(36.8f+width*t),y,eyeZ(t,y)},iris,s*(t*width+.5f)/7.15f,(y-1.2f)/7.15f};
  });
  for(int sign:{-1,1}){
   bool top=sign==1;
   auto lid=[&](float t){return corner(t)+curve(t)*open*(top?1.09f:-.78f);};
   sheet(near?24:10,4,40,[&](float u,float v){
    float t=2*u-1,x=s*(36.8f+t*width),yy=lid(t),y=yy+sign*(.5+curve(t)*(top?9:10))*v;
    float a=eyeZ(t,yy)+1.3,d=z(x,y)+.2;
    float zz=lerp(a,d,v)+(top?3:1.6)*sinf(PI*v)*curve(t);
    V co=mix(top?upper:skin*V{.97,.65,.54},chroma(x,y),v);
    return Dot{{x,y,zz},co,u*.2f,v*.06f};
   });
   stroke([&](float u){float t=2*u-1,y=lid(t);return V{s*(36.8f+width*t),y,eyeZ(t,y)+2.53f};},top?.67:.33,top?lash:upper*.43f,46,18);
   if(near)stroke([&](float u){float t=2*u-1,x=s*(36.8f+(width+2)*t),y=lid(t)+sign*(3+curve(t)*(top?6:9));return at(x,y,1.98);},top?.83:.65,upper*.65f);
  }
  // Crescent eyebrows and small painted crow's-feet.
  V brow=old?V{.078,.061,.052}:hair*.77;
  if(role==3)brow={.137,.074,.047};
  float arch=kai&&s<0?8:role==2?3.6:role==3?6:young?(s>0?1.12:-.5):0;
  auto eyebrow=[&](float t){
   float x=13+t*55,y=17+(role==3?11:role==2?4:young?5:7)*sinf(t*PI*.96)+arch+(young?8.7*t-4.9:0)-(fem?5:8)*t*t*t;
   return at(s*x,y,3.35);
  };
  float wide=old?6.32:role==2?4.6:role==3?3.2:4.0;
  stroke(eyebrow,wide*.78f,brow,42,18);
  if(near)for(int j=0;j<12;j++){
   float t=.008+j*.076;
   V a=eyebrow(t),b=eyebrow(t+.135);a.z+=4;b.z+=4;
   lock(a-Y*(wide*.52),mix(a,b,.5)+Y*(2+2*cosf(j*2.1))+Z*2,b+Y*(wide*.62),.47,1.39,.08,brow*(1.18+.29*sinf(j*3.66)),42,3);
  }
  if(old&&near){
   for(int k=0;k<2;k++){
    stroke([&](float u){return at(s*(19+51*u),-7-13*sinf(PI*u)+6*u-4*k,2.5);},1.1,skin*.42);
    stroke([&](float u){return at(s*(4+u*6+k*8),27+u*16+1.4f*sinf(u*5),1.85);},1.32,skin*.42f);
   }
  }
  if(near&&(old||kai)){
   // Tapered glazes sit on the sculpted anatomy, with paired dark and light edges.
   auto glaze=[&](V c,float w,float x1,float y1,float x2,float y2,float bend){
    stroke([&](float u){return at(s*lerp(x1,x2,u),lerp(y1,y2,u)+bend*sinf(PI*u),1.03);},w,c,46,14);
   };
   glaze(skin*V{.47,.38,.43},1.59,25,-9,68,-10,-6.6);
   glaze(skin*V{1.04,.87,.74},1.46,34,-20,64,-14,-1.53);
   glaze(skin*V{1.29,1.16,1.04},1.57,48,-34,80,-21,1.4);
   glaze(skin*V{.57,.58,.65},1.42,54,-40,76,-31,2.62);
   glaze(skin*V{.59,.45,.37},1.24,38,-63,24,-47,.7);
   if(s<0)glaze(skin*1.25,1.44,5,6,4,-29,1.73);
   if(old)glaze(skin*.45,1.41,39,-24,81,-19,-3.44);
  }
  if(old||kai)for(int k=0;k<3;k++)line(s*63,k*2-5,s*(79+k*2),k*7-12,.97,skin*.44f);
 }
 void noseMouth(){
  for(int s:{-1,1}){
   stroke([&](float t){float x=s*(6+14*t),y=-51+3*t+sinf(PI*t)*2.7;return at(x,y,2.85);},2.19,V{.064,.027,.019});
   stroke([&](float t){float x=s*(18+7*sinf(PI*t)),y=-34-18*t;return at(x,y,1.33);},.83,skin*V{.64,.49,.39});
   if(old||kai)stroke([&](float t){return at(s*(24+24*t-5*t*t),-45-44*t+6*t*t,1.4);},1.5,skin*V{.49,.37,.33});
  }
  float wid=role==3?35:role==2?29:old?37:young?34:35;
  auto split=[&](float t){return -77+1.5*bell(t,.24)-1.8*t*t+(young?1.76*t-2.11f*sq(t):kai?7*sq(t)+4*t:role==2?-2.6f*t*t+2:role==3?2.5*t*t:0);};
  for(int sign:{-1,1}){
   bool top=sign==1;
   sheet(near?22:12,5,40,[&](float u,float v){
    float t=2*u-1,x=wid*t,fall=1-t*t;
    float h=top?5.8+2.1*bell(fabsf(t)-.26,.24)-1.8*bell(t,.13):8.;
    float y=split(t)+sign*(.6+fall*h*v);
    V tint=skin*(top?V{.82,.59,.58}:V{1.03,.71,.68});
    if(fem)tint=tint*V{1.01,.87,.77};
    return Dot{at(x,y,.63+fall*(3.1*(1-v)+2.3*sinf(v*PI))),mix(tint,chroma(x,y),v*v),u*.18f,v*.04f};
   });
  }
  // Interior strip expands from the seam as jaw opens; UV.y identifies lower edge.
  sheet(near?30:14,3,6100,[&](float u,float v){
   float t=u*2-1,fall=1-t*t,x=wid*t,y=split(t)-.65f*v*fall;
   return Dot{at(x,y,1.0f+3.8f*fall),V{.062,.014,.011},u,v};
  });
  stroke([&](float u){float t=u*2-1;return at(wid*t,split(t),1.1+3.5*(1-t*t));},.76,V{.063,.024,.018},46,24);
 }
 void ears(float s){
  V p={s*101,-22,-13};
  oval(p,{16,38,17},40,skin*V{1,.76,.71},X,12,8);
  oval(p+V{4*s,2,10},{9,24,9},40,skin*V{.59,.32,.29},X,10,7);
  lock(p+V{6*s,-19,7},p+V{31*s,44,0},p+V{-3*s,31,8},2,6,3,skin,40,9,1);
  if(role==2||role==3||kai||young){
   V gear=p+V{11*s,-12,7};
   oval(gear,{6,14,11},39,gold,X,12,6);
   oval(gear+V{s*4,0,2},{4,9,9},33,(kai?V{1.96,.49,.036}:V{.025,.72,.87}),X,12,6);
   if(role==3||kai){
    tube(gear-Y*8,gear-Y*37,1.3,1.3,1,gold);
    oval(gear-Y*41,{4,6,4},1,gold,X,8,6);
   }
  }
 }
 void hairStyle(){
  bool shaved=role==2,cap=role==4;
  float extra=shaved?.83f:cap?21:eren?9:13;
  auto base=[&](float t){
   float c=cosf(t),h=lim((c-.26f)*2.3f);
   float cut=lerp(-58,77,soft((c+.44f)*.81));
   cut+=h*(eren?5:kai?1:-7)+5*sinf(t*7)*h-11*bell(t,.24);
   if(cap)cut=lerp(-79,58,soft((c+.6f)*.8f));
   return cut;
  };
  auto scalp=[&](float t,float v){
   float y=lerp(base(t),149.94f,v);
   Section r=cut(y,fem);
   float c=cosf(t),x=sinf(t)*r.half;
   float z0=c>0?depth(x,y,r):.5f*(r.front+r.back+(r.front-r.back)*c);
   V normal=norm({sinf(t),mx(0,y-46)*.014f,cosf(t)});
   return V{x,y,z0}+normal*extra*(.87f+.13f*cosf(t*15))*(1-.8f*powf(v,15));
  };
  sheet(near?52:26,near?19:10,cap?43:42,[&](float u,float v){
   float t=(u-.5f)*TAU;
   V c=cap?V{.63,.14,.096}:hair;
   if(shaved)c=mix(skin*.21f,c,.26f);
   return Dot{scalp(t,v),c,u*(cap?2:3),1-v};
  },true);
  if(shaved)return;
  if(!cap){
   for(int i=-11;i<=11;i++){
    float w=i/11.f,t=w*1.53f;
    V p=scalp(t,.025)+Y*(2*sinf(i*4.1f)),q=scalp(t,.78);
    float crest=kai?17:eren?7:role==3?7:12;
    V curl=V{1.13f*q.x+(kai?61:young?-21-13*sinf(i): -32),(young?135:163)+crest-45*w*w+(young?12*sinf(i*1.4f):0),q.z+36};
    V end=V{w*61+(kai?28:-9),148-71*w*w,-71-28*w*w};
    V col=hair*(.96+.39*cosf(i*5.151));
    lock(p-Y*6-Z*7,curl+Y*15,end,.32,18,7,col,42,10,.76);
    if(near){
     for(int b=0;b<3;b++){
      float d=sinf(i*3.14f+b*1.97f+i*1.27f);
      lock(p+X*(6*d)-Y*(2-3*d),curl+Y*(29+d*7)+X*(11*d)+Z*7,end+X*(d*13),.12,1.18f+.32f*d,.08,col*(1.3f+.54f*d),42,14,.62);
     }
     lock(p+X*1.5f+Z*1.5,curl+Y*37+Z*10,end-Y*8,.12,1.62,.21,col*1.5f,42,12,.64);
     lock(p-Y*7+X*4,curl+Y*31+Z*8,end+Y*3,.11,7,.1,col*1.19,42,11);
    }
   }
   for(int s:{-1,1}){
    for(int j=0;j<6;j++){
     float a=s*(.98+j*.12);
     V p=scalp(a,.27);
     lock(p,{s*118.f,66-j*3.f,9},{s*97.f,-20.f-j*5,-87.f},6,17,2,hair*(.72+.11*j),42,9);
    }
    lock({s*94.f,66,37},{s*103.f,16,37},{s*94.f,-28,23},11,14,2,hair);
   }
   if(young||eren||role==3||role==7){
    V knot={-2,120,-106};
    oval(knot,{67,46,51},42,hair,X,16,10);
    for(int j=0;j<11;j++){
     float a=j*2.37f;
     V bump={sinf(a)*29,cosf(a)*24,0};
     lock(knot+bump,knot+bump*2.18f+V{17,23,-101},knot+bump+V{23,-41,-54},8,20,3,hair*(.85f+.37*cosf(j*1.8f)));
    }
    if(young){
     // Swept lengths, short flyaways under the madder tie, and a low tied tail.
     for(int s:{-1,1})for(int i=0;i<9;i++){
      float h=1.75f*i;
      V q={s*(91.f-3*i),69.f-7*i,-12-4*h};
      V r={s*(131+18*cosf(h)),-49-5*h,-124.f+8*i};
      V z={s*(95+47*sinf(h)),-167.f-9*i,-66.f-9*i};
      lock(q,r,z,12,22,1.4,hair*(.76+.37*sinf(h)),42,11,.53);
      if(near)lock(q+X*5,r+X*(s*34.f),z-X*11-Y*12,3,4.1,.19,hair*1.31,42,11,.6);
      if(i<5)lock({s*(63.f+6*i),69,92},{s*(113.f-4*i),40,88},{s*(98.f-6*i),-27.f-9*i,40.f+10*i},3,4.2,.1,hair,42,11,.7);
     }
     tube(knot-Y*24-Z*19,knot-Y*43-Z*19,43,38,1,gold,15);
     for(int j=0;j<9;j++){
      float h=j*2.4;
      V start=knot+flat(h)*20-Y*37-Z*21;
      lock(start,start+V{32,-82,-51},start+V{69,-192,-12},15,20,1,hair*(.84+.28*cosf(j*1.81)),42,10);
     }
    }
   }
   if(role==3){
    for(int j=0;j<14;j++){
     float x=-74+9.8f*j;
     lock({x,109,76},{x+71,66+(float)j,143-3.f*j},{57.f+3*j,18.f-4*j,81.f-3*j},3,9.7,.21,hair*(.94+.37*sinf(j*2.4)),42,12,.65);
    }
   }
   if(kai||role==3||young){
    float s=kai?1:-1;
    for(int i=0;i<4;i++){
     V p={s*(45.f+i*6),130,69},b={s*(96.f+i*5),56,128},q={s*(65.f+i*7),16.f-11*i,76.f-i*6};
     lock(p,b,q,11,9-i,1,hair*(1+.12*i),42,12,.68);
    }
   }
  }
  if(old||role==3||role==7){
   for(int s:{-1,1}){
    for(int j=0;j<7;j++){
     V p={s*(88.f+4*j),36.f,-51.f-j*9};
     lock(p,p+V{s*34.f,-154,-62},p+V{43.f*s,-323.f-j*8,15},18,29,4,hair*(.72+.19*cosf(j*3)),42,8);
    }
    if(cap)lock({s*88.f,73,63},{s*122.f,-61,26},{s*162.f,-311,77},11,47,32,{.34,.025,.021},47,14,.85);
    for(int j=0;j<13;j++){
     float flip=j%2?1:-1;
     V p={s*(104.f+2.95f*j),-36.f-j*21,2.f+j*7.6f};
     V r={flip*13,-10,6};
     if(j==4||j==10)tube(p+Y*5,p-Y*19+Z*7,20,19,1,gold,14);
     else lock(p-r,p+V{0,-18,24},p+r-Y*26,12,21,11,hair*(.82+.23*sinf(j*5)),42,5,.69);
    }
   }
  }
  if(!fem&&!young)for(float s:{-1.f,1.f}){
   V tint=eren?V{.145,.114,.096}:hair;
   int count=near?12:5;
   for(int j=0;j<count;j++){
    float t=float(j)/count;
    V p=at(s*(1+15*t),-54-4*t,1);
    V c=at(s*(19+12*t),-61-10*t,16);
    V e=at(s*(54-26*t),-97+24*t+(kai?13:0),8);
    lock(p,c,e,.29,eren?9:kai?5.2:2.7,.24,tint*(.81+.43*cosf(j*2.7)),42,6,.74);
   }
   if(eren||kai)for(int j=0;j<(near?26:9);j++){
    float t=j/(near?26.f:9.f),x=s*(1+(kai?42:89)*t);
    float h=(kai?-102:-92)+(kai?-3:61)*t*t+7*sinf(j*4.6);
    V p=at(x,h,-.94);
    V c={x*(eren?.961f:1.12f)+4*cosf(j*2.41),h-(eren?54:23),p.z+34-14*t+(eren?20:0)};
    V end=eren?V{x*.69f+8*cosf(j*2.66)+s*6,-248+97*t*t+16*sinf(j*13.4),176-64*t*t}:at(x*.73f,-143+17*t*t,6);
    if(!eren)c=at(x*.93f,h-18,8);
    lock(p,c,end,.06,eren?13:kai?5.4:4.5,.27,tint*(.86+.55*cosf(j*2.43)),42,7,.85);
    if(near&&eren){
     lock(p+Z*3,c+Z*18,end+V{6,-9,3},.15,2.15,.19,tint*(1.22+.92*sinf(j*2.6)),42,9);
    }
   }
  }
 }
 void markings(){
  if(role==7){
   // Twin bronze lenses and a pair of enamel drops for Esma's apothecary.
   for(int s:{-1,1}){
    V col={1.37,.81,.31};
    auto rim=[&](float a){return V{s*(42+32*cosf(a)),29*sinf(a)-2,125-8*cosf(a)};};
    for(int i=0;i<32;i++)tube(rim(i*TAU/32),rim((i+1)*TAU/32),1.44,1.44,1,col,6);
    tube(rim(0),{s*102.f,2,3},1.4,1.8,1,col,6);
    tube(rim(PI),{0,6,136},1.6,1.7,1,col,6);
    V bead={s*102.f,-51,17};
    tube(bead,bead-Y*24,1.5,1.5,1,col,6);
    oval(bead-Y*27,{5,9,5},33,{.04,.83,.61},X,9,6);
   }
  }
  if((eren||role==4)&&!variant){
   V ink=eren?V{.03,.065,.083}:V{.119,.017,.008};
   for(int s:{-1,1}){
    line(s*4,24,s*4,77,2.2,ink);
    line(s*4,36,s*24,51,2.64,ink);line(s*25,51,s*16,61,1.9,ink);
    for(int j=0;j<3;j++)line(s*10,47+j*8,s*22,57+j*8,1.76,ink);
    if(!eren)for(int j=0;j<3;j++){
     line(s*(55+10*j),-16,s*(49+10*j),-34,2.6,ink);
     line(s*(49+10*j),-34,s*(65+10*j),-51,2.14,ink);
    }
   }
  }
  if(young||role==2){
   line(-68,33,-57,6,1.3,skin*1.20);line(-55,-6,-38,-56,1.35,skin*1.17);
   line(-57,-6,-40,-56,.87,skin*.49);
  }
  if(role==3){
    for(int j=0;j<14;j++){
     float x=-74+9.8f*j;
     lock({x,109,76},{x+71,66+(float)j,143-3.f*j},{57.f+3*j,18.f-4*j,81.f-3*j},3,9.7,.21,hair*(.94+.37*sinf(j*2.4)),42,12,.65);
    }
   }
   if(variant==9){
   for(int j=0;j<3;j++){
    line(73-j*8,-14,53-j*7,-44,1.8,{.3,.064,.02});
    line(53-j*7,-44,66-j*8,-55,1.36,{.67,.25,.027},1);
   }
   line(-61,38,-45,5,1.72,skin*1.34);
  }
  if(young){
   for(int j=0;j<2;j++){
    float x=55+j*11;
    line(x,-16-j*3,x-2,-42-j*4,1.2,skin*.76f);
    line(x-2,-42-j*4,x-5,-52-j*5,.65,skin*.72f);
   }
   for(int j=0;j<14;j++)for(int s:{-1,1}){
    float t=j/13.f;
    V a=at(s*(1+17*t),-53-5*t,2.5),b=at(s*(12+28*t),-65-17*t*t+1.77*sinf(j),3.3);
    lock(a,at(s*(8+24*t),-61-3*t,6),b,.52,1.36,.12,hair*(1.13+.31*sinf(j*3.71)),42,6);
    float q=s*(1.1f+23.5f*t);
    V l=at(q,-98-17*t*t,2.1);
    lock(l,at(q*.875,-117-5*t,8.1),at(q*.63,-141+19*t*t+3*cosf(j*4.3),3.5),.30,1.24,.10,hair*(1.08+.89*sq(sinf(j*1.83))),42,7);
    // Cheek stubble is baked into the continuous skin tint; avoid subpixel intersecting geometry.
   }
  }
  if((kai||role==3)&&!variant){
   int s=kai?1:-1;
   V c=kai?V{.69,.33,.034}:V{.013,.45,.376};
   line(s*88,36,s*76,6,2.9,c,kai?1:33);
   line(s*76,6,s*82,-21,2.1,c,kai?1:33);
   line(s*82,-21,s*66,-33,1.76,c,kai?1:33);
   oval(at(s*78,1,3),{4,5,4},33,kai?amber:V{.067,1.34,1.42},X,8,5);
  }
 }
 void build(){
  fem=(role>=2&&role<=4)||role==7;old=role==4||role==0;kai=role==1;eren=role==0;young=role==6;
  skin=role==7?V{.52,.292,.187}:eren?V{.43,.214,.138}:role==2?V{.551,.323,.241}:role==3?V{.67,.447,.34}:role==4?V{.396,.195,.099}:kai?V{.467,.23,.143}:V{.395,.227,.158};
  hair=role==7?V{.108,.052,.041}:eren?V{.17,.16,.141}:role==4?V{.174,.147,.116}:role==3?V{.595,.54,.449}:V{.045,.032,.027};
  if(variant==8){old=true;hair={.186,.154,.145};skin={.593,.345,.231};}
  if(variant==9){hair={.124,.043,.019};skin={.498,.236,.131};}
  if(variant==10){hair={.024,.021,.034};skin={.414,.24,.169};}
  if(variant==11){hair={.43,.38,.294};skin={.62,.39,.238};}
  if(variant==12){hair={.064,.036,.047};skin={.42,.193,.116};}
  if(personality){const V tone[]={ {1,1,1},{.92f,.86f,.83f},{1.15f,1.10f,.93f},{.82f,.87f,.96f} };
   skin=skin*tone[personality];hair=hair*(.85f+.19f*personality);
  }
  headBase();
  eyes(-1);eyes(1);noseMouth();ears(-1);ears(1);hairStyle();markings();
  // Original subdermal terminal on temple; nonuniform resident augmentations.
  if(young||personality==2){
   float side=young?-1.f:1.f;
   V c={.065f,.092f,.104f},edge={.21f,.24f,.25f},glow={.04f,.51f,.63f};
   V a=at(side*79,31,1.6f),b=at(side*88,19,2.1f),d=at(side*82,-7,2.1f),e=at(side*70,5,2.1f);
   quad(a,b,d,e,39,c);
   line(side*79,31,side*88,19,1.25f,edge,39);
   line(side*82,-7,side*70,5,1.4f,edge,39);
   line(side*78,8,side*83,17,1.3f,glow,33);
   oval(at(side*79,11,2.5f),{2.1f,2.3f,1.25f},33,glow,X,8,5);
  }
 }
};
// Static meshes stay resident on the GPU. A per-instance transform keeps facial
// geometry out of the per-frame host buffer, also in the mirror and depth pass.
struct Cache{u32 vao,vbo;int size;};
Cache heads[104][2]={};
struct Instance{Cache* mesh;Mat pose;V faceDrive;};
Instance list[24];int count=0;
V previewFace={-1,-1,-1};
void place(V pos,V side,V front,int role,bool close,V faceDrive={}){
 int id=role;
 if((zone==8||zone==11)&&role==3)id=8;
 if(zone==10&&role==3)id=9;
 if(zone==6&&role==3)id=10;
 if(zone==6&&role==0)id=11;
 if(zone==8&&role==0)id=12;
 int temperament=Living::activeID<0?0:1+(Living::activeID%3);
 Cache&cache=heads[id+13*temperament+(Art50::enabled?52:0)][close];
 if(!cache.vao){
  int start=nv;
  Head h{};h.variant=id>=8?id:0;h.personality=temperament;h.role=role;h.near=close;h.build();
  cache.size=nv-start;
  V scale={role==0?.001105f:role==2?.000964f:role==3?.001036f:role==4?.001084f:.00104f,role==0?.00109f:role==3?.000982f:role==4?.000961f:.00102f,.00104f};
  for(int i=start;i<nv;i++){
   V& p=verts[i].p;
   if(role==7)p.x*=1-.103f*soft((-p.y-28)/103);
   if(role==3)p.x*=1-.143f*soft((-p.y-33)/93);
   if(role==2)p.x*=1+.045f*soft((-p.y-43)/68);
   if(role==4)p.x*=1+.096f*soft((-p.y-53)/81);
   if(role==6){
    p.x*=1-.108f*soft((-p.y-37)/84)+.031f*bell(p.y+84,14);
    p.y-=4.3f*soft((-p.y-21)/91);
    p.z+=2.7f*soft((-p.y-78)/55);
   }
   if(role==1)p.x*=1-.115f*soft((-p.y-55)/86);
   if(id==8){p.x*=1.077f;p.y*=1.035f;}
   if(id==9){p.y*=.973f;p.x*=1+.21f*soft((-p.y-25)/102);}
   if(id==10)p.x*=.937f;
   if(id==11)p.y*=.927f;
   if(id==12)p.x*=.885f;
   if(temperament){p.x*=.95f+.025f*temperament;p.y*=1.035f-.015f*temperament;p.z*=.97f+.022f*temperament;
    p.x*=1+(temperament-2)*.072f*soft((-p.y-28)/112);}
   V stretch=scale*V{.86f,.85f,.90f};
   p=p*stretch;
   V& n=verts[i].n;n=norm(V{n.x/stretch.x,n.y/stretch.y,n.z/stretch.z});
  }
  glGenVertexArrays(1,&cache.vao);glBindVertexArray(cache.vao);
  glGenBuffers(1,&cache.vbo);glBindBuffer(ARRAY,cache.vbo);
  glBufferData(ARRAY,cache.size*sizeof(Vertex),verts+start,0x88e4);
  for(int i=0;i<4;i++){glEnableVertexAttribArray(i);glVertexAttribPointer(i,3,FLOAT,0,sizeof(Vertex),(void*)(long)(12*i));}
  nv=start;
 }
 V up=norm(cross(side,front));
 Mat pose={{side.x,side.y,side.z,0,up.x,up.y,up.z,0,front.x,front.y,front.z,0,pos.x,pos.y,pos.z,1}};
 if(count>=24)fail("Face instance limit");
 list[count++]={&cache,pose,previewFace.x>=0&&role==6?previewFace:faceDrive};
}
void draw(){
 uni("anatomy",1);
 for(int i=0;i<count;i++){
  auto &a=list[i];uni("model",a.pose);uni("faceMotion",a.faceDrive);
  glBindVertexArray(a.mesh->vao);glDrawArrays(TRI,0,a.mesh->size);
 }
 uni("anatomy",0);
}
}
