// V24: existing procedural SFX plus original preloaded stereo sample bank.
u32 audioDev=0;
bool audioOn=true;
float volume=1;
namespace Audio {
 constexpr float truePeakCeiling=.89125f; // -1 dBTP safe loudness ceiling (GANG / EBU R128)
 float sfxGain=1.f,musicGain=1.f,ambientGain=1.f,pauseScale=1.f,pauseTarget=1.f;
 inline float softLimit(float x){
  if(!std::isfinite(x))return 0.f;
  float a=fabsf(x);
  if(a<=.72f)return x;
  float knee=truePeakCeiling-.72f;
  float limited=.72f+knee*tanhf((a-.72f)/knee);
  return x<0?-limited:limited;
 }
 inline void setBuses(float sfx,float music,float ambient){
  if(audioDev)SDL_LockAudioDevice(audioDev);
  sfxGain=lim(sfx,0.f,1.f);
  musicGain=lim(music,0.f,1.f);
  ambientGain=lim(ambient,0.f,1.f);
  if(audioDev)SDL_UnlockAudioDevice(audioDev);
 }
 inline void setPaused(bool paused){
  pauseTarget=paused?.55f:1.f;
  if(!audioDev)pauseScale=pauseTarget;
 }
 u32 state=932449;
 float noise(){state=state*1664525+1013904223;return float(state>>9)/4194304.f-1;}
 float wind=0,water=0,thump=0,step=10,pulse=10,which=0,clockTime=0;
 bool wade=false;
 struct Fault {
  float gain=0,pan=0,goal=0,side=0,phase=0,beat=0,cycle=0,hiss=0,grain=0;
  float delay[48000]={};int head=0;bool inside=false;
 } wall;
 void listen(float v,float pan,bool inside){
  if(audioDev)SDL_LockAudioDevice(audioDev);
  wall.goal=v;wall.side=pan;
  if(wall.inside!=inside){
   wall.inside=inside;wall.head=0;
   for(auto &x:wall.delay)x=0;
   step=10;
  }
  if(audioDev)SDL_UnlockAudioDevice(audioDev);
 }
 // Low beating resonance, filtered breath, a broken carrier. No musical samples.
 float voice(float f,float b){
  auto &w=wall;
  w.pan+=(w.side-w.pan)*.00022f;
  w.phase+=(47.2f+1.9f*sinf(w.cycle)+.46f*wind)*TAU/48000;
  w.beat+=(48.03f+1.53f*sinf(w.cycle*2))*(TAU/48000);
  w.cycle+=TAU/(48000*7.36f);
  if(w.phase>TAU)w.phase-=TAU;
  if(w.beat>TAU)w.beat-=TAU;
  if(w.cycle>TAU)w.cycle-=TAU;
  float breath=sq(.5f+.5f*sinf(2*w.cycle-.86f));
  float carrier=sinf(w.phase*3+.62f*sinf(w.beat))+.68f*sinf(w.beat*2);
  float rip=mx(0,sinf(w.cycle*11)+.47f*sinf(w.cycle*29)-1.06f);
  w.hiss+=.172f*(b-w.hiss);
  w.grain+=.057f*(f-w.grain);
  float air=(w.hiss-water)*(.064f+.119f*sinf(w.phase*6))+w.grain*.23f;
  return w.gain*((.063f*sinf(w.phase)+.041f*sinf(w.beat))*(.73f+.22f*breath)+
   (.023f+.014f*breath)*carrier+air*breath+.29f*rip*w.gain*(b*.24f+water+sinf(14*w.beat)*.35f));
 }

