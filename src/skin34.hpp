// Included inside Skin20, after the mesh format and loader.
// One immutable indexed surface per LOD; one palette stream each frame.
// All 22 mesh parts share a single actor draw, including the optional skirt.
namespace GPU34 {
constexpr u32 TBO=0x8c2a,EBO=0x8893,U32=0x1405;
constexpr int Unit=16,Bones=Rig::Count*2,Slots=Parts*2,Widths=Parts,Stride=Bones+Slots+Widths+1;
struct F4{float x,y,z,w;};
static_assert(sizeof(F4)==16&&sizeof(Q)==16&&sizeof(DQ)==32,"palette layout");
struct Packed{Weighted vertex;float slot;};
static_assert(sizeof(Packed)==56,"GPU vertex layout");
struct Surface{
 u32 vao=0,vbo=0,ebo=0;
 int count[2]={},offset[2]={}; // count/offset in 32-bit indices, without/with skirt
 std::vector<Packed> vertices; // retained for validation and reinitialization
};
Surface surfaces[3];
u32 paletteBuffer=0,paletteTexture=0;
bool enabled=true,ready=false,attempted=false,building=false;
int active=-1,maxTexels=0;
struct Actor{int lod,base;u32 mask=0;bool skirt=false;};
std::vector<Actor> actors;
std::vector<F4> palette;
struct Metrics{uint64_t cpuVertices=0,skinIndices=0,gpuVertices=0,draws=0,paletteBytes=0,staticBytes=0;};
Metrics stats;
uint64_t immutableBytes=0;
float boundary(int id){return id<2?.64f:id<4?.62f:(id==5||id==6)?.89f:2.f;}
F4 pack(Q q){return {q.v.x,q.v.y,q.v.z,q.w};}
bool initialize(){
 if(attempted)return ready;
 attempted=true;
 int units=0,vertexUnits=0;
 glGetIntegerv(0x8b4d,&units);glGetIntegerv(0x8b4c,&vertexUnits);glGetIntegerv(0x8c2b,&maxTexels);
 // OpenGL 3.3 guarantees buffer textures; reject limited drivers before collecting.
 if(units<=Unit||vertexUnits<1||maxTexels<Stride*32){
  fprintf(stderr,"V34 | palette capacity insufficient; CPU skinning\n");return false;
 }
 for(int l=0;l<3;l++){
  auto &s=surfaces[l];std::vector<u32> partIndices[Parts],indices;
  for(int id=0;id<Parts;id++){
   const auto &m=mesh[id][l];
   std::vector<int> remap(m.v.size()*2,-1);
   for(size_t i=0;i<m.idx.size();i+=3){
    // Preserve the old CPU triangle-level color/material split. Duplicate
    // only vertices on a split; no interpolated material IDs.
    int group=(m.v[m.idx[i]].v+m.v[m.idx[i+1]].v+m.v[m.idx[i+2]].v)/3>=boundary(id)?1:0;
    for(int j=0;j<3;j++){
     u32 vi=m.idx[i+j];int &r=remap[vi*2+group];
     if(r<0){r=int(s.vertices.size());s.vertices.push_back({m.v[vi],float(id*2+group)});}
     partIndices[id].push_back(u32(r));
    }
   }
  }
  constexpr int order[]={0,7,1,8,4,5,6,2,9,10,11,12,13,14,3,15,16,17,18,19,20,21};
  for(int coat=0;coat<2;coat++){
   s.offset[coat]=int(indices.size());
   for(int id:order)if(coat||(id!=5&&id!=6))indices.insert(indices.end(),partIndices[id].begin(),partIndices[id].end());
   s.count[coat]=int(indices.size())-s.offset[coat];
  }
  glGenVertexArrays(1,&s.vao);glBindVertexArray(s.vao);
  glGenBuffers(1,&s.vbo);glBindBuffer(ARRAY,s.vbo);
  glBufferData(ARRAY,s.vertices.size()*sizeof(Packed),s.vertices.data(),0x88e4);
  glGenBuffers(1,&s.ebo);glBindBuffer(EBO,s.ebo);
  glBufferData(EBO,indices.size()*sizeof(u32),indices.data(),0x88e4);
  auto attribute=[&](int loc,int components,u32 type,size_t offset){
   glEnableVertexAttribArray(loc);glVertexAttribPointer(loc,components,type,0,sizeof(Packed),(const void*)offset);
  };
  attribute(0,3,FLOAT,offsetof(Packed,vertex)+offsetof(Weighted,p));
  attribute(1,3,FLOAT,offsetof(Packed,vertex)+offsetof(Weighted,n));
  attribute(3,2,FLOAT,offsetof(Packed,vertex)+offsetof(Weighted,u));
  attribute(4,4,UB,offsetof(Packed,vertex)+offsetof(Weighted,id));
  attribute(5,4,FLOAT,offsetof(Packed,vertex)+offsetof(Weighted,w));
  attribute(6,1,FLOAT,offsetof(Packed,slot));
  immutableBytes+=s.vertices.size()*sizeof(Packed)+indices.size()*sizeof(u32);
 }
 glGenBuffers(1,&paletteBuffer);glBindBuffer(TBO,paletteBuffer);
 F4 initial{};glBufferData(TBO,sizeof(initial),&initial,0x88e0);
 glGenTextures(1,&paletteTexture);bind(Unit,paletteTexture,TBO);glTexBuffer(TBO,0x8814,paletteBuffer);
 glBindVertexArray(0);
 if(u32 error=glGetError()){
  fprintf(stderr,"V34 | GPU setup error 0x%x, using CPU path\n",error);
  return false;
 }
 ready=true;
 printf("V34 | indexed GPU skinning | static %.2f MiB | palette %d texels/actor\n",immutableBytes/1048576.0,Stride);
 return true;
}
void startFrame(){
 stats={};actors.clear();palette.clear();active=-1;
 building=enabled&&initialize();stats.staticBytes=immutableBytes;
}
void begin(const DQ*q,int lod){
 if(!building)return;
 if(active>=0)fail("V34 nested actor");
 if(palette.size()+Stride>size_t(maxTexels))return; // CPU geometry for overflow actor
 int base=int(palette.size());palette.resize(base+Stride);
 actors.push_back({lod,base});active=int(actors.size())-1;
 for(int i=0;i<Rig::Count;i++){palette[base+i*2]=pack(q[i].r);palette[base+i*2+1]=pack(q[i].d);}
 palette[base+Stride-1]={0,0,0,1};
}
bool record(int id,int lod,int mat,V c,int mat2,V c2,float split,float width){
 if(!building||active<0)return false;
 auto&a=actors[active];
 if(lod!=a.lod||id<0||id>=Parts||(a.mask&(1u<<id))||(mat2>=0&&split!=boundary(id)))fail("V34 unsupported skin part layout");
 a.mask|=1u<<id;
 auto &p=palette;int k=a.base+Bones+2*id;
 int code=64*(id+1);
 p[k]={c.x,c.y,c.z,float(code+mat)};
 p[k+1]=mat2<0?p[k]:F4{c2.x,c2.y,c2.z,float(code+mat2)};
 p[a.base+Bones+Slots+id]={width,0,0,0};
 stats.skinIndices+=mesh[id][lod].idx.size();stats.gpuVertices+=mesh[id][lod].v.size();
 return true;
}
void finish(float scale=1,V offset={}){
 if(!building||active<0)return;
 auto&a=actors[active];constexpr u32 all=(1u<<Parts)-1,noCoat=all&~((1u<<5)|(1u<<6));
 if(a.mask!=all&&a.mask!=noCoat)fail("V34 incomplete body");
 a.skirt=a.mask==all;
 palette[a.base+Stride-1]={offset.x,offset.y,offset.z,scale};
 active=-1;
}
void endFrame(){
 if(active>=0)fail("V34 unfinished actor");
 building=false;
 if(actors.empty())return;
 stats.paletteBytes=palette.size()*sizeof(F4);
 glBindBuffer(TBO,paletteBuffer);
 // Orphaning guarantees the previous submitted frame may finish safely.
 glBufferData(TBO,stats.paletteBytes,palette.data(),0x88e0);
 // Reattach after storage replacement, avoiding stale buffer storage on older drivers.
 bind(Unit,paletteTexture,TBO);glTexBuffer(TBO,0x8814,paletteBuffer);
}
void draw(){
 if(actors.empty())return;
 uni("skinPass",1);bind(Unit,paletteTexture,TBO);
 for(auto&a:actors){
  const auto&s=surfaces[a.lod];uni("skinBase",a.base);
  glBindVertexArray(s.vao);
  glDrawElements(TRI,s.count[a.skirt],U32,(const void*)(uintptr_t(s.offset[a.skirt])*sizeof(u32)));
  ++stats.draws;
 }
 uni("skinPass",0);
}
}
