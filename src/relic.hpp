namespace Relic {
namespace A=Artisan;
const char* legendBlock(int k){
 if(k<0||k>=relics)return "Geçersiz miras.";
 auto&r=legacy[k];int i=r.recipe;
 if(A::station()<0)return "Miras için yerleşim atölyesine yaklaş.";
 if(s.earned[k])return "Bu eşsiz miras zaten bağlandı.";
 if(!A::s.inventory[i][2])return "Önce tarifin Ustalık kalitesini üret.";
 if(A::s.condition[i][2]<100)return "Önce ustalık parçasını tamir et.";
 if(A::rank(A::recipes[i].prof)<3)return "İlgili meslekte Başusta gerekli.";
 if(Grove::clearCount(r.site)<1)return "Belirtilen çatışma bölgesini en az bir kez temizle.";
 if(g.vk<24||A::quantity(19)<1||A::quantity(17)<2||A::quantity(9)<2)return "24 VK, 1 Kara çekirdek, 2 Ruh mührü, 2 Kün kristali gerekli.";
 return nullptr;
}
bool bindLegacy(int k){if(auto why=legendBlock(k)){A::tell(why,false);return false;}int old=hpMax();g.vk-=24;A::quantity(19)--;A::quantity(17)-=2;A::quantity(9)-=2;s.earned[k]=1;A::committed("Kadim miras uyandı. Efsanevi etki bağlandı.",old);return true;}
int currentCode(){int c=A::s.worn[0];return A::matches(0,c)?c:-1;}
const char* sigilBlock(int k,int slot){
 int c=currentCode();
 if(A::station()<0)return "Rün işlemek için atölyeye yaklaş.";
 if(c<0)return "Önce zanaatla üretilen sağlam silahı kuşan.";
 if(slot<0||slot>=2||c%3<slot+1)return "I. yuva İnce, II. yuva Ustalık kalitesi ister.";
 int*x=s.socket[c/3][c%3];
 if(k==seals)return x[slot]?nullptr:"Yuva zaten boş.";
 if(k<0||k>=seals)return "Geçersiz rün.";
 if(x[slot]==k+1)return "Bu rün zaten bu yuvada.";
 if(x[1-slot]==k+1)return "Aynı rün iki yuvaya bağlanamaz.";
 auto&r=sigil[k];if(A::rank(5)<r.rank)return "Siber zanaat rütbesi eksik.";
 if(g.vk<r.cost||A::quantity(r.material)<r.amount||A::quantity(17)<1)return "Rün için yeterli işçilik ve malzeme yok.";
 return nullptr;
}
bool bindSigil(int k,int slot){
 if(auto why=sigilBlock(k,slot)){A::tell(why,false);return false;}
 int c=currentCode(),*x=s.socket[c/3][c%3];
 if(k==seals){x[slot]=0;A::committed("Yuva temizlendi. Harcanan malzeme geri dönmez.",hpMax());return true;}
 auto&r=sigil[k];g.vk-=r.cost;A::quantity(r.material)-=r.amount;A::quantity(17)--;x[slot]=k+1;A::s.xp[5]=std::min(1000000,A::s.xp[5]+r.rank+1);A::committed("Şamanik rün silaha bağlandı.",hpMax());return true;
}
bool allowedSale(int i,int q){if(legendary(i,q)){A::tell("Uyanmış miras satılamaz veya sökülemez.",false);return false;}if(s.socket[i][q][0]||s.socket[i][q][1]){A::tell("Önce rün yuvalarını temizle.",false);return false;}return true;}
int money(int t,int delta){auto &v=s.town[t].treasury;v=std::max(0,std::min(240,v+delta));return v;}
bool storeUsed(int t,int i,int q,int price){
 auto&v=s.town[t];if(v.treasury<price){A::tell("Tüccarın kasasında yeterli VK yok.",false);return false;}
 if(A::recipes[i].kind==1){int n=-1;for(int k=0;k<lots;k++)if(v.used[k].code<0){n=k;break;}if(n<0){A::tell("İkinci el tezgâhı dolu.",false);return false;}v.used[n]={A::code(i,q),A::s.condition[i][q],price+3};}
 money(t,-price);return true;
}
bool buyUsed(int n){
 int t=A::station();if(t<0||n<0||n>=lots){A::tell("Yerel pazara yaklaş.",false);return false;}if(!Polity23::tradeAllowed(t)){A::tell("Siyasi ambargo / ikinci el satış kapalı.",false);return false;}auto&l=s.town[t].used[n];if(l.code<0){A::tell("Tezgâh boş.",false);return false;}
 int i=l.code/3,q=l.code%3;if(A::s.inventory[i][q]||g.vk<l.ask){A::tell("Bu kalitede ekipmanın var veya VK eksik.",false);return false;}
 g.vk-=l.ask;money(t,l.ask);A::s.inventory[i][q]=1;A::s.condition[i][q]=l.condition;l=Lot{};A::committed("İkinci el ekipman satın alındı.",hpMax());return true;
}
bool refine(int t,int j){
 auto&r=A::recipes[j];auto&stock=A::s.stock[t];if(stock[r.output-4]+r.qty>20)return false;
 for(auto a:r.in)if(a.mat>=0&&(a.mat<4?Society::s.town[t].stock[a.mat]:stock[a.mat-4])<a.qty)return false;
 for(auto a:r.in)if(a.mat>=0){if(a.mat<4)Society::addStock(t,a.mat,-a.qty);else stock[a.mat-4]-=a.qty;}
 stock[r.output-4]+=r.qty;s.town[t].refined+=r.qty;return true;
}
int regionNext(int t){return t<3?(t+1)%3:3+(t-3+1)%6;}
void economyTick(int k){
 for(int t=0;t<9;t++){auto&c=s.town[t].cargo;if(c.item>=0&&k>=c.eta){if(!Polity23::routeAllowed(t,c.dest)){c.eta=k+1;continue;}int&stock=A::s.stock[c.dest][c.item];int got=std::min(c.n,20-stock);stock+=got;c.n-=got;s.town[c.dest].received+=got;if(!c.n)c=Cargo{};else c.eta=k+1;}}
 bool local=zone==3;int start=Grove::field()?3:0,end=Grove::field()?9:3;if(local)Living::ensure();
 for(int t=0;t<9;t++){
  auto&v=s.town[t];auto&stock=A::s.stock[t];
  bool herb=false,carry=false,forge=false,trade=false,ritual=false;
  if(local&&t>=start&&t<end){int h=t-start;for(int i=0;i<int(Living::people.size());i++)if(Living::people[i].hub==h)for(int p=0;p<3;p++){int task=Living::sample(i,(k-1)*30.f+5+p*10).task;herb|=task==Living::HERB;carry|=task==Living::CARRY;forge|=task==Living::FORGE;trade|=task==Living::TRADE;ritual|=task==Living::RITUAL;}}
  else{herb=(k+t)%4!=0;carry=(k+t*2)%3!=0;forge=(k+t)%3!=0;trade=(k+t)%3==1;ritual=(k+t)%4==2;}
  auto add=[&](int j,int n){int got=std::min(n,20-stock[j]);stock[j]+=got;v.gathered+=got;};
  if(herb)add((k+t)%2?0:4,2);
  if(carry){static const int mining[]={1,2,3,5,6};add(mining[(k+t*2)%5],2);}
  if(forge&&!refine(t,(k+t)%4))for(int j=0;j<4;j++)if(refine(t,j))break;
  if(trade||ritual){int j=(k+t*3)%7;if(stock[j]>0){stock[j]--;v.consumed++;money(t,2);}}
  if(trade&&k%3==0){int j=8+(t+k)%4;if(stock[j]>0){stock[j]--;v.consumed++;money(t,5);}}
  if(trade&&(k+t)%3==0)for(auto&lot:v.used)if(lot.code>=0){money(t,lot.ask);lot=Lot{};break;}
  if(v.cargo.item<0&&carry){int dest=regionNext(t),j=-1,gap=0;for(int m=0;m<12;m++)if(m!=7&&stock[m]>=6&&stock[m]-A::s.stock[dest][m]>=4&&stock[m]-A::s.stock[dest][m]>gap){j=m;gap=stock[m]-A::s.stock[dest][m];}
   if(j>=0&&Polity23::routeAllowed(t,dest)){int n=std::min(4,gap/2);stock[j]-=n;v.cargo={j,n,dest,k+2};v.sent+=n;}}
  if(v.demand>=0&&stock[v.demand]>=7){v.demand=-1;v.amount=0;}
  if(v.demand<0&&k>=v.ready){int j=-1;for(int m=0;m<7;m++)if(stock[m]<=3&&(j<0||stock[m]<stock[j]))j=m;if(j>=0){v.demand=j;v.amount=std::min(4,7-stock[j]);}}
 }
}
int pay(int t){auto&v=s.town[t];return v.demand<0?0:A::marketPrice(t,v.demand+4,true)*v.amount+5;}
bool fulfill(int t){auto&v=s.town[t];if(A::station()!=t||v.demand<0){A::tell("İhtiyaç için o yerleşimin tezgâhına git.",false);return false;}if(!Polity23::tradeAllowed(t)){A::tell("Siyasi ambargo / sipariş kapalı.",false);return false;}int j=v.demand,n=v.amount,cost=pay(t);if(A::quantity(j+4)<n||A::s.stock[t][j]+n>20||v.treasury<cost){A::tell("Malzeme, depo veya yerel kasa yetersiz.",false);return false;}
 A::quantity(j+4)-=n;A::s.stock[t][j]+=n;g.vk+=cost;money(t,-cost);v.orders++;v.demand=-1;v.amount=0;v.ready=A::s.stockTick+4;Society::reputation(t,2);g.gxp+=2;A::committed("Yerel ihtiyaç karşılandı. +2 itibar.",hpMax());return true;
}
std::vector<int> listed(){std::vector<int>v;if(sub==0)for(int i=0;i<relics;i++)v.push_back(i);if(sub==1)for(int i=0;i<=seals;i++)v.push_back(i);if(sub==2)for(int i=0;i<9;i++)v.push_back(i);if(sub==3){int t=A::station();if(t>=0)for(int i=0;i<lots;i++)if(s.town[t].used[i].code>=0)v.push_back(i);}return v;}
const char* jobName(){return work.mode==1?A::recipes[work.id].name:work.mode==2?legacy[work.id].name:work.id==seals?"Rün temizleme":sigil[work.id].name;}
const char* workBlock(int mode,int id,int q){return mode==1?A::block(id,q):mode==2?legendBlock(id):sigilBlock(id,q);}
bool begin(int mode,int id,int q){
 if(work.mode)return false;
 if(auto why=workBlock(mode,id,q)){A::tell(why,false);return false;}
 int t=A::station(),local=t-(Grove::field()?3:0),prof=mode==1?A::recipes[id].prof:5;
 work={mode,id,q,prof,t,0,mode==2?3.8f:mode==3?2.65f:2.5f,0,Living::bench(local),yaw,pitch,cameraMode};
 // Find a safe working position close to the current player, away from other residents.
 Living::ensure();V best=hero;float score=999.f;
 for(int n=0;n<16;n++){V p=Grove::floor(work.pos+flat(n*TAU/16)*1.18f);
  if(dxz(hero,p)>1.9f||!Grove::pass(p)||Grove::collide(p,.39f))continue;
  bool reachable=true;for(int j=1;j<5;j++)if(!Grove::pass(mix(hero,p,j/5.f))||Grove::collide(mix(hero,p,j/5.f),.35f))reachable=false;
  if(!reachable)continue;
  float sc=dxz(hero,p)*.55f;
  for(int i=0;i<int(Living::people.size());i++)sc+=mx(0,1.55f-dxz(p,Living::sample(i,Grove::w.seconds).p))*4;
  if(sc<score){score=sc;best=p;}
 }
 hero=best;A::open=false;Kit::clearMotion();practiceTime=speedMix=0;moveDir={};bodyAngle=turnTo(work.pos-hero);
 cameraMode=0;yaw=bodyAngle+1.12f;pitch=-.12f;camera();cursorMode();noticeTime=0;shadowDirty=true;return true;
}
void restoreView(const Work&job){yaw=job.savedYaw;pitch=job.savedPitch;cameraMode=job.savedCam;camera();shadowDirty=true;}
void cancel(bool reopen){if(!work.mode)return;auto job=work;work=Work{};restoreView(job);A::open=reopen;if(reopen)A::tell("İşlem iptal edildi; malzemeler korundu.");cursorMode();}
void advance(float dt){
 if(!work.mode)return;
 elapsed+=dt;work.time+=dt;work.pulse+=dt;CombatFX::tick(dt);
 V c=work.mode==2?legacy[work.id].color:work.mode==3&&work.id<seals?sigil[work.id].color:work.kind==4?V{.20f,2.4f,.9f}:V{3.6f,.97f,.22f};
 V p=mix(hero,work.pos,.66f)+Y*1.17f;
 if(work.pulse>=.42f){work.pulse=0;CombatFX::emit(p,c,work.kind<=2?28:20,1.9f,.78f,work.kind>=3?1:0);if(work.kind>=3)CombatFX::wave(p-Y*.95f,c,.8f,.5f,1);Audio::event(work.kind<=2?6:2);}
 if(work.time>=work.duration){auto job=work;work=Work{};restoreView(job);if(A::station()==job.town){if(job.mode==1)A::produce(job.id,job.choice);else if(job.mode==2)bindLegacy(job.id);else bindSigil(job.id,job.choice);}else A::tell("İşlem kesildi, malzeme korunuyor.",false);A::open=true;cursorMode();}
}
void key(int code){if(code>=30&&code<=33){sub=code-30;A::row=A::scroll=0;A::note[0]=0;return;}if(code==4||code==7||code==79||code==80){if(sub==1)socketChoice=1-socketChoice;return;}if(code!=40&&code!=44)return;auto v=listed();if(v.empty())return;int n=v[A::row];if(sub==0)begin(2,n,0);else if(sub==1)begin(3,n,socketChoice);else if(sub==2)fulfill(n);else buyUsed(n);}
}
void Artisan::advance(float clock){int t=Society::clock(clock);if(t<=s.stockTick)return;for(int k=std::max(s.stockTick+1,t-100);k<=t;k++)Relic::economyTick(k);s.stockTick=t;}
