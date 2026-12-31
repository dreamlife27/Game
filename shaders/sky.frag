#version 330 core
in vec2 tc;
out vec4 outCol;
uniform vec3 forward,right,up,sun;
uniform sampler2DArray normalTex,weft;
uniform bool useColor;
uniform int zone;
uniform float time,rain,daylight,twilight;
uniform bool art50;
void main(){
 vec3 dir=normalize(forward+right*(2.*tc.x-1.)+up*(2.*tc.y-1.));
 float h=clamp(dir.y,0.,1.);
 float f=max(dot(dir,sun),0.);
 vec3 sky=mix(vec3(.31,.42,.51),vec3(.022,.075,.14),1.-exp(-h*3.8));
 vec2 uv=dir.xz/(.12+h)*.18+vec2(time*.0007,0.);
 float n=texture(normalTex,vec3(uv,3)).z;
 n=n*7.-1.25;
 sky=mix(sky,vec3(.79,.76,.69),smoothstep(.28,.88,n)*.45);
 sky+=vec3(1.,.727,.408)*(pow(f,8.)*.34+pow(f,61.)*.85+pow(f,1380.)*3.6+smoothstep(.99982,.99991,f)*12.);
 if(zone==1)sky=sky*vec3(.30,.43,.65)+vec3(.065,.105,.15)*exp(-h*4.);
 if(zone==0)sky=sky*vec3(.16,.351,.43)+vec3(.83,.232,.03)*exp(-h*6.);
 if(zone==12)sky=sky*vec3(.75,.55,.4)+vec3(.53,.33,.17)*exp(-h*4.);
 if(zone==3)sky=sky*vec3(.62,.72,.59)+vec3(.12,.088,.035)*exp(-h*4.);
 if(zone==2)sky=sky*vec3(.207,.144,.294)+vec3(.363,.057,.02)*exp(-h*4.);
 if(zone==7)sky=vec3(1.3);
 if(zone==6||zone==9)sky=vec3(.027,.047,.069);
 if(zone==10)sky=sky*vec3(.057,.121,.231)+vec3(.143,.044,.031)*exp(-h*6.);
 if(zone==8)sky=sky*vec3(.105,.158,.30)+vec3(.155,.076,.035)*exp(-h*5.);
 if(zone==11)sky=sky*vec3(.64,.47,.86)+vec3(.33,.202,.061)*exp(-h*5.);
 if(zone==13||zone==14)sky=vec3(.012,.023,.034);
 if(zone==15)sky=sky*vec3(.025,.048,.092);
 if(zone==16)sky=vec3(.006,.015,.026)+.071*sky*exp(-h*5.);
 if(zone==17)sky=sky*vec3(.087,.147,.143);
 if(zone==18)sky=sky*vec3(.133,.037,.134);
 if(zone==21){
  float ribbon=exp(-abs(dir.y-.24-.15*sin(dir.x*5.+time*.025))*15.);
  float ribbon2=exp(-abs(dir.y-.49-.11*sin(dir.z*9.-time*.018))*21.);
  sky=vec3(.014,.025,.065)+vec3(.035,.27,.27)*ribbon+vec3(.19,.036,.26)*ribbon2;
  vec3 q=floor(dir*380.);float star=fract(sin(dot(q,vec3(17.34,38.93,5.73)))*43758.5453);
  sky+=step(.9987,star)*vec3(.48,.72,.81)*smoothstep(.02,.25,h);
 }
 if(zone==19)sky=vec3(.018,.026,.076)+vec3(.68,.17,.055)*exp(-h*4.6)+.2*sky;
 if(useColor&&zone!=7&&zone!=9&&zone<13&&zone!=8){
   vec2 plane=dir.xz/(.212+h)*.31+vec2(time*.00059,0.);
   vec3 skyPaint=texture(weft,vec3(plane,12)).rgb;
   float streak=texture(weft,vec3(plane*vec2(1.47,3.7),16)).r;
   float split=smoothstep(.25,.71,n+.59*(skyPaint.r-.21)+.8*(streak-.36));
   sky*=.84+.48*skyPaint+.22*streak;
   sky=mix(sky,sky*vec3(1.42,1.33,1.28)+vec3(.065,.051,.029),split*.25);
 }
 if(rain>.005){
   vec2 q=dir.xz/(.15+h)*.12+time*vec2(.0008,.0011);
   float cloud=texture(normalTex,vec3(q,3.)).z;
   vec3 storm=mix(vec3(.035,.055,.088),vec3(.16,.224,.29),smoothstep(.26,.75,cloud));
   sky=mix(sky,storm*(.52+.48*exp(-h*1.4)),rain*.90);
 }
 if(art50&&(zone==0||zone==1||zone==3||zone==4||zone==5||zone==8||zone==10||zone==11||zone==12)){
  vec3 nocturnal=mix(vec3(.036,.074,.145),vec3(.005,.015,.044),h);
  float moon=pow(f,180.)*.30+pow(f,1800.)*1.0;
  nocturnal+=vec3(.40,.58,.94)*moon*(1.-rain);
  sky=mix(nocturnal,sky,daylight);
  sky+=vec3(.31,.075,.025)*twilight*exp(-h*6.)*(1.-rain);
 }
 outCol=vec4(sky,1.);
}
