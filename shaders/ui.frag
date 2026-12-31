#version 330 core
uniform sampler2DArray font;
uniform sampler2D faces;
uniform sampler2D skyline;
uniform sampler2D life;
uniform float pulse;
in vec4 c;
in vec3 coord;
out vec4 outCol;
void main(){
 if(coord.z < -39.) {
   float n=floor(-coord.z-39.99);
   vec2 uv=(vec2(mod(n,4.),floor(n/4.))+.009+.982*coord.xy)*.25;
   vec3 icon=pow(texture(life,uv).rgb,vec3(.455));
   outCol=vec4(icon,smoothstep(.038,.19,max(icon.r,max(icon.g,icon.b))));return;
 }
 if(coord.z < -19.){
   vec2 p=(coord.xy-.5)*2.86;
   float d=length(p),ang=atan(p.y,p.x);
   float f=max(fwidth(d),.007);
   float s=-coord.z-20.;
   float grit=fract(sin(dot(floor(gl_FragCoord.xy),vec2(127.1,311.7)))*43758.54);
   vec3 col=mix(vec3(.032,.055,.08),c.rgb,.035+s*.038+grit*.055);
   col+=c.rgb*pow(d,5.)*.12;
   float rim=1.-smoothstep(.019,.019+f,abs(d-.984));
   rim+=.6*(1.-smoothstep(.004,.007+f,abs(d-.814)));
   float tick=step(.35,sin(ang*28.));
   rim+=tick*.46*(1.-smoothstep(.045,.045+f,abs(d-.907)));
   col=mix(col,c.rgb,clamp(rim,0.,1.));
   float a=1.-smoothstep(1.,1.+f,d);
   float aura=pow(max(0.,1.-abs(1.-d)*2.45),3.)*(.10+s*.115);
   outCol=vec4(mix(c.rgb,col,a),max(a,aura));return;
 }
 if(coord.z < -15.5){
  vec2 u=coord.xy;
  vec3 t=pow(texture(skyline,u).rgb,vec3(.455));
  float edge=1.-smoothstep(.18,.69,u.x);
  t=mix(t*1.09,vec3(.016,.043,.057),edge*.88);
  t*=1.-.64*smoothstep(.81,1.,u.y);
  t+=vec3(.98,.55,.18)*max(0.,1.-length((u-vec2(.48,.82))*vec2(10.,18.)))*(.15+.06*sin(pulse));
  outCol=vec4(t,1.);return;
 }
 if(coord.z< -14.){
   vec2 uv=coord.xy;
   vec3 tex=pow(texture(skyline,uv).rgb,vec3(.455));
   float glow=max(0.,1.-length((uv-vec2(.33,.50))*vec2(2.8,1.95)));
   tex=tex*.63+c.rgb*glow*(.09+.02*sin(pulse*1.4));
   tex*=.89+.1*cos((uv.y-.5)*6.);
   outCol=vec4(tex,1.);return;
 }
 if(coord.z< -1.5){
   float index=floor(-coord.z-1.99);
   vec2 st=(vec2(mod(index,3.),floor(index/3.))+.01+.98*coord.xy)/vec2(3.,2.);
   outCol=vec4(texture(faces,st).rgb,c.a);
   outCol.rgb=pow(outCol.rgb,vec3(.4545));return;
 }
 float a=coord.z<0.?1.:texture(font,coord).r;
 outCol=vec4(c.rgb,c.a*a);
}
