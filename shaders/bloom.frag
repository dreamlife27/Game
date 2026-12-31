#version 330 core
in vec2 tc;
out vec4 outCol;
uniform sampler2D source;
uniform vec2 stepUV;
uniform int pass;
float luma(vec3 c){return dot(c,vec3(.2126,.7152,.0722));}
vec3 softThreshold(vec3 c,float threshold,float knee){
 float b=max(c.r,max(c.g,c.b));
 float soft=clamp(b-threshold+knee,0.,2.*knee);
 soft=(soft*soft)/(4.*knee+1e-4);
 float contrib=max(soft,b-threshold)/max(b,1e-4);
 return c*contrib;
}
void main(){
 vec3 c=vec3(0.);
 if(pass==0){
  vec2 offsets[5]=vec2[5](vec2(0.,0.),vec2(-1.,-1.),vec2(1.,-1.),vec2(-1.,1.),vec2(1.,1.));
  float baseW[5]=float[5](.5,.125,.125,.125,.125);
  float wSum=0.;
  for(int i=0;i<5;i++){
   vec3 s=min(texture(source,tc+offsets[i]*stepUV).rgb,vec3(12.));
   float w=baseW[i]/(1.+luma(s));
   c+=softThreshold(s,.78,.22)*w;
   wSum+=w;
  }
  c/=max(wSum,1e-4);
 }else{
  // Hardware-linear paired taps matching normalized exp(-0.098*i*i) weights (5 taps vs 11).
  c=texture(source,tc).rgb*0.18486;
  vec2 o1=stepUV*1.42704,o2=stepUV*3.33495;
  c+=(texture(source,tc+o1).rgb+texture(source,tc-o1).rgb)*0.29251;
  c+=(texture(source,tc+o2).rgb+texture(source,tc-o2).rgb)*0.11506;
 }
 outCol=vec4(c,1.);
}
