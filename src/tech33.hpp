// Fixed simulation clock, renderer counters and opt-in resolution governor.
namespace Tech33 {
constexpr double step=1.0/60.0;
struct Clock {
 double carry=0,dropped=0;
 uint64_t ticks=0;
 void pause(){carry=0;}
 template<class Tick> int advance(double seconds,Tick tick){
  if(!std::isfinite(seconds)||seconds<=0)return 0;
  // Bound catch-up independently of rendering. Discard only excess full ticks.
  carry+=std::min(seconds,.25);dropped+=std::max(0.0,seconds-.25);
  int n=0;
  while(carry+1e-10>=step&&n<8){
   carry=std::max(0.0,carry-step);++n;++ticks;
   if(!tick()){pause();return n;}
  }
  if(carry>=step){double excess=floor(carry/step)*step;carry-=excess;dropped+=excess;}
  return n;
 }
};
struct Governor {
 double scale=1,seconds=0,work=0;
 int samples=0,slow=0,fast=0;
 bool sample(double wallMs,double budgetMs){
  if(!std::isfinite(wallMs)||wallMs<=0)return false;
  wallMs=std::min(wallMs,250.0);
  seconds+=wallMs*.001;work+=wallMs;++samples;
  if(seconds<1)return false;
  double avg=work/samples;seconds=work=0;samples=0;
  if(avg>budgetMs*1.12){++slow;fast=0;}
  else if(avg<budgetMs*.85){++fast;slow=0;}
  else slow=fast=0;
  double old=scale;
  if(slow>=2){scale=std::max(.65,scale-.10);slow=fast=0;}
  if(fast>=4){scale=std::min(1.,scale+.05);slow=fast=0;}
  return fabs(old-scale)>.001;
 }
 void restart(){seconds=work=0;samples=slow=fast=0;}
};
Governor governor;
bool optimized=true,profile=false,adaptive=false;
int targetFPS=30;
double nowMs(){return 1000.0*SDL_GetPerformanceCounter()/SDL_GetPerformanceFrequency();}
struct Counters {
 uint64_t queries=0,cacheHits=0,groups=0,culled=0,ranges=0,staticTriangles=0,
  instances=0,instanceDraws=0,skinVertices=0,actors=0,npcSamples=0,npcs=0,uploadBytes=0;
 double castMs=0,shadowMs=0,mirrorMs=0,mainMs=0,postMs=0,submitMs=0;
} perf;
struct Entry{u32 program=0;char name[64]={};int value=0;};
Entry uniform[2048];
int location(u32 program,const char*name){
 if(optimized&&strlen(name)<sizeof(Entry::name)){
  u32 hash=2166136261u^program;
  for(const char*p=name;*p;++p)hash=(hash^u8(*p))*16777619u;
  for(unsigned i=0;i<2048;++i){
   Entry&e=uniform[(hash+i)&2047];
   if(e.program==program&&!strcmp(e.name,name)){++perf.cacheHits;return e.value;}
   if(!e.program){e.program=program;strcpy(e.name,name);++perf.queries;e.value=glGetUniformLocation(program,name);return e.value;}
  }
 }
 ++perf.queries;return glGetUniformLocation(program,name);
}
struct Frustum {
 struct Plane{V normal;float offset,length;};
 Plane planes[6];
 Mat vp;
 explicit Frustum(Mat m):vp(m){
  int i=0;
  if(!optimized)return;
  for(int j=0;j<3;j++)for(int s:{-1,1}){
   auto q=[&](int k){return m.m[k+3]+s*m.m[k+j];};
   V n={q(0),q(4),q(8)};planes[i++]={n,q(12),len(n)};
  }
 }
 bool contains(V p,float radius)const{
  if(!optimized){
   for(int j=0;j<3;j++)for(int s:{-1,1}){
    auto q=[&](int k){return vp.m[k+3]+s*vp.m[k+j];};
    V n={q(0),q(4),q(8)};
    if(dot(p,n)+q(12)<-radius*len(n))return false;
   }
  }else for(auto &a:planes)if(dot(p,a.normal)+a.offset<-radius*a.length)return false;
  return true;
 }
};
}
