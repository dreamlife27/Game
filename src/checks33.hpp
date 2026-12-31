// Repeatable tests and an A/B profile of the same scene, GPU synchronization
// confined to benchmark mode (never added to the interactive render loop).
void techFixture33(int scene){
 woodland=scene==1;arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;
 reset();decide(0);
 page=0;menu=journal=help=book=examine=false;showHUD=false;prologue=0;
 cameraMode=0;distortion=false;elapsed=16;
 if(scene==0){arrive(1);positionAt({0,0,7.7f});}
 else{Grove::w.seconds=42;positionAt(Grove::camps[1]+Z*7.4f);}
 Weather30::preset=0;Weather30::advance(zone,weatherClock(),0,true);
}
std::vector<u8> techPixels33(){
 std::vector<u8> pixels(size_t(W)*H*3);
 glPixelStorei(0x0d05,1);glReadPixels(0,0,W,H,RGB,UB,pixels.data());checkGL();return pixels;
}
struct TechResult33{double median;Tech33::Counters counters;std::vector<u8> pixels;};
TechResult33 techProfile33(bool optimize,int samples){
 Tech33::optimized=optimize;
 for(int i=0;i<2;++i){shadowDirty=true;frame=0;render();glFinish();}
 std::vector<double> time;
 for(int i=0;i<samples;i++){
  shadowDirty=true;frame=0;glFinish();double start=Tech33::nowMs();render();glFinish();time.push_back(Tech33::nowMs()-start);checkGL();
 }
 std::sort(time.begin(),time.end());
 return {time[time.size()/2],Tech33::perf,techPixels33()};
}
void tech33Checks(){
 using namespace Tech33;
 for(int hz:{30,60,90,144}){
  Clock c;int n=0;
  for(int i=0;i<hz*3;i++)c.advance(1.0/hz,[&](){++n;return true;});
  expect(n==180&&c.ticks==180&&c.dropped<1e-7,"V33 frame rate independent clock");
 }
 Clock c;int n=0;
 for(int i=0;i<120;i++){c.advance((i%2?1:3)/120.0,[&](){++n;return true;});}
 expect(n==120,"V33 irregular frame clock");
 expect(c.advance(2,[&](){return true;})==8&&c.dropped>1.8&&c.carry<step,"V33 bounded catch-up");
 c.pause();expect(c.advance(step*.5,[]{return true;})==0,"V33 pause clears remainder");
 expect(c.advance(step*5,[]{return false;})==1&&c.carry==0,"V33 transition stops pending ticks");
 Governor g;
 for(int i=0;i<1000;i++)g.sample(40,1000./30);
 expect(fabs(g.scale-.65)<.001,"V33 render scale floor");
 for(int i=0;i<2200;i++)g.sample(15,1000./30);
 expect(fabs(g.scale-1)<.001,"V33 render scale recovery");
 // Actual game update, not a mock movement function.
 auto travel=[&](int hz){
  techFixture33(0);u8 keys[512]={};keys[26]=1;Clock clock;
  for(int i=0;i<hz;i++)clock.advance(1.0/hz,[&](){update(float(step),keys);return true;});
  expect(clock.ticks==60,"V33 sixty game ticks");return hero;
 };
 V a=travel(30),b=travel(144);expect(len(a-b)<.0001f,"V33 movement parity");
 // Unchanged resolution must preserve framebuffer IDs.
 resize();u32 old=shadowMap.fbo,viewOld=mainView.fbo;resize();expect(old==shadowMap.fbo&&viewOld==mainView.fbo,"V33 targets reused");
 adaptive=true;governor.scale=.75;resize();expect(mainView.fbo!=0&&shadowMap.fbo==old&&mainView.w<W,"V33 dynamic render targets");
 adaptive=false;governor.scale=1;resize();checkGL();
 for(int scene=0;scene<2;scene++){
  techFixture33(scene);
  auto ref=techProfile33(false,1);auto opt=techProfile33(true,1);
  const auto&r=ref.counters;const auto&o=opt.counters;
  expect(r.groups==o.groups&&r.culled==o.culled&&r.staticTriangles==o.staticTriangles&&r.instances==o.instances,"V33 identical visible geometry");
  expect(r.skinVertices==o.skinVertices&&r.actors==o.actors&&r.uploadBytes==o.uploadBytes&&r.npcs==o.npcs,"V33 identical actor geometry");
  expect(o.queries<r.queries&&o.ranges<=r.ranges,"V33 draw batching and cache");
  if(scene==1)expect(o.npcSamples<r.npcSamples&&o.npcs>0,"V33 cached resident poses");
  size_t changed=0;for(size_t i=0;i<ref.pixels.size();++i)changed+=ref.pixels[i]!=opt.pixels[i];
  expect(changed==0,"V33 pixel parity");
  printf("PASS | scene %d: identical %zu RGB bytes; uniform %llu -> %llu, ranges %llu -> %llu, NPC samples %llu -> %llu\n",scene,ref.pixels.size(),(unsigned long long)r.queries,(unsigned long long)o.queries,(unsigned long long)r.ranges,(unsigned long long)o.ranges,(unsigned long long)r.npcSamples,(unsigned long long)o.npcSamples);
 }
 optimized=true;puts("PASS | V33 clocks, actual movement, governor, target reuse, geometry and pixel parity");
}
void benchmarkTech33(){
 printf("GL | %s / %s / %s\n",glGetString(0x1f00),glGetString(0x1f01),glGetString(0x1f02));
 puts("scene,path,width,height,median_render_finish_ms,cpu_cast_ms,cpu_submit_ms,uniform_queries,uniform_hits,static_groups,culled_groups,draw_ranges,static_triangles,tree_instances,tree_draws,npc_samples,npcs,actors,skin_vertices,cast_upload_bytes");
 for(int scene=0;scene<2;scene++){
  techFixture33(scene);
  for(bool optimize:{false,true}){
   auto r=techProfile33(optimize,5);auto&p=r.counters;
   printf("%s,%s,%d,%d,%.3f,%.3f,%.3f,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu,%llu\n",
    scene?"vardun":"pazar",optimize?"optimized":"reference",mainView.w,mainView.h,r.median,p.castMs,p.submitMs,
    (unsigned long long)p.queries,(unsigned long long)p.cacheHits,(unsigned long long)p.groups,(unsigned long long)p.culled,(unsigned long long)p.ranges,(unsigned long long)p.staticTriangles,
    (unsigned long long)p.instances,(unsigned long long)p.instanceDraws,(unsigned long long)p.npcSamples,(unsigned long long)p.npcs,(unsigned long long)p.actors,(unsigned long long)p.skinVertices,(unsigned long long)p.uploadBytes);
   fflush(stdout);
  }
 }
 Tech33::optimized=true;puts("PASS | V33 benchmark");
}
