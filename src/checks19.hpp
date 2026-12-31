// V19 validation exercises the real scene material pass and animated poses.
void visualChecks(bool save,bool film=false){
 bool oldWood=woodland,oldDist=distortion;woodland=false;distortion=false;arena=directRPG=directMarket=Road::shortcut=false;reset();
 Skin20::load();
 // Verify actual DQ skinning bind identity and rigid world translation.
 Rig::Pose bind{},moved{};
 for(int i=0;i<Rig::Count;i++){bind.j[i].p=Skin20::bindPose[i].p;bind.j[i].world=Skin20::bindPose[i].axes;moved.j[i]=bind.j[i];moved.j[i].p=moved.j[i].p+V{1.3f,.7f,-2.2f};}
 Skin20::Deformer identity(bind),translation(moved);
 int multi=0,total=0;
 for(auto &part:Skin20::mesh)for(auto &m:part)for(const auto &v:m.v){
  Vertex a=identity.vertex(v),b=translation.vertex(v);
  expect(len(a.p-v.p)<.0001f&&len(a.n-v.n)<.004f,"V20 inverse bind DQ");
  expect(len(b.p-a.p-V{1.3f,.7f,-2.2f})<.0002f,"V20 rigid DQ");
  int influences=0;for(float w:v.w)if(w>.01f)influences++;
  if(influences>=3)multi++;total++;
 }
 expect(multi>500&&Skin20::triCount[0]>Skin20::triCount[1]&&Skin20::triCount[1]>Skin20::triCount[2],"V20 weights and LOD budgets");
 printf("PASS | DQ identity/translation, %d / %d vertices with >=3 influences\n",multi,total);
 // Check stance travel as a physical cancellation of forward translation.
 for(float run:{0.f,.5f,1.f}){
  float d=Gait19::duty(run)*.7f;
  auto a=Gait19::sample(.1f*TAU,run),b=Gait19::sample(d*TAU,run);
  expect(a.planted&&b.planted&&fabsf((a.travel-b.travel)-(d-.1f)*Gait19::cycle(run))<.001f,"V19 planted foot");
  auto air=Gait19::sample((Gait19::duty(run)+1)*PI,run);
  expect(!air.planted&&air.lift>.10f,"V19 lifted swing");
 }
 int oldCam=cameraMode;cameraMode=0;showHUD=false;page=0;examine=Kit::open=menu=false;noticeTime=0;redHit=0;prologue=0;
 positionAt({0,0,8.9f});hero.y=floorY(hero);bodyAngle=0;yaw=0;walk=gaitPhase=0;speedMix=0;Kit::run=0;Kit::draw=0;Kit::gesture=0;
 for(float run:{0.f,1.f})for(int k=0;k<72;k++){
  Kit::run=run;Rig::Pose p{};p.build(hero,bodyAngle,6,k*TAU/72,1,0,.96f);
  expect(Rig::BaseCount==61&&Rig::Count==100,"V20 100 joints");
  for(int i=1;i<Rig::Count;i++){
   expect(p.j[i].parent>=0&&p.j[i].parent<Rig::Count&&p.j[i].parent!=i,"V20 hierarchy");
   expect(std::isfinite(p.j[i].p.x)&&std::isfinite(p.j[i].p.y)&&std::isfinite(p.j[i].p.z),"V19 finite bone");
  }
  Skin20::Deformer d(p);
  for(auto &part:Skin20::mesh){
   auto &m=part[0];for(size_t vi=0;vi<m.v.size();vi+=7){auto v=d.vertex(m.v[vi]);expect(std::isfinite(v.p.x)&&std::isfinite(v.p.y)&&std::isfinite(v.p.z)&&fabsf(len(v.n)-1)<.005f,"V20 posed surface");}
  }
  for(int h:{Rig::LHip,Rig::RHip}){
   expect(fabsf(len(p.pt(h)-p.pt(h+1))-.427f)<.001f&&fabsf(len(p.pt(h+1)-p.pt(h+2))-.433f)<.001f,"V19 constant thigh/shin");
   expect(p.pt(h+2).y>=hero.y-.015f,"V19 floor clearance");
  }
  for(int h:{Rig::LShoulder,Rig::RShoulder})expect(fabsf(len(p.pt(h)-p.pt(h+1))-.312f)<.001f&&fabsf(len(p.pt(h+1)-p.pt(h+2))-.302f)<.001f,"V19 arm lengths");
 }
 auto look=[&](V from,V focus,float f){eye=hero+from;V aim=norm(hero+focus-eye);yaw=turnTo(aim);pitch=asinf(aim.y);fov=f;shadowDirty=true;};
 auto shot=[&](const char*name){if(save)screen(name,true);else{render();checkGL();}};
 Kit::run=speedMix=0;gaitPhase=0;look({1.78f,1.18f,-3.72f},{0,.96f,0},34);
 shot("v20-standing.ppm");
 // Actual GPU image differential isolates the projected sculpt normal maps.
 std::vector<u8> first(W*H*3),second(W*H*3);glPixelStorei(0x0d05,1);
 showBaked20=true;shadowDirty=true;render();glReadPixels(0,0,W,H,RGB,UB,first.data());
 showBaked20=false;shadowDirty=true;render();glReadPixels(0,0,W,H,RGB,UB,second.data());
 if(save)capture("v20-bake-off.ppm");showBaked20=true;
 int changed=0;for(size_t i=0;i<first.size();i+=3)if(abs(int(first[i])-int(second[i]))+abs(int(first[i+1])-int(second[i+1]))+abs(int(first[i+2])-int(second[i+2]))>5)changed++;
 expect(changed>100,"V20 actual baked normal pixel difference");printf("PASS | baked detail affected %d rendered pixels\n",changed);
 showBones=true;shot("v20-rig.ppm");showBones=false;
 showWire20=true;shot("v20-wire.ppm");showWire20=false;
 look({.46f,1.72f,-1.43f},{0,1.62f,0},35);shot("v20-face.ppm");
 speedMix=1;Kit::run=0;gaitPhase=TAU*.10f;look({3.7f,1.18f,-1.69f},{0,.91f,0},35);shot("v20-walk.ppm");
 Kit::run=1;gaitPhase=TAU*.21f;shot("v20-run.ppm");
 // Real render sequence: the same movement/ground collision function runs
 // while camera tracks the character. No generated video frames.
 if(film){
  const int count=24;
  for(int mode=0;mode<2;mode++){
   Kit::run=float(mode);speedMix=1;
   positionAt({0,0,8.9f});bodyAngle=0;Kit::run=float(mode);speedMix=1;
   for(int i=0;i<count;i++){
    move(-Z*(mode?4.15f:1.98f)/20.f,1.f/20);elapsed+=1.f/20;
    look({3.7f,1.18f,-1.69f},{0,.91f,0},35);
    char path[96];snprintf(path,sizeof(path),"v20-film-%d-%03d.ppm",mode,i);
    screen(path,true);
   }
  }
 }
 if(save){
  Kit::run=speedMix=0;arrive(1);positionAt({0,0,7.7f});bodyAngle=PI*.5f;look({-4.56f,2.65f,5.1f},{0,1.46f,-3.7f},55);shot("v20-market.ppm");
 }
 showHUD=true;Kit::run=speedMix=0;cameraMode=oldCam;distortion=oldDist;woodland=oldWood;reset();
 puts("PASS | V20 100 joints, 144 gait poses, fixed bone lengths, foot contact, real GL render");
}

