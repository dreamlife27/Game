// NPCs have deterministic, save-clock driven work cycles and obstacle-safe routes.
namespace Living {
enum Task{FORGE,TRADE,CARRY,HERB,WATCH,RITUAL,REST,WALK,REPAIR,MEET};
const char *taskName[]={"Silah işliyor","Tezgâh açıyor","Yük teslim ediyor","Ot topluyor","Nöbet tutuyor","Mühür işliyor","Dinleniyor","Yol alıyor","Hücre onarıyor","Sohbet ediyor"};
const char *jobName[]={"Silah ustası","Tüccar","Taşıyıcı","Otacı","Nöbetçi","Kam","Yolcu","Haberci","Teknisyen"};
const char *names[]={"Alp","Aybike","Togan","Umay","Börü","Aksu","Kutlu","Gökçe","Demir","İlbike","Aras","Suna","Kaya","Yıldız","Ekin","Yalın","Bengi","Ayaz","Batur","Selen","Ozan","Yel","Tuna","Elçin","Arel","Işık","Savcı","Alara","Tigin","Aysu","Uras","Ilgın","Bora","Deren","Gün","Töre","Asena","Onat","Aylaç","Sarp","Ece","Korkut","Gülay","Baran","Altuğ","Aysel","Ediz","Yaren","Özge","Koray","Akın","İdil","Kaan","Bade","Yavuz","Elif","Oğuz","Akça","Tolga","Beren"};
const char* residentNameFor(bool field,int id){
 static const char* marketNames[]={"Alptekin","Aybars","Töles","Umayla","Baysungur","Akay","Göktay","Duru","Temir","İlbilge","Arda","Selin","Kıraç","Yıldızhan","Ekinay","Yalçın","Bengisu","Ayberk","Batuhan","Selcen","Ozanca","Yelda","Tunç","Elvan","Aren","Işıl","Savaş","Almina","Tilbe","Aysima","Ulaş","Ilgaz","Boran","Derin","Günce","Törehan","Asenay","Onur","Ayla","Sarpay","Ecem","Korkmaz","Gülce","Barış","Altan","Ayser","Edizhan","Yarenay","Özden","Korhan","Akınay","İlay","Kağan","Badey","Yaman","Elvanay","Oğuzhan","Akbilge","Tolunay","Berna"};
 return field?marketNames[id]:names[id];
}
const char* residentName(int id){return residentNameFor(Grove::field(),id);}
struct Leg {std::vector<V> p;float length=0;};
struct Resident {int hub,job,role,partner=-1;float phase,speed,extraRest=0,meetAt=0;V stop[4];int task[4];Leg legs[4];};
struct Sample{V p;float yaw,stride,motion;int task;float taskWeight=1;};
int activeTask=-1,activeJob=-1,activeID=-1;float activeWeight=1;
std::vector<Resident> people;int built=-1;int talkID=-1,mode=0; // 0 buy / 1 craft / 2 conversation / 3 selection
constexpr int grid=43;constexpr float step=.65f;
struct LocalGrid{
 V origin;bool ok[grid*grid];
 V point(int n)const{return Grove::floor(origin+X*((n%grid-grid/2)*step)+Z*((n/grid-grid/2)*step));}
 LocalGrid(V c):origin(c){for(int n=0;n<grid*grid;n++){V p=point(n);ok[n]=Grove::pass(p)&&!Grove::collide(p,.39f)&&p.y>.05f;}}
 int nearest(V p){int best=-1;float d=1e5;for(int i=0;i<grid*grid;i++)if(ok[i]&&Grove::dist(p,point(i))<d){best=i;d=Grove::dist(p,point(i));}return best;}
 Leg path(int from,int to){
  Leg r;if(from<0||to<0)return r;
  int pred[grid*grid],q[grid*grid],head=0,tail=0;std::fill(pred,pred+grid*grid,-1);q[tail++]=from;pred[from]=from;
  while(head<tail&&pred[to]<0){
   int a=q[head++],x=a%grid,z=a/grid;
   for(int k=0;k<4;k++){
    int u=x+(k==0?1:k==1?-1:0),v=z+(k==2?1:k==3?-1:0);
    if(u<0||u>=grid||v<0||v>=grid)continue;
    int b=u+v*grid;
    if(!ok[b]||pred[b]>=0||!Grove::pass(mix(point(a),point(b),.5f)))continue;
    pred[b]=a;q[tail++]=b;
   }
  }
  if(pred[to]<0)return r;
  for(int n=to;;n=pred[n]){r.p.push_back(point(n));if(n==from)break;}
  std::reverse(r.p.begin(),r.p.end());
  // Merge straight segments only; the route retains its collision guarantees.
  std::vector<V> compact;for(V p:r.p){
   if(compact.size()>=2){V a=compact[compact.size()-2],b=compact.back();
    if(dot(norm(planar(b-a)),norm(planar(p-b)))>.999f){compact.back()=p;continue;}}
   compact.push_back(p);
  }
  r.p=compact;for(size_t i=1;i<r.p.size();i++)r.length+=dxz(r.p[i-1],r.p[i]);return r;
 }
};
float basePause(const Resident&r,int k){return k==0?(r.job==FORGE?31.f:18.f):k==2?13.f:7.f;}
void ensure(){
 if(built==revision)return;
 built=revision;people.clear();
 for(int h=0;h<hubs();h++){
  V c=center(h);LocalGrid g(c);bool town=h<settlements();int n=town?6:3;
  int first=int(people.size());
  for(int j=0;j<n;j++){
   Resident r{};r.hub=h;r.job=town?j:(j==0?CARRY:j==1?WATCH:(h%2?REPAIR:HERB));
   r.role=r.job==FORGE||r.job==TRADE?1:r.job==HERB?4:r.job==RITUAL?0:r.job==WATCH?3:2;
   r.phase=float((h*29+j*17)%93);r.speed=1.35f+.12f*(j%3);
   V station=town&&j==0?bench(h)+Z*1.45f:
     c+X*((j%3-1)*3.35f)+Z*(j<3?7.1f:-5.8f);
   V dest[4]={station,c+flat(j*1.7f+.4f)*(town?10.8f:8.1f),c+flat(j*1.9f+2.6f)*(town?7.6f:6.1f),c+flat(j*2.3f+4.3f)*(town?11.6f:8.7f)};
   r.task[0]=r.job;r.task[1]=r.job==WATCH?WATCH:r.job==CARRY?CARRY:r.job==HERB?HERB:r.job==REPAIR?REPAIR:REST;
   r.task[2]=r.job==FORGE?TRADE:r.job==TRADE?CARRY:r.job==RITUAL?RITUAL:r.job==WATCH?WATCH:r.job==HERB?HERB:REST;
   r.task[3]=r.job==WATCH?WATCH:r.job==CARRY?CARRY:r.job==HERB?HERB:r.job==REPAIR?REPAIR:REST;
   int a[4];for(int k=0;k<4;k++)a[k]=g.nearest(dest[k]);
   if(a[0]<0)continue;
   for(int k=1;k<4;k++)if(a[k]<0||g.path(a[0],a[k]).p.empty())a[k]=a[0];
   for(int k=0;k<4;k++){r.stop[k]=g.point(a[k]);r.legs[k]=g.path(a[k],a[(k+1)%4]);}
   people.push_back(r);
  }
  if(town&&int(people.size())==first+6)for(int pair=0;pair<3;pair++){
   int ia=first+pair*2,ib=ia+1;auto &a=people[ia];auto &b=people[ib];
   V mid=c+flat(pair*2.09f+.8f)*6.2f;
   float best=1e6;int na=-1,nb=-1;
   // Try several orientations until both standing cells and the connection are clear.
   for(int k=0;k<16;k++){
    V side=flat(k*TAU/16)*.72f;int u=g.nearest(mid+side),v=g.nearest(mid-side);
    if(u<0||v<0||u==v)continue;
    float d=dxz(g.point(u),g.point(v));
    if(d<1.05||d>2.2||!Grove::pass(mix(g.point(u),g.point(v),.5f)))continue;
    if(g.path(g.nearest(a.stop[1]),u).p.empty()||g.path(g.nearest(b.stop[1]),v).p.empty())continue;
    float score=dxz(mid,g.point(u))+dxz(mid,g.point(v));
    if(score<best){best=score;na=u;nb=v;}
   }
   if(na<0)continue;
   auto align=[&](Resident r,int target,int partner){
    r.stop[2]=g.point(target);r.legs[1]=g.path(g.nearest(r.stop[1]),target);r.legs[2]=g.path(target,g.nearest(r.stop[3]));
    float total=0,until=0;for(int k=0;k<4;k++){float leg=basePause(r,k)+r.legs[k].length/r.speed;total+=leg;if(k<2)until+=leg;}
    if(total>190||r.legs[1].p.empty()||r.legs[2].p.empty())return r;
    r.extraRest=190-total;r.meetAt=(24+pair*51+h*7)%190;r.phase=fmodf(until+190-r.meetAt,190.f);
    r.task[2]=MEET;r.partner=partner;return r;
   };
   Resident ra=align(a,na,ib),rb=align(b,nb,ia);
   if(ra.partner==ib&&rb.partner==ia){a=std::move(ra);b=std::move(rb);}
  }
 }
 // Long-distance carriers traverse the real cleared road network, not an idle orbit.
 // Each route is trimmed to its longest navigable, safe road segment.
 const Grove::Lane* lanes=Grove::field()?Grove::silk:Grove::road;
 int indicesForest[]={0,3,4,7,8,13},indicesField[]={0,1,2,3,4,5};
 for(int k=0;k<6;k++){
  auto lane=lanes[(Grove::field()?indicesField:indicesForest)[k]];std::vector<V> best,run;
  int steps=std::max(2,int(dxz(lane.a,lane.b)*2));
  for(int j=0;j<=steps;j++){
   V q=Grove::floor(mix(lane.a,lane.b,j/float(steps)));
   bool safe=Grove::pass(q)&&!Grove::collide(q,.4f)&&q.y>.08;
   if(!Grove::field())for(auto l:Grove::lair)if(dxz(q,l)<19)safe=false;
   if(safe&&!run.empty()&&!Grove::pass(mix(run.back(),q,.5f)))safe=false;
   if(!safe){if(run.size()>best.size())best=run;run.clear();}
   else run.push_back(q);
  }
  if(run.size()>best.size())best=run;
  if(best.size()<64)continue;
  Resident r{};r.hub=k%settlements();r.job=CARRY;r.role=2;r.speed=1.68f;r.phase=k*21.0f;
  int ix[]={0,int(best.size()/2),int(best.size()-1),int(best.size()/2)};
  for(int j=0;j<4;j++){r.stop[j]=best[ix[j]];r.task[j]=j%2?REST:CARRY;
   auto&l=r.legs[j];int a=ix[j],b=ix[(j+1)%4],d=b>a?1:-1;
   for(int i=a;;i+=d){l.p.push_back(best[i]);if(i==b)break;}
   for(size_t i=1;i<l.p.size();i++)l.length+=dxz(l.p[i-1],l.p[i]);}
  people.push_back(r);
 }
}
float dwell(const Resident&r,int k){return basePause(r,k)+(k==0?r.extraRest*.7f:k==3?r.extraRest*.3f:0);}
float period(const Resident&r){if(r.partner>=0)return 190.f;float t=0;for(int k=0;k<4;k++)t+=dwell(r,k)+r.legs[k].length/r.speed;return t;}
Sample sample(int id,float t){
 const auto&r=people[id];float clock=fmodf(mx(0,t)+r.phase,period(r));
 if(r.partner>=0){
  float social=fmodf(mx(0,t)+190-r.meetAt,190.f);
  if(social<13.f)return {r.stop[2],turnTo(people[r.partner].stop[2]-r.stop[2]),0,0,MEET};
  float until=dwell(r,0)+r.legs[0].length/r.speed+dwell(r,1)+r.legs[1].length/r.speed;
  clock=fmodf(social+until,190.f);
 }
 for(int k=0;k<4;k++){
  float pause=dwell(r,k);auto &l=r.legs[k];
  if(clock<pause){
   if(k==2&&r.partner>=0)return {r.stop[k],turnTo(r.stop[3]-r.stop[k]),0,0,WALK};
   V at=r.stop[k];V look=r.task[k]==MEET&&r.partner>=0?people[r.partner].stop[2]-at:k==0&&r.job==FORGE?bench(r.hub)-at:center(r.hub)-at;
   float angle=turnTo(look),weight=1;
   if(Anim35::enabled){
    const auto&prev=r.legs[(k+3)%4].p;
    if(prev.size()>1&&clock<.36f){float from=turnTo(prev.back()-prev[prev.size()-2]);angle=from+Motion26::angleDelta(angle,from)*Grove::fade(clock/.36f);}
    if(l.p.size()>1&&pause-clock<.36f){float to=turnTo(l.p[1]-l.p[0]);angle+=Motion26::angleDelta(to,angle)*Grove::fade(1-(pause-clock)/.36f);}
    if(r.task[k]!=CARRY&&r.job!=WATCH)weight=Grove::fade(mn(clock,pause-clock)/.32f);
   }
   return {at,angle,0,0,r.task[k],weight};
  }
  clock-=pause;
  float reach=l.length/r.speed;
  if(clock<reach){
   float travel=clock*r.speed,weight=1;
   if(Anim35::enabled){
    // Integrate smooth speed ramps at both ends without altering schedule
    // duration, route waypoints, destinations or job/economic clocks.
    float t=clock/reach,e=mn(.18f,.25f/reach);
    auto ramp=[&](float x){float z=x/e;return e*(z*z*z-.5f*z*z*z*z)/(1-e);};
    float along=t<e?ramp(t):t>1-e?1-ramp(1-t):(t-.5f*e)/(1-e);
    travel=l.length*along;
    weight=Grove::fade(mn(t,1-t)/e)*lim(r.speed/(1-e)/1.52f);
   }
   float d=travel;
   for(size_t i=1;i<l.p.size();i++){V a=l.p[i-1],b=l.p[i];float len=dxz(a,b);
    if(d<=len){
     V p=Grove::floor(mix(a,b,d/mx(.001f,len)));float angle=turnTo(b-a);
     if(Anim35::enabled){
      float band=mn(.27f,len*.45f);
      if(i>1&&d<band){float from=turnTo(a-l.p[i-2]);angle=from+Motion26::angleDelta(angle,from)*(.5f+.5f*Grove::fade(d/band));}
      if(i+1<l.p.size()&&len-d<band){float to=turnTo(l.p[i+1]-b);angle+=Motion26::angleDelta(to,angle)*.5f*Grove::fade(1-(len-d)/band);}
     }
     return {p,angle,travel*TAU/1.31f,Anim35::enabled?weight:lim(.26f+mn(travel,l.length-travel)*2.1f),WALK};
    }d-=len;
   }
  }
  clock-=reach;
 }
 return {r.stop[0],0,0,0,r.task[0]};
}
int eventIndex(int local){return Society::postID(Grove::field(),local);}
bool eventActive(int local){return Society::s.tick>=Society::s.eventReady[eventIndex(local)];}
int eventPath(int type){static const int paths[]={2,0,1};return paths[type];}
int eventType(int local){int id=eventIndex(local);return (local+Society::s.eventDone[id])%3;}
const char* eventName(int local){static const char* t[]={"Kün rölesi arızası","Yitmiş erzak","Ruh sızıntısı"};return t[eventType(local)];}
V eventPos(int local){return Grove::floor(center(settlements()+local)+X*1.7f);}
int nearestTown(V p){int best=0;for(int j=1;j<settlements();j++)if(dxz(p,center(j))<dxz(p,center(best)))best=j;return Society::townID(Grove::field(),best);}
int near(V p){
 ensure();float dist=2.25f;int hit=-1;
 for(int i=0;i<settlements();i++){float d=dxz(p,bench(i));if(d<dist){dist=d;hit=300+i;}}
 for(int i=0;i<6;i++)if(eventActive(i)){float d=dxz(p,eventPos(i));if(d<dist){dist=d;hit=400+i;}}
 if((hit>=400&&dist<1.55f)||(hit>=300&&hit<400&&dist<1.65f))return hit;
 for(size_t i=0;i<people.size();i++){auto a=sample(i,Grove::w.seconds);float d=dxz(a.p,p);if(d<dist){dist=d;hit=200+i;}}
 return hit;
}
const char *prompt(int k){
 static char msg[128];if(k>=400)return eventName(k-400);if(k>=300)return "Silah atölyesi / Üretim ve geliştirme";
 int i=k-200;if(i<0||i>=int(people.size()))return nullptr;
 snprintf(msg,sizeof(msg),"%s / %s",residentName(i),jobName[people[i].job]);return msg;
}
const int recipe[3][4]={{1,2,2,1},{1,4,3,2},{3,1,2,3}};
bool acquire(int arm,bool craft,int town=-1){
 if(arm<4||arm>=7)return false;
 if(Kit::bag.own[0]>>arm&1){Kit::bag.wear[0]=arm;checkpoint();message("Kuşanıldı.");return true;}
 int n=arm-4;
 if(craft){
  for(int j=0;j<4;j++)if(rpg.material[j]<recipe[n][j]){message("Eksik malzeme: Lif, Hurda, Hücre ve Yankı.",3);return false;}
  for(int j=0;j<4;j++)rpg.material[j]-=recipe[n][j];
  g.gxp+=2;
 }else{
  if(town<0)town=nearestTown(hero);
  if(!Polity23::tradeAllowed(town)){message("Siyasi ambargo / silah satışı reddedildi.");return false;}
  auto &stock=Society::s.town[town].arms[n];
  if(stock<=0){message("Ustanın bu silahtan stoğu kalmadı.",3);return false;}
  int cost=Society::armPrice(town,Kit::arms[arm].price,n);if(g.vk<cost){message("Yeterli VK yok.",2);return false;}g.vk-=cost;stock--;
 }
 Kit::bag.own[0]|=1<<arm;Kit::bag.wear[0]=arm;Kit::clearMotion();Audio::event(3);checkpoint();
 message(craft?"Silah üretildi ve kuşanıldı.":"Silah satın alındı ve kuşanıldı.",3);
 return true;
}
int marketTown=0,marketItem=0,eventLocal=0;
int currentTown(){
 if(talkID>=400)return nearestTown(eventPos(talkID-400));
 if(talkID>=300)return Society::townID(Grove::field(),talkID-300);
 if(talkID>=200&&talkID-200<int(people.size())){
  int h=people[talkID-200].hub;
  return h<settlements()?Society::townID(Grove::field(),h):nearestTown(center(h));
 }
 return nearestTown(hero);
}
const char* townName(int id){return id<3?Grove::campName[id]:Grove::portName[id-3];}
void go(int m){mode=m;openPage(69);}
void open(int id){
 ensure();Society::advance(Grove::w.seconds);talkID=id;
 if(id>=400){eventLocal=id-400;go(9);return;}
 if(id>=300){go(1);return;}
 go(people[id-200].job==FORGE?0:2);
}
bool trade(int town,int item,int quantity,bool sell){
 if(town<0||town>=Society::towns||item<0||item>=4||quantity<=0||quantity>3)return false;
 if(!Polity23::tradeAllowed(town)){message("Siyasi ambargo / ticaret reddedildi.");return false;}
 auto &stock=Society::s.town[town].stock[item];int cost=Society::price(town,item,sell)*quantity;
 if(sell){
  if(rpg.material[item]<quantity||stock+quantity>30){message("Çantada malzeme yok veya depo dolu.",2.5);return false;}
  rpg.material[item]-=quantity;stock+=quantity;g.vk+=cost;
 }else{
  if(stock<quantity||g.vk<cost){message("Yetersiz stok veya VK.",2.5);return false;}
  stock-=quantity;rpg.material[item]+=quantity;g.vk-=cost;
 }
 char b[120];snprintf(b,sizeof(b),"%d %s %s / %d VK",quantity,parts[item],sell?"satıldı":"alındı",cost);
 message(b,3);Audio::event(1);checkpoint();return true;
}
bool upgrade(int arm){
 if(arm<0||arm>=7||!(Kit::bag.own[0]>>arm&1))return false;
 int &tier=Society::s.tier[arm];if(tier>=3){message("Silah en yüksek kademede.");return false;}
 int scrap=2+tier,cell=1+tier,echo=1+tier/2,cost=8+6*tier;
 if(rpg.material[1]<scrap||rpg.material[2]<cell||rpg.material[3]<echo||g.vk<cost){message("Geliştirme için malzemen veya VK eksik.");return false;}
 rpg.material[1]-=scrap;rpg.material[2]-=cell;rpg.material[3]-=echo;g.vk-=cost;tier++;g.gxp+=2;
 message("Silah geliştirildi: +4 hasar ve ek menzil.",3);Audio::event(3);checkpoint();return true;
}
const char* modules[]={"İşlenmemiş","Kurt dişi","Hız hücresi","Ruh iletkeni"};
bool install(int arm,int mod){
 if(arm<0||arm>=7||mod<1||mod>3||!(Kit::bag.own[0]>>arm&1))return false;
 if(Society::s.mod[arm]==mod){message("Bu modül zaten takılı.");return false;}
 int mat=mod==1?1:mod==2?2:3;
 if(rpg.material[mat]<2||g.vk<6){message("Modül için 2 malzeme ve 6 VK gerekir.");return false;}
 rpg.material[mat]-=2;g.vk-=6;Society::s.mod[arm]=mod;
 message("Modül bağlandı. Önceki modülün yerini aldı.",3);Audio::event(3);checkpoint();return true;
}
int personID(int local){return Society::residentID(Grove::field(),local);}
int orderItem(int job){static const int item[]={1,2,0,0,1,3,0,0,2};return item[job];}
bool helpResident(int local){
 if(local<0||local>=int(people.size()))return false;
 int id=personID(local),item=orderItem(people[local].job),quantity=people[local].job==HERB?3:2;
 if(Society::s.tick<Society::s.orderReady[id]){message("Bu ihtiyaç karşılandı. Yeni iş daha sonra.");return false;}
 if(rpg.material[item]<quantity){message("İstenen malzeme çantanda eksik.");return false;}
 int h=people[local].hub,town=h<settlements()?Society::townID(Grove::field(),h):nearestTown(center(h));
 if(Society::s.town[town].stock[item]+quantity>30){message("Yerel depo dolu. Şu anda yeni mal gerekmiyor.");return false;}
 int pay=Society::price(town,item,false)*quantity+4;
 rpg.material[item]-=quantity;Society::addStock(town,item,quantity);
 g.vk+=pay;g.gxp+=2;Society::s.trust[id]=std::min(10,Society::s.trust[id]+2);Society::reputation(town,1);
 Society::s.orders[id]++;Society::s.orderReady[id]=Society::s.tick+5;
 message("Yerel ihtiyaç karşılandı. Güven +2, itibar +1 ve VK.",3);Audio::event(3);checkpoint();return true;
}
bool settleEvent(int local,int action){
 if(local<0||local>=6||!eventActive(local)||action<0||action>2)return false;
 int id=eventIndex(local),type=eventType(local),town=nearestTown(eventPos(local));
 int item=type==0?2:type==1?0:3;
 if(action==0){
  if(rpg.material[item]<2){message("Yardım etmek için 2 malzeme gerekiyor.");return false;}
  rpg.material[item]-=2;Society::addStock(town,item,2);
  g.vk+=14;g.gxp+=3;Society::reputation(town,2);
  message("Yol durağı onarıldı. +14 VK, +2 itibar",4);
 }else if(action==1){
  // Each power is capable only of its corresponding kind of exceptional intervention.
  if(story.path!=eventPath(type)){message("Bu müdahale seçtiğin güç yolu ile uyumlu değil.");return false;}
  if(charge<35){message("Mühür için 35 enerji gerekiyor.");return false;}
  charge-=35;g.vk+=10;g.gxp+=3;Society::reputation(town,1);Society::addStock(town,item,1);
  CombatFX::cast(route(),3,hero,eventPos(local));message("Güç yolunla müdahale ettin. +10 VK, +1 itibar",4);
 }else{
  rpg.material[item]+=2;Society::addStock(town,item,-2);Society::reputation(town,-3);
  message("Yükü aldın; çevredeki yerleşim sana güven kaybetti.",4);
 }
 Society::s.eventReady[id]=Society::s.tick+7+local%3;Society::s.eventDone[id]++;
 if(Society::s.tracked[Grove::field()?1:0]==local)Society::s.tracked[Grove::field()?1:0]=-1;
 Audio::event(3);checkpoint();return true;
}
Speech speech(){
 static char title[120],line[400],opt[4][140];
 int town=currentTown(),arm=Kit::bag.wear[0];auto &t=Society::s.town[town];
 auto result=[&](const char* heading,int n=4){
  return Speech{-1,heading,line,opt[0],n>1?opt[1]:nullptr,n>2?opt[2]:nullptr,n>3?opt[3]:nullptr};
 };
 if(mode==0||mode==1){
  snprintf(title,sizeof(title),"%s",mode==1?"Silah atölyesi / Üretim":"Silah ustası / Satış");
  snprintf(line,sizeof(line),"VK: %d | Lif %d · Hurda %d · Hücre %d · Yankı %d. %s",g.vk,rpg.material[0],rpg.material[1],rpg.material[2],rpg.material[3],mode==1?"Tarif: Lif / Hurda / Hücre / Yankı.":"Yerel silah stoğu ve itibar fiyatı etkiler.");
  for(int j=0;j<3;j++)if(Kit::bag.own[0]>>(4+j)&1)snprintf(opt[j],140,"%s / Kuşan",Kit::arms[4+j].name);
  else if(mode==1)snprintf(opt[j],140,"%s / %d-%d-%d-%d",Kit::arms[4+j].name,recipe[j][0],recipe[j][1],recipe[j][2],recipe[j][3]);
  else snprintf(opt[j],140,"%s / %d VK · Stok %d",Kit::arms[4+j].name,Society::armPrice(town,Kit::arms[4+j].price,j),t.arms[j]);
  snprintf(opt[3],140,"%s",mode==1?"Kuşanılmış silahı geliştir / modül":"Usta ile konuş");
  return result(title);
 }
 if(mode==2){
  int i=talkID-200,id=personID(i);auto &r=people[i];auto a=sample(i,Grove::w.seconds);
  static const char* lore[]={"Eski çeliği enerji hücreleriyle birleştiriyorum.","Stok azaldığında fiyat yükselir. Kervan yolunu izliyoruz.","Yük taşımak için açık geçitlere ihtiyacım var.","Lif, köklerin gölgesinde yetişir.","Yol duraklarını ve yarık haberlerini izliyorum.","Kökün işaretlerini hücreye aktarıyorum.","","", "Kün devrelerini onarıyorum."};
  snprintf(title,sizeof(title),"%s / %s",residentName(i),jobName[r.job]);
  snprintf(line,sizeof(line),"%s. %s Güven: %d/10 | %s itibarı: %+d",taskName[a.task],lore[r.job],Society::s.trust[id],townName(town),t.rep);
  snprintf(opt[0],140,"%s",r.job==FORGE?"Silah satışına bak":r.job==TRADE?"Yerel pazarı aç":r.job==CARRY?"Sevkiyat defterini göster":"Mesleğini anlat");
  snprintf(opt[1],140,"Yerel ihtiyaç / İş talebi");snprintf(opt[2],140,"Kişisel sohbet");snprintf(opt[3],140,"Yoluma devam et.");
  return result(title);
 }
 if(mode==3){
  snprintf(title,sizeof(title),"%s / Pazar",townName(marketTown));auto &m=Society::s.town[marketTown];
  snprintf(line,sizeof(line),"VK: %d | İtibar: %+d | Alış ve satış fiyatları stokla değişir. Bir malzeme seç.",g.vk,m.rep);
  for(int i=0;i<4;i++)snprintf(opt[i],140,"%s: %d VK / stok %d · Sende %d",parts[i],Society::price(marketTown,i,false),m.stock[i],rpg.material[i]);
  return result(title);
 }
 if(mode==4){
  int buy=Society::price(marketTown,marketItem,false),sell=Society::price(marketTown,marketItem,true);
  snprintf(title,sizeof(title),"%s / Takas",parts[marketItem]);
  snprintf(line,sizeof(line),"VK: %d | Sende %d | Yerel depo %d/30. Alış %d, satış %d VK/adet.",g.vk,rpg.material[marketItem],Society::s.town[marketTown].stock[marketItem],buy,sell);
  snprintf(opt[0],140,"1 al / %d VK",buy);snprintf(opt[1],140,"3 al / %d VK",buy*3);snprintf(opt[2],140,"1 sat / +%d VK",sell);snprintf(opt[3],140,"Pazara dön (Esc kapatır)");
  return result(title);
 }
 if(mode==5){
  int k=Society::s.tier[arm];
  snprintf(title,sizeof(title),"%s / Kademe %d",Kit::arms[arm].name,k);
  snprintf(line,sizeof(line),"Hasar bonusu %+d · Menzil %.1f m · Modül: %s. Silahı değiştirip tezgâha dönerek diğerlerini de geliştirebilirsin.",Society::damageBonus(arm),Kit::arms[arm].reach+Society::reachBonus(arm),modules[Society::s.mod[arm]]);
  if(k<3)snprintf(opt[0],140,"Yükselt / %d Hurda · %d Hücre · %d Yankı · %d VK",2+k,1+k,1+k/2,8+6*k);else snprintf(opt[0],140,"Kademe 3 / Tamamlandı");
  snprintf(opt[1],140,"Modül bağla");snprintf(opt[2],140,"Geniş zanaat kataloğu (N)");snprintf(opt[3],140,"Kapat");
  return result(title);
 }
 if(mode==6){
  snprintf(line,sizeof(line),"Tek modül yuvası: %s. Yeni modül öncekini değiştirir.",modules[Society::s.mod[arm]]);
  snprintf(opt[0],140,"Kurt dişi: +3 hasar / 2 Hurda + 6 VK");
  snprintf(opt[1],140,"Hız hücresi: hızlı saldırı, az nefes / 2 Hücre + 6 VK");
  snprintf(opt[2],140,"Ruh iletkeni: isabette enerji / 2 Yankı + 6 VK");snprintf(opt[3],140,"Geri dön");return result("Kam teknolojisi / Modüller");
 }
 if(mode==7){
  int i=talkID-200,id=personID(i),item=orderItem(people[i].job),qty=people[i].job==HERB?3:2;
  snprintf(title,sizeof(title),"%s / İhtiyaç",residentName(i));
  if(Society::s.tick<Society::s.orderReady[id]){
   snprintf(line,sizeof(line),"Son yardımını unutmadım. Yeni talep %d saniye sonra. Tamamlanan iş: %d.",(Society::s.orderReady[id]-Society::s.tick)*30,Society::s.orders[id]);snprintf(opt[0],140,"Geri dön");return result(title,1);
  }
  if(t.stock[item]+qty>30){snprintf(line,sizeof(line),"Depomuz dolu. Yeni %s ihtiyacı oluştuğunda haber veririm.",parts[item]);snprintf(opt[0],140,"Geri dön");return result(title,1);}
  snprintf(line,sizeof(line),"Yerel depo için %d %s gerekiyor. Sende %d var. Ödül: %d VK, 2 güven ve 1 itibar.",qty,parts[item],rpg.material[item],Society::price(town,item,false)*qty+4);
  snprintf(opt[0],140,"Malzemeyi teslim et");snprintf(opt[1],140,"Sonra dönerim");return result(title,2);
 }
 if(mode==8){
  int i=talkID-200,id=personID(i);auto &r=people[i];
  snprintf(title,sizeof(title),"%s / %s",residentName(i),Society::s.trust[id]>=6?"Dost":Society::s.trust[id]>=2?"Tanıdık":"Yabancı");
  if(r.job==CARRY){
   auto &c=Society::s.cargo[town];
   if(c.item>=0)snprintf(line,sizeof(line),"Sevkiyat: %d %s → %s. Varış yaklaşık %d sn. %s",c.amount,parts[c.item],townName(c.dest),std::max(0,c.eta-Society::s.tick)*30,Life75::bio(id));
   else snprintf(line,sizeof(line),"Şu anda yeni sevkiyat hazırlanıyor. %s",Life75::bio(id));
  }else snprintf(line,sizeof(line),"%s %s",Life75::bio(id),Society::s.trust[id]>=6?"Buralarda adın saygıyla anılıyor.":Society::s.trust[id]>=2?"Yardımını hatırlıyorum.":"Önce birbirimizi tanımamız gerek.");
  snprintf(opt[0],140,"Geri dön");snprintf(opt[1],140,"Kişisel hikâye ve görev");return result(title,2);
 }
 if(mode==9){
  int type=eventType(eventLocal);int item=type==0?2:type==1?0:3;
  static const char* desc[]={"Kün rölesi sinyal veremiyor. Bölgenin devreleri onarım bekliyor.","Kervanın bıraktığı sandığın erzağı tükenmiş. Yolcular için yeniden doldurulabilir.","Kara Duvar'dan sızan yankı yol taşını bozmuş. Mühür kapatılabilir."};
  snprintf(title,sizeof(title),"%s",eventName(eventLocal));snprintf(line,sizeof(line),"%s Yakın yerleşim: %s.",desc[type],townName(town));
  snprintf(opt[0],140,"Yardım et / 2 %s · +14 VK ve itibar",parts[item]);
  snprintf(opt[1],140,"%s ile çöz / 35 enerji %s",Grove::routeName[eventPath(type)],story.path==eventPath(type)?"":"(yol uyumsuz)");
  snprintf(opt[2],140,"Yükü kendine al / +2 %s, -3 itibar",parts[item]);snprintf(opt[3],140,"Uzaklaş");return result(title);
 }
 snprintf(line,sizeof(line),"Yola devam et.");snprintf(opt[0],140,"Kapat");return result("Yol",1);
}
void resolve(int a){
 int arm=Kit::bag.wear[0];
 if(mode==0||mode==1){if(a<3)acquire(4+a,mode==1,currentTown());else go(mode==1?5:2);return;}
 if(mode==2){auto &r=people[talkID-200];if(a==0){if(r.job==FORGE)go(0);else if(r.job==TRADE){marketTown=currentTown();go(3);}else go(8);}else if(a==1)go(7);else if(a==2)Life75::open(personID(talkID-200));return;}
 if(mode==3){marketItem=a;go(4);return;}
 if(mode==4){if(a==3)go(3);else trade(marketTown,marketItem,a==1?3:1,a==2);return;}
 if(mode==5){if(a==0)upgrade(arm);else if(a==1)go(6);else if(a==2)Artisan::show(0);return;}
 if(mode==6){if(a==3)go(5);else install(arm,a+1);return;}
 if(mode==7){int id=personID(talkID-200);if(a==0&&Society::s.tick>=Society::s.orderReady[id]&&Society::s.town[currentTown()].stock[orderItem(people[talkID-200].job)]+(people[talkID-200].job==HERB?3:2)<=30)helpResident(talkID-200);else if(a==0)go(2);return;}
 if(mode==8){if(a==1)Life75::open(personID(talkID-200));else go(2);return;}
 if(mode==9&&a<3)settleEvent(eventLocal,a);
}
}
