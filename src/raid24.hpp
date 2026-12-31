namespace Raid24 {
void resetRuntime(){
 active=false;t=lie=rise=fire=0;prologue=0;
 Drum24::open=Drum24::storyRite=Drum24::playing=Drum24::record=false;
 Audio::Samples::cinematic(false);Audio::Samples::music(false);
}
float ease(float a){a=lim(a);return a*a*(3-2*a);}
V priest(int i){
 float q=ease((t-2.7f-i*.65f)/8.3f);
 return mix(V{-1.6f+1.55f*i,.32f,-9.1f-i*.21f},V{-2.4f+i*2.5f,.32f,-2.1f+.35f*i},q);
}
void begin(){
 if(zone!=0||story.stage!=0)return;
 resetRuntime();s.started=1;s.seen=0;openPage(0);menu=false;active=true;t=0;lie=1;prologue=duration;
 hero=bed;bodyAngle=0;speedMix=0;cameraMode=0;sceneTitle=noticeTime=0;shadowDirty=true;
 checkpoint();Audio::Samples::cinematic(true);
}
void finish(){
 if(!active)return;
 active=false;prologue=0;t=duration;lie=rise=0;fire=1;s.seen=1;
 hero={0,.325f,10.8f};yaw=bodyAngle=0;pitch=-.12f;fov=60;speedMix=0;sceneTitle=3;camera();
 Audio::Samples::cinematic(false);Evac25::begin();checkpoint();message("Eren'i bul.   /   E Etkileşim   /   0 Kam davulu",6);
}
void advance(float dt){
 float before=t;t=mn(duration,t+dt);prologue=duration-t;
 if(before<7.1f&&t>=7.1f)Audio::event(3);
 if(before<9.4f&&t>=9.4f)Audio::event(8);
 if(before<14.1f&&t>=14.1f)Audio::event(10);
 fire=ease((t-7.1f)/3.2f);lie=1-ease((t-15.4f)/3.2f);
 rise=(t>15.4f&&t<20.2f)?sinf(PI*lim((t-15.4f)/4.8f)):0;
 hero=mix(bed,V{0,.325f,10.8f},ease((t-21.8f)/5.2f));bodyAngle=t<19?0:lerp(.7f,0.f,ease((t-20)/7.f));
 speedMix=.36f*ease((t-21.8f)/1.4f)*(1-ease((t-26)/1.0f));gaitPhase+=dt*5*speedMix;shadowDirty=true;
 if(t>=duration)finish();
}
bool cameraShot(){
 float q;V p,look;
 auto arc=[](V a,V b,V c,float t){return mix(mix(a,b,t),mix(b,c,t),t);};
 if(t<4){q=ease(t/4);p=arc({-2.92f,7.21f,14.25f},{-1.22f,5.52f,12.96f},{-.54f,3.48f,11.64f},q);look=mix(V{0,1.12f,1.1f},V{0,1.44f,-3.78f},q);fov=lerp(62,52,q);}
 else if(t<8.3){q=ease((t-4)/4.3);p=arc({2.44f,1.16f,-3.56f},{1.09f,1.31f,-3.1f},{1.42f,1.7f,-1.97f},q);look=priest(1)+Y*1.22f;fov=lerp(46,41,q);}
 else if(t<12.6){q=ease((t-8.3f)/4.3f);p=arc({3.34f,2.1f,2.4f},{2.1f,1.43f,3.79f},{-.76f,1.77f,2.84f},q);look=fireA+Y*1.35f;fov=55;}
 else if(t<16.1){q=ease((t-12.6f)/3.5f);p=bed+arc({1.73f,1.48f,-.84f},{1.28f,1.42f,-.36f},{1.03f,1.13f,.13f},q);look=hero+Y*.52f+Z*.46f;fov=44;}
 else if(t<20.8){q=ease((t-16.1f)/4.7f);p=bed+arc({1.82f,1.12f,-1.39f},{1.34f,1.36f,-1.46f},{1.25f,1.87f,-1.42f},q);look=hero+Y*lerp(.55f,1.24f,q);fov=47;}
 else {q=ease((t-20.8f)/7.2f);p=hero+arc({2.32f,2.25f,.92f},{2.79f,1.76f,3.07f},{.91f,1.92f,4.19f},q);look=hero+mix(V{0,1.02f,-.78f},V{.91f,1.416f,0},q);fov=lerp(51,60,q);}
 eye=p;V d=norm(look-eye);yaw=turnTo(d);pitch=asinf(d.y);return false;
}
}
namespace Drum24 {
void enter(bool ritual){
 if(open)return;
 storyRite=ritual;open=true;practice=record=playing=metronome=false;clock=phase=0;lastHit=10;swing=feedback=0;hits=miss=combo=bestCombo=judged=next=count=hitMask=quality=0;step=-1;
 oldYaw=yaw;oldPitch=pitch;oldFov=fov;oldBody=bodyAngle;oldCamera=cameraMode;oldEye=eye;
 cameraMode=0;speedMix=0;Defense22::stop();Feel21::cancel();Kit::draw=0;Audio::Samples::music(true);cursorMode();shadowDirty=true;
}
void close(){
 if(!open)return;
 bool rite=storyRite;open=storyRite=playing=record=practice=false;Audio::Samples::music(false);
 yaw=oldYaw;pitch=oldPitch;fov=oldFov;bodyAngle=oldBody;cameraMode=oldCamera;eye=oldEye;shadowDirty=true;
 if(count>0&&rite)Raid24::s.ritualPlayed=1;
 if(rite){openPage(15);Audio::event(1);}
 checkpoint();cursorMode();
}
void startPractice(){
 practice=true;record=playing=false;clock=phase=0;hits=miss=combo=bestCombo=judged=next=quality=0;step=-1;feedback=0;
 for(bool &a:scored)a=false;
}
void result(){
 if(judged!=notes)return;
 int rating=quality*100/(notes*2);
 if(rating>Raid24::s.best){Raid24::s.best=rating;checkpoint();}
}
void strike(int n){
 lane=n;count++;lastHit=0;swing=1;Audio::Samples::play(n);
 if(record){int i=int(floorf(clock/interval()+.5f))%16;Raid24::s.loop[i]|=1<<n;}
 if(!practice)return;
 int nearest=-1;float dif=.19f;
 for(int i=0;i<notes;i++)if(!scored[i]&&pattern[i]==n&&fabsf(clock-timeOf(i))<dif){dif=fabsf(clock-timeOf(i));nearest=i;}
 if(nearest>=0){scored[nearest]=true;hits++;judged++;combo++;bestCombo=std::max(combo,bestCombo);quality+=dif<.075f?2:1;hitMask=dif<.075f?2:1;feedback=.65f;result();}
 else{combo=0;hitMask=-1;feedback=.5f;}
}
void tick(float dt){
 float previous=clock;clock+=dt;lastHit+=dt;swing=mx(0,swing-dt*4.1f);feedback=mx(0,feedback-dt);phase+=dt;shadowDirty=true;
 if(practice){
  while(next<notes&&clock>timeOf(next)+.19f){if(!scored[next]){scored[next]=true;miss++;judged++;combo=0;hitMask=-1;feedback=.55f;}next++;}
  result();
 }
 int beat=int(clock/interval());
 if(beat!=step){
  if(metronome&&beat%2==0)Audio::Samples::play(3,.34f);
  if(playing&&!record){int mask=Raid24::s.loop[beat%16];for(int n=0;n<4;n++)if(mask&(1<<n)){Audio::Samples::play(n,.82f);lane=n;lastHit=0;swing=1;}}
  step=beat;
 }
 (void)previous;
}
void key(int code){
 if(code>=30&&code<=33){strike(code-30);return;}
 if(code==41||code==39||code==40){close();return;}
 if(code==20){if(practice)practice=false;else startPractice();return;}
 if(code==21){if(record){record=false;checkpoint();}else{record=true;playing=practice=false;clock=0;step=-1;for(int &n:Raid24::s.loop)n=0;}return;}
 if(code==44){if(record){record=false;checkpoint();}practice=false;playing=!playing;if(playing){clock=0;step=-1;}return;}
 if(code==16){metronome=!metronome;return;}
 if(code==82||code==81){Raid24::s.tempo=std::clamp(Raid24::s.tempo+(code==82?4:-4),60,120);if(practice)startPractice();return;}
}
}
