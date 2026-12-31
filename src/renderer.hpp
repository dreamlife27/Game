#include "tech33.hpp"
struct Target{u32 fbo,col,z;int w,h;};
Target shadowMap,mirror,mainView,glow[2];
u32 world,depthProg,skyProg,blur,post,mesh,emptyVAO,buffer,prog;
int W=1280,H=720,quality=1;
bool showWire20=false,showBaked20=true;
u32 skinBake20=0;
bool showMap=true,showColor=true,showMirror=true,showSSS=true,showShadow=true,menu=false,shadowDirty=true;
bool softFlash=false;
float flashScale(){return softFlash?.2f:1.f;}
float elapsed=1.2,flash=0,opened=0,seal[3]={};
V stepWave={0,0,10};
V eye={0,1.96,12.54};
float yaw=0,pitch=.015;
float fov=60;
u32 shader(const char*path,u32 type){
 u32 sh=glCreateShader(type);const char*s=(char*)readfile(path);
 glShaderSource(sh,1,&s,nullptr);glCompileShader(sh);int ok=0;glGetShaderiv(sh,0x8b81,&ok);free((void*)s);
 if(!ok){char buf[8192];glGetShaderInfoLog(sh,8192,nullptr,buf);fprintf(stderr,"%s\n",buf);fail(path);}
 return sh;
}
u32 program(const char*v,const char*f){
 u32 vs=shader(v,0x8b31),fs=shader(f,0x8b30),p=glCreateProgram();
 glAttachShader(p,vs);glAttachShader(p,fs);glLinkProgram(p);glDeleteShader(vs);glDeleteShader(fs);
 int ok=0;glGetProgramiv(p,0x8b82,&ok);
 if(!ok){char buf[8192];glGetProgramInfoLog(p,8192,nullptr,buf);fprintf(stderr,"%s\n",buf);fail(f);}return p;
}
void use(u32 p){glUseProgram(p);prog=p;}
int loc(const char*s){return Tech33::location(prog,s);}
void uni(const char*s,int a){glUniform1i(loc(s),a);}
void uni(const char*s,float a){glUniform1f(loc(s),a);}
void uni(const char*s,V v){glUniform3f(loc(s),v.x,v.y,v.z);}
void uni(const char*s,Mat m){glUniformMatrix4fv(loc(s),1,0,m.m);}
void pair(const char*s,float x,float y){glUniform2f(loc(s),x,y);}
void bind(int unit,u32 texture,u32 type=T2){glActiveTexture(T0+unit);glBindTexture(type,texture);}
void filter(u32 t,int minfilter=0x2601,int wrap=0x812f){
 glTexParameteri(t,0x2801,minfilter);glTexParameteri(t,0x2800,0x2601);glTexParameteri(t,0x2802,wrap);glTexParameteri(t,0x2803,wrap);
}
namespace Renderer99 {
bool forceFixed=false,allowAutoAdaptive=true;
bool needsAdaptive(const char* gpu){
 if(!gpu)return false;
 return strstr(gpu,"Intel")||strstr(gpu,"HD Graphics")||strstr(gpu,"UHD")||strstr(gpu,"940M")||strstr(gpu,"930M")||strstr(gpu,"920M")||strstr(gpu,"llvmpipe")||strstr(gpu,"SwiftShader")||strstr(gpu,"Vega 3");
}
}
namespace Renderer100 {
bool useCompression=true,s3tcSupported=false,anisoSupported=false,softwareGL=false,probed=false;
float anisoMax=1.f;
int hdrFormat=0x8c3a,hdrBytes=4,compressedAtlases=0;
void probeExtensions(){
 if(probed)return;
 probed=true;
 const char* gpu=(const char*)glGetString(0x1f01);
 softwareGL=gpu&&(strstr(gpu,"llvmpipe")||strstr(gpu,"SwiftShader"));
 int n=0;glGetIntegerv(0x821d,&n);
 for(int i=0;i<n;i++){
  const char* ext=(const char*)glGetStringi(0x1f03,u32(i));
  if(!ext)continue;
  if(!strcmp(ext,"GL_EXT_texture_compression_s3tc"))s3tcSupported=true;
  if(!strcmp(ext,"GL_EXT_texture_filter_anisotropic"))anisoSupported=true;
 }
 if(anisoSupported){glGetFloatv(0x84ff,&anisoMax);if(anisoMax<1.f)anisoMax=1.f;}
 printf("V100 | HDR %s (%dB/px) | S3TC %s | Aniso %s (max %.0fx)\n",
  hdrFormat==0x8c3a?"R11F_G11F_B10F":"RGBA16F",hdrBytes,
  (s3tcSupported&&useCompression)?"etkin":"kapali",
  (anisoSupported&&!softwareGL)?"1x/2x/4x":"kapali(yazilim)",anisoMax);
}
int albedoFormat(){
 if(s3tcSupported&&useCompression){++compressedAtlases;return 0x8c4c;}
 return 0x8c41;
}
void applyAniso(u32 texTarget){
 if(!anisoSupported||softwareGL)return;
 float want=quality==0?1.f:quality==1?2.f:4.f;
 glTexParameterf(texTarget,0x84fe,mn(anisoMax,want));
}
}
void target(Target&t,int w,int h,bool color=true,bool depth=true){
 if(t.fbo&&t.w==w&&t.h==h&&bool(t.col)==color&&bool(t.z)==depth)return;
 if(t.fbo){glDeleteFramebuffers(1,&t.fbo);glDeleteTextures(1,&t.col);glDeleteTextures(1,&t.z);}
 t={0,0,0,w,h};glGenFramebuffers(1,&t.fbo);glBindFramebuffer(FB,t.fbo);
 if(color){
  glGenTextures(1,&t.col);bind(0,t.col);filter(T2);
  glTexImage2D(T2,0,Renderer100::hdrFormat,w,h,0,RGB,FLOAT,nullptr);glFramebufferTexture2D(FB,0x8ce0,T2,t.col,0);
 }else{glDrawBuffer(0);glReadBuffer(0);}
 if(depth){
  glGenTextures(1,&t.z);bind(0,t.z);filter(T2);
  glTexImage2D(T2,0,0x81a6,w,h,0,DEPTH,0x1405,nullptr);glFramebufferTexture2D(FB,0x8d00,T2,t.z,0);
  if(!color){glTexParameteri(T2,0x884c,0x884e);glTexParameteri(T2,0x884d,0x0203);}
  else{glTexParameteri(T2,0x2800,0x2600);glTexParameteri(T2,0x2801,0x2600);}
 }
 if(glCheckFramebufferStatus(FB)!=0x8cd5){
  if(color&&Renderer100::hdrFormat==0x8c3a){
   Renderer100::hdrFormat=0x881a;Renderer100::hdrBytes=8;
   bind(0,t.col);glTexImage2D(T2,0,0x881a,w,h,0,RGBA,FLOAT,nullptr);
   if(glCheckFramebufferStatus(FB)!=0x8cd5)fail("OpenGL framebuffer");
  }else fail("OpenGL framebuffer");
 }
 glBindFramebuffer(FB,0);
}
void resize(){
 float scale=mn(1.f,(quality==0?854.f:quality==1?1280.f:1920.f)/W);
 scale=mn(scale,(quality==0?480.f:quality==1?720.f:1080.f)/H);
 if(Tech33::adaptive)scale*=Tech33::governor.scale;
 int w=mx(16,roundf(W*scale)),h=mx(16,roundf(H*scale));
 float r=quality==0?.25f:quality==1?.375f:.50f;
 target(mainView,w,h);target(mirror,int(w*r),int(h*r));int n=quality==0?1024:quality==1?1536:2048;
 target(shadowMap,n,n,false,true);
 for(auto&g:glow)target(g,w/4,h/4,true,false);
 shadowDirty=true;
}
#include "material.hpp"
#include "tailor.hpp"
#include "pbr19.hpp"
int staticCount=0;
void forestTexture(){
 static u8 a[512*512];u32 old=seed;seed=623470;
 auto leaf=[&](float x,float y,float angle,float l,float w,float c){
  float dx=cosf(angle),dy=sinf(angle);
  for(int j=mx(0,y-l-2);j<=mn(511,y+l+2);j++)for(int i=mx(0,x-l-2);i<=mn(511,x+l+2);i++){
   float u=((i-x)*dx+(j-y)*dy)/l,v=(-(i-x)*dy+(j-y)*dx)/w;
   if(fabsf(v)+u*u<1.)a[j*512+i]=u8(255*lim(c*(.84f+v*.18f+.13f*(fabsf(v)<.1f))));
  }
 };
 for(int k=0;k<30;k++){
  float ang=R(.54,2.6),length=R(172,445);
  for(int i=0;i<65;i++){
   float f=i/65.f,x=256+cosf(ang)*length*f*.53f,y=length*f;
   leaf(x,y,1.57,6,3-2.2*f,.47);
   if(f<.12)continue;
   float h=R(-1.56,1.56),r=R(0,79)*sinf(PI*f);
   leaf(x+cosf(ang+h)*r,y+sinf(ang+h)*r,ang+h,R(10,26),R(4,11),R(.57,1.19));
  }
 }
 seed=old;u32 tx;glGenTextures(1,&tx);bind(13,tx);filter(T2,0x2703);
 glTexImage2D(T2,0,0x8229,512,512,0,RED,UB,a);glGenerateMipmap(T2);
}
#include "weather30.hpp"
float weatherClock();
void initRenderer(){
 const char* gpu=(const char*)glGetString(0x1f01);
 printf("GPU | %s | %s\n",gpu?gpu:"?",glGetString(0x1f02));
 Renderer100::probeExtensions();
 forestTexture();
 Weather30::init();
 surfaceAtlas();weave();pbr19();staticCount=nv;
 if(Renderer99::allowAutoAdaptive&&!Renderer99::forceFixed&&!Tech33::adaptive&&Renderer99::needsAdaptive(gpu)){
  Tech33::adaptive=true;Tech33::targetFPS=30;
  printf("V99 | Uyarlamalı çözünürlük etkin (hedef %d FPS, --sabit-cozunurluk ile kapatılabilir)\n",Tech33::targetFPS);
 }
 world=program("shaders/scene.vert","shaders/scene.frag");depthProg=program("shaders/scene.vert","shaders/depth.frag");
 for(u32 p:{world,depthProg}){use(p);uni("skinPalette",16);uni("skinPass",0);}
 skyProg=program("shaders/full.vert","shaders/sky.frag");blur=program("shaders/full.vert","shaders/bloom.frag");post=program("shaders/full.vert","shaders/post.frag");
 glGenVertexArrays(1,&emptyVAO);glGenVertexArrays(1,&mesh);glBindVertexArray(mesh);
 glGenBuffers(1,&buffer);glBindBuffer(ARRAY,buffer);glBufferData(ARRAY,nv*sizeof(Vertex),verts,0x88e4);free(verts);verts=nullptr;
 for(int i=0;i<4;i++){glEnableVertexAttribArray(i);glVertexAttribPointer(i,3,FLOAT,0,sizeof(Vertex),(void*)(long)(12*i));}
 long n;u8*packed=(u8*)readfile("data/terrain.kd",&n);
 unsigned long size=512*512*8*6;u8*raw=(u8*)malloc(size);
 if(uncompress(raw,&size,packed,n)||size!=512*512*8*6)fail("terrain.kd");
 for(int i=0;i<2;i++){
  u32 t;glGenTextures(1,&t);bind(i+1,t,TA);filter(TA,0x2703,0x2901);
  glTexImage3D(TA,0,i?0x8051:Renderer100::albedoFormat(),512,512,8,0,RGB,UB,raw+i*(size/2));Renderer100::applyAniso(TA);glGenerateMipmap(TA);
 }
 free(packed);free(raw);resize();
}
void selectTarget(Target t){glBindFramebuffer(FB,t.fbo);glViewport(0,0,t.w,t.h);}
void full(){glBindVertexArray(emptyVAO);glDrawArrays(TRI,0,3);}
void animate(){uni("leaves",13);uni("time",elapsed);uni("opened",opened);uni("stepWave",stepWave);uni("seals",V{seal[0],seal[1],seal[2]});}
#include "stand.hpp"
void drawGroups(Mat vp,bool shadow){
 int off[8192],cnt[8192],n=0;
 Tech33::Frustum fr(vp);
 for(int i=0;i<nb;i++){
  const Batch& b=batches[i];
  if(!shadow&&b.overhang&&cameraMode==1){++Tech33::perf.culled;continue;}
  if(b.maxDistance>0&&(shadow||len(b.mid-eye)-b.radius>b.maxDistance*(quality?1.f:.73f))){++Tech33::perf.culled;continue;}
  if((zone!=3&&shadow&&len(b.mid)-b.radius>33)||!fr.contains(b.mid,b.radius)){++Tech33::perf.culled;continue;}
  ++Tech33::perf.groups;Tech33::perf.staticTriangles+=b.num/3;
  if(Tech33::optimized&&n&&off[n-1]+cnt[n-1]==b.offset)cnt[n-1]+=b.num;
  else{off[n]=b.offset;cnt[n++]=b.num;}
 }
 Tech33::perf.ranges+=n;
 glBindVertexArray(mesh);if(n)glMultiDrawArrays(TRI,off,cnt,n);if(zone==3)drawTrees(vp,shadow);
}
Mat lightVP;
V forward(){return V{sinf(yaw)*cosf(pitch),sinf(pitch),-cosf(yaw)*cosf(pitch)};}
// Skip a second world pass when the river is beyond the fog.
bool cityMirror(){return Weather30::city(zone)&&Weather30::wetness>.075f;}
bool visibleMirror(){return showMirror&&((zone==2)||(zone==3&&(Grove::ex.fields?Grove::dist(eye,Grove::lake)<94:fabsf(eye.x-60)<(quality?55:42)))||cityMirror());}
float reflectionPlane(){return cityMirror()?.327f:0.f;}
void feelUniforms();
void feelCamera();
void raidUniforms();void drawRaidFX();
void scenePass(Target target,bool reflect){
 selectTarget(target);glClear(0x0100);
 float aspect=float(W)/H,f=1.f/tanf(fov*PI/360);
 V d=forward(),r=norm(cross(d,Y)),u=cross(r,d);
 V p=eye;
 V flip={1,-1,1};
 if(reflect){p=p*flip+Y*(2*reflectionPlane());d=d*flip;u=u*flip;}
 Mat projection=perspective(f,aspect);
 if(reflect)projection.m[0]*=-1;
 Mat vp=projection*view(p,d,u);
 glDisable(DT);use(skyProg);uni("weft",11);uni("useColor",int(showColor));uni("forward",d);uni("right",r*(aspect/f));uni("up",u/f);uni("sun",sun);uni("time",elapsed);uni("normalTex",2);uni("zone",Grove::field()?12:zone);uni("rain",Weather30::rain);uni("art50",int(Art50::enabled));uni("daylight",Art50::daylight);uni("twilight",Art50::twilight);full();
 glEnable(DT);use(world);uni("vp",vp);uni("eye",p);uni("sun",sun);uni("lightVP",lightVP);animate();
 uni("art50",int(Art50::enabled));uni("daylight",Art50::daylight);uni("twilight",Art50::twilight);uni("reflected",int(reflect));uni("rain",Weather30::rain);uni("wetness",Weather30::wetness);uni("reflectPlane",reflectionPlane());uni("cityWet",int(cityMirror()));uni("quality",quality);uni("useMap",int(showMap));uni("useSSS",int(showSSS));uni("useShadow",int(showShadow));uni("useColor",int(showColor));uni("useMirror",int(visibleMirror()));
 uni("albedoTex",1);uni("normalTex",2);uni("shadowTex",3);uni("mirrorTex",4);pair("screen",target.w,target.h);bind(3,shadowMap.z);bind(4,reflect?0:mirror.col);
 feelUniforms();contactUniforms();raidUniforms();uni("sculptBake",0);uni("useSculptBake",int(showBaked20));bind(0,skinBake20,TA);uni("weft",11);uni("warp",12);uni("detail",8);uni("slope",9);uni("pbrColor",14);uni("pbrNormalRough",15);uni("zone",Grove::field()?12:zone);
 drawGroups(vp,false);drawCast();glBindVertexArray(mesh);
 if(!reflect){
  if(zone>=2&&zone<=3)glDrawArrays(TRI,waterStart,6);
  drawRaidFX();glBindVertexArray(mesh);
  glEnable(BLEND);glBlendFunc(1,1);glDepthMask(0);glDrawArrays(TRI,particleStart,staticCount-particleStart);glDepthMask(1);glDisable(BLEND);
  Weather30::draw(vp,p,r,zone,quality,elapsed);
 }
}
int frame=0;
bool closeUp=false;
bool portraitCamera();
bool testimony();
float wallView();
float worldNightValue();
V renderOffset35();
void render(){
 Tech33::perf={};double start=Tech33::nowMs(),mark=start;
 V oldEye=eye;
 float oldYaw=yaw,oldPitch=pitch,oldFov=fov;
 closeUp=portraitCamera();if(!closeUp)eye=eye+renderOffset35();feelCamera();
 Weather30::advance(zone,weatherClock(),0);
 if(loadedZone!=zone){
  makeScene();staticCount=nv;
  glBindBuffer(ARRAY,buffer);glBufferData(ARRAY,nv*sizeof(Vertex),verts,0x88e4);
  free(verts);verts=nullptr;shadowDirty=true;
 }
 Art50::sample(Grove::field()?12:zone,weatherClock());
 if(len(sun-Art50::direction)>.002f){sun=Art50::direction;shadowDirty=true;}
 prepCast();
 Tech33::perf.castMs=Tech33::nowMs()-mark;mark=Tech33::nowMs();

 int shadowStep=quality==0?6:quality==1?3:2;
 bool updateShadow=shadowDirty||(zone==3&&frame%shadowStep==0);
 if(zone!=3)lightVP=ortho(21,53)*view({0,1.5,3},-sun);
 else if(updateShadow)lightVP=ortho(32,77)*view(eye+forward()*9,-sun);
 if(showShadow&&updateShadow&&(!menu||shadowDirty)){
  selectTarget(shadowMap);glClear(0x0100);glEnable(DT);use(depthProg);uni("vp",lightVP);animate();drawGroups(lightVP,true);drawCast();shadowDirty=false;
 }
 Tech33::perf.shadowMs=Tech33::nowMs()-mark;mark=Tech33::nowMs();
 if(visibleMirror()&&!menu)scenePass(mirror,true);
 Tech33::perf.mirrorMs=Tech33::nowMs()-mark;mark=Tech33::nowMs();
 scenePass(mainView,false);
 Tech33::perf.mainMs=Tech33::nowMs()-mark;mark=Tech33::nowMs();
 glDisable(DT);use(blur);uni("source",0);
 for(int i=0;i<3;i++){
  selectTarget(glow[i%2]);bind(0,i?glow[1-i%2].col:mainView.col);uni("pass",i);
  pair("stepUV",i==2?0.f:1.f/(i?glow[0].w:mainView.w),i==1?0.f:1.f/(i?glow[0].h:mainView.h));full();
 }
 glBindFramebuffer(FB,0);glViewport(0,0,W,H);use(post);
 bind(0,mainView.col);bind(5,glow[0].col);bind(6,mainView.z);uni("source",0);uni("glow",5);uni("zbuf",6);
 V d=forward(),r=norm(cross(d,Y)),u=cross(r,d);
 float zoom=tanf(fov*PI/360);
 uni("forward",d);uni("right",r*(zoom*W/H));uni("up",u*zoom);uni("sun",sun);
 uni("eye",eye);uni("lightVP",lightVP);uni("shadowTex",3);uni("useShadow",int(showShadow));
 uni("day58",Art50::daylight);uni("worldNight",Art50::enabled?0.f:worldNightValue());uni("rain",Weather30::rain);uni("quality",quality);uni("rift",wallView());uni("time",elapsed);uni("flash",flash*flashScale());uni("wound",redHit*(softFlash?.45f:1.f));uni("slow",slowFx);uni("zone",Grove::field()?12:zone);uni("closeUp",int(closeUp&&!testimony()));uni("menu",int(menu));pair("invSize",1.f/mainView.w,1.f/mainView.h);full();
 eye=oldEye;yaw=oldYaw;pitch=oldPitch;fov=oldFov;
 Tech33::perf.postMs=Tech33::nowMs()-mark;Tech33::perf.submitMs=Tech33::nowMs()-start;
 frame++;
}
void capture(const char*path){
 u8*img=(u8*)malloc(W*H*3);glPixelStorei(0x0d05,1);glReadPixels(0,0,W,H,RGB,UB,img);
 FILE*f=fopen(path,"wb");if(!f)fail(path);fprintf(f,"P6\n%d %d\n255\n",W,H);for(int y=H-1;y>=0;y--)fwrite(img+y*W*3,1,W*3,f);fclose(f);free(img);
}
