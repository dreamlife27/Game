namespace Evac25 {
void runtime(){selected=0;watchTime=watch=alert=drive=gesture=0;}
void begin(){
 if((testing&&!liveTest)||s.enabled)return;
 s=State{};s.enabled=1;
 using namespace Polity23;
 change(Outnodes,4);bond(Primus,Outnodes,-18);Polity23::s.supply[Outnodes]=std::max(0,Polity23::s.supply[Outnodes]-17);
 Polity23::s.power[Outnodes]=std::max(0,Polity23::s.power[Outnodes]-5);
 if(Scenes48::s.provision==1){rpg.material[0]+=2;Society::addStock(0,0,2);}
 if(Scenes48::s.provision==2){rpg.material[1]+=2;Society::addStock(0,1,2);}
 Society::addStock(0,0,-5);Society::addStock(0,1,-4);Society::addStock(0,2,-4);
}
void migrate(){
 if(Raid24::s.seen&&story.stage<=1&&!s.enabled){
  bool old=liveTest;liveTest=true;begin();liveTest=old;
  if(s.enabled&&Raid24::s.rescued){s.route[0]=3;s.method[0]=1;s.progress[0]=4;}
 }
}
void remember(){if(s.enabled&&zone==0&&!Raid24::active){s.positionValid=1;s.position=hero;s.view=yaw;}}
void restorePosition(){if(zone==0&&s.enabled&&s.positionValid&&legal(s.position)){hero=s.position;yaw=bodyAngle=s.view;camera();}}
V projectAt(int i){
 if(zone==0)return V{i==0?-3.97f:i==1?3.67f:-3.55f,.32f,i==0?8.85f:i==1?11.78f:12.25f};
 if(zone==1)return reliefMarket+V{-.52f,0,(i-1)*.91f};
 return Grove::floor(reliefAt()+V{i==0?-2.1f:i==1?1.7f:-1.6f,0,i==0?-2.2f:i==1?1.85f:3.8f});
}
bool footprint(V p,V q,float x,float z){return fabsf(p.x-q.x)<x&&fabsf(p.z-q.z)<z;}
bool blocked(V p,V q,float x,float z,bool camera){
 if(!footprint(p,q,x,z))return false;
 if(camera)return true;
 // A newly completed project never traps a player already inside its footprint.
 return !footprint(hero,q,x,z)||dxz(p,q)<=dxz(hero,q);
}
bool pass(V p){
 if(!s.enabled)return true;
 if(task())for(int i=0;i<3;i++)if(s.route[i]<2&&blocked(p,debris[i],i==2?.45f:.57f,.30f,false))return false;
 if(zone!=0&&zone!=1)return true;
 if(hasRelief()&&blocked(p,reliefAt(),.51f,.36f,false))return false;
 if(zone==0)for(int i=0;i<3;i++)if(s.project[i]&&blocked(p,projectAt(i),i==0?.57f:.86f,i==0?.50f:.9f,false))return false;
 return true;
}
bool cameraBlocked(V p){
 if(!s.enabled||p.y>2.30f)return false;
 if(zone!=0&&zone!=1)return false;
 if(zone==0)for(int i=0;i<3;i++)if(s.project[i]&&footprint(p,projectAt(i),i==0?.64f:1.f,i==0?.60f:1.05f))return true;
 if(hasRelief()&&p.y<.95f&&footprint(p,reliefAt(),.58f,.43f))return true;
 return false;
}
V reliefAt(){if(zone==0)return reliefOba;if(zone==1)return reliefMarket;if(zone==3)return Grove::floor(Grove::camps[0]+V{-4.1f,0,5.8f});return V{1000,0,1000};}
bool hasRelief(){return s.enabled&&((zone==0&&Raid24::s.seen)||(zone==1&&s.departed)||(zone==3&&s.departed&&!Grove::field()&&Grove::campAt(hero)==0));}
float fireScale(){if(Raid24::active||!s.enabled)return Raid24::active?Raid24::fire:1.f;return s.project[0]==2?0.f:s.project[0]==1?.52f:1.f;}
void noise(int n){
 s.alarm=std::clamp(s.alarm+n,0,100);
 Polity23::s.heat=std::min(100,Polity23::s.heat+n/2);
 if(n>=15)Polity23::change(Polity23::Primus,-3);
}
bool watchable(){return task()&&!s.convoy&&rescued()<3;}
V guardAt(){float t=watchTime*.46f;return {2.85f*sinf(t),.32f,-6.85f+.55f*cosf(t)};}
float guardYaw(){float t=watchTime*.46f;return turnTo({2.85f*cosf(t),0,-.55f*sinf(t)});}
bool sees(){
 V p=guardAt(),d=planar(hero-p);float n=len(d);
 if(n>(Polity23::crouch?2.15f:4.6f))return false;
 V f={sinf(guardYaw()),0,-cosf(guardYaw())};
 if(n>1.15f&&dot(norm(d),f)<.28f)return false;
 for(int i=1;i<12;i++){V q=mix(p,hero,i/12.f);for(int k=0;k<3;k++)if(s.route[k]<2&&fabsf(q.x-debris[k].x)<.6f&&fabsf(q.z-debris[k].z)<.40f)return false;}
 return true;
}
void rewardRoute(int i){
 s.route[i]=3;s.progress[i]=4;s.active=-1;s.prep=0;Raid24::s.rescued=1;
 // Named people become part of the local population/resource economy.
 Polity23::change(Polity23::Outnodes,6);Society::reputation(0,2);
 Polity23::s.supply[Polity23::Outnodes]=std::min(100,Polity23::s.supply[Polity23::Outnodes]+4);
 rpg.material[i==2?0:i==1?1:2]+=2;g.gxp+=7;g.vk+=3;
 Society::s.trust[0+i]=std::min(10,Society::s.trust[0+i]+3);
 char msg[170];snprintf(msg,sizeof(msg),"%s güvenli alana ulaştı. +6 Outnodes / +7 deneyim / +2 malzeme",survivors[i]);message(msg,5);Audio::event(1);checkpoint();
}
void completeProject(int i){
 s.project[i]=2;s.build[i]=duration[i];
 int k=Polity23::Outnodes;Polity23::s.supply[k]=std::min(100,Polity23::s.supply[k]+(i==0?10:i==1?8:12));
 Polity23::s.power[k]=std::min(100,Polity23::s.power[k]+(i==2?4:2));Polity23::change(k,7);
 Society::reputation(0,3);Society::addStock(0,i==0?2:i==1?0:1,7);g.gxp+=8;
 char b[130];snprintf(b,sizeof(b),"%s tamamlandı. Oba kaynakları ve itibarı arttı.",projects[i]);message(b,5);Audio::event(1);checkpoint();
}
void tick(float dt){
 if(!s.enabled)return;
 for(int i=0;i<3;i++)if(s.project[i]==1){s.build[i]=mn(duration[i],s.build[i]+dt);if(s.build[i]>=duration[i])completeProject(i);}
 if(!task())return;
 float previousDrive=drive;drive=mx(0,drive-dt);if(previousDrive>2.6f&&drive<=2.6f)Audio::event(8);gesture=mx(0,gesture-dt);
 if(watchable()){
  watchTime+=dt;alert=mx(0,alert-dt);
  if(alert<=0){watch=lim(watch+dt*(sees()?(Polity23::crouch?.45f:.95f):-.55f));if(watch>=1){noise(15);watch=0;alert=10;message("Gözcü işaret verdi. Aranma ve baskın alarmı arttı. Örtüye geç.",4);Audio::event(3);checkpoint();}}
 }else watch=0;
 int i=s.active;if(i<0)return;
 if(s.route[i]==1){
  if(dxz(hero,control[i])<2.6f&&(i!=0||s.method[i]!=1||Polity23::crouch)){s.prep=mx(0,s.prep-dt);gesture=.2f;}
  if(s.prep<=0){s.route[i]=2;s.progress[i]=0;message("Geçit açıldı. Grubun yanında yürü; uzaklaşırsan bekler.",5);checkpoint();}
 }else if(s.route[i]==2){
  V p=routeAt(i);
  if(dxz(hero,p)<=3.25f){
   int seg=std::min(3,int(s.progress[i]));
   s.progress[i]=mn(4.f,s.progress[i]+dt*(i==2?1.08f:1.35f)/mx(.2f,dxz(path[i][seg],path[i][seg+1])));
   if(s.progress[i]>=3.999f){rewardRoute(i);return;}
  }
 }
}
int near(){
 if(travelAvailable()&&dxz(hero,zone==1?returnMarket:exitPoint)<1.55f)return travelCode;
 if(hasRelief()&&dxz(hero,reliefAt())<1.55f)return reliefCode;
 if(!task())return -1;
 for(int i=0;i<3;i++)if(!(s.cache&(1<<i))&&dxz(hero,salvageAt[i])<.97f)return cacheCode+i;
 for(int i=0;i<3;i++)if(s.route[i]==0&&dxz(hero,control[i])<1.5f)return routeCode+i;
 if(!s.choice&&rescued()>0&&dxz(hero,Raid24::evidence)<1.6f)return evidenceCode;
 if(s.choice&&rescued()>0&&s.active<0&&!s.convoy&&dxz(hero,exitPoint)<2.1f)return convoyCode;
 if(s.convoy&&!s.trail&&dxz(hero,clue)<1.4f)return trailCode;
 return -1;
}
const char* prompt(int k){
 switch(k){case routeCode:return "Su yolu / vanayı aç";case routeCode+1:return "Boyacı geçidi / yük makarası";case routeCode+2:return "Tahliye sedyesini hazırla";case evidenceCode:return "Yalın'ın ölüm fişini oku";case convoyCode:return "Sevk arabası / Eren";case trailCode:return "Beyaz kil ve teker izini incele";case reliefCode:return "Oba yardım masası / yeniden inşa";case travelCode:return zone==1?"Kuzey obasına dön":"Vapora’ya geri dön";}
 if(k>=cacheCode&&k<cacheCode+3)return "Enkazdan sağlam malzeme topla";return nullptr;
}
void interact(int k){
 if(k>=routeCode&&k<=routeCode+2){
  if(s.active>=0){message("Önce başlayan tahliye grubunu güvenli alana ulaştır.",4);return;}
  selected=k-routeCode;openPage(pRoute);return;
 }
 if(k==evidenceCode){openPage(pEvidence);return;}
 if(k==convoyCode){openPage(pConvoy);return;}
 if(k==trailCode){s.trail=1;g.gxp+=4;message("Beyaz kil ve demir izleri Vapora yönünü gösteriyor. Kuzey kapısı açık.",5);checkpoint();return;}
 if(k==reliefCode){openPage(pRelief);return;}
 if(k==travelCode){openPage(pTravel);return;}
 if(k>=cacheCode&&k<cacheCode+3){int i=k-cacheCode;if(s.cache&(1<<i))return;s.cache|=1<<i;rpg.material[i==0?1:i==1?2:0]+=2;message("Enkazdan 2 sağlam malzeme çıkarıldı.",3);Audio::event(1);checkpoint();}
}
bool pageOwned(int p){return p>=pRoute&&p<=pTravel;}
Speech talk(){
 static char line[500],a[160],b[160],c[160];
 if(page==pTravel)return {-1,zone==1?"Kuzey obasına dönüş":"Vapora’ya dönüş",zone==1?"Yeni sevkiyat ve onarımları yerinde görmek için eski obaya dönebilirsin. Vapora görev durumun korunur.":"Vapora pazarındaki ana görevine geri dön. Tamamlanan yapılar ve yardım kararları kalır.","Yola çık.","Burada kal."};
 if(page==pRoute){
  if(selected==0)return {-1,"Kuru su yolu","Ayça, revirin vanasını gösteriyor. Buhar, enkazın altında bir çıkış açabilir. Dengeyi koruyarak yavaş açarsan daha az ses çıkar.","Çömelerek aç. Alt ile 5 sn, sessiz.","Hızlı aç. 1 sn, +20 alarm.","Geri dön."};
  if(selected==1)return {-1,"Boyacı geçidi","Tülin'in yükü makaranın altında sıkışmış. Bir denge taşı koyarak yükü indir veya zinciri boşaltıp gürültüyü göze al.","Karşı ağırlık tak. 1 Hurda, 4 sn.","Zinciri boşalt. 1 sn, +15 alarm.","Geri dön."};
  return {-1,"Tahliye kolu","İlter sedyeyi tutuyor. Önce bağlarını sık; yükün yanında koşamazsın. Diğer taşıyıcıyı beklemek veya hemen çıkmak mümkün.","Sedye bağlarını sık. 3 sn, sessiz.","Hemen çık. 1 sn, +10 alarm.","Geri dön."};
 }
 if(page==pEvidence)return {-1,"YALIN / Arşiv fişi","Kapsül bakım vardiyası. Durum: ÖLÜ. Kayıt yaşı: 11 yıl. İkinci emir: CANLI GETİRİLECEK. Tülin kâğıdı tanıyor. Aynı isim iki farklı kayıtta. Bunu kimin bilmesine izin vereceksin?","Tanıkları çağır. +Outnodes, -Primus.","Fişi Tülin'e ver. +Obscura, gizli kopya.","İsmi sil, mührü sakla. Düşük siyasi risk."};
 if(page==pConvoy)return {-1,"Basamak / Son sevk","Eren'in bilekleri serbest. Şoför pimi yukarı iterken Eren basamağı kendi indiriyor. Onu kimse sürüklemiyor. İki kısa, bir uzun vuruş. Araba kuzeye gitmeye hazırlanıyor.","Baba! diye seslen. Aranma artar.","Sessiz kal. Eren'in hareketini izle.","Arabaya işaret bırak. İz sürmeyi kolaylaştır."};
 if(page==pAid){
  snprintf(line,sizeof(line),"Bir anlaşma seçebilirsin. Primus yardımı itaat şartına bağlıdır; Vapora yükü 8 VK karşılığında gönderir. Kendi malzemenle inşa etmek her zaman mümkün. %s",s.aid?"Bir anlaşma zaten yapıldı.":"");
  return {-1,"Kervan ve siyasi yardım",line,"Outnodes gönüllüleri. +1 Lif, +1 Hurda.","Vapora kervanı. 8 VK / +2 Lif, +2 Hurda.","Primus şartlı yardım. +2 Hücre, +3 Hurda.","Yardımı reddet / geri dön"};
 }
 snprintf(line,sizeof(line),"Kuzey obası: %d/3 yapı, %d/3 tahliye. Lif %d | Hurda %d | Hücre %d | Yankı %d. İnşa aktif oyun süresinde ilerler.",restored(),rescued(),rpg.material[0],rpg.material[1],rpg.material[2],rpg.material[3]);
 auto label=[&](char*dst,int i){if(s.project[i]==2)snprintf(dst,160,"%s / tamamlandı",projects[i]);else if(s.project[i]==1)snprintf(dst,160,"%s / %d%%",projects[i],int(100*s.build[i]/duration[i]));else if(i==0)snprintf(dst,160,"Su pompası / 3 Hurda + 2 Hücre");else if(i==1)snprintf(dst,160,"Sahra reviri / 3 Lif + 2 Hücre");else snprintf(dst,160,"Barınak / 4 Lif + 3 Hurda + 1 Yankı");};
 label(a,0);label(b,1);label(c,2);return {-1,"Küllerden Doğan / Yardım masası",line,a,b,c,"Siyasi yardım anlaşması"};
}
void apply(int pg,int opt){
 if(pg==pTravel){if(opt||!travelAvailable())return;
  if(zone==1){s.visit=1;arrive(0);positionAt(exitPoint+Z*1.65f);yaw=bodyAngle=PI;camera();message("Kuzey obası / Yardım masası güneyde. Kuzey kapısından Vapora'ya dön.",5);}
  else{s.visit=0;s.positionValid=0;arrive(1);message("Vapora / Ana görevin kaldığı yerden devam ediyor.",4);}
  checkpoint();return;
 }
 if(pg==pRoute){
  if(opt>1||s.active>=0||s.route[selected])return;
  int i=selected;if(i==1&&opt==0){if(rpg.material[1]<1){message("Karşı ağırlık için 1 Hurda gerekiyor.",4);openPage(pRoute);return;}rpg.material[1]--;}s.active=i;s.route[i]=1;s.method[i]=opt+1;s.prep=opt?1.f:float(5-i);
  if(opt)noise(20-i*5);message(i==0&&!opt?"Vanaya yakın dur ve Sol Alt ile çömel.":"İşaretin yanında kal. Geçit hazırlanıyor.",4);checkpoint();return;
 }
 if(pg==pEvidence){
  if(s.choice)return;s.choice=opt+1;Raid24::s.evidence=1;g.gxp+=6;
  using namespace Polity23;
  if(opt==0){change(Outnodes,9);change(Primus,-12);bond(Outnodes,Primus,-12);noise(12);}
  else if(opt==1){change(Obscura,8);change(Outnodes,4);story.trust+=2;bond(Outnodes,Obscura,6);}
  else{change(Outnodes,3);g.vk+=3;}
  message("Yalın'ın kaydı günlüğe işlendi. Kuzey kapısındaki sevk arabasına git.",5);checkpoint();return;
 }
 if(pg==pConvoy){
  if(s.convoy)return;s.convoy=opt+1;drive=4;g.gxp+=4;
  if(opt==0){noise(20);Polity23::change(Polity23::Primus,-5);}
  else if(opt==1&&Raid24::s.ritualPlayed){g.gxp+=2;message("Ritüelin iki kısa, bir uzun vuruşunu tanıdın.",5);}
  else if(opt==2){Polity23::change(Polity23::Obscura,3);}
  message("Eren yola çıktı. Sağ tarafta kalan teker izini incele.",5);checkpoint();return;
 }
 if(pg==pAid){
  if(opt>=3){openPage(pRelief);return;}
  if(s.aid){message("Daha önce bir yardım anlaşması yapıldı.",4);openPage(pRelief);return;}
  using namespace Polity23;
  if(opt==1&&g.vk<8){message("8 VK gerekli.",4);openPage(pRelief);return;}
  int sponsor=opt==0?Outnodes:opt==1?Vapora:Primus;int units=opt==0?2:opt==1?4:5;
  if(Polity23::s.supply[sponsor]<units){message("Topluluğun yardım stoku yetersiz.",4);openPage(pRelief);return;}
  Polity23::s.supply[sponsor]-=units;s.aid=opt+1;
  if(opt==0){rpg.material[0]++;rpg.material[1]++;change(Outnodes,3);}
  else if(opt==1){g.vk-=8;rpg.material[0]+=2;rpg.material[1]+=2;change(Vapora,6);bond(Outnodes,Vapora,8);Polity23::s.cash[Vapora]=std::min(240,Polity23::s.cash[Vapora]+8);}
  else{rpg.material[1]+=3;rpg.material[2]+=2;change(Primus,15);change(Outnodes,-8);bond(Primus,Outnodes,13);Polity23::s.heat=std::max(0,Polity23::s.heat-12);}
  message("Yardım anlaşması yapıldı; siyasi sonucu kalıcı.",4);checkpoint();openPage(pRelief);return;
 }
 if(pg==pRelief){
  if(opt==3){openPage(pAid);return;}
  if(s.project[opt]){message(s.project[opt]==1?"İnşa sürüyor. Yolculuk ederken de ilerler.":"Bu yapı tamamlandı.",3);openPage(pRelief);return;}
  for(int i=0;i<4;i++)if(rpg.material[i]<cost[opt][i]){message("Malzeme eksik. Enkazı topla veya pazardan temin et.",4);openPage(pRelief);return;}
  for(int i=0;i<4;i++)rpg.material[i]-=cost[opt][i];
  s.project[opt]=1;s.build[opt]=0;message("Malzemeler teslim edildi. İnşa başladı.",4);checkpoint();openPage(pRelief);
 }
}
V goal(){
 if(s.active>=0){int i=s.active;return s.route[i]==1?control[i]:routeAt(i);}
 if(!rescued()){int best=0;for(int i=1;i<3;i++)if(dxz(hero,control[i])<dxz(hero,control[best]))best=i;return control[best];}
 if(!s.choice)return Raid24::evidence;
 if(!s.convoy)return exitPoint;
 if(!s.trail)return clue;
 return exitPoint;
}
const char* goalText(){
 if(s.active>=0)return s.route[s.active]==1?"Geçidi hazırlamayı bitir":"Tahliye grubuna eşlik et";
 if(!rescued())return "Bir tahliye hattı aç";
 if(!s.choice)return "Yalın'ın ölüm fişini bul";
 if(!s.convoy)return "Eren'in sevk arabasına yaklaş";
 if(!s.trail)return "Beyaz kil izini incele";
 return "Kuzey kapısından Vapora'ya git";
}
void depart(){s.departed=1;s.positionValid=0;s.visit=0;watch=0;}
}