void exportBind20(){
 reset();elapsed=0;Kit::run=Kit::draw=Kit::gesture=0;Rig::Pose p{};
 p.build({0,0,0},0,6,0,0,0,.96f);
 FILE*f=fopen("SanatKaynaklari/bind20.json","wb");if(!f)fail("bind20");
 fprintf(f,"[");
 auto v=[&](V a){fprintf(f,"[%.9g,%.9g,%.9g]",a.x,a.y,a.z);};
 for(int i=0;i<Rig::Count;i++){
  if(i)fprintf(f,",");auto&j=p.j[i];fprintf(f,"{\"parent\":%d,\"p\":",j.parent);v(j.p);
  fprintf(f,",\"x\":");v(j.world.x);fprintf(f,",\"y\":");v(j.world.y);fprintf(f,",\"z\":");v(j.world.z);fprintf(f,"}");
 }
 fprintf(f,"]\n");fclose(f);
 // Runtime gait clips, not hand-authored substitute poses.
 f=fopen("SanatKaynaklari/poses20.json","wb");if(!f)fail("poses20");fprintf(f,"{");
 const char*clips[]={"Idle","Walk","Run","Attack","Cast"};
 for(int mode=0;mode<5;mode++){
  if(mode)fprintf(f,",");fprintf(f,"\"%s\":[",clips[mode]);
  for(int k=0;k<=16;k++){
   if(k)fprintf(f,",");fprintf(f,"[");elapsed=k/16.f*(mode==0?2.f:1.f);Kit::run=mode==2?1:0;
   Kit::draw=mode==3?1:0;castTimer=mode==4?.69f*(1-k/16.f):0;
   p.build({0,0,0},0,6,k*TAU/16,mode==1||mode==2?1.f:0,0,.96f,mode==3?k/16.f:-1);
   for(int i=0;i<Rig::Count;i++){
    if(i)fprintf(f,",");auto&j=p.j[i];fprintf(f,"{\"parent\":%d,\"p\":",j.parent);v(j.p);
    fprintf(f,",\"x\":");v(j.world.x);fprintf(f,",\"y\":");v(j.world.y);fprintf(f,",\"z\":");v(j.world.z);fprintf(f,"}");
   }
   fprintf(f,"]");
  }
  fprintf(f,"]");
 }
 fprintf(f,"}\n");fclose(f);
 // Export original face surface as two UV-aligned grids (head-local sculpt).
 elapsed=0;Kit::draw=Kit::run=castTimer=0;p.build({0,0,0},0,6,0,0,0,.96f);
 f=fopen("SanatKaynaklari/head20.bin","wb");if(!f)fail("head20");Sculpt::Head h{};h.role=6;h.young=true;
 for(int size:{64,176}){
  u32 n=(size+1)*(size+1);fwrite(&n,4,1,f);
  for(int j=0;j<=size;j++)for(int i=0;i<=size;i++){
   float u=float(i)/size,t=(u-.5f)*2;t=PI*t*(.46f+.54f*t*t);
   float y=-145+295.f*j/size;auto r=Sculpt::cut(y,false);float x=r.half*sinf(t),c=cosf(t);
   float z=c<0?.5f*(r.front+r.back+(r.front-r.back)*c):h.depth(x,y,r);
   if(size==176)z+=.34f*sinf(x*1.83f+y*.91f)*sinf(y*1.46f)*Sculpt::soft((z-40)/40);
   x*=1-.108f*Sculpt::soft((-y-37)/84)+.031f*Sculpt::bell(y+84,14);
   y-=4.3f*Sculpt::soft((-y-21)/91);z+=2.7f*Sculpt::soft((-y-78)/55);
   V local=V{x,y,z}*V{.00104f*.86f,.00102f*.85f,.00104f*.90f};
   V world=p.pt(Rig::Head)+p.j[Rig::Head].world.world(local);fwrite(&world,sizeof(V),1,f);
  }
 }
 fclose(f);
 // The existing original eyes, lips, hair, cybernetic ornament and face paint
 // are exported as separate weighted triangle overlays for the artist file.
 Vertex*oldVerts=verts;int oldNV=nv;verts=(Vertex*)malloc(sizeof(Vertex)*cap);if(!verts)fail("head export RAM");nv=0;
 h.near=true;h.build();int d=Art50::enabled?104:86;int baseCount=d*d*6;u32 count=nv-baseCount;
 f=fopen("SanatKaynaklari/head20-details.bin","wb");if(!f)fail("head details");
 fwrite(&count,4,1,f);
 for(int i=baseCount;i<nv;i++){
  Vertex a=verts[i];V local=a.p;
  local.x*=1-.108f*Sculpt::soft((-local.y-37)/84)+.031f*Sculpt::bell(local.y+84,14);
  local.y-=4.3f*Sculpt::soft((-local.y-21)/91);local.z+=2.7f*Sculpt::soft((-local.y-78)/55);
  local=local*V{.00104f*.86f,.00102f*.85f,.00104f*.90f};
  a.p=p.pt(Rig::Head)+p.j[Rig::Head].world.world(local);fwrite(&a.p,sizeof(V),1,f);fwrite(&a.c,sizeof(V),1,f);fwrite(&a.mat,sizeof(float),1,f);
 }
 fclose(f);free(verts);verts=oldVerts;nv=oldNV;
 puts("PASS | bind matrices, five action clips, face grids and original overlays exported");
}