 // Polyphonic attack layers. Every voice has its own envelope and stereo location.
 struct Layer{int type,surface,path;float t,len,gain,pan;};
 Layer layers[32]={};unsigned layerCursor=0;
 int layerCount(){int n=0;for(auto&v:layers)n+=v.t<v.len;return n;}
 void layer(int type,int surface,float gain,float pan,int path,float time){
  layers[layerCursor++%32]={type,surface,path,0,time,gain,pan};
 }
 void combat(int type,int surface,float gain,float pan,int path){
  if(audioDev)SDL_LockAudioDevice(audioDev);
  if(type==0)layer(0,surface,gain,pan,path,.29f);
  else if(type==1||type==3){
   layer(1,surface,gain,pan,path,.32f);layer(2,surface,gain,pan,path,.43f);
  }else if(type==4){
   layer(3,surface,gain,pan,path,.34f);layer(2,surface,gain*.74f,pan,path,.32f);
  }else if(type==5)layer(4,surface,gain,pan,path,.32f);
  else if(type==6){layer(5,surface,gain,pan,path,.72f);layer(2,surface,gain*.80f,pan,path,.47f);}
  else if(type==7)layer(6,surface,gain,pan,path,.49f);
  else if(type==8)layer(7,surface,gain,pan,path,.105f);
  if(audioDev)SDL_UnlockAudioDevice(audioDev);
 }
 void mixCombat(float n,float low,float&l,float&r){
  for(auto&v:layers)if(v.t<v.len){
   float t=v.t,e=expf(-t*13),a=0;
   switch(v.type){
    case 0:a=(.26f*n+.25f*low)*sinf(PI*lim(t/.29f))*(.6f+.4f*sinf(t*54));break;
    case 1: // material contact: metallic resonance, dry stone, woody snap, dirt or spirit.
      if(v.surface==2||v.surface==5)a=e*(.17f*n+.13f*sinf(t*7540)+.09f*sinf(t*11971)+.12f*sinf(t*4370));
      else if(v.surface==3)a=expf(-t*24)*(.32f*low+.16f*n+.11f*sinf(t*1320));
      else if(v.surface==4)a=expf(-t*31)*(.36f*low+.13f*n);
      else if(v.surface==7)a=expf(-t*22)*(.39f*low+.12f*n+.08f*sinf(t*790));
      else if(v.surface==6)a=e*(.22f*sinf(t*1370-1220*t*t)+.12f*n);
      else a=expf(-t*18)*(.35f*n+.17f*low+.08f*sinf(t*2540));
      break;
    case 2:a=.44f*expf(-t*12)*sinf(t*511-440*t*t)+.18f*low*e;break;
    case 3:a=.61f*expf(-t*34)*n+.23f*e*sinf(t*1560-2200*t*t);break;
    case 4:if(t>.065f){float u=t-.065f;a=expf(-u*29)*(.14f*sinf(u*12750)+.13f*sinf(u*5830)+.1f*n);}break;
    case 5:{float f=v.path==0?985:v.path==1?603:1570;a=e*.13f*n+.19f*expf(-t*4)*(sinf(t*f-240*t*t)+.33f*sinf(t*f*2.71f));break;}
    case 6:{float u=lim(t/v.len);float f=v.path==0?550:v.path==1?355:850;
      a=sin(PI*u)*(.08f*n+.20f*u*sinf(t*f+850*t*t));break;}
    case 7:a=.22f*expf(-t*38)*(sinf(t*9300)+.4f*sinf(t*12600));break;
   }
   a*=v.gain*mn(1.f,(v.len-t)*90)*.69f;l+=a*(1-.5f*v.pan);r+=a*(1+.5f*v.pan);
   v.t+=1.f/48000;
  }
 }
 namespace Samples {
 struct Clip{float* p=nullptr;int frames=0;};
 Clip bank[6];
 struct Hit{int id=-1,at=0;float gain=0;};Hit hit[12];int cursor=0;
 int raidAt=-1,harmAt=0;float harmGain=0,harmTarget=0,raidGain=0,raidTarget=0;
 bool loaded=false;
  void load(){
   if(loaded)return;
   loaded=true;
   const char* names[]={"center","edge","muted","rim","raid","harmonic"};
   for(int i=0;i<6;i++){
    char p[120];snprintf(p,sizeof(p),"data/raid24/%s.pcm",names[i]);
    FILE*f=fopen(p,"rb");if(!f)continue;
    fseek(f,0,SEEK_END);long n=ftell(f);rewind(f);
    if(n>0&&n%8==0&&n<=48000L*8*60){bank[i].p=(float*)malloc(n);if(bank[i].p&&fread(bank[i].p,1,n,f)==size_t(n))bank[i].frames=int(n/8);else {free(bank[i].p);bank[i].p=nullptr;}}
    fclose(f);
   }
  }
  void play(int lane,float gain=1){
   if(audioDev)SDL_LockAudioDevice(audioDev);
   if(lane>=0&&lane<4&&bank[lane].frames)hit[cursor++%12]={lane,0,lim(gain,.1f,1.f)};
   if(audioDev)SDL_UnlockAudioDevice(audioDev);
  }
  void cinematic(bool start){
   if(audioDev)SDL_LockAudioDevice(audioDev);
   if(start){raidAt=0;raidGain=0;raidTarget=1;}else raidTarget=0;
   if(audioDev)SDL_UnlockAudioDevice(audioDev);
  }
  void music(bool on){
   if(audioDev)SDL_LockAudioDevice(audioDev);
   harmTarget=on?.65f:0;
   if(audioDev)SDL_UnlockAudioDevice(audioDev);
  }
  void mix(float&l,float&r){
   harmGain+=(harmTarget-harmGain)*.00012f;raidGain+=(raidTarget-raidGain)*.0003f;
   if(raidAt>=0&&raidAt<bank[4].frames){
    l+=bank[4].p[raidAt*2]*raidGain*musicGain;r+=bank[4].p[raidAt*2+1]*raidGain*musicGain;
    raidAt++;if(raidTarget==0&&raidGain<.0005f)raidAt=-1;
   }
   if(bank[5].frames&&harmGain>.00003f){
    l+=bank[5].p[harmAt*2]*harmGain*musicGain;r+=bank[5].p[harmAt*2+1]*harmGain*musicGain;
    if(++harmAt>=bank[5].frames)harmAt=0;
   }
   for(auto&v:hit)if(v.id>=0&&v.at<bank[v.id].frames){
    l+=bank[v.id].p[2*v.at]*v.gain*sfxGain;r+=bank[v.id].p[2*v.at+1]*v.gain*sfxGain;
    if(++v.at>=bank[v.id].frames)v.id=-1;
   }
  }
  }
  constexpr int frames=921600;
  int16_t breaths[frames*2];
  int sampleAt=0;
  void fill(void*,u8*bytes,int n){
   float*out=(float*)bytes;
   for(int i=0;i<n/8;i++){
    float f=noise(),b=noise();wind+=.0036f*(f-wind);water+=.047f*(b-water);thump+=.011f*(b-thump);
    float amb=wind*(.37f+.15f*sinf(clockTime*.52f))+.036f*water;
    wall.gain+=(wall.goal-wall.gain)*.00019f;
    amb*=wall.inside?0:1-wall.gain*.94f;
    float sfx=0,foot=0;
    if(step<.41){
     float e=expf(-step*(wade?12:25));
     foot=e*(thump*1.16f+water*(wade?.47f:.16f)+.051f*sinf(step*420));
    }
    if(wall.inside){
     sfx+=wall.delay[wall.head];wall.delay[wall.head]=foot;
     if(++wall.head==48000)wall.head=0;
    }else sfx+=foot;
    if(which>=8&&pulse<2.2){float t=pulse;
     float phase=which==10?394*t+340*t*t:563*t-117*t*t;
     sfx+=(.088f*sinf(phase)+.084f*sinf(.431f*phase)+.55f*thump+.074f*water)*expf(-t*(which==9?4.1f:2.6f));
    }else if(which>=5&&pulse<.58f){float t=pulse;
     sfx+=which==5?(.081f*water+.23f*wind)*sinf(PI*lim(t*3.2f)):(.56f*water+.16f*sinf(t*497-273*t*t)+.118f*sinf(227*t)+.061f*sinf(t*3247))*expf(-t*14);
    }else if(which<5&&pulse<4.8f){
     float t=pulse;
     float h=TAU*(239.f+which*24.f)*t;
     sfx+=mn(1.f,t*90)*(.105f*sinf(h)*expf(-t*1.8f)+.042f*sinf(h*2.74f)*expf(-t*3.1f)+.12f*sinf(386*t+1.8f*sinf(t*3))*expf(-t*1.39f));
    }
    float fault=wall.gain>.0001f?voice(f,b):0;
    float amp=wall.gain*(.33f+.57f*wall.gain)/32768.f;
    int idx=2*sampleAt;
    if(wall.gain>.001f&&++sampleAt==frames)sampleAt=0;
    pauseScale+=(pauseTarget-pauseScale)*.0006f;
    float combatL=0,combatR=0;mixCombat(f,thump,combatL,combatR);combatL*=sfxGain;combatR*=sfxGain;
    float musicL=0,musicR=0;Samples::mix(musicL,musicR);
    float a=amb*ambientGain*pauseScale+sfx*sfxGain;
    float ambR=(amb*.91f+.052f*water*(wall.inside?0:1-wall.gain))*ambientGain*pauseScale;
    if(audioOn){
     out[i*2]=volume*softLimit(a+combatL+musicL*pauseScale+(fault+amp*breaths[idx])*ambientGain*pauseScale*(1-.36f*wall.pan));
     out[i*2+1]=volume*softLimit(combatR+musicR*pauseScale+ambR+sfx*sfxGain+(fault+amp*breaths[idx+1])*ambientGain*pauseScale*(1+.36f*wall.pan));
    }
    else out[i*2]=out[i*2+1]=0;
    step+=1.f/48000;pulse+=1.f/48000;clockTime+=1.f/48000;
    if(clockTime>=120.83049f)clockTime=0;
   }
  }
 void init(){
  Samples::load();
  if(SDL_InitSubSystem(0x10)){audioOn=false;return;}
  if(auto f=fopen("data/whispers.pcm","rb")){
   if(fread(breaths,sizeof(breaths),1,f)!=1)fprintf(stderr,"Eksik ses katmanı.\n");
   fclose(f);
  }
  AudioSpec spec={48000,0x8120,2,0,1024,0,0,fill,nullptr};
  audioDev=SDL_OpenAudioDevice(nullptr,0,&spec,nullptr,0);
  if(audioDev)SDL_PauseAudioDevice(audioDev,0);else audioOn=false;
 }
 void event(int k){
  if(!audioDev)return;
  SDL_LockAudioDevice(audioDev);
  if(k<0){wade=k==-2;step=0;}
  else if(k==4)audioOn=!audioOn;
  else {pulse=0;which=k;}
  SDL_UnlockAudioDevice(audioDev);
 }
}
