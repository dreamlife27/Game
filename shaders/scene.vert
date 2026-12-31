#version 330 core
layout(location=0) in vec3 pos;
layout(location=1) in vec3 normal;
layout(location=2) in vec3 tint;
layout(location=3) in vec3 uvMat;
layout(location=4) in vec4 jointID;
layout(location=5) in vec4 jointWeight;
layout(location=6) in float skinSlot;
uniform bool skinPass;
uniform int skinBase;
uniform samplerBuffer skinPalette;
// Layout: 100 dual quaternions, 44 material slots, 22 widths, affine.
vec4 dqMul(vec4 a,vec4 b){return vec4(b.xyz*a.w+a.xyz*b.w+cross(a.xyz,b.xyz),a.w*b.w-dot(a.xyz,b.xyz));}
vec3 dqRotate(vec4 r,vec3 p){return p+2.*cross(r.xyz,cross(r.xyz,p)+p*r.w);}
vec4 skinFetch(int i){return texelFetch(skinPalette,skinBase+i);}

uniform mat4 vp,model;
uniform bool anatomy,standPass;
uniform vec3 faceMotion;
uniform vec4 stands[96];
uniform float time,opened;
uniform vec3 seals;
out vec3 P,N,C,restPoint;
out vec2 uv;
flat out int mat;
mat2 rot(float a){float s=sin(a),c=cos(a);return mat2(c,s,-s,c);}
void main(){
 P=pos;restPoint=pos;N=normal;C=tint;uv=uvMat.xy;mat=int(uvMat.z+.1);
 if(skinPass){
  vec4 r=vec4(0.),d=vec4(0.);
  vec4 ref=skinFetch(2*int(jointID.x));
  for(int i=0;i<4;++i)if(jointWeight[i]>.00001){
   int j=int(jointID[i])*2;vec4 a=skinFetch(j);
   float w=jointWeight[i]*(dot(ref,a)<0.?-1.:1.);
   r+=a*w;d+=skinFetch(j+1)*w;
  }
  float inv=inversesqrt(max(.000001,dot(r,r)));r*=inv;d*=inv;
  d-=r*dot(r,d);
  vec3 t=2.*dqMul(d,vec4(-r.xyz,r.w)).xyz;
  int slot=int(skinSlot+.1);float width=skinFetch(244+slot/2).x;
  vec4 affine=skinFetch(266),material=skinFetch(200+slot);
  P=dqRotate(r,vec3(pos.x*width,pos.yz))+t;
  P=P*affine.w+affine.xyz;
  N=normalize(dqRotate(r,vec3(normal.x/width,normal.yz)));
  C=material.rgb;mat=int(material.w+.1);restPoint=P;
 }
 if(standPass){
  vec4 a=stands[gl_InstanceID];
  mat2 r=rot(a.x*3.37+a.z*4.1);P.xz=r*P.xz;N.xz=r*N.xz;P=P*a.w+a.xyz;
 }
 if(anatomy){
  vec3 local=pos;
  // Close the eyelids on the local orbital plane. The eye, eyelash and skin
  // share a deformation so the cornea never passes through the lashes.
  if(pos.z>.052&&abs(pos.y)<.023&&abs(pos.x)<.074){
   float phase=mod(time+model[3].x*.38+model[3].z*.12,4.53);
   float close=max(faceMotion.y,.91*(1.-smoothstep(.014,.116,abs(phase-2.08))));
   if(mat==45){vec2 gaze=vec2(sin(.77*time+model[3].x),cos(1.38*time+model[3].z)); uv+=.066*gaze+.04*tanh(9.*gaze);}
   float lid=1.-smoothstep(.009,.021,abs(pos.y));
   float side=1.-smoothstep(.018,.03,abs(abs(pos.x)-.0368));
   if(mat==45)side=1.;
   local.y=mix(local.y,-.0014+pos.y*.013,lid*close*side);
  }
  // Weighted lower jaw and brow layer on the cached face mesh.
  float jaw=smoothstep(.065,.092,-pos.y)*smoothstep(.024,.078,pos.z);
  float lip=exp(-pow(pos.x/.030,4.))*smoothstep(.052,.078,pos.z);
  float lower=smoothstep(.066,.073,-pos.y);
  local.y-=faceMotion.x*(jaw*.0095+lip*lower*.0045);
  local.z-=jaw*faceMotion.x*.0025;
  if(mat==6100){
   local.y=pos.y-uv.y*faceMotion.x*.014*max(.0,1.-pow((uv.x-.5)*2.,2.));
   local.z=pos.z+.0005;
  }
  float brow=exp(-pow((abs(pos.x)-.044)/.029,2.)-pow((pos.y-.026)/.014,2.))*smoothstep(.025,.1,pos.z);
  local.y+=brow*faceMotion.z*(.0036+.0008*sign(pos.x));
  if(mat==42&&pos.y<-.115)local.x+=.0026*smoothstep(.115,.31,-pos.y)*sin(3.45*time+pos.y*8.+model[3].z);
  local.x*=1.-.054*lip*faceMotion.x*smoothstep(.052,.068,-pos.y);
  P=(model*vec4(local,1.)).xyz;N=mat3(model)*normal;
 }
 if(mat==6206&&abs(N.y)<.2)P.xz+=N.xz*pow(1.-uv.y,2.)*(.061*sin(3.2*time+uv.x*3.+P.z)+.024*cos(time*1.75+P.x*8.));
 if(mat==48)P.xz+=uv.y*.157*vec2(sin(time*1.75+P.z*.37),cos(time*1.8+P.x*.29));
 if(mat==8||mat==9||mat==5){
  float f=sin(P.x*1.4+P.z*.66+time*1.71)+.51*sin(P.y*2.67+time*3.1);
  float amp=mat==8?.105:(mat==9?.052*uv.y:.29*uv.y);
  P.xz+=amp*vec2(f,f*.65);
  if(mat==5)P.z+=.26*uv.y*sin(uv.y*7.-time*2.56);
 }
 if(mat==12){
  vec3 o=vec3(0.,3.91,-4.65);
  mat2 r=rot(.46*time+opened*4.2);
  P.xz=o.xz+r*(P.xz-o.xz);N.xz=r*N.xz;
  P.y+=sin(time*1.37)*.11;
 }
 if(mat>=23&&mat<=25)P.y+=.047*sin(time*2.+float(mat))+.115*seals[mat-23];
 if(mat==15){
  P+=vec3(.51*sin(time*.46+P.y),.44*cos(time*.59+P.z),.37*sin(P.x+time*.74));
  C*=.32+.25*sin(time*1.63+pos.x*2.7+pos.z);
 }
 gl_Position=vp*vec4(P,1.);
}
