#version 330 core
in vec3 P,N,C,restPoint;
uniform bool anatomy;
in vec2 uv;
flat in int mat;
uniform sampler2DArray sculptBake;
uniform bool useSculptBake;
out vec4 outCol;
uniform sampler2DArray albedoTex,normalTex;
uniform sampler2DShadow shadowTex;
uniform sampler2D mirrorTex,leaves;
uniform sampler2DArray weft,warp;
uniform vec3 feelPos[4],feelCol[4];
uniform vec3 eye,sun,seals,stepWave,walker,contact1,contact2;
uniform mat4 lightVP;
uniform vec2 screen;
uniform float time,opened,raidFire,rain,wetness,reflectPlane;
uniform bool cityWet;
uniform bool reflected,useShadow,useMap,useColor,useSSS,useMirror;
uniform int quality,zone;
uniform sampler2DArray detail,slope,pbrColor,pbrNormalRough;
uniform bool art50;
uniform float daylight,twilight;
#define lightColor (art50 ? mix(vec3(.18,.31,.65),mix(vec3(4.24,4.38,4.50),vec3(5.45,2.95,1.42),twilight*.80),daylight) : vec3(5.26,4.71,3.89))
const vec3 gem=vec3(0.,3.91,-4.65);
const vec3 jade=vec3(.076,.985,.77);
const vec3 orange=vec3(1.,.352,.064);
const vec3 beacon[3]=vec3[3](vec3(-4.37,2.02,6.4),vec3(4.37,2.02,1.3),vec3(0,2.02,-7.35));
float sat(float a){return clamp(a,0.,1.);}
float sq(float a){return a*a;}
float lum(vec3 a){return dot(a,vec3(.2126,.7152,.0722));}
float shadow(vec3 n){
 if(!useShadow)return 1.;
 vec4 s=lightVP*vec4(P+n*.021,1.);
 vec3 p=s.xyz*.5+.5;
 if(any(greaterThan(abs(p-.5),vec3(.497))))return 1.;
 p.z-=.00017+.00031*(1.-abs(dot(n,sun)));
 vec2 d=1./vec2(textureSize(shadowTex,0));
 if(reflected||quality==0)return texture(shadowTex,p);
 if(quality==1||dot(P-eye,P-eye)>324.){
  float k=texture(shadowTex,p+vec3(vec2(-.55,-1.15)*d,0.));
  k+=texture(shadowTex,p+vec3(vec2(1.15,-.55)*d,0.));
  k+=texture(shadowTex,p+vec3(vec2(-.55,1.15)*d,0.));
  k+=texture(shadowTex,p+vec3(vec2(1.15,.55)*d,0.));
  return k*.25;
 }
 float k=0.;
 for(int i=-1;i<=1;i++)for(int j=-1;j<=1;j++)k+=texture(shadowTex,p+vec3(vec2(i,j)*d*1.18,0.));
 return k/9.;
}
vec3 air(vec3 col,vec3 ray,float dist){
 float sunward=pow(max(dot(ray,sun),0.),6.);
 float under=exp(-max(P.y,0.)*.39);
 float heat=.35+.65*sunward;
 vec3 fog=mix(vec3(.147,.265,.343),vec3(.658,.564,.421),heat*.64);
 float tau=.0021*dist+.019*max(0.,dist-14.)*under+.006*max(0.,dist-21.);
 fog+=vec3(1.,.73,.49)*sunward*.24;
 if(zone==0){
   // Amber streaks from the east settle above cool haze along the valley floor.
   float shaft=pow(max(0.,dot(ray,normalize(vec3(-.41,.23,-.88)))),5.);
   fog=mix(vec3(.068,.164,.182),vec3(.75,.532,.318),shaft*.75);
   tau=.0062*dist+.022*max(0.,dist-8.)*(.48+.52*under)+.016*max(0.,dist-16.);
  }
 if(zone==3){
  fog=mix(vec3(.1,.218,.238),vec3(.75,.623,.39),pow(max(0.,dot(ray,sun)),3.));
  fog=mix(fog,vec3(.033,.086,.109),smoothstep(111.,196.,P.x)*.94);
  tau=.006*dist+.028*max(0.,dist-10.)+.014*max(0.,dist-27.);
 }
 if(zone==1){fog=vec3(.065,.109,.152)+vec3(.09,.044,.025)*sunward;tau=.0035*dist+.012*max(0.,dist-19.);}
 if(zone==12){fog=mix(vec3(.45,.35,.24),vec3(1.35,.79,.26),sunward);tau=.011*dist+.037*max(0.,dist-49.);}
 if(zone==4||zone==5){fog=mix(vec3(.27,.39,.37),vec3(1.37,.84,.33),sunward);tau=.017*dist+.062*max(0.,dist-14.);}
 if(zone==6||zone==9){fog=zone==6?vec3(.023,.133,.174):vec3(.26,.065,.027);tau=.017*dist;}
 if(zone==8){fog=mix(vec3(.044,.070,.108),vec3(.36,.195,.136),sunward);tau=.007*dist+.024*max(0.,dist-16.);}
 if(zone==11){fog=mix(vec3(.12,.102,.19),vec3(.47,.35,.28),sunward);tau=.006*dist+.018*max(0.,dist-20.);}
 if(zone==10){fog=vec3(.063,.117,.187);tau=.019*dist+.043*max(0.,dist-12.);}
 if(zone==7){fog=vec3(1.24);tau=.017*dist+.06*max(0.,dist-14.);}
 if(zone==13){fog=vec3(.034,.107,.16);tau=.019*dist;}
 if(zone==14){fog=vec3(.143,.043,.012);tau=.022*dist;}
 if(zone==15){fog=vec3(.029,.059,.102);tau=.023*dist;}
 if(zone==16){fog=vec3(.016,.064,.078);tau=.036*dist;}
 if(zone==17){fog=vec3(.063,.119,.13);tau=.018*dist+.028*max(0.,dist-13.);}
 if(zone==21){fog=vec3(.047,.09,.19);tau=.019*dist+.028*max(0.,dist-15.);}
 if(zone==18){fog=vec3(.16,.044,.125);tau=.034*dist;}
 if(zone==2)fog*=vec3(.43,.32,.67);
 // Clear interaction range; deeper silhouettes retain atmospheric separation.
 if(zone!=7){fog*=zone==3?.30:zone==0?.52:.61;tau*=zone==3?.43:zone==0?.57:.70;}
 if(rain>.005){
  fog=mix(fog,vec3(.052,.094,.136),rain*.53);
  tau+=rain*(.007*dist+.006*max(0.,dist-7.)*exp(-max(P.y-1.,0.)*.23));
  col*=mix(vec3(1.),vec3(.66,.78,.88),rain*.52);
 }
 if(art50){fog=mix(fog*vec3(.23,.35,.66),fog,daylight);fog+=vec3(.085,.032,.015)*twilight*daylight;}
 return mix(col,fog,1.-exp(-tau));
}
vec3 mapped(vec3 n,vec2 m,float force,vec2 coords){
 if(force<.001)return n;
 vec3 a=dFdx(P),b=dFdy(P);
 vec2 uvx=dFdx(coords),uvy=dFdy(coords);
 vec3 t=a*uvy.y-b*uvx.y,s=b*uvx.x-a*uvy.x;
 float signuv=sign(uvx.x*uvy.y-uvx.y*uvy.x);
 return normalize(n+(t*m.x+s*m.y)*force*signuv*inversesqrt(max(1e-15,max(dot(t,t),dot(s,s)))));
}
vec3 art50Bounce(vec3 n,vec3 a){
 if(!art50||!(zone==0||zone==1||zone==8||zone==11||zone==9||zone==13||zone==14))return vec3(0.);
 float edge=zone==0?5.25:zone==1?4.75:zone==8||zone==11?9.25:8.78;
 float height=zone==0?2.2:zone==1?2.9:zone==8||zone==11?3.5:1.8;
 float z=clamp(round((10.4-P.z)/6.),0.,2.);
 vec3 q=vec3(sign(P.x)*edge,height,10.4-z*6.)-P;
 float d=dot(q,q);
 vec3 tint=zone==0?vec3(.1,.99,.72):zone==1?vec3(1.32,.12,.51):zone==8?vec3(1.1,.09,.06):zone==11?vec3(.19,.68,1.14):vec3(1.25,.42,.065);
 return tint*(a*.88+vec3(.018))*(.15+.85*sat(dot(n,q*inversesqrt(d+.0002))))*(1.0+.85*(1.-daylight))/(1.1+d*.91);
}
vec3 illuminate(vec3 n,vec3 v,vec3 a,float r,float m,float nl){
 vec3 h=normalize(v+sun);
 float nv=max(dot(n,v),.005);
 float nh=sat(dot(n,h)),hv=sat(dot(h,v));
 float alpha=sq(max(.085,r)),a2=alpha*alpha;
 float D=a2/(3.14159*sq(nh*nh*(a2-1.)+1.));
 float k=sq(r+1.)*.125;
 float G=1./(4.*mix(nv,1.,k)*mix(nl,1.,k));
 vec3 f0=mix(vec3(.041),a,m);
 float om=1.-hv,om2=om*om;
 vec3 F=f0+(1.-f0)*(om2*om2*om);
 return ((1.-F)*(1.-m)*a*.31831+min(vec3(12.),D*G*F))*nl;
}
vec3 lamps(vec3 n,vec3 base){
 if(zone==3){
  vec3 d=P-vec3(P.x< -96.?-171.7:-1.7,1.32,P.x< -96.?0.:sign(P.z)*172.);
  return base*vec3(6.,2.4,.57)*(.9+.117*sin(time*5.17))/(.4+dot(d,d));
 }
 if(zone==10){vec3 d=vec3(.4,1.3,1.5)-P;return base*vec3(10.,3.4,.69)*(.91+.13*cos(time*6.))/(.72+dot(d,d));}
 if(zone==4){vec3 d=P-vec3(0.,.49,-3.);return base*vec3(7.,2.8,.37)/(.82+dot(d,d));}
 if(zone==8){
  vec3 d=vec3(abs(P.x)-1.61,P.y-3.22,P.z-3.55);
  vec3 b=vec3(abs(P.x)-6.62,P.y-2.15,P.z-3.7);
  vec3 c=vec3(abs(P.x)-4.66,P.y-1.85,mod(P.z+3.,5.62)-2.81);
  return base*(vec3(7.4,3.1,.89)*(.24+.76*sat(dot(n,normalize(-d))))/(.65+dot(d,d))
    +vec3(.38,2.7,2.4)*(.28+.72*sat(dot(n,normalize(-b))))/(.52+dot(b,b))
    +vec3(1.17,.58,2.33)/(.9+dot(c,c)));
 }
 if(zone==6||zone==9||zone==11){
   vec3 d=vec3(abs(P.x)-4.66,P.y-1.85,mod(P.z+3.,5.62)-2.81);
   return base*(zone==6?vec3(.13,2.33,2.23):zone==9?vec3(3.,.91,.29):vec3(2.42,.72,3.76))/(.59+dot(d,d));
 }
 if(zone!=2){
  vec3 delta=vec3(.1,.75,4.17)-P;
  vec3 fire=zone==0?orange*(2.4+.28*sin(time*5.15))*(.23+.77*max(0.,dot(n,normalize(delta))))/(.25+dot(delta,delta)):vec3(0.);
  vec3 d=vec3(abs(P.x)-4.02,P.y-2.94,mod(P.z-6.48+3.91,7.82)-3.91);
  vec3 pool=vec3(0.);
  if(zone==0&&abs(P.x)>1.93){
   float row=clamp(round((P.z-1.33)/8.27),-1.,1.);
   vec3 lamp=vec3(sign(P.x)*4.45,1.911,1.33+row*8.27);
   for(int i=0;i<2;i++){
    vec3 q=lamp+vec3(0.,0.,i==0?-.854:.854)-P;
    float d2=dot(q,q);
    float nl=sat(dot(n,q)*inversesqrt(d2+.0002));
    pool+=vec3(2.56,1.48,.59)*(.12+.88*nl)*(.962+.038*sin(time*3.47+row))/(.184+d2*1.36);
   }
  }
  return base*(pool+fire+vec3(1.39,.81,.36)/(.42+dot(d,d)));
 }
 vec3 p=vec3(abs(P.x),P.y,P.z);
 vec3 q=p-vec3(3.48,1.015,9.52);
 if(p.z<6.6)q=p-vec3(3.89,1.015,3.7);
 if(p.z<.12)q=p-vec3(4.07,1.015,-2.44);
 if(p.z< -6.2)q=p-vec3(5.84,1.015,-8.97);
 float k=dot(q,q);
 vec3 c=orange*(.75+.045*sin(time*4.+P.z))*(.19+.81*max(0.,dot(n,-q)*inversesqrt(k+.02)))/(.1+k);
 for(int i=0;i<3;i++){
  vec3 d=beacon[i]-P;
  c+=mix(orange,jade,seals[i])*(.24+.38*seals[i])*(.3+.7*max(dot(n,normalize(d)),0.))/(.13+dot(d,d));
 }
 vec3 d=gem-P;
 c+=jade*(1.5+opened*6.)*max(dot(n,normalize(d)),.12)/(.56+dot(d,d));
 return c*base;
}
float contact(vec3 p){
 vec3 d=P-p;
 return exp(-5.35*dot(d.xz,d.xz)-3.8*abs(d.y));
}
// Approximation of the local sign illumination, tied to geometry coordinates;
// it falls off spatially and is not a global color wash.
vec3 cyberBounce(vec3 n,vec3 base){
 if(zone!=1&&zone!=8&&zone!=11&&zone!=0)return vec3(0.);
 vec3 c=vec3(0.);
 float sz=zone==1?5.35:8.27;
 float row=round((P.z-(zone==1?11.2:9.6))/sz);
 vec3 signP=vec3(sign(P.x)*(zone==1?4.41:4.7),zone==1?3.35:2.8,(zone==1?11.2:9.6)+row*sz);
 vec3 d=signP-P;float d2=dot(d,d);
 vec3 hue=zone==8||zone==11?vec3(.56,.10,1.17):zone==1?(mod(abs(row),3.)<1.?vec3(.045,.87,1.38):mod(abs(row),3.)<2.?vec3(1.23,.075,.41):vec3(1.10,.43,.06)):vec3(.03,.63,.91);
 if(zone!=0||abs(P.x)>2.5)c+=hue*(.21+.79*max(dot(n,normalize(d+vec3(.0001))),0.))/(.75+d2)*1.23;
 if(zone==1){vec3 a=vec3(sign(P.x)*2.75,.37,P.z)-P;c+=vec3(.032,.32,.47)*(.28+.72*max(dot(n,normalize(a+vec3(.0001))),0.))/(.62+dot(a,a));}
 return c*(base*.80+vec3(.025));
}
vec3 pool(vec3 v){
 vec2 xy=P.xz;
 vec2 u=texture(normalTex,vec3(xy*vec2(.112,.169)+time*vec2(.003,-.015),4.)).rg*2.-1.;
 vec2 w=texture(normalTex,vec3(xy.yx*vec2(.24,.19)+time*vec2(-.015,.009),4.)).gr*2.-1.;
 vec2 dx=useMap?(u+w*.52)*.109:vec2(0.);
 vec2 ring=xy-stepWave.xy;
 float radi=length(ring);
 float wave=radi-stepWave.z*1.27;
 dx+=ring/(radi+.04)*sin(wave*35.)*exp(-wave*wave*21.-stepWave.z*1.2)*.19;
 vec3 n=normalize(vec3(dx.x,1.,dx.y));
 vec2 coord=gl_FragCoord.xy/screen;
 vec2 distort=dx*vec2(.053,.132)*min(1.5,length(P-eye)*.16);
 vec3 reflection=useMirror?texture(mirrorTex,clamp(coord+distort,.003,.997)).rgb:vec3(.09,.138,.173);
 float f=.058+.89*pow(1.-sat(dot(v,n)),3.64);
 vec3 a=useColor?texture(albedoTex,vec3(xy*.32,6.)).rgb:vec3(.09);
 vec3 bottom=(vec3(.007,.054,.055)+a*vec3(.088,.203,.168))*(.44+.56*shadow(vec3(0,1,0)));
 vec3 water=mix(bottom,reflection,f)*(1.-.53*max(contact(walker),max(contact(contact1),contact(contact2))));
 water+=lightColor*pow(max(dot(reflect(-v,n),sun),0.),220.)*shadow(vec3(0,1,0));
 return water;
}
float wetMask(vec3 n){
 if(!cityWet||P.y<.24||P.y>.43||n.y<.72)return 0.;
 float noise=texture(pbrNormalRough,vec3(P.xz*.138,19.)).g;
 float patches=.52+.27*sin(P.x*1.69+sin(P.z*.72))+.18*sin(P.z*1.44+P.x*.63);
 return wetness*mix(.18,1.,smoothstep(.34,.75,patches+.26*(noise-.5)));
}
vec3 wetFloor(vec3 base,vec3 n,vec3 view,float w){
 if(w<.006||reflected)return base;
 float f1=1.-sat(dot(n,view));float fres=.20+.80*(f1*f1*f1);
 vec2 coord=gl_FragCoord.xy/screen;
 vec2 rip=vec2(sin(P.x*18.+P.z*7.-time*13.),cos(P.z*14.-P.x*9.+time*11.));
 vec2 tex=texture(pbrNormalRough,vec3(P.xz*.61,19.)).rg*2.-1.;
 vec2 shift=(useMap?tex*.011:vec2(0.))+rip*(.0014*rain);
 vec2 uv=clamp(coord+shift,.004,.996);
 vec3 r=vec3(.062,.112,.16);
 if(useMirror){
  r=texture(mirrorTex,uv).rgb;
  if(quality>0){
    vec2 d=vec2(.006,.009)*(1.-.65*w);
    r=r*.52+.12*(texture(mirrorTex,clamp(uv+d,.004,.996)).rgb+texture(mirrorTex,clamp(uv-d,.004,.996)).rgb+texture(mirrorTex,clamp(uv+d*vec2(-1,1),.004,.996)).rgb+texture(mirrorTex,clamp(uv+d*vec2(1,-1),.004,.996)).rgb);
  }
 }
 float contactShade=1.-.67*max(contact(walker),max(contact(contact1),contact(contact2)));
 return base*(1.-w*.46)+r*(w*fres*.94)*contactShade;
}
void main(){
 if(mat==6210){
  vec2 a=uv*2.-1.;float t=time+restPoint.z*.31;
  a.x+=.26*sin(4.*a.y-t*2.65+restPoint.z*4.)+.15*sin(t*5.+a.y*8.);
  float m=1.-smoothstep(.0,1.,length(a*vec2(1.42-.47*a.y,1.03)));
  float noise=texture(pbrNormalRough,vec3(uv*.36+vec2(t*.035,-.29*t),49.)).r;
  outCol=vec4((C*.007+vec3(.015,.02,.025))*m*(.26+1.43*noise)*(.7+.3*sin(t*3.)),1.);return;
 }
 if((mat>=6200&&mat<=6207)||(mat>=6220&&mat<=6227)){
  if(reflected&&P.y<reflectPlane+(cityWet?.035:.001))discard;
  int id=mat>=6220?8+mat-6220:mat-6200;float layer=float(45+id);
  vec3 v=normalize(eye-P),g=normalize(N),n=g;
  if(dot(g,v)<0.)g=-g;
  vec2 coords=uv;
  vec3 nr=texture(pbrNormalRough,vec3(coords,layer)).rgb;
  vec3 albedo=useColor?texture(pbrColor,vec3(coords,layer)).rgb*C:vec3(.155);
  n=useMap?mapped(g,2.*nr.xy-1.,id==4||id==11?.44:id==6?.32:.58,coords):g;
  float w=wetMask(g),m=id==5||id==7||id==8||id==12?.72:id==10?.32:id==14?.34:id==2?.42:.025;
  float r=mix(clamp(nr.z,.22,.94),.14,w*.90);
  float vis=shadow(g),nl=sat(dot(n,sun));
  vec3 sky=mix(vec3(.083,.144,.245),vec3(.41,.47,.55),daylight);
  vec3 col=albedo*sky*(.82+.34*n.y)+illuminate(n,v,albedo,r,m,nl)*vis*lightColor*.71;
  float fr1=1.-sat(dot(n,v)),fr2=fr1*fr1;
  col+=sky*mix(vec3(.05),albedo,m)*(1.-r)*(.32+.91*fr2*fr1);
  if(id==14)col+=sky*vec3(.065,.11,.15)*fr2+albedo*.19;
  if(id<4){
   float em=id==2?.28:id==3?.79:1.28;
   col+=albedo*(em+1.6*smoothstep(.18,.81,max(max(albedo.r,albedo.g),albedo.b)));
  }
  if(zone==1){
   for(int side=-1;side<=1;side+=2){
    float j=clamp(floor((11.2-P.z)/5.35+.5),0.,4.);
    vec3 hue=side<0?(j==0.?vec3(.17,1.35,.76):j==1.?vec3(1.35,.16,.65):j==3.?vec3(1.65,.58,.16):vec3(.15,.93,1.5)):(j<2.?vec3(1.6,.82,.25):j<4.?vec3(1.25,.35,.54):vec3(.15,.93,1.5));
    vec3 light=vec3(float(side)*4.26,2.87,11.2-j*5.35)-P;
    vec3 l=normalize(light);
    float fall=1./(1.+.22*dot(light,light));
    vec3 hn=normalize(v+l);
    col+=hue*fall*(albedo*(.27+sat(dot(n,l)))+(.085+.38*w)*pow(sat(dot(hn,n)),mix(100.,11.,r)));
   }
   if(id==4||id==11)col+=albedo*.23;
  }else col+=lamps(n,albedo)*.45+art50Bounce(n,albedo);
  col=wetFloor(col,n,v,w);
  outCol=vec4(air(col,-v,length(P-eye)),1.);return;
 }
 if(mat==6100){outCol=vec4(air(C*.58,normalize(P-eye),length(P-eye)),1.);return;}
 if(mat>=6000&&mat<=6026){
  if(reflected&&P.y<reflectPlane+(cityWet?.035:.001))discard;
  int id=mat-6000;
  vec3 v=normalize(eye-P),g=normalize(N),n=g;
  float dist=length(eye-P);
  // True local UV detail from the eight original, independent atlas layers.
  vec2 coords=uv*(id==2||id==10?2.4:id==3?2.0:id==6?.58:id==4?.48:1.05);
  if(id==8){
   // Embedded screen pixels and refresh line, in the model's own coordinates.
   vec2 q=uv*12.;
   float line=.76+.24*cos(q.y*135.);
   float scan=.76+.24*pow(.5+.5*cos(q.y*2.-time*2.6),7.);
   float pixels=.84+.16*cos(q.x*147.);
   float fade=.65+.35*max(dot(g,v),0.);
   vec3 color=C*(.23+.25*line*scan*pixels)*fade;
   outCol=vec4(air(color,-v,dist),1.);return;
  }
  int layer=id<8?id+13:id+12;
  if(id==0||id==17)layer=38;else if(id==1||id==9)layer=28;else if(id==2||id==10)layer=37;
  else if(id==4||id==11)layer=36;else if(id==6)layer=35;
  if(id==0&&zone==0)layer=30;
  if((id==1||id==9)&&zone==11)layer=31;
  if((id==0||id==9)&&zone==1&&C.r>C.b*1.32)layer=32;
  if(art50){
   if(id==25)layer=43;else if(id==26)layer=44;
   else if(id==2||id==10)layer=61;
   else if(id==1||id==9||id==19)layer=44;
   else if((id==0&&zone==0)||(id==20&&zone==1))layer=43;
  }
  if(id==6)coords=P.xz*.63;
  vec3 tex=texture(pbrColor,vec3(coords,float(layer))).rgb;
  vec3 nr=texture(pbrNormalRough,vec3(coords,float(layer))).rgb;
  if(layer==30){vec3 alloy=texture(pbrColor,vec3(coords*1.55,38.)).rgb;vec3 bn=texture(pbrNormalRough,vec3(coords*1.55,38.)).rgb;tex=mix(tex,alloy*.70,.48);nr=mix(nr,bn,.55);}
  vec3 base=useColor?tex*C:vec3(.145)*mix(vec3(1.),C,.24);
  if(useMap)n=mapped(g,2.*nr.xy-1.,id==6?.43:id==4?.43:id==2?.42:.51,coords);
  float w=wetMask(g);
  float rough=mix(clamp(nr.z,.20,.95),.16,w*.72);
  if(art50&&layer==43)rough=max(rough,.52);
  if(art50&&id==6){base=mix(base,vec3(lum(base))*vec3(.82,.89,.98),.35);rough=mix(.76,.19,w*.77);}
  float metal=layer==43?.58:layer==44?.02:layer==29||layer==32||layer==38?.86:layer==30?.48:layer==28?.12:layer==31?.02:id==3?.45:id==5?.81:id==7||id==12?.26:0.;
  float vis=shadow(g),nl=sat(dot(n,sun));float mr1=1.-sat(dot(v,n)),mr2=mr1*mr1,rim=mr2*mr2;
  vec3 ambient=mix(vec3(.075,.082,.108),vec3(.26,.31,.39),n.y*.5+.5);
  vec3 horizon=mix(vec3(.10,.125,.18),vec3(.61,.77,.95),smoothstep(-.25,.65,reflect(-v,n).y));
  if(art50){ambient*=mix(vec3(.32,.46,.71),vec3(1.),daylight);horizon*=mix(vec3(.31,.42,.68),vec3(1.),daylight);}
  vec3 color=base*ambient*(1.-metal*.53)+illuminate(n,v,base,rough,metal,nl)*vis*lightColor*(zone==1?.64:.82);
  color+=horizon*mix(vec3(.042),base,metal)*(1.-rough)*(.65+.3*rim);
  color+=cyberBounce(n,base)*.73+lamps(n,base)*.62+art50Bounce(n,base);
  if(id==7||id==12){
   // Multilayer dielectric glass: Fresnel and tiny warm interior window cells.
   float fres=pow(1.-sat(dot(v,n)),3.2);
   vec2 panel=fract(uv*vec2(1.8,.89));
   float divider=smoothstep(.035,.055,panel.x)*smoothstep(.035,.055,1.-panel.x)*smoothstep(.028,.045,panel.y)*smoothstep(.028,.045,1.-panel.y);
   float win=step(.79,fract(sin(dot(floor(uv*vec2(1.8,.89)),vec2(12.9898,78.233)))*43758.5453));
   color=color*(.73+.27*divider)+horizon*fres*.29;
   color+=vec3(.38,.22,.088)*win*divider*.87;
  }
  // Actual painted tracks in the copper-board albedo stay non-emissive; only
  // small inset signals use emissive geometry, like the sign letters.
  if(id==6&&P.y<.75){
   float puddle=smoothstep(.56,.83,texture(pbrNormalRough,vec3(P.xz*.11,18.)).g+.29*sin(P.z*.58));
   color+=horizon*.023*puddle*(.24+.76*rim);
   if(useShadow)color*=1.-.60*max(contact(walker),max(contact(contact1),contact(contact2)));
  }
  if(id==6||id==23)color=wetFloor(color,n,v,w);
  outCol=vec4(air(color,-v,dist),1.);return;
 }
 if(mat==56||mat==57){
  vec2 q=uv;float p=C.x;
  float noise=sin(q.y*13.+time*4.+p*3.+sin(q.x*9.+time*2.))*sin(q.x*14.-q.y*8.+p);
  if(mat==56){
   float width=max(.14,.75-.41*(q.y*.5+.5));
   float alpha=(1.-smoothstep(width*.53,width,abs(q.x+.13*sin(q.y*5.+p+time*4.))))*(1.-smoothstep(.40,1.,abs(q.y)))*(.45+.17*noise)*C.y;
   vec3 c=mix(vec3(4.6,1.18,.075),vec3(1.9,.22,.021),clamp(q.y*.5+.5,0.,1.));
   outCol=vec4(c,alpha);return;
  }
  float a=(1.-smoothstep(.28,.99,length(q+vec2(.10*noise,.06*noise))))*(.24+.065*noise)*C.y;
  outCol=vec4(vec3(.064,.060,.065)*(1.+.13*noise),a);return;
 }

 int bakedLayer=mat/64-1;
 int material=mat%64;
 #define mat material
 if(reflected&&P.y<reflectPlane+(cityWet?.035:.001))discard;
 vec3 v=normalize(eye-P);float dist=length(eye-P);
 if(mat==49){
  vec2 a=P.xz+vec2(0.,3.);float r=length(a);
  float b=texture(albedoTex,vec3(.39*a+time*.081,3.)).g;
  float d=texture(albedoTex,vec3(.74*a-.127*time+b*.6,6.)).r;
  float f=pow(.5+.5*cos(13.*r+2.*time+b*6.+4.*d),4.);
  vec3 glow=vec3(.37,.062,.008)+vec3(1.,.34,.022)*(.23+b*.84+f*1.6+d);
  outCol=vec4(air(glow,-v,dist),1.);return;
 }
 if(mat==48){
   float m=texture(leaves,uv).r;if(m<.32)discard;
   vec3 leaf=mix(vec3(lum(C)),C,.86)*(.37+.85*m)*(.35+.58*shadow(N));
   if(zone==3)leaf*=mix(vec3(1.),vec3(.53,.69,.70),smoothstep(96.,178.,P.x));
   float skyLight=smoothstep(2.,15.,P.y);
   float scatter=pow(max(0.,dot(-v,sun)),4.);
   vec3 col=leaf*(.36+.46*abs(dot(N,sun))+.22*skyLight)+leaf*vec3(.89,.57,.26)*scatter;
   if(raidFire>0.0){
  for(int i=0;i<2;i++){
   vec3 lightP=i==0?vec3(-4.93,1.10,.92):vec3(4.95,1.10,-5.95);
   vec3 lv=lightP-P;float d2=dot(lv,lv);
   col+=vec3(3.7,.78,.14)*raidFire*(.87+.13*sin(time*11.+float(i)*6.))*max(.14,dot(normalize(lv),N))/(1.+d2*1.65);
  }
 }
 outCol=vec4(air(col,-v,dist),1.);return;
 }
 if(mat==34){
  vec2 a=zone==3?P.zy:P.xy;
  // Broken basalt striae, thin blue data veins and a bank of rolling mist.
  float q=texture(albedoTex,vec3(a*vec2(.048,.027),3.)).g;
  float r=texture(albedoTex,vec3(a*.23,6.)).r;
  float grit=texture(albedoTex,vec3(a*vec2(1.08,.19),3.)).r;
  float split=texture(albedoTex,vec3(a*vec2(.0082,.0061),3.)).g;
  float fault=a.x+1.66*sin(.18*a.y+.52*a.x)+2.38*(q-.5)+.31*r+.066*grit;
  fault+=smoothstep(9.,42.,abs(a.x))*(8.3*(split-.42)+3.2*sin(a.x*.077+a.y*.036)+1.7*sin(a.x*.21-.14*a.y));
  float seam=abs(fract(fault*.086+.5)-.5)*11.63;
  float thread=abs(fract((fault+.89*sin(a.y*.67+q*2.)+.08*r)*.086+.5)-.5)*11.63;
  float glow=.46+.32*cos(a.y*.57+a.x*.31-time*1.37)+.21*sin(a.y*.92-time*.8);
  float width=max(.018,min(.14,fwidth(seam)*.49));
  float spark=exp(-seam/width)*(.58+.42*sin(a.y*2.3+time*.64))+.12*exp(-seam*4.1);
  spark+=.19*exp(-thread/width)*smoothstep(.25,.92,glow);
  vec3 wall=vec3(.0007,.0013,.0023)*(.18+grit*1.76+q*q*2.15+r);
  if(useColor){
   float stone=lum(texture(pbrColor,vec3(a*vec2(.37,.24),3.)).rgb);
   wall+=vec3(.020,.026,.031)*stone*(.35+.65*smoothstep(.12,.58,q));
   if(useMap){vec2 ridges=texture(pbrNormalRough,vec3(a*vec2(.37,.24),3.)).xy-.5;wall*=clamp(1.+dot(ridges,vec2(1.1,.7)),.63,1.4);}
  }
  wall+=vec3(.007,.185,.495)*spark*glow*(.23+1.5*smoothstep(.18,.48,split));
  float bank=texture(albedoTex,vec3(a*vec2(.021,.08)+vec2(time*.006,0.),6.)).r;
  wall+=vec3(.042,.106,.128)*exp(-max(0.,P.y-1.)*.195)*(.24+bank*1.27)*smoothstep(0.,39.,dist);
  if(zone==3){
   float weld=abs(a.x+.094*sin(5.*q+P.y*2.)+.07*r);
   float gate=exp(-weld*8.)+.028*exp(-weld*.46);
   wall+=vec3(.045,1.79,3.11)*gate*(.65+.3*sin(time*1.23+P.y*.4))*exp(-P.y*.081);
   float code=abs(fract(2.74*a.y)-.5);
   wall+=vec3(.032,.41,.68)*step(code,.041)*step(.66,fract(q*7.+floor(time*3.)*.24))*exp(-weld*.62);
  }
  wall+=vec3(.0016,.003,.004)*smoothstep(30.,295.,dist);
  wall+=vec3(.019,.052,.066)*max(0.,1.-P.y/38.)*smoothstep(26.,165.,dist)*(.58+bank);
  outCol=vec4(wall,1.);return;
 }
 if(mat==27){
  vec2 q=(P.xy-gem.xy)/2.41;
  float radius=length(q);
  if(radius>opened*1.01||opened<.001)discard;
  float a=atan(q.y,q.x);
  vec2 p=vec2(radius*.76-time*.077,a*.15915+.26*radius+.037*time);
  float t=texture(albedoTex,vec3(p,3.)).g;
  float j=texture(albedoTex,vec3(p.yx*2.+t*.14,3.)).g;
  float filament=pow(.5+.5*cos(39.*radius+3.4*t+sin(a*7.+time)+time),6.);
  vec3 tunnel=vec3(.004,.018,.029)+jade*(.12+.52*filament)*t*j+vec3(.026,.075,.094)*t;
  tunnel+=jade*(1.7*pow(radius,15.)+smoothstep(.75,1.,t*j));
  outCol=vec4(air(tunnel,-v,dist),1.);return;
 }
 if(mat==4){outCol=vec4(pool(v),1.);return;}
 if(mat==15){outCol=vec4(smoothstep(.56,1.98,dist)*C*(1.-smoothstep(0.,1.,length(uv))),1.);return;}
 vec3 n=normalize(N);
 if(dot(n,v)<0.)n=-n;
 bool plant=mat==8||mat==9||mat==10;
 bool stone=mat==12||(mat>=23&&mat<=25);
 int tex=stone?3:clamp(mat,0,7);
 vec3 map=texture(normalTex,vec3(uv,float(tex))).rgb;
 vec3 a=texture(albedoTex,vec3(uv,float(tex))).rgb;
 if(!useColor)a=vec3(.215);
 a*=C;
 if(plant)a=pow(C,vec3(2.16));
 if(mat==6&&useColor){
  vec3 q=P*.29+.23;
  vec3 l=texture(albedoTex,vec3(q.xy+q.z*.38,6.)).rgb;
  a*=clamp(l*8.24,.25,2.1);
  if(useColor){
   float moss=smoothstep(.62,1.22,N.y*.78+l.g*2.4+.17*max(0.,2.71-P.y));
   a=mix(a,texture(albedoTex,vec3(q.xz+q.y*.43,7.)).rgb,moss*.83);
  }
 }
 float rough=map.z,metal=mat==1?.81:0.;
 if(mat==0){
  float wet=texture(normalTex,vec3(P.xz*.159,0.)).b;
  rough-=.34*sat(.87-P.y*.38)*smoothstep(.36,.71,wet);
  a*=.8+.29*smoothstep(.44,.66,wet);
 }
 if(mat==5){
  float band=abs(uv.x-.5);
  if(abs(band-.415)<.016||abs(uv.y-.924)<.006||abs(dot(abs(uv-vec2(.5,.34)),vec2(1.,3.))-.28)<.034)a=vec3(.866,.438,.128);
  a*=.73+.27*sin(uv.x*16.+uv.y);
  if(useColor){
   vec3 embroidery=texture(weft,vec3(uv,0)).rgb;
   a=mix(a,embroidery*1.76,.89);
   map.xy=texture(warp,vec3(uv,0)).xy;
  }
 }
 if(mat==0||mat==6||mat==35||mat==1){
  float m=mat==0?0.:mat==6?1.:mat==35?2.:3.;
  vec2 u=mat==35?P.xz*.265:uv;
  vec3 d=texture(detail,vec3(u,m)).rgb;
  vec3 s=texture(slope,vec3(u,m)).rgb;
  if(useColor)a=mat==35?d*1.17:mix(a,d*C*(mat==6?1.18:1.47),mat==1?.42:mat==0?.615:.68);
  map.xy=mix(map.xy,s.xy,.59);
  if(mat==35){
   rough=s.z+.21;
   if(useColor){
    vec3 f=texture(detail,vec3(P.xz*.089+P.zx*.031,1)).rgb;
    float spot=smoothstep(.049,.171,lum(f));
    a*=mix(vec3(.73,.81,.82),vec3(1.68,1.34,.97),spot);
    a=mix(a,d*1.33*vec3(.8,.94,1.),smoothstep(.53,.73,s.z)*.42);
   }
  }
 }
 if(mat>=30&&mat!=33&&mat!=35){
  float tex=texture(albedoTex,vec3(uv*2.,0.)).g;
  a=C*(useColor?.731+1.96*tex:.93);
  if(mat==36&&useColor){
   a*=.802+.163*cos(P.y*19.+.12*sin(P.x*12.));
   if(abs(P.y-1.96)<.124)a*=vec3(.61,.11,.071);
  }
  rough=mat==31?.355:.72;
  metal=mat==31?.49:0.;
  map.xy=.5+(map.xy-.5)*.46;
 }
 if(mat==8){
   float z=uv.y*.8;
   if(abs(uv.x-.5)>.43*(1.-z)*(.84+.16*cos(z*27.)))discard;
   a*=.81+.19*sin(z*16.);
 }
 // Character materials are in their own UV domains. No portrait sampler in the world pass.
 if(mat==30||mat==36||mat>=37||mat==2||mat==31||mat==32){
  int lay=(mat>=52&&mat<=55)?8+(mat-52):mat==37?0:mat==38||mat==31?1:mat==39?2:mat==40||mat==32||mat==41?4:mat==42?5:mat==43||mat==36?6:mat==2?7:3;
  vec2 u=uv;
  if(mat==30)u=uv*1.8;
  if(mat==36)u=vec2(uv.x*.54,P.y*.47);
  if(mat==2)u*=.72;
  vec3 dyes=texture(weft,vec3(u,lay)).rgb;
  vec3 bump=texture(warp,vec3(u,lay)).rgb;
  float grain=lum(dyes);
  metal=0.;rough=.68;
  if(lay==8){
    vec2 folds=vec2(u.x*.87+.12*u.y,u.y*.85);
    vec3 canvas=texture(weft,vec3(folds,15)).rgb;
    a=C*(mix(dyes,canvas*vec3(1.84,1.15,.91),.86)+vec3(.008,.003,.0035));
    bump.xy=mix(vec2(.5),texture(warp,vec3(folds,15)).xy,.63);
    rough=.86;
  }else if(lay==9){
    vec3 locks=texture(weft,vec3(u,19)).rgb;
    a=C*mix(dyes*1.41,locks*1.23,.85);
    rough=.83;
    bump.xy=mix(vec2(.5),texture(warp,vec3(u,19)).xy,.49);
  }else if(lay==10){
    dyes=mix(dyes,texture(weft,vec3(u,14)).rgb,.76);
    a=dyes*C*1.85;
    bump=texture(warp,vec3(u,14)).rgb;
    metal=.44+.39*smoothstep(.01,.25,dyes.r-dyes.g);rough=.23+.39*bump.z;
  }else if(lay==11){
    a=dyes*C*vec3(.81,.852,.834);rough=.87;
    bump.xy=mix(vec2(.5),bump.xy,.37);
  }else if(lay==0){
    a=dyes*1.92*C;metal=.38*smoothstep(.1,.32,dyes.g);rough=bump.z;
  }else if(lay==1){
    a=C*(.36+7.7*grain)*vec3(1.21,.94,.86);rough=bump.z*.79;
  }else if(lay==2){
    a=dyes*1.7*C;metal=.62;rough=.15+.485*bump.z;
  }else if(lay==3){
    a=C*(.48+20.*grain)*vec3(.94,1.,1.02);
  }else if(lay==4){
    a=C*(.68+1.53*grain)*vec3(1.,.987,.99);
    bump.xy=mix(vec2(.5),bump.xy,.13);rough=.58+.19*bump.z;
  }else if(lay==5){
    float lock=texture(weft,vec3(u*vec2(.63,.89),19)).r;
    a=C*(.46+5.3*grain+1.91*lock);rough=.64;bump.xy=mix(vec2(.5),bump.xy,.32);
  }else if(lay==6){
    a=C*(dyes*vec3(1.28,1.21,1.09)+vec3(.022,.018,.013));rough=.83;bump.xy=mix(vec2(.5),bump.xy,.4);
    if(mat==36){
      float seam=abs(fract(P.y*.566+.046)-.17);
      float stitch=1.-smoothstep(.043,.049,seam);
      vec2 q=vec2(uv.x*.72, P.y*.56);
      vec3 felt=texture(weft,vec3(q,16)).rgb;
      a=mix(C*felt*1.41,a,stitch);
      bump=texture(warp,vec3(q,16)).rgb;
      a*=.42+.58*smoothstep(-.03,1.54,P.y);
    }
  }else{
    vec3 beams=texture(weft,vec3(u*vec2(.68,1.31),13)).rgb;
    a=C*mix(dyes,beams*vec3(1.12,1.28,1.38),.78);
    bump=texture(warp,vec3(u*vec2(.68,1.31),13)).rgb;
    rough=.31+.59*bump.z;
  }
  if(mat==2&&zone==3&&useColor){
    // A second scale breaks up repeated strokes on the broad, old trunks.
    vec2 q=vec2(P.x+.72*P.z,P.y*.41);
    vec3 fibres=texture(weft,vec3(q*.516,7.)).rgb;
    vec3 lichen=texture(albedoTex,vec3(P.xz*.28+P.y*.091,7.)).rgb;
    float cover=smoothstep(.091,.38,lichen.g+.072*N.x+.093*N.y);
    a*=vec3(.76,.68,.59)+fibres*vec3(2.56,1.98,1.35);
    a=mix(a,lichen*vec3(.53,.54,.361),cover*.68);
  }
  if(mat==41){a=C;bump.xy=vec2(.5);rough=.52;}
  if(mat==45){a=C;bump.xy=vec2(.5);rough=.41;}
  if(mat==46){a=C*(.846+.481*grain);bump.xy=vec2(.5);rough=.66;}
  if(mat==47){a=C*(.61+15.*grain);rough=.67;}
  if(!useColor)a=mat==39?vec3(.118):mat==37?vec3(.27,.041,.025):C;
  map.xy=bump.xy;
 }
 if(mat==35&&(zone==3||zone==12)&&useColor){
  vec3 moss=texture(detail,vec3(P.xz*.157,1)).rgb;
  float path=smoothstep(.23,.86,C.x+.64*(C.y-.5));
  a=mix(a*vec3(1.19,.96,.71),moss*vec3(1.26,1.76,1.21)+vec3(.009,.037,.008),path*C.z);
  if(zone==12)a*=vec3(1.85,1.15,.79);
  a*=.78+.29*texture(normalTex,vec3(P.xz*.082,6.)).b;
 }
 // Orient the brush in material space for the cast and world space for scenery.
 // It stays attached through head turns, camera motion and the reflection pass.
 bool portrait=mat==40||mat==32||mat==41||mat==46;
 bool woven=mat==30||mat==36||mat==38||mat==39||mat==43||mat==44||mat>=52;
 float impasto=0.;
 if(useColor){
  vec2 stoneUV=vec2(P.x+.617*P.z,P.y+.37*P.z);
  vec2 paintUV=anatomy?vec2(restPoint.x+restPoint.z*.37,restPoint.y-restPoint.z*.22)*5.74:
        woven?uv*.777:(stoneUV*.54);
  if(mat==35||mat==0)paintUV=P.xz*.511;
  if(mat==0||mat==6){
   vec2 r=mat==0?P.xz*.334:stoneUV*.217;
   vec3 rock=texture(weft,vec3(r,17)).rgb;
   a=mix(a,rock*C*1.12,mat==0?.44:.76);
   map.xy=mix(map.xy,texture(warp,vec3(r,17)).xy,.75);
  }
  if(mat==35){
   vec2 road=mat2(.396,.038,-.038,.396)*P.xz+.013*vec2(sin(P.z*3.2),cos(P.x*2.));
   float pave=zone==3?(1.-smoothstep(.24,.83,C.x))*.84:zone==12?.48:.95;
   vec3 s=texture(weft,vec3(road,18)).rgb;
   a=mix(a,s*vec3(1.17,1.25,1.31),pave);
   map.xy=mix(map.xy,texture(warp,vec3(road,18)).xy,pave);
   rough=mix(rough,.35+.37*smoothstep(.033,.14,lum(s)),pave);
   paintUV=road;
  }
  if(mat==1||mat==39){
   vec3 bronze=texture(weft,vec3(uv*.84,14)).rgb;
   a=mix(a,bronze*C*1.31,mat==1?.73:.26);
   rough=clamp(rough,.29,.62);
  }
  if(anatomy||woven||mat==0||mat==2||mat==6||mat==35||mat==1){
   vec3 strokes=texture(weft,vec3(paintUV,12)).rgb;
   impasto=clamp((lum(strokes)-.172)*3.47,-.48,.77);
   if(quality>0){
    vec2 strokeFine=mat2(2.03,-.73,.73,2.03)*paintUV+.39;
    float fine=texture(weft,vec3(strokeFine,12)).r;
    impasto+=.91*(fine-.21);
   }
   a*=1.+(portrait?.03:mat==42?.10:.26)*impasto;
  }
 }
 // V19 materials: independent albedo, tangent slope and roughness.
 // Keep cultural stitching, ornament and macroscopic fabric folds, suppress old
 // impasto on engineered materials. Stable UVs on actors and world surfaces.
 int realMat=-1;
 vec2 realUV=uv,realisticSlope=vec2(.5);float realisticForce=0.;
 if(mat==30||mat==44||mat==52)realMat=0;
 if(mat==36||mat==5)realMat=9;
 if(mat==2)realMat=zone==3?12:8;
 if(mat==1||mat==39||mat==37)realMat=mat==1&&lum(C)>.96?6:1;
 if(mat==38||mat==31||mat==55)realMat=2;
 if(mat==0||mat==6)realMat=mat==0&&zone==3?5:3;
 if(mat==40||mat==32)realMat=40;
 if(mat==42)realMat=34;
 if(mat==35)realMat=zone==3||zone==12?5:zone==1?3:10;
 if(mat==54)realMat=11;
 if(mat==47)realMat=7;
 if(mat==58)realMat=25;
 if(mat==59)realMat=37;
 if(mat==60)realMat=39;
 if(mat==61)realMat=27;
 if(mat==62)realMat=28;
 if(mat==63)realMat=38;
 if(realMat>=0){
  if(realMat==3||realMat==5||realMat==10)realUV=(abs(n.y)>.59?P.xz:abs(n.x)>abs(n.z)?P.zy:P.xy)*(realMat==5?.72:realMat==10?.44:.81);
  else if(realMat==40)realUV=anatomy?vec2(restPoint.x+restPoint.z*.19,restPoint.y)*5.4:uv*1.6;
  else if(realMat==37)realUV=uv*vec2(4.5,4.8);
  else if(realMat==39)realUV=uv*vec2(1.5,1.4);
  else if(realMat==34)realUV=uv*vec2(.65,1.2);
  else if(realMat==12)realUV=uv*vec2(1.25,1.8);
  else realUV*=(realMat==15||realMat==22)?1.45:realMat==0?1.35:realMat==2?1.45:1.2;
  if(realMat==3)realUV+=.23*vec2(sin(realUV.y*.73),cos(realUV.x*.81));
  int realLayer=realMat;
  if(art50){
   if(realMat==40){realLayer=62;realUV*=2.0;}
   else if(realMat==37){realLayer=61;realUV*=1.18;}
  }
  vec3 raw=texture(pbrColor,vec3(realUV,float(realLayer))).rgb;
  vec3 nr=texture(pbrNormalRough,vec3(realUV,float(realLayer))).rgb;
  // Albedo stays in linear space. The tint is a material dye, not a screen filter.
  float ref=(realMat==15||realMat==22)?.125:realMat==0?.14:realMat==1?.155:realMat==2?.083:realMat==3?.15:realMat==4?.26:realMat==5?.107:realMat==6?.23:realMat==7?.049:realMat==8?.093:realMat==9?.071:realMat==10?.16:realMat==11?.15:.10;
  float detailFactor=clamp(lum(raw)/ref,.37,2.15);
  if(useColor){
   if(realMat>=25){
    float mean=realLayer==62?.40:realLayer==61?.34:realLayer==41?.48:realLayer==42?.34:realMat==37?.34:realMat==38?.47:realMat==39?.28:realMat==40?.48:realMat==25?.24:realMat==26?.185:realMat==27?.37:realMat==28?.33:realMat==29?.47:realMat==33?.43:.16;
    float k=clamp(lum(raw)/mean,realMat==37?.62:.76,realMat==37?1.42:1.24);
    if(realMat==37){float wear=lum(texture(pbrColor,vec3(uv*.65,25.)).rgb);k*=mix(.86,1.10,smoothstep(.12,.33,wear));}
    a=C*k*(realMat==40?vec3(1.0,.97,.95):vec3(1.));
   }else if(realMat==15||realMat==22){a=mix(C*detailFactor*vec3(.71,.81,.91),raw*mix(vec3(.78),C*1.8,.44),.63);}
   else if(realMat==0){
    if(mat==52)a=mix(a,C*detailFactor*vec3(.084,.033,.026),.76);
    else a=mix(a,C*detailFactor*vec3(.77,.82,.88),.72);
   }else if(realMat==1||realMat==6||realMat==11){
    vec3 metalBase=realMat==1?vec3(.57,.63,.69):vec3(.62,.40,.17);
    a=mix(a,C*detailFactor*metalBase,.73);
   }else if(realMat==2){
    a=mix(a,C*detailFactor*vec3(1.02,.82,.65),.72);
   }else if(realMat==4){
    a=mix(a,C*detailFactor*vec3(.84,.89,.91),.73);
   }else if(realMat==3||realMat==5||realMat==10){
    vec3 baseTex=raw*mix(vec3(.87),C,.20);
    if(realMat==5&&zone==3){
     float soil=smoothstep(.29,.69,C.x);
     baseTex=mix(baseTex*vec3(.75,1.01,.69),baseTex*vec3(1.17,1.0,.81),soil);
    }
    a=mix(a*detailFactor,baseTex,realMat==5?.83:realMat==3?.49:.79);
   }else if(realMat==12){
    a=mix(a*detailFactor,raw*mix(vec3(.78),C,.24),.84);
   }else if(realMat==8||realMat==9){
    a=mix(a*detailFactor,raw*mix(vec3(.75),C,.25),.68);
   }else a=mix(a,C*detailFactor,.78);
  }
  float amount=realMat==40?.24:realMat==37?.54:realMat==39?.59:realMat==38?.62:realMat==34?.2:realMat>=25?.34:realMat==0?.44:realMat==1?.61:realMat==3?.44:realMat==12?.98:.92;
  map.xy=mix(map.xy,vec2(.5),realMat==40?.89:amount);realisticSlope=nr.xy;realisticForce=realMat==40?amount*.55:amount;
  rough=mix(rough,nr.z,realMat==40?.91:.87);
  if(art50&&realMat==40){rough=clamp(rough+.135,.57,.79);realisticForce*=.76;}
  if(realMat>=25){map.xy=vec2(.5);metal=(realMat==29||realMat==38)?.78:0.;}
  if(realMat<25&&(mat==30||mat==44||mat==52)){
   vec3 weave28=texture(pbrColor,vec3(uv*2.1,15.)).rgb;
   vec3 bump28=texture(pbrNormalRough,vec3(uv*2.1,15.)).rgb;
   if(useColor)a*=mix(.75,1.35,clamp(lum(weave28)*5.,0.,1.));
   realisticSlope=mix(realisticSlope,bump28.xy,.52);
   rough=mix(rough,bump28.z,.47);
  }
  if(realMat==1)metal=mat==37?.4:.84;
  else if(realMat==6||realMat==11)metal=.78;
  else if(realMat==2)metal=mat==31?.18:0.;
  impasto*=.16;
 }
 vec3 g=n;
 if(useMap&&!plant){n=mapped(n,2.*map.xy-1.,mat==0?.86:mat==6?.76:mat==35?.82:.74,uv);if(realisticForce>.001)n=mapped(n,2.*realisticSlope-1.,realisticForce,realUV);}
 if(useMap&&useSculptBake&&bakedLayer>=0){
  vec3 baked=texture(sculptBake,vec3(uv,float(bakedLayer))).rgb*2.-1.;
  vec3 pu=dFdx(P),pv=dFdy(P);vec2 du=dFdx(uv),dv=dFdy(uv);
  float s=sign(du.x*dv.y-du.y*dv.x);
  vec3 t=pu*dv.y-pv*du.y,b=pv*du.x-pu*dv.x;
  t=normalize(t*s-g*dot(t*s,g)+vec3(1e-8));b=normalize(b*s-g*dot(b*s,g)+vec3(1e-8));
  n=normalize(n*max(.35,baked.z)+(t*baked.x+b*baked.y)*(realMat>=25?.36:.66));
 }
 float wWet=wetMask(g);if(mat==0||mat==35||mat==6)rough=mix(rough,.18,wWet*.72);
 float vis=shadow(g);
 float nl=max(0.,dot(n,sun));
 vec3 ambient=mix(vec3(.072,.065,.057),vec3(.33,.38,.43),n.y*.5+.5);
 float value=dot(n,sun)+.105*impasto;
 float diffuse=.63*smoothstep(-.039,.241,value)+.37*smoothstep(.336,.685,value);
 nl=mix(nl,diffuse,.13);
 float ao=mix(.45,1.,smoothstep(-.08,.56,P.y));
 if(art50)ambient*=mix(vec3(.40,.54,.76),vec3(1.),daylight);
 vec3 col=ambient*a*ao*(1.-metal*.74);
 col*=zone==0?.71:zone==1?1.:.745;
 col+=illuminate(n,v,a,rough,metal,nl)*vis*lightColor*(zone==0?.73:zone==1?1.:.64);
 if((mat==32||mat==40)&&useSSS){float back=sat(-dot(n,sun)+.25);col+=a*vec3(.24,.095,.055)*(.37+.63*vis)*(.45*sat((dot(n,sun)+.45)/1.45)+.62*back);}
 if(mat>=30&&mat!=35)col+=a*(mat==40?.065:.105);
 if(art50&&(mat==32||mat==40)){col+=a*vec3(.08,.073,.067)*(.42+.58*sat(dot(n,v)));float g1=1.-sat(dot(n,v));float grazing=g1*g1*g1;col+=a*vec3(.045,.021,.012)*grazing;col+=vec3(.005,.004,.003)*pow(sat(dot(n,normalize(v+sun))),21.)*daylight*vis;}
 float r1=1.-sat(dot(v,n)),r2=r1*r1,rim=r2*r2;
 vec3 env=mix(vec3(.085,.086,.091),vec3(.69,.74,.80),smoothstep(-.14,.45,reflect(-v,n).y));
 if(art50)env*=mix(vec3(.31,.42,.68),vec3(1.),daylight);
 col+=env*mix(vec3(.027),a,metal)*(1.-rough)*ao+rim*env*.21*(1.-rough);
 if(dist<40.)col+=(lamps(n,a)+cyberBounce(n,a)+art50Bounce(n,a))*(portrait?.30:1.);
 for(int j=0;j<4;j++){vec3 q=feelPos[j]-P;float d2=dot(q,q);if(d2<36.0){float f0=1.0-d2*0.02777778;float falloff=(f0*f0)/(1.0+d2*.72);col+=feelCol[j]*(portrait?.19:1.)*falloff*(.16+.84*max(0.0,dot(n,q*inversesqrt(d2+.0002))))*(a*.82+vec3(.15));}}
 if(mat==8||mat==9||mat==5){
  // Thin stochastic leaf and woven-sheet diffusion, with transmitted back light.
  float thin=mat==8?.53:mat==9?.39:.27;
  float wrap=sat((dot(n,sun)+.55)/1.55);
  float back=pow(sat(dot(-v,sun)),3.);
  float vein=abs(uv.x-.5);
  float thick=mat==8?.47+.61*exp(-vein*33.):.67;
  if(useSSS)col+=lightColor*a*vec3(1.13,.79,.34)*thin*exp(-thick)*(.24+.76*vis)*(.27+.39*wrap+.92*back+.42*max(-dot(n,sun),0.));
 }
 if(stone){
  float litState=mat==12?1.:seals[clamp(mat-23,0,2)];
  vec3 core=mix(orange,jade,litState);
  if(mat!=12)col*=.28;
  float y=mat==12?(P.y-gem.y-.11*sin(time*1.37))/1.48:(P.y-2.02-.115*litState)/.36;
  float path=clamp(1.-abs(y),.0,1.)*(.42+.58*abs(dot(n,v)));
  // RGB extinction and a broad diffusion lobe through the tapered crystal.
  vec3 transmitted=exp(-vec3(3.4,1.23,1.65)*path);
  float phase=pow(sat(dot(-v,normalize(sun+n*.21))),3.);
  if(useSSS)col+=core*transmitted*(.19+phase*1.37+vis*.35+rim*.52)*(1.+3.*lum(a));
  col+=core*(.088+.056*sin(time*2.)+lum(a)*1.21+opened*.73);
 }
 if(useShadow&&(mat==0||mat==35)&&P.y<.66)col*=1.-.71*max(contact(walker),max(contact(contact1),contact(contact2)));
 if(mat==35&&zone==0&&useShadow){
   float zP=P.z-1.33-8.27*clamp(round((P.z-1.33)/8.27),-1.,1.);
   float eave=length(vec2(abs(P.x)-7.77,zP));
   float post=length(vec2(abs(P.x)-4.25,mod(P.z-6.48+3.91,7.82)-3.91));
   col*=.34+.66*smoothstep(2.61,3.91,eave);
   col*=.46+.54*smoothstep(.09,.66,post);
 }
 if(portrait||mat==42){
  // Shape the sitter with a side key, sky fill and one thin enamel highlight.
  vec3 key=normalize(vec3(-.81,.72,-.46));
  vec3 lift=normalize(vec3(.66,.16,.39));
  float angle=dot(n,key)+.092*impasto;
  float halfTone=smoothstep(-.11,.06,angle);
  float sunFace=.55*smoothstep(.09,.29,angle)+.45*smoothstep(.46,.72,angle);
  float cool=sat(dot(n,lift)*.82+.18);
  vec3 glaze=mix(vec3(.18,.19,.22),vec3(.53,.44,.36),halfTone);
  glaze+=sunFace*vec3(.62,.53,.46)+cool*vec3(.065,.114,.155);
  float gloss=pow(sat(dot(n,normalize(v+key))),36.);
  float edge=pow(sat(1.-dot(v,n)),3.7);
  if(mat==42){
    col=col*.26+a*(glaze+.119);
    col+=vec3(.099,.081,.059)*gloss+.052*edge*vec3(.61,.81,1.);
  }else{
    col=col*.93+a*vec3(.075,.064,.055)+a*glaze*vec3(.16,.13,.11);
    if(useSSS&&mat==40)col+=a*vec3(.15,.070,.046)*sat(1.-abs(angle)*2.37);
    if(mat!=46)col+=vec3(.016,.014,.012)*gloss+edge*vec3(.013,.016,.022)*(.27+.73*cool);
  }
 }
 if(mat==38||mat==31)col+=a*vec3(.19,.14,.097);
 if(mat>=52&&mat<=55){
  float rim=sat(1.-dot(n,v));
  float wrap=sat(.51+.49*dot(n,vec3(.54,.82,.27)));
  vec3 brushed=mix(vec3(.176,.241,.32),vec3(.84,.59,.318),wrap);
  col+=a*(brushed*.33+(.12+.11*rim));
  if(mat==53||mat==52)col+=vec3(.083,.052,.037)*pow(rim,3.)*(.19+.81*vis);
  if(mat==54)col+=vec3(.45,.245,.1)*pow(sat(dot(n,normalize(v+vec3(.32,.64,.37)))),17.)*(.27+vis);
 }
 if(mat==37||mat==39||mat==43||mat==44){
  col+=a*vec3(.38,.437,.5)*sat(.56+.43*dot(n,vec3(-.55,.71,.42)));
  col+=a*.21*pow(sat(1.-dot(n,v)),2.);
 }
 if(woven&&mat!=36&&realMat<25){
    float w=sat(dot(n,normalize(vec3(-.76,.66,-.47)))+.14*impasto);
    float bounce=.24+.76*smoothstep(.13,.29,w);
    col=col*.91+a*(vec3(.055,.074,.086)+vec3(.21,.16,.12)*bounce);
    if(mat==53)col+=a*.62*pow(sat(1.-dot(v,n)),2.);
 }
 if(zone==3&&P.x>100.&&mat!=33){
   float east=smoothstep(102.,194.,P.x);
   col*=mix(vec3(1.),vec3(.61,.76,.84),east);
   col+=vec3(.002,.008,.012)*east*exp(-max(0.,P.y-1.)*.58);
 }
 if(zone==8&&mat!=33)col*=vec3(.63,.73,.91);
 if(zone==13)col*=vec3(.43,.73,1.);
 if(zone==14)col*=vec3(.66,.4,.29);
 if(zone==15)col*=vec3(.18,.27,.46);
 if(zone==16||zone==17)col*=vec3(.25,.43,.49);
 if(zone==18)col*=vec3(.37,.21,.54);
 if(zone==19&&mat!=33)col*=vec3(.43,.57,.81);
 if(zone==10)col*=vec3(.27,.38,.58);
 if(zone==6||zone==9)col*=.69;
 if(mat==33)col=C;
 if(mat==45){
  float r=length(uv);
  float w=smoothstep(.82,1.02,r);
  float spokes=sin(atan(uv.y,uv.x+.000001)*47.+sin(uv.x*18.));
  vec3 iris=C*(.78+.31*spokes+.39*uv.y);
  iris*=.38+.62*smoothstep(.006,.22,1.-r);
  iris=mix(vec3(.002,.002,.003),iris,smoothstep(.31+.1*(1.-daylight),.42+.1*(1.-daylight),r));
  col=mix(iris,vec3(.54,.49,.45),w)*(.43-.072*uv.y)*(.62+.38*(1.-smoothstep(.49,2.45,abs(uv.x))));
  col+=vec3(1.12,1.03,.91)*(1.-smoothstep(.035,.12,length(uv-vec2(.25,.24))));
  col+=vec3(.37,.45,.53)*(1.-smoothstep(.0,.109,length(uv+vec2(.39,.21))));
  if(art50){float spec=pow(sat(dot(n,normalize(v+sun))),72.);col*=mix(.59,1.,daylight);col+=vec3(.13,.15,.17)*spec*(.35+.65*daylight);}
 }
 if(mat==11||mat==14)col=mix(C,jade*4.,mat==11?opened:0.)*(mat==14?.814+.08*sin(time*4.+P.z):.76);
 if(mat==14&&useColor){
   col*=vec3(1.,1.33,1.52)*(.53+.4*sat(dot(n,v)));
   float banding=.8+.19*cos(uv.y*92.);
   float fibers=.74+lum(texture(weft,vec3(uv*1.7,6)).rgb)*.83;
   col*=clamp(banding*fibers,.39,1.32);
  }
 if(mat==26)col=mix(C*.69,jade*3.1,opened);
 if(mat>=20&&mat<=22)col=mix(orange,jade,seals[mat-20])*2.35;
 if(raidFire>0.0){
  for(int i=0;i<2;i++){
   vec3 lightP=i==0?vec3(-4.93,1.10,.92):vec3(4.95,1.10,-5.95);
   vec3 lv=lightP-P;float d2=dot(lv,lv);
   col+=vec3(3.7,.78,.14)*raidFire*(.87+.13*sin(time*11.+float(i)*6.))*max(.14,dot(normalize(lv),N))/(1.+d2*1.65);
  }
 }
 if(mat==0||mat==35||mat==6)col=wetFloor(col,n,v,wWet);
 outCol=vec4(air(col,-v,dist),1.);
}
