namespace Polity23 {
int reputation(int f){
 int base=0;
 switch(f){case Primus:base=g.primus;break;case Obscura:base=g.obscura;break;case Synaptics:base=Road::s.syn;break;case Cogs:base=Road::s.cogs*5;break;case Nodr:base=Road::s.nyra*5;break;case Outnodes:base=story.ritual?5:0;break;default:break;}
 return bounded(s.rep[f]+base,-100,100);
}
void change(int f,int n){s.rep[f]=bounded(s.rep[f]+n,-100,100);}
void bond(int a,int b,int n){if(a!=b)s.diplomacy[a][b]=s.diplomacy[b][a]=bounded(s.diplomacy[a][b]+n,-100,100);}
bool rivalPact(int f){for(int i=0;i<Count;i++)if(i!=f&&s.pledge[i]&&s.diplomacy[f][i]<=-45)return true;return false;}
int tariff(int town){
 int f=townFaction(town),r=reputation(f);
 return Age84::tariff(town)+(r< -15?2:r>=30?-1:0)+(s.supply[f]<25?3:s.supply[f]>90?-1:0)+(s.power[Primus]>90&&f!=Primus?1:0)+(s.pledge[f]?-1:0)+(rivalPact(f)?4:0);
}
bool tradeAllowed(int town){
 int f=townFaction(town);
 return !Stealth77::tradeLock(f)&&reputation(f)> -40&&!(f==Primus&&s.heat>=45)&&!(rivalPact(f)&&reputation(f)<15);
}
bool restricted(){return zone==8;}
bool permit(){return !Stealth77::permitLock(Primus)&&s.permit&&s.heat<45&&reputation(Primus)>=-20&&!rivalPact(Primus);}
const V desks[]={{2.45f,.323f,5.1f},{-6.65f,.323f,5.1f},{6.65f,.323f,5.1f}};
int lane(float x){return fabsf(x)<1.48f?0:x>5.8f&&x<7.45f?2:x< -5.8f&&x> -7.45f?1:-1;}
bool pass(V p){
 if(!restricted())return true;
 // Checkpoint walls and real cover. A central egress lane prevents trapping old saves.
 if(fabsf(p.z-3.3f)<.30f){
  int l=lane(p.x);
  if(l<0)return false;
  if(l==0)return permit()||(hero.z<3.6f&&p.z>hero.z);
  if(l==1)return s.west==1&&crouch;
  return s.east&&s.heat<70;
 }
 for(int side:{-1,1})for(float z:{.85f,-3.45f})
  if(fabsf(p.x-side*4.05f)<.71f&&fabsf(p.z-z)<.62f)return false;
 return true;
}
int near(){
 if(!restricted())return -1;
 for(int i=0;i<3;i++)if(dxz(hero,desks[i])<1.5f){routeDesk=i;return 77;}
 return -1;
}
const char* prompt(){return routeDesk==0?"Primus kimlik terminali":routeDesk==1?"Bakım hendeği / gizli geçiş":"Kargo kapısı / denetim";}
void interact(){openPage(77);}
void registration(int opt){
 if(opt==0&&reputation(Primus)>=10&&s.heat<25&&!rivalPact(Primus))s.permit=1;
 else if(opt!=0)s.permit=0;
 if(opt==1)s.heat=std::max(10,s.heat);
 if(opt==2)s.heat=std::max(20,s.heat);
}
V guardAt(int i){
 float t=fmodf(scan*.29f+i*PI,TAU);
 return {(i?1.f:-1.f)*(2.9f+.9f*sinf(t)),.323f,-1.2f+1.1f*cosf(t)};
}
float guardYaw(int i){
 float t=fmodf(scan*.29f+i*PI,TAU);
 return turnTo({(i?1.f:-1.f)*.9f*cosf(t),0,-1.1f*sinf(t)});
}
bool clearSight(V a,V b){
 for(int i=1;i<22;i++){
  V p=a+(b-a)*(i/22.f);
  for(int side:{-1,1})for(float z:{.85f,-3.45f})
   if(fabsf(p.x-side*4.05f)<.72f&&fabsf(p.z-z)<.63f)return false;
 }
 return true;
}
bool sees(int i){
 V a=guardAt(i),d=hero-a;float distance=len(planar(d));
 float limit=crouch?3.1f:5.5f;
 V forward={sinf(guardYaw(i)),0,-cosf(guardYaw(i))};
 return distance<limit&&(distance<1.05f||dot(norm(planar(d)),forward)>.36f)&&clearSight(a,hero);
}
float detection(){return mx(suspicion[0],suspicion[1]);}
const char* stateName(){return alertTime>0?"ALARM":detection()>.66f?"ARAMA":detection()>.12f?"ŞÜPHE":"SAKİN";}
void economy(){
 if(s.cycle>=100000000)return;
 s.cycle++;
 // Each faction consumes resources. Trade flows on diplomatic links and treasury is conserved per deal.
 for(int i=0;i<Count;i++){
  s.supply[i]=bounded(s.supply[i]+(i==Techmenders||i==Vapora?5:i==Outnodes||i==Nodr?3:2)-(s.power[i]>65?4:3),0,100);
  if(s.cycle%3==0)s.power[i]=bounded(s.power[i]+(s.supply[i]>70?1:s.supply[i]<25?-1:0),0,100);
 }
 for(int a=0;a<Count;a++){
  int b=(a+1+s.cycle% (Count-1))%Count;
  if(a==b||s.supply[a]-s.supply[b]<12||s.cash[b]<6||s.cash[a]>234)continue;
  if(s.diplomacy[a][b]< -35){s.blocked++;continue;}
  s.supply[a]-=3;s.supply[b]+=3;s.cash[a]+=6;s.cash[b]-=6;s.exports++;
  if(s.cycle%4==0&&s.diplomacy[a][b]<45)bond(a,b,1);
 }
 // Rival authorities react to shortages: relations deteriorate at the edges of the supply network.
 if(s.cycle%4==0&&s.supply[Cogs]<35)bond(Primus,Cogs,-2);
 if(s.cycle%4==0&&s.supply[Outnodes]<40)bond(Primus,Outnodes,-1);
}
void tick(float dt){
 s.elapsed+=dt;
 if(zone!=3&&!arena&&(zone==1||zone==20||Road::s.step>=Road::POOL)){Grove::w.seconds+=dt;Society::advance(Grove::w.seconds);Artisan::advance(Grove::w.seconds);}
 while(s.elapsed>=30){s.elapsed-=30;economy();}
 if(!restricted()||hero.z>3.65f){
  suspicion[0]=mx(0,suspicion[0]-dt);suspicion[1]=mx(0,suspicion[1]-dt);alertTime=0;
  if(s.heat>0&&(s.heatTime+=dt)>=25){s.heat=std::max(0,s.heat-10);s.heatTime=0;}
 }
 if(!restricted()||arena)return;
 scan+=dt;
 if(testing&&!liveTest)return;
 if(hero.z>=3.2f||permit()||(s.east&&s.heat<25)){suspicion[0]=mx(0,suspicion[0]-dt);suspicion[1]=mx(0,suspicion[1]-dt);return;}
 for(int i=0;i<2;i++)suspicion[i]=lim(suspicion[i]+dt*(sees(i)?(crouch?.55f:1.5f):-.38f));
 if(detection()>=.99f&&alertTime<=0){alertTime=2.1f;s.heat=bounded(s.heat+25,0,100);change(Primus,-8);message("ALARM / Primus devriyesi kimliğini işaretledi.",4);Audio::event(3);}
 if(alertTime>0){
  if(detection()<.35f){alertTime=0;message("Arama ekibi izini kaybetti.");}
  else if((alertTime-=dt)<=0){
   s.arrests++;s.permit=s.east=0;s.heat=bounded(s.heat+15,0,100);
   g.vk=std::max(0,g.vk-std::min(g.vk,6));positionAt({0,.323f,9.5f});suspicion[0]=suspicion[1]=alertTime=0;
   message("Kontrol noktasına çıkarıldın / 6 VK'ya kadar el konuldu.",5);checkpoint();
  }
 }
}
int localFaction(){
 if(zone==8||zone==11)return Primus;
 if(zone==0)return Outnodes;
 if(zone==1||zone==15)return Vapora;
 if(zone==9||zone==13||zone==14)return Techmenders;
 if(zone==6)return Cogs;
 if(zone==7)return Synaptics;
 if(zone==3){int t=Artisan::station();return t<0?-1:townFaction(t);}
 if(zone==4||zone==5||zone==10)return Outnodes;
 return -1;
}
int pledged(){int n=0;for(int p:s.pledge)n+=p;return n;}
bool aid(int f){
 if(localFaction()!=f){message("Bu işlem için ilgili topluluğun yerleşimine git.",3);return false;}
 if(s.ready[f]>s.cycle){message("Yeni teslimat için sonraki ticaret döngüsünü bekle.");return false;}
 if(rpg.material[2]<2||rpg.material[1]<2){message("İnsani yük: 2 Hurda ve 2 Hücre gerekli.",3);return false;}
 rpg.material[2]-=2;rpg.material[1]-=2;s.supply[f]=bounded(s.supply[f]+12,0,100);
 s.power[f]=bounded(s.power[f]+2,0,100);if(zone==3){int t=Artisan::station();if(t>=0){Society::addStock(t,1,2);Society::addStock(t,2,2);}}change(f,12);s.ready[f]=s.cycle+2;s.aid++;
 for(int i=0;i<Count;i++)if(s.diplomacy[f][i]< -25)change(i,-3);
 if(f==Primus)s.heat=std::max(0,s.heat-10);
 message("Yardım ulaştı / +12 itibar, +12 kaynak; rakipler tepki verdi.",3);checkpoint();return true;
}
bool compact(int f){
 if(localFaction()!=f){message("Pakt için yetkili topluluğun bölgesinde olmalısın.");return false;}
 if(s.pledge[f]){s.pledge[f]=0;change(f,-15);message("Pakttan çekildin / -15 itibar.");checkpoint();return true;}
 if(pledged()>=3||reputation(f)<20||g.vk<15){message("Pakt: en çok 3 topluluk, 20 itibar ve 15 VK gerekli.",4);return false;}
 for(int i=0;i<Count;i++)if(s.pledge[i]&&s.diplomacy[f][i]< -40){message("Mevcut müttefikin bu paktı kabul etmiyor.");return false;}
 s.pledge[f]=1;g.vk-=15;s.cash[f]=bounded(s.cash[f]+15,0,240);s.contracts++;
 change(f,10);
 for(int i=0;i<Count;i++)if(i!=f&&s.diplomacy[f][i]<-25){change(i,-8);bond(f,i,-3);}
 if(f==Primus&&s.heat<45)s.permit=2;
 message("Pakt imzalandı / Rakiplerin itibarı düşebilir.",3);checkpoint();return true;
}
bool negotiate(int f,int other,bool sanction){
 if(f==other||localFaction()!=f||reputation(f)<15||g.vk<10||s.ready[f]>s.cycle){
  message("Müzakere: yerel yetki, 15 itibar, 10 VK ve hazır teslimat döngüsü gerekli.",4);return false;
 }
 if(sanction&&s.pledge[other]){message("Aktif müttefikine yaptırım uygulanamaz.");return false;}
 int old=s.diplomacy[f][other];int delta=sanction?-16:16;
 if((sanction&&old<=-90)||(!sanction&&old>=90)){message("Siyasi ilişki sınıra ulaştı.");return false;}
 g.vk-=10;s.cash[f]=bounded(s.cash[f]+10,0,240);s.ready[f]=s.cycle+2;bond(f,other,delta);
 change(f,3);change(other,sanction?-7:4);
 if(sanction)message("Yaptırım kararı / ilişki -16, karşı taraf itibar -7.",4);
 else message("Ticaret uzlaşısı / ilişki +16. Ambargo eşiği -45.",4);
 checkpoint();return true;
}
Speech talk(){
 static char line[530],a[160],b[160],c[160];
 if(page==77){
  if(routeDesk==0){
   snprintf(line,sizeof(line),"Kimlik okutma. İtibar %d / Aranma %d. Geçiş: %s. Düşman paktı resmi izni engeller. En az 10 itibar ve 25'ten az aranma ile ücretsiz izin. 12 VK harçla geçici izin (itibar -15 ve üzeri).",reputation(Primus),s.heat,permit()?"AÇIK":"KAPALI");
   return {-1,"PRIMUS / KİMLİK DENETİMİ",line,"Kimliğini doğrulat","12 VK harç öde","Temize çık: 2 hücre teslim et","Ayrıl"};
  }
  if(routeDesk==1)return {-1,"BAKIM HENDEĞİ","Eski drenaj hattı. 1 Hurda ile aç; yoksa kilidi iki seferde gürültülü şekilde sök. Sol Alt ile çömelerek geç; avluda devriye görüşünden ve açık alanlardan kaçın.","Hendeği aç","Geri dön"};
  return {-1,"KARGO DENETİMİ","Kargo mührü ticaret yetkisi sağlar. 2 Hurda ve 1 Hücre ile teslimat kaydı aç; ağır aranma altında kayıt reddedilir.","Kargo kaydını aç","Geri dön"};
 }
 if(page==79){
  int f=selection;snprintf(line,sizeof(line),"%s ↔ %s. İlişki %+d. -45 ve altı sevkiyat engeli. Arabuluculuk ilişkiyi +16; yaptırım -16 değiştirir. Yerel yetki, 15 itibar ve 10 VK gerekir.",names[f],names[partner],s.diplomacy[f][partner]);
  int next=(partner+1)%Count;if(next==f)next=(next+1)%Count;
  snprintf(a,sizeof(a),"Karşı tarafı değiştir: %s",names[next]);
  return {-1,"TİCARET MÜZAKERESİ",line,a,"Arabuluculuk / 10 VK","Yaptırım / 10 VK","Siyaset ekranına dön"};
 }
 int f=selection,friendID=-1,enemy=-1;
 for(int i=0;i<Count;i++)if(i!=f){if(friendID<0||s.diplomacy[f][i]>s.diplomacy[f][friendID])friendID=i;if(enemy<0||s.diplomacy[f][i]<s.diplomacy[f][enemy])enemy=i;}
 snprintf(line,sizeof(line),"%s / %s. İtibar %+d · Güç %d · Kaynak %d · Kasa %d VK. Yakın: %s %+d; rakip: %s %+d. Konum: %s. %s",names[f],aims[f],reputation(f),s.power[f],s.supply[f],s.cash[f],names[friendID],s.diplomacy[f][friendID],names[enemy],s.diplomacy[f][enemy],localFaction()<0?"Yol":names[localFaction()],rivalPact(f)?"Pakt çatışması: ek vergi / izin engeli.":s.pledge[f]?"Müttefik indirimi etkin.":"Tarafsız ticaret.");
 snprintf(a,sizeof(a),"Sonraki topluluk: %s",names[(f+1)%Count]);snprintf(b,sizeof(b),"Yardım teslim et (2 Hurda + 2 Hücre)");snprintf(c,sizeof(c),"%s",s.pledge[f]?"Pakttan ayrıl":"Pakt imzala (20 itibar + 15 VK)");
 return {-1,"TOPLUMLAR / SİYASİ EKONOMİ",line,a,b,c,"Ticaret müzakeresi"};
}
void apply(int pg,int opt){
 if(pg==78){if(opt==0){selection=(selection+1)%Count;openPage(78);}else if(opt==1)aid(selection);else if(opt==2)compact(selection);else {partner=selection==Obscura?Primus:Obscura;openPage(79);}return;}
 if(pg==79){if(opt==0){partner=(partner+1)%Count;if(partner==selection)partner=(partner+1)%Count;openPage(79);}else if(opt==3)openPage(78);else negotiate(selection,partner,opt==2);return;}
 if(routeDesk==0){
  if(opt==0){if(reputation(Primus)>=10&&s.heat<25&&!rivalPact(Primus)){s.permit=1;message("Primus geçiş izni etkin.");}else message("Kimlik reddedildi. Bakım ve kargo yollarını incele.");}
  if(opt==1){if(g.vk>=12&&reputation(Primus)>=-15&&s.heat<25&&!rivalPact(Primus)){g.vk-=12;s.cash[Primus]=bounded(s.cash[Primus]+12,0,240);s.permit=1;message("Harç alındı / geçici izin verildi.");}else message("Harç işlemi reddedildi: VK, itibar veya aranma.");}
  if(opt==2){if(rpg.material[2]>=2&&s.heat>0){rpg.material[2]-=2;s.heat=std::max(0,s.heat-25);message("İtiraz kaydı kabul edildi / aranma -25.");}else message("İki hücre gerekli veya aranman yok.");}
 }else if(routeDesk==1&&opt==0){
  if(s.west==1)message("Hendek açık. Sol Alt ile çömel.");
  else if(s.west==2){s.west=1;s.heat=bounded(s.heat+10,0,100);message("Kilit söküldü. Gürültü aranmayı artırdı. Sol Alt ile geç.");}
  else if(rpg.material[1]>=1){rpg.material[1]--;s.west=1;message("Hendek açıldı / Sol Alt ile çömelerek geç.");}
  else {s.west=2;s.heat=bounded(s.heat+10,0,100);message("Kilit zorlandı; ikinci kez etkileş. Gürültü aranmayı artırdı.");}
 }else if(routeDesk==2&&opt==0){
  if(s.east)message("Kargo mührü geçerli.");
  else if(rpg.material[1]>=2&&rpg.material[2]>=1&&s.heat<25&&reputation(Primus)>-30){rpg.material[1]-=2;rpg.material[2]--;s.east=1;s.supply[Primus]=bounded(s.supply[Primus]+3,0,100);message("Kargo kaydı kabul edildi. Doğu kapısından geç.");}
  else message("Kargo reddedildi: malzeme, itibar veya aranma.");
 }
 checkpoint();
}
}
