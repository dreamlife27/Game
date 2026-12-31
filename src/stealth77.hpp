bool shotClear(V,V,V&);
namespace Stealth77 {
bool scripted(){return Road::s.step==Road::SORTIE&&Road::pact.battle==1;}
bool wild(){return enabled()&&zone==3&&!Grove::field()&&!arena&&!scripted();}
bool clear(V a,V b,float eyeHeight,float targetHeight){
 a.y=Grove::level(a)+eyeHeight;b.y=Grove::level(b)+targetHeight;
 int n=std::max(1,int(ceilf(dxz(a,b)/.35f)));
 for(int k=1;k<n;k++){V p=mix(a,b,k/float(n));if(p.y<=Grove::level(p)+.08f||Grove::collide(p,.10f,true))return false;}
 return true;
}
bool sees(V a,float angle,V b,bool crouch,float range){
 float d=dxz(a,b);if(d>range)return false;
 V dir=norm(planar(b-a));V f={sinf(angle),0,-cosf(angle)};
 return (d<1.2f||dot(dir,f)>.38f)&&clear(a,b,1.55f,crouch?.82f:1.35f);
}
void movement(float speed,bool water){
 if(!wild()){noise=0;return;}
 noise=speed<.08f?0:Polity23::crouch?.95f:speed>2.6f?8.0f:3.8f;
 if(water&&noise>0)noise+=1.6f;
 if(trained(QUIET))noise*=.72f;
 if(Kit::coat()==4)noise*=.82f;
}
void sound(float n){if(wild())impulse=mx(impulse,n);}
float audible(){return mx(noise,impulse);}
void ensure(int i){
 auto &b=brains[i];float wave=Grove::emerged(i),now=Grove::w.seconds;
 if(s.wave[i]!=wave){s.wave[i]=wave;s.health[i][0]=s.health[i][1]=-1;}
 if(b.stamp!=wave||b.lastTick<0||now-b.lastTick>3||now<b.lastTick){
  b=Brain{};b.stamp=wave;b.lastTick=now;
  for(int j=0;j<2;j++){b.pos[j]=Grove::patrol(i,j);b.yaw[j]=turnTo(b.pos[j]-Grove::lair[i])+PI*.5f;}
 }
 b.lastTick=now;
}
V point(int i,int j){return wild()&&brains[i].stamp==Grove::emerged(i)&&brains[i].lastTick>=0?brains[i].pos[j]:Grove::patrol(i,j);}
float heading(int i,int j){return wild()&&brains[i].stamp==Grove::emerged(i)&&brains[i].lastTick>=0?brains[i].yaw[j]:turnTo(hero-Grove::patrol(i,j));}
const char*label(int i){
 if(i<0||i>=sites)return "Devriye";
 switch(brains[i].mode){case Alert:return "Şüphe";case Investigate:return "İzi araştırıyor";case Search:return "Son izi arıyor";case Combat:return "Çatışma";default:return "Devriye";}
}
float suspicion(int i){return i>=0&&i<sites?lim(brains[i].score):0;}
bool liveMember(int i,int j){return s.wave[i]!=Grove::emerged(i)||s.health[i][j]!=0;}
void moveToward(Brain& b,int i,int j,V target,float speed,float dt){
 V p=b.pos[j],d=planar(target-p);
 if(len(d)<.08f)return;
 V dir=norm(d);float amount=mn(len(d),speed*dt);
 V candidate=Grove::floor(p+dir*amount);
 // Use playable cells and local steering; never move a patrol through walls/water.
 if(!Grove::pass(candidate)||Grove::dist(candidate,Grove::lair[i])>17.f){
  V side=norm(cross(dir,Y));
  for(float sign:{1.f,-1.f}){V q=Grove::floor(p+norm(dir*.3f+side*sign)*amount);if(Grove::pass(q)&&Grove::dist(q,Grove::lair[i])<=17.f){candidate=q;break;}}
 }
 if(Grove::pass(candidate)&&Grove::dist(candidate,Grove::lair[i])<=17.f){b.pos[j]=candidate;V v=planar(candidate-p);if(len(v)>.005f){float a=turnTo(v);b.yaw[j]+=Motion26::angleDelta(a,b.yaw[j])*lim(dt*10.f);}}
}
int tick(float dt){
 if(!wild())return -1;
 impulse=mx(0,impulse-dt*9.f);int best=-1;float bestD=1e6f;
 for(int i=0;i<sites;i++){
  auto &b=brains[i];
  if(!Grove::active(i)||Grove::w.seconds-Grove::emerged(i)<(i<4?.64f:2.2f)||Grove::dist(hero,Grove::lair[i])>40){b=Brain{};continue;}
  ensure(i);
  if(Grove::encounter==i){b.mode=Combat;continue;}
  if(Grove::campAt(hero)>=0){b.score=mx(0,b.score-dt*.6f);b.mode=Patrol;continue;}
  bool seen=false,heard=false;float near=1e6f;
  float range=Spirit85::sight(Grove::shade(i))*Grove::detection(i)*(Polity23::crouch?.62f:1.f)*(1-.22f*Society::night(Grove::w.seconds));
  for(int j=0;j<2;j++)if(liveMember(i,j)){
   float d=dxz(hero,b.pos[j]);near=mn(near,d);
   seen|=sees(b.pos[j],b.yaw[j],hero,Polity23::crouch,range);
   // Sound is not sight. It can attract attention through cover but cannot alone confirm identity.
   float soundRange=Spirit85::sound(Grove::shade(i))*audible()*(Grove::shade(i)?1.15f:1.f);if(d<soundRange)heard|=d<soundRange*(clear(b.pos[j],hero,1.3f,.9f)?1.f:.58f);
  }
  int old=b.mode;
  if(seen){b.score=mn(1,b.score+dt*(near<2.2f?2.2f:Polity23::crouch?.45f:.95f));b.lastSeen=hero;b.timer=4;}
  else if(heard){b.score=mx(b.score,mn(.68f,b.score+dt*.38f));b.lastSeen=hero;b.timer=4;}
  else{b.timer=mx(0,b.timer-dt);b.score=mx(0,b.score-dt*(b.timer>0?.10f:.48f));}
  if(b.score>=.99f&&seen&&Grove::encounter<0&&near<bestD){
   best=i;bestD=near;
  }
  if(b.mode==Combat)b.mode=Search;
  if(b.score>=.38f&&b.timer>0)b.mode=seen||heard?Investigate:Search;
  else if(b.score>.08f)b.mode=Alert;else b.mode=Patrol;
  if(old!=b.mode&&b.mode==Investigate&&near<14)message("Devriye bir iz sezdi. Görüş hattından uzaklaş.",2);
  for(int j=0;j<2;j++)if(liveMember(i,j)){
   V dest=Grove::patrol(i,j);float speed=2.65f;
   if(b.mode==Investigate||b.mode==Search){dest=Grove::floor(b.lastSeen+Z*(j?1.05f:-1.05f));speed=1.45f;
    if(dxz(dest,Grove::lair[i])>15.f)dest=Grove::floor(Grove::lair[i]+norm(planar(dest-Grove::lair[i]))*15.f);
   }
   if(b.mode==Alert){V dir=planar(b.lastSeen-b.pos[j]);if(len(dir)>.1f)b.yaw[j]+=Motion26::angleDelta(turnTo(dir),b.yaw[j])*lim(dt*6.f);continue;}
   moveToward(b,i,j,dest,speed,dt);
  }
 }
 return best;
}
float fraction(int i,int j){return wild()&&s.wave[i]==Grove::emerged(i)&&s.health[i][j]>=0?s.health[i][j]:1.f;}
void start(int i){
 if(!wild())return;ensure(i);auto &b=brains[i];b.mode=Combat;b.score=1;b.lastSeen=hero;blind=0;
 for(int j=0;j<2;j++){combatLast[j]=hero;combatMemoryTime[j]=0;}
}
void finish(int i,int outcome){
 if(!wild()||i<0||i>=sites)return;
 auto &b=brains[i];if(outcome==1){s.health[i][0]=s.health[i][1]=-1;b=Brain{};return;}
 s.wave[i]=Grove::emerged(i);b.stamp=s.wave[i];b.lastTick=Grove::w.seconds;b.mode=Search;b.score=.48f;b.timer=4.5f;b.lastSeen=hero;
 for(int j=0;j<2;j++){s.health[i][j]=lim(foes[j].hp/mx(1,foes[j].maxHP));b.pos[j]=foes[j].pos;b.yaw[j]=foes[j].yaw;}
}
bool combatLost(float dt){
 if(!tactical())return false;bool visible=false;
 for(auto &e:foes)if(e.hp>0&&dxz(e.pos,hero)<18&&clear(e.pos,hero,1.55f,1.2f))visible=true;
 blind=visible?0:blind+dt;return blind>5.0f;
}
bool search(int j,float dt,bool los,V&target){
 if(!tactical())return false;
 if(los&&clear(foes[j].pos,hero,1.55f,1.2f)){combatLast[j]=hero;combatMemoryTime[j]=0;return false;}
 combatMemoryTime[j]+=dt;target=combatLast[j];return true;
}
// Civil security: actual witnessed weapon threat, jurisdiction-specific record and finite fine.
int local(){
 if(zone==1&&!Evac25::visiting())return Polity23::Vapora;
 if(zone==3){if(Grove::field()){for(int t=0;t<6;t++)if(dxz(hero,Grove::port[t])<12)return Polity23::townFaction(3+t);}else if(Grove::campAt(hero)>=0)return Polity23::townFaction(Grove::campAt(hero));}
 if(Border74::active()&&Border74::s.phase==2)return Border74::faction(Border74::s.to);
 if(zone==8)return Polity23::Primus;
 return -1;
}
void record(int f,int n){
 if(!enabled()||f<0||f>=9)return;
 s.wanted[f]=std::clamp(s.wanted[f]+n,0,100);s.reports++;Polity23::change(f,-2);Age84::witnessed(f);checkpoint();
}
void clock(float dt){
 threatCD=mx(0,threatCD-dt);
 int now=Society::s.tick;if(now<=s.last)return;
 int steps=std::min(now-s.last,24);s.last=now;
 // Warnings are temporary; warrants only decay slowly, and not below the trade restriction until paid/long time.
 for(int i=0;i<9;i++){s.warnings[i]=0;s.wanted[i]=std::max(0,s.wanted[i]-steps);}
}
bool witness(){
 if(zone==1){for(int i=0;i<City59::count;i++){V p=City59::sample(i,Grove::w.seconds).p;V end;if(dxz(hero,p)<4.4f&&shotClear(hero+Y*1.2f,p+Y*1.2f,end))return true;}}
 if(zone==3){Living::ensure();for(int i=0;i<int(Living::people.size());i++){V p=Living::sample(i,Grove::w.seconds).p;if(dxz(hero,p)<4.4f&&clear(hero,p,1.2f,1.2f))return true;}}
 return false;
}
bool threat(int kind){
 if(!enabled()||Evac25::carrying()||kind>1||inFight()||page||menu||book||Kit::draw<.65f||Border74::active())return false;
 int f=local();if(f<0||(zone!=1&&zone!=3)||!witness())return false;
 if(threatCD>0)return true;
 if(!s.warnings[f]){s.warnings[f]=1;message("Silahını indir. Sivil yerleşimde tehdit yasak.",3);checkpoint();}
 else if(threatCD<=0){record(f,20);message("Tanık ihbarı / yerel aranma +20. F2 güvenlik kaydı.",4);}
 threatCD=mx(threatCD,.8f);return true;
}
bool atDesk(){
 if(inFight())return false;
 if(zone==1){V p=City59::sample(City59::Guard,Grove::w.seconds).p;return dxz(hero,p)<2.2f;}
 if(zone==3){Living::ensure();for(int i=0;i<int(Living::people.size());i++)if(Living::people[i].job==Living::WATCH&&dxz(hero,Living::sample(i,Grove::w.seconds).p)<2.2f)return local()>=0;}
 if(zone==20&&Border74::s.phase==2)return dxz(hero,V{0,.323f,2.3f})<2.f;
 if(zone==8)return dxz(hero,Polity23::desks[0])<2.0f;
 return false;
}
int cost(int f){return f<0?0:std::min(20,5+(s.wanted[f]+3)/4);}
bool fine(){
 int f=local();if(f<0||!atDesk()||!s.wanted[f])return false;
 int fee=cost(f);if(g.vk<fee||Polity23::s.cash[f]+fee>240)return false;
 g.vk-=fee;Polity23::s.cash[f]+=fee;s.wanted[f]=std::max(0,s.wanted[f]-40);s.warnings[f]=0;s.fines++;checkpoint();message("Ceza ödendi. Yerel aranma 40 puana kadar düştü.",3);return true;
}
void open(){openPage(lawPage);}
Speech line(){
 static char head[120],body[450],a[100];int f=local();
 if(f<0){int maxF=0;for(int i=1;i<9;i++)if(s.wanted[i]>s.wanted[maxF])maxF=i;snprintf(body,sizeof(body),"En yüksek yerel aranma: %s %d/100. İhbar %d / ceza %d. Gizlilik: Alt çömel, koşu sesi daha uzağa ulaşır; görüş ve engeller önemlidir.",Polity23::names[maxF],s.wanted[maxF],s.reports,s.fines);return {-1,"Güvenlik kaydı",body,"Kapat"};}
 snprintf(head,sizeof(head),"%s / Güvenlik kaydı",Polity23::names[f]);
 snprintf(body,sizeof(body),"Aranma %d/100. %s. %s. Ceza sadece yerel nöbetçi yanında ve kasa uygunsa ödenir. En fazla 40 aranma silinir; siyasi itibar başka bir kayıttır.",s.wanted[f],tradeLock(f)?"Ticaret ve resmi izin kapalı":risk(f)?"Ek sınır denetimi":"Normal güvenlik",s.warnings[f]?"Uyarı etkin":"Uyarı yok");
 snprintf(a,sizeof(a),!s.wanted[f]?"Kapat":atDesk()?"Ceza öde / %d VK":"Nöbetçiye yaklaş",cost(f));
 return {-1,head,body,a,"Kapat"};
}
bool choose(int n){if(page!=lawPage)return false;openPage(0);if(n==0&&local()>=0&&s.wanted[local()]){if(!fine())message("Ceza koşulları karşılanmadı.",3);open();}return true;}
}
