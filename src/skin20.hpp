// Indexed retopology mesh, up to four normalized weights and dual-quaternion
// skinning. Bind points are exported by the same gameplay pose implementation.
namespace Skin20 {
struct Q{V v;float w;
 Q operator+(Q b)const{return {v+b.v,w+b.w};}
 Q operator*(float k)const{return {v*k,w*k};}
 Q mul(Q b)const{return {b.v*w+v*b.w+cross(v,b.v),w*b.w-dot(v,b.v)};}
 Q conj()const{return {-v,w};}
 float similarity(Q b)const{return dot(v,b.v)+w*b.w;}
 V rot(V p)const{return p+cross(v,cross(v,p)+p*w)*2.f;}
};
Q quat(Rig::Frame m){
 float a=m.x.x,b=m.y.y,c=m.z.z,t=a+b+c;
 Q q{};
 if(t>0){float s=sqrtf(t+1)*2;q={{(m.y.z-m.z.y)/s,(m.z.x-m.x.z)/s,(m.x.y-m.y.x)/s},s*.25f};}
 else if(a>b&&a>c){float s=sqrtf(1+a-b-c)*2;q={{s*.25f,(m.y.x+m.x.y)/s,(m.z.x+m.x.z)/s},(m.y.z-m.z.y)/s};}
 else if(b>c){float s=sqrtf(1+b-a-c)*2;q={{(m.y.x+m.x.y)/s,s*.25f,(m.z.y+m.y.z)/s},(m.z.x-m.x.z)/s};}
 else{float s=sqrtf(1+c-a-b)*2;q={{(m.z.x+m.x.z)/s,(m.z.y+m.y.z)/s,s*.25f},(m.x.y-m.y.x)/s};}
 return q*(1.f/sqrtf(mx(.000001f,q.similarity(q))));
}
struct DQ{Q r,d;};
struct Bind{V p;Rig::Frame axes;};
struct Weighted{V p,n;float u,v;u8 id[4];float w[4];};
static_assert(sizeof(Weighted)==52,"mesh format");
struct Mesh{std::vector<Weighted> v;std::vector<u32> idx;std::vector<Vertex> deformed;};
constexpr int Parts=22;
Bind bindPose[Rig::Count];
Mesh mesh[Parts][3];
int triCount[3]={};bool loaded=false;
u32 bakeTexture=0;
void load(){
 if(loaded)return;
 FILE*f=fopen("data/mesh20.bin","rb");if(!f)fail("mesh20.bin");
 char magic[4];u32 joints,parts;
 auto read=[&](void*p,size_t size){if(fread(p,1,size,f)!=size)fail("mesh20 truncated");};
 read(magic,4);read(&joints,4);read(&parts,4);
 if(memcmp(magic,"VX20",4)||joints!=Rig::Count||parts!=Parts)fail("mesh20 header");
 read(bindPose,sizeof(bindPose));
 for(auto &part:mesh)for(int l=0;l<3;l++){
  auto&m=part[l];u32 n,k;read(&n,4);read(&k,4);
  if(!n||n>100000||!k||k>600000||k%3)fail("mesh20 counts");
  m.v.resize(n);m.idx.resize(k);m.deformed.resize(n);read(m.v.data(),n*sizeof(Weighted));read(m.idx.data(),k*sizeof(u32));
  for(auto&v:m.v){float sum=0;for(int i=0;i<4;i++){if(v.id[i]>=Rig::Count||v.w[i]<0||!std::isfinite(v.w[i]))fail("skin20 weights");sum+=v.w[i];}if(fabsf(sum-1)>.001f)fail("skin20 normalized");}
  for(u32 i:m.idx)if(i>=n)fail("skin20 index");
  triCount[l]+=k/3;
 }
 if(fgetc(f)!=EOF)fail("mesh20 trailing");
 fclose(f);loaded=true;
 long bytes=0;u8*pix=(u8*)readfile("data/bake20.rgb",&bytes);
 if(bytes!=512*512*3L*Parts)fail("bake20.rgb");
 glGenTextures(1,&bakeTexture);bind(0,bakeTexture,TA);filter(TA,0x2703,0x812f);
 glPixelStorei(0x0cf5,1);glTexImage3D(TA,0,0x8051,512,512,Parts,0,RGB,UB,pix);glGenerateMipmap(TA);free(pix);skinBake20=bakeTexture;
 printf("V20 | %d bones | LOD triangles %d / %d / %d\n",Rig::Count,triCount[0],triCount[1],triCount[2]);
}
#include "skin34.hpp"
struct Deformer{
 DQ q[Rig::Count];
 Deformer()=default;
 Deformer(const Rig::Pose& pose){
  for(int i=0;i<Rig::Count;i++){
   auto &a=bindPose[i];auto &b=pose.j[i];auto &r=b.world;
   Rig::Frame m={r.world(a.axes.local(X)),r.world(a.axes.local(Y)),r.world(a.axes.local(Z))};
   Q rot=quat(m);V translation=b.p-rot.rot(a.p);
   q[i]={rot,Q{translation,0}.mul(rot)*.5f};
  }
 }
 Vertex vertex(const Weighted&w,float width=1){
  Q r{},d{};Q ref=q[w.id[0]].r;
  for(int i=0;i<4;i++)if(w.w[i]>.00001f){
   DQ a=q[w.id[i]];float f=w.w[i]*(ref.similarity(a.r)<0?-1.f:1.f);
   r=r+a.r*f;d=d+a.d*f;
  }
  float inv=1.f/sqrtf(mx(.000001f,r.similarity(r)));r=r*inv;d=d*inv;
  d=d+r*(-r.similarity(d));
  V translation=d.mul(r.conj()).v*2;
  V p=w.p;p.x*=width;
  V normal=w.n;normal.x/=width;
  return {r.rot(p)+translation,norm(r.rot(normal)),{},w.u,w.v,0};
 }
 void draw(int id,int lod,int mat,V c,int mat2=-1,V c2={},float split=2,float width=1){
  Mesh&m=mesh[id][lod];Tech33::perf.skinVertices+=m.v.size();int code=64*(id+1);
  if(GPU34::record(id,lod,mat,c,mat2,c2,split,width))return;
  GPU34::stats.cpuVertices+=m.v.size();
  for(size_t i=0;i<m.v.size();i++)m.deformed[i]=vertex(m.v[i],width);
  if(nv+int(m.idx.size())>=cap)fail("skin20 scene limit");
  for(size_t i=0;i<m.idx.size();i+=3){
   bool other=mat2>=0&&(m.v[m.idx[i]].v+m.v[m.idx[i+1]].v+m.v[m.idx[i+2]].v)/3>=split;
   for(int j=0;j<3;j++){Vertex v=m.deformed[m.idx[i+j]];v.c=other?c2:c;v.mat=float(code+(other?mat2:mat));verts[nv++]=v;}
  }
 }
};
int lod(bool detail,bool main){
 return main?(quality>=1||examine?0:1):detail?(quality==2?0:1):2;
}
}
