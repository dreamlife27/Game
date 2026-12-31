// Capture the actual scene vertex shader's outputs with transform feedback,
// and compare every GPU-packed vertex against the retained CPU DQ reference.
void feedback34(){
 using namespace Skin20;
 using namespace Skin20::GPU34;
 Skin20::load();expect(initialize(),"V34 GPU buffer support");
 u32 p=glCreateProgram(),vs=shader("shaders/scene.vert",0x8b31),fs=shader("shaders/depth.frag",0x8b30);
 glAttachShader(p,vs);glAttachShader(p,fs);
 const char* names[]={"P","N","C","uv","mat"};
 glTransformFeedbackVaryings(p,5,names,0x8c8c);glLinkProgram(p);glDeleteShader(vs);glDeleteShader(fs);
 int linked=0;glGetProgramiv(p,0x8b82,&linked);
 if(!linked){char log[8192];glGetProgramInfoLog(p,sizeof(log),nullptr,log);fprintf(stderr,"%s\n",log);}
 expect(linked,"V34 TF program link");
 struct Out{V p,n,c;float u,v;int mat;};
 static_assert(sizeof(Out)==48,"V34 TF layout");
 u32 out=0;glGenBuffers(1,&out);
 float maxPos=0,maxNormal=0;uint64_t verified=0;
 for(int motion=0;motion<4;motion++){
  Rig::Pose pose{};
  Kit::run=motion==2?1.f:0.f;Kit::draw=motion==3?1.f:0.f;speedMix=motion?1:0;
  pose.build({motion*3.f,.4f,-7.f},motion*.61f,motion==3?7:6,motion*1.57f,motion?1.f:0.f,0,.96f);
  Deformer cpu(pose);
  for(int lod=0;lod<3;lod++){
   startFrame();expect(building,"V34 collecting GPU actor");begin(cpu.q,lod);
   for(int id=0;id<Parts;id++){
    float width=.8f+.025f*id;
    // Deliberately different per-segment colors and material IDs.
    expect(record(id,lod,59,{.13f,.25f,.35f},60,{.48f,.52f,.73f},boundary(id),width),"V34 material record");
   }
   float scale=motion==3?1.72f:1.f;V offset=motion==3?V{2.f,.3f,-1.4f}:V{};
   finish(scale,offset);endFrame();
   auto &s=surfaces[lod];std::vector<Out> read(s.vertices.size());
   glBindBuffer(0x8c8e,out);glBufferData(0x8c8e,read.size()*sizeof(Out),nullptr,0x88e1);glBindBufferBase(0x8c8e,0,out);
   use(p);uni("skinPass",1);uni("skinBase",0);uni("skinPalette",Unit);uni("standPass",0);uni("anatomy",0);
   Mat identity={{1,0,0,0,0,1,0,0,0,0,1,0,0,0,0,1}};uni("vp",identity);
   bind(Unit,paletteTexture,TBO);glBindVertexArray(s.vao);glEnable(0x8c89);
   glBeginTransformFeedback(0);glDrawArrays(0,0,int(read.size()));glEndTransformFeedback();glDisable(0x8c89);
   glBindBuffer(0x8c8e,out);glGetBufferSubData(0x8c8e,0,read.size()*sizeof(Out),read.data());checkGL();
   for(size_t i=0;i<read.size();i++){
    const auto&v=s.vertices[i];const auto&a=read[i];int slot=int(v.slot),id=slot/2,group=slot%2;
    Vertex b=cpu.vertex(v.vertex,.8f+.025f*id);b.p=b.p*scale+offset;
    expect(std::isfinite(a.p.x+a.p.y+a.p.z+a.n.x+a.n.y+a.n.z),"V34 finite GPU vertex");
    float ep=len(a.p-b.p),en=len(a.n-b.n);maxPos=mx(maxPos,ep);maxNormal=mx(maxNormal,en);
    expect(ep<.0003f&&en<.0003f,"V34 CPU GPU dual quaternion tolerance");
    V color=group?V{.48f,.52f,.73f}:V{.13f,.25f,.35f};
    expect(a.mat==64*(id+1)+(group?60:59)&&len(a.c-color)<.0001f&&fabsf(a.u-v.vertex.u)<.00001f&&fabsf(a.v-v.vertex.v)<.00001f,"V34 actual GPU material and UV");
    verified++;
   }
  }
 }
 glBindBufferBase(0x8c8e,0,0);glDeleteBuffers(1,&out);use(world);glDeleteProgram(p);
 Kit::run=Kit::draw=speedMix=0;
 printf("PASS | GPU vertex shader transform feedback: %llu vertices, position max %.9f m, normal max %.9f; 4 poses, 3 LODs, width + king affine + material/UV\n",(unsigned long long)verified,maxPos,maxNormal);
}
struct SkinShot34{
 Tech33::Counters frame;
 Skin20::GPU34::Metrics skin;
 int actors=0;
 double ms=0;
 std::vector<u8> pixels;
};
SkinShot34 skinShot34(bool gpu,bool capturePixels){
 using namespace Skin20::GPU34;
 enabled=gpu;shadowDirty=true;frame=0;glFinish();double t=Tech33::nowMs();render();glFinish();
 SkinShot34 r{Tech33::perf,stats,int(actors.size()),Tech33::nowMs()-t,{}};
 checkGL();if(capturePixels)r.pixels=techPixels33();return r;
}
void compare34(const char*label,bool photo=false){
 using namespace Skin20::GPU34;
 auto a=skinShot34(false,true),b=skinShot34(true,true);
 expect(b.actors>0&&b.skin.gpuVertices>0&&b.skin.cpuVertices==0&&b.skin.paletteBytes>0&&b.skin.draws>=uint64_t(b.actors),"V34 real GPU actor path");
 expect(a.frame.skinVertices==b.frame.skinVertices&&a.frame.actors==b.frame.actors&&a.skin.cpuVertices==b.skin.gpuVertices&&b.skin.skinIndices*48+b.frame.uploadBytes==a.frame.uploadBytes,"V34 same submitted geometry");
 uint64_t gpuBytes=b.frame.uploadBytes+b.skin.paletteBytes;
 expect(gpuBytes<a.frame.uploadBytes,"V34 reduced dynamic bytes");
 size_t significant=0,nonzero=0;uint64_t sum=0;int maxDelta=0;
 for(size_t i=0;i<a.pixels.size();i+=3){
  int d=0;for(int c=0;c<3;c++){int x=abs(int(a.pixels[i+c])-int(b.pixels[i+c]));sum+=x;d+=x;maxDelta=std::max(maxDelta,x);}
  nonzero+=d>0;significant+=d>12;
 }
 double pct=100.*significant/(a.pixels.size()/3),mean=double(sum)/a.pixels.size();
 printf("V34 parity | %s | affected %zu / %zu pixels, sumRGB>12 %.4f%%, MAE %.6f / channel, max %d | bytes %llu -> %llu | actors %d | indexed draw calls %llu\n",label,nonzero,a.pixels.size()/3,pct,mean,maxDelta,(unsigned long long)a.frame.uploadBytes,(unsigned long long)gpuBytes,b.actors,(unsigned long long)b.skin.draws);fflush(stdout);
 // Floating-point shader vs CPU skinning and solid depth order can differ on
 // triangle edges. Check scene-level perceptual equivalence, not exact bytes.
 expect(pct<.7&&mean<.65,"V34 CPU/GPU image parity");
 if(photo){
  enabled=false;shadowDirty=true;frame=0;render();char f[128];snprintf(f,sizeof(f),"v34-%s-cpu.ppm",label);capture(f);
  enabled=true;shadowDirty=true;frame=0;render();snprintf(f,sizeof(f),"v34-%s-gpu.ppm",label);capture(f);
 }
}
void tech34Checks(bool photo=false){
 using namespace Skin20::GPU34;
 bool old=enabled;enabled=true;techFixture33(0);feedback34();
 techFixture33(0);compare34("pazar",photo);
 // Close body skin, fingers, coat, belt and face overlaps.
 eye=hero+V{2.6f,1.45f,-1.1f};V dir=norm(hero+Y*.95f-eye);yaw=turnTo(dir);pitch=asinf(dir.y);fov=40;
 gaitPhase=1.6f;speedMix=.8f;Kit::run=1.f;Kit::draw=1.f;compare34("pazar-kosu",photo);
 Weather30::preset=2;Weather30::advance(zone,10,0,true);compare34("pazar-isil",photo);
 techFixture33(1);compare34("vardun",photo);
 // Real boss render (optional regalia and post-skin enlarged body is validated
 // by transform feedback; the integration suite exercises the boss scene).
 enabled=old;puts("PASS | V34 GPU skinning, indexed LOD, same geometry, dynamic upload reduction and image parity");
}
void benchmarkTech34(){
 using namespace Skin20::GPU34;
 printf("GL | %s / %s / %s\n",glGetString(0x1f00),glGetString(0x1f01),glGetString(0x1f02));
 puts("scene,path,width,height,median_render_finish_ms,median_cast_ms,dynamic_cast_bytes,palette_bytes,total_dynamic_bytes,immutable_gpu_bytes,cpu_skin_vertices,gpu_skin_vertices,skin_index_count,skin_draw_calls,actors");
 for(int scene=0;scene<2;scene++){
  techFixture33(scene);for(int i=0;i<2;i++){skinShot34(false,false);skinShot34(true,false);}
  std::vector<double> times[2],cast[2];SkinShot34 last[2];
  // Interleave paths and rotate the order to reduce drift from CPU load.
  for(int i=0;i<5;i++)for(int j=0;j<2;j++){
   int mode=(i+j)%2;auto r=skinShot34(mode,false);times[mode].push_back(r.ms);cast[mode].push_back(r.frame.castMs);last[mode]=std::move(r);
  }
  for(int mode=0;mode<2;mode++){
   auto &a=last[mode];auto &b=a.skin;
   std::sort(times[mode].begin(),times[mode].end());std::sort(cast[mode].begin(),cast[mode].end());
   printf("%s,%s,%d,%d,%.3f,%.3f,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu\n",scene?"vardun":"pazar",mode?"gpu":"cpu",mainView.w,mainView.h,times[mode][2],cast[mode][2],
    (unsigned long long)a.frame.uploadBytes,(unsigned long long)b.paletteBytes,(unsigned long long)(a.frame.uploadBytes+b.paletteBytes),
    (unsigned long long)(mode?b.staticBytes:0),(unsigned long long)b.cpuVertices,(unsigned long long)b.gpuVertices,(unsigned long long)b.skinIndices,(unsigned long long)b.draws,(unsigned long long)a.frame.actors);
   fflush(stdout);
  }
 }
 enabled=true;puts("PASS | V34 benchmark");
}
