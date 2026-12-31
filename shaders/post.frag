#version 330 core
in vec2 tc;
out vec4 outCol;
uniform sampler2D source,glow,zbuf;
uniform int quality;
uniform float flash,wound,slow,rift,time,worldNight,rain,day58;
uniform int zone;
uniform bool menu,closeUp;
uniform vec2 invSize;
uniform vec3 eye,forward,right,up,sun;
uniform mat4 lightVP;
uniform sampler2DShadow shadowTex;
uniform bool useShadow;
vec3 scatter(float d){
 if(menu||quality==0||!useShadow||day58<.02)return vec3(0.);
 vec3 rawDir=forward+right*(tc.x*2.-1.)+up*(tc.y*2.-1.);
 float reach=min(22.,length(rawDir)*d);
 vec3 dir=normalize(rawDir);
 float facing=max(0.,dot(dir,sun));
 if(facing<=.04)return vec3(0.);
 vec3 a=(lightVP*vec4(eye,1.)).xyz*.5+.5;
 vec3 b=(lightVP*vec4(dir*reach,0.)).xyz*.5;
 float k=fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711,.005837))));
 float s=0.;
 int steps=quality==2?12:8;
 for(int i=0;i<steps;i++){
  float t=(float(i)+k)/float(steps);
  s+=texture(shadowTex,a+b*t)*(.75+.5*t);
 }
 return day58*vec3(1.,.683,.339)*(.00084+.008*pow(facing,4.)+.027*pow(facing,29.))*s*reach/float(steps);
}
// Ray-integrated, spatial light scattering in rain mist. Local lights
// correspond to visible signage/portal architecture, not full screen grading.
vec3 wetScattering(float d){
 if(menu||rain<.015||!(zone==1||zone==8||zone==11))return vec3(0.);
 vec3 direction=forward+right*(tc.x*2.-1.)+up*(tc.y*2.-1.);
 float reach=min(24.,length(direction)*d);direction=normalize(direction);
 int steps=quality==0?4:quality==1?6:10;
 float delta=reach/float(steps);vec3 sum=vec3(0.);
 for(int i=0;i<steps;i++){
  float t=(float(i)+.5)*delta;vec3 p=eye+direction*t;
  float side=sign(p.x);
  float row=round((p.z-11.2)/5.35);
  vec3 l=zone==1?vec3(side*4.41,3.35,11.2+row*5.35):vec3(side*1.64,3.2,3.64);
  vec3 q=l-p;float r2=dot(q,q);
  float bay=mod(abs(row)+(side>0.?2.:0.),5.);
  vec3 hue=zone==1?(bay==1.||bay==3.?vec3(1.16,.047,.32):bay==4.?vec3(.025,.84,1.24):vec3(1.04,.35,.065)):vec3(.65,.15,1.25);
  float shadowing=1.;
  if(useShadow&&quality>0){
   vec3 uv=(lightVP*vec4(p,1.)).xyz*.5+.5;
   if(all(lessThan(abs(uv-.5),vec3(.495))))shadowing=.42+.58*texture(shadowTex,uv);
  }
  sum+=hue*shadowing*exp(-t*.045)*exp(-abs(p.y-1.6)*.25)/(1.1+r2)*delta;
 }
 return sum*rain*.14;
}
float sat(float a){return clamp(a,0.,1.);}
vec3 filmic(vec3 x){
 return clamp((x*(2.51*x+.03))/(x*(2.43*x+.59)+.14),0.,1.);
}
float depth(vec2 p){return .06/(1.00010527-texture(zbuf,p).r);}
float occlusion(float d){
 if(menu||quality==0||d>26.)return 1.;
 float occ=0.;
 float radius=min(.85,d*.15);
 vec2 v=vec2(.788,.616);
 int pairs=quality==2?6:4;
 float normW=quality==2?.085:.125;
 for(int i=0;i<pairs;i++){
  v=mat2(-.7374,.6755,-.6755,-.7374)*v;
  vec2 offset=vec2(invSize.x/invSize.y,1.)*v*radius/d*float(i+1)*.106;
  vec2 a=vec2(d-depth(tc+offset),d-depth(tc-offset));
  vec2 m=clamp(a/(radius*.08),-1.,1.)*(1.-smoothstep(vec2(0.),vec2(radius),abs(a)));
  occ+=sat(m.x+m.y);
 }
 return 1.-occ*normW;
}
float luma(vec3 c){return dot(c,vec3(.299,.587,.114));}
// Four overlapping sectors, weighted by local luminance variance. A coherent
// brush stroke wins on a flat wall, but a thin silhouette keeps its own color.
vec4 sector(vec3 c,vec3 a,vec3 b,vec3 e){
 vec3 m=(c+a+b+e)*.25;
 vec4 l=vec4(luma(c),luma(a),luma(b),luma(e));
 float avg=luma(m);
 float delta=max(0.,dot(l,l)*.25-avg*avg);
 float spread=delta/(.007+.22*avg*avg);
 float w=1./(1.+spread*spread*4.);
 return vec4(m*w,w);
}
// Contrast-guided, subpixel edge AA; skips flat sky/wall pixels early.
vec3 sampleAA(vec2 at){
 vec3 c=texture(source,at).rgb;
 if(menu||quality==0)return c;
 vec3 l=texture(source,at-vec2(invSize.x,0)).rgb,r=texture(source,at+vec2(invSize.x,0)).rgb;
 vec3 t=texture(source,at+vec2(0,invSize.y)).rgb,b=texture(source,at-vec2(0,invSize.y)).rgb;
 vec2 grad=vec2(luma(r)-luma(l),luma(t)-luma(b));
 float edge=length(grad);
 if(edge<=.065)return c;
 vec2 along=vec2(-grad.y,grad.x)/(edge+.00001)*invSize*.48;
 vec3 aa=.5*(texture(source,at+along).rgb+texture(source,at-along).rgb);
 return mix(c,aa,.25*smoothstep(.075,.38,edge));
}
void main(){
 vec2 at=tc;
 float tear=0.,edge=smoothstep(.045,.31,dot(tc-.5,tc-.5));
 if(rift>0.){
  float band=floor(tc.y*74.);
  float frame=floor(time*8.);
  float gate=fract(sin(band*47.17+frame*9.91)*1245.7);
  tear=smoothstep(.997-.183*rift,1.,gate);
  float dir=fract(sin(73.*band+frame)*547.2)-.5;
  at.x+=rift*(.084*tear*dir+.0024*edge*sin(tc.y*147.+time*4.));
 }
 float d=depth(at);
 vec3 hdr=sampleAA(at)*occlusion(d);
 if(rift>0.){
  vec2 shift=vec2((.0007+edge*.0045+tear*.009)*rift,0.);
  hdr.r=mix(hdr.r,texture(source,at+shift).r,.85);
  hdr.b=mix(hdr.b,texture(source,at-shift).b,.85);
 }
  if(!menu&&closeUp&&d>3.35){
  // CoC in screen space; keep the foreground out of the distant bokeh.
  float blur=smoothstep(3.35,9.5,d);
  vec2 dir=vec2(0.,1.);
  vec3 base=hdr;float weight=1.;
  int taps=quality==0?6:quality==1?10:14;
  for(int i=0;i<taps;i++){
   dir=mat2(-.7374,.6755,-.6755,-.7374)*dir;
   vec2 offset=dir*sqrt((float(i)+.35)/float(taps))*vec2(invSize.x/invSize.y,1.)*blur*.0065;
   float wt=step(3.25,depth(tc+offset));
   base+=texture(source,tc+offset).rgb*wt;weight+=wt;
  }
  hdr=mix(hdr,base/weight,blur)*mix(vec3(1.),vec3(.77,.82,.86),blur);
 }
 vec3 bloom=texture(glow,tc).rgb;
 vec2 uv=tc-.5;
 // Rich filmic curve: clean blacks, vibrant midtones, controlled highlight shoulder.
 vec3 color=hdr+bloom*(.115+.055*rain)+scatter(d)*.22+wetScattering(d);
 color*=1.-.26*dot(uv,uv);
 color+=vec3(.27,.748,.617)*flash;
 color*=zone==3?vec3(1.04,1.02,.975):zone==0?vec3(1.045,1.005,.955):zone==1?vec3(1.04,1.0,.97):vec3(.985,1.005,1.04);
 float base=luma(color);
 color=mix(color,vec3(base),.035*smoothstep(.9,3.0,base));
 color=mix(color,color*vec3(.34,.47,.64)+vec3(.001,.004,.008),worldNight*(1.-.83*smoothstep(.65,2.1,luma(color))));
 color=filmic(color*1.08);
 float lit=luma(color);
 float chroma=max(max(color.r,color.g),color.b)-min(min(color.r,color.g),color.b);
 color=mix(vec3(lit),color,mix(1.18,1.02,smoothstep(.25,.80,chroma)));
 // Near-black protection without a colored veil.
 color=max(color,vec3(0.));
 color=pow(color,vec3(.4545));
 color+=(fract(52.982*fract(dot(gl_FragCoord.xy,vec2(.06711,.005837))))-.5)*.003;
 color=mix(color,vec3(.14,.64,.78)*luma(color)+.16*color,slow*.61);
 color+=wound*vec3(.98,.022,.012)*smoothstep(.04,.38,dot(uv,uv));
 if(zone==7)color=mix(color,vec3(luma(color))*.95+.046,.966);
 if(zone==10)color=mix(color,vec3(luma(color)),.26);
 if(rift>0.){
   vec3 tint=mix(color,vec3(.76,1.01,1.08)*luma(color),.57*rift);
   float s=fract(52.982*fract(dot(gl_FragCoord.xy+floor(time*13.),vec2(.06711,.005837))));
   color=tint*(1.-rift*(.33*edge+.039*sin(gl_FragCoord.y*2.18)+tear*.18));
   color+=rift*(.039*edge*(s-.5)+tear*vec3(-.018,.093,.103)*s);
 }
 if(menu)color*=.42;
 outCol=vec4(color,1.);
}
