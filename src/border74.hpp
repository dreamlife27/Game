namespace Border74 {
bool enabled(){return (!testing||testMode)&&!Polity23::preview;}
const char* name(int z){
 static const char* n[]={"Kuzey Obası","Vapora Batı Pazarı","Kızıl Eşik","Vardün / Vapora kırsalı","Batı Havzası","Rüzgâr Sırtı","Node Sector","Omnis Arşivi","Luxora","Ferrum Nex Gece Vardiyası","Sınır Kampı","Luxora Entegrasyon","Geçit","Ferrum Kuzey","Ferrum Derin","Vapora Doğu","Ses Kırılması","Kayıp Şehir","Norm Ormanı","Sıfır Arşivi"};
 return n[std::clamp(z,0,19)];
}
int faction(int z){
 using namespace Polity23;
 switch(z){case 1:case 15:return Vapora;case 2:case 6:return Cogs;case 7:return Synaptics;case 8:case 11:return Primus;case 9:case 13:case 14:return Techmenders;case 3:return s.kind==2&&s.field?Vapora:Outnodes;default:return Outnodes;}
}
int originFaction(){return s.kind==2?(s.field?Polity23::Outnodes:Polity23::Vapora):faction(s.from);}
int risk(){
 auto& p=Polity23::s;int a=originFaction(),b=faction(s.to);
 int base=(p.diplomacy[a][b]<=-45?2:p.diplomacy[a][b]<-15?1:0)+(p.supply[b]<35?2:0)+(p.heat>=30&&b==Polity23::Primus?2:0)+(Polity23::rivalPact(b)?2:0)+World76::factionRisk(b)+Stealth77::risk(b)+Age84::risk(b)+Spirit85::risk(b);
 return std::max(0,base+Implant30::graft()-Convoy89::escort(a,b));
}
const char* reason(){
 auto& p=Polity23::s;int a=originFaction(),b=faction(s.to);
 if(p.diplomacy[a][b]<=-45)return "AMBARGO / Yükler durduruldu";
 if(Polity23::rivalPact(b))return "PAKT ÇATIŞMASI / Kimlik taraması";
 if(p.supply[b]<35)return "KITLIK / El koyma devriyesi";
 if(p.heat>=30&&b==Polity23::Primus)return "ARANMA / Silahlı kontrol";
 if(p.diplomacy[a][b]<-15)return "GERİLİM / Sıkı denetim";
 if(Implant30::graft())return "SİBERNETİK KOL / Ek tarama";
 if(Spirit85::risk(b))return "YANKI PARAZİTİ / Ek kimlik taraması";
 if(Stealth77::risk(b))return "YEREL ARANMA / Kimlik denetimi";
 if(World76::factionRisk(b))return "YEREL KITLIK / Ek denetim";
 return "OLAĞAN TİCARET / Açık hat";
}
int cargo(bool blockedOnly){
 int n=0;for(int i=0;i<Society::towns;i++){const auto &c=Society::s.cargo[i];if(c.item<0)continue;
  if(Polity23::townFaction(i)!=originFaction()&&Polity23::townFaction(c.dest)!=faction(s.to))continue;
  if(!blockedOnly||!Polity23::routeAllowed(i,c.dest))n+=c.amount;
 }return n;
}
int fee(){return 3+risk()*2+(Polity23::reputation(faction(s.to))<0?3:0);}
bool official(){
 int b=faction(s.to);auto& p=Polity23::s;
 return !Stealth77::permitLock(b)&&p.diplomacy[originFaction()][b]>-45&&!Polity23::rivalPact(b)&&Polity23::reputation(b)>=(b==Polity23::Primus?10:-15)&&!(b==Polity23::Primus&&p.heat>=25);
}
V sourceGate(){
 if(s.from==3)return Grove::floor(Grove::field()?Grove::port[0]+Z*8:Grove::camps[2]-Z*9);
 if(s.kind==3&&s.from<2)return exitPoint;
 return {0,.323f,s.from<2?11.4f:s.from==2?11.67f:11.6f};
}
V target(){
 if(s.phase==1)return sourceGate();
 if(!s.permit)return {0,.323f,2.3f};
 if(s.raid==1&&!s.settled)return {0,.323f,-10.4f};
 return {0,.323f,-29.6f};
}
const char* prompt(){return s.phase==1?"Şehir çıkışı / kara yolu":!s.permit?"Sınır memuru / geçiş izni":s.raid==1&&!s.settled?"Baskın / arama emri":"Şehir giriş kapısı";}
bool request(int dest,int kind){
 if(!enabled()||active()||dest<0||dest>19)return false;
 if(zone>=16&&zone<=19)return false; // supernatural passages retain their separate rules
 if(kind==1&&zone>=4)Road::savePosition();
 s=State{};s.phase=1;s.from=zone;s.to=dest;s.kind=kind;s.field=Grove::ex.fields;
 journal=help=false;openPage(0);cursorMode();message("Kara yolu işaretlendi. Çıkış kapısına yürü.",5);
 return true;
}
bool early(int dest){if(!enabled()||active())return false;if(!request(dest,3))return false;if(dxz(hero,target())<2.f)interact();return true;}
bool forest(bool field){if(!request(3,2))return false;s.field=field?1:0;checkpoint();return true;}
void remember(){if(active()){s.at=hero;s.view=yaw;}}
void restore(){
 zone=s.phase==2?20:s.from;
 if(zone==3){Grove::layout();Grove::clean();}
 if(Road::s.step&&!Road::s.forest)story.stage=9;
 openPage(0);journal=help=false;positionAt(s.at);yaw=bodyAngle=s.view;camera();hp=hpMax();cursorMode();
 message("Sınır yolculuğu kaydından devam.",4);
}
bool legal(V p){
 if(fabsf(p.x)>6.55f||p.z>12.7f||p.z<-31.6f)return false;
 // Fence has two openings: main controlled gate and low maintenance tunnel.
 if(fabsf(p.z)<.31f){
  if(!s.permit)return false;
  if(s.permit==2)return p.x<-4.6f&&p.x>-6.25f&&Polity23::crouch;
  return fabsf(p.x)<1.65f;
 }
 if(s.raid==1&&!s.settled&&fabsf(p.z+12)<.35f)return false;
 return true;
}
void finish(){
 const auto old=s;s=State{};openPage(0);journal=help=false;
 if(old.kind==3){arrive(old.to);}
 else if(old.to==3){
  if(old.kind==2){Grove::ex.fields=old.field;loadedZone=-1;}
  else{Road::s.forest=1;Grove::ex.fields=0;}
  zone=3;Grove::layout();Grove::w.location=Grove::floor(Grove::ex.fields?Grove::port[0]+Z*8:Grove::camps[2]-Z*9);Grove::w.view=0;Grove::w.life=hp;Grove::begin(true);
 }else{
  if(old.kind==1){Road::s.forest=0;Grove::clean();}
  zone=old.to;story.stage=9;story.phase=0;positionAt({0,.323f,10.72f});Road::s.place=hero;Road::s.view=yaw;Road::elapsedSave=0;sceneTitle=3.65f;
 }
 message("Kontrol tamamlandı. Yeni bölgeye giriş.",4);checkpoint();
}
void enterRoad(){
 if(s.from==3){if(Grove::field()){Grove::ex.marketAt=hero;Grove::ex.marketView=yaw;}else{Grove::ex.forestAt=hero;Grove::ex.forestView=yaw;}Grove::clean();}
 if(Road::s.step&&!Road::s.forest)story.stage=9;
 s.phase=2;s.raid=(risk()>=2||(Polity23::s.cycle+s.from*3+s.to)%7==0)?1:0;s.settled=0;s.clock=0;zone=20;positionAt({0,.323f,11.3f});
 openPage(0);message(reason(),5);checkpoint();
}
void interact(){
 if(!active()||dxz(hero,target())>=2.0f){message("İşaretli kontrol noktasına yaklaş.");return;}
 if(s.phase==1){enterRoad();return;}
 if(!s.permit||(s.raid==1&&!s.settled)){openPage(pg);return;}
 finish();
}
Speech line(){
 static char info[480],a[100],b[100];
 int f=faction(s.to);auto&p=Polity23::s;
 if(!s.permit){
  snprintf(info,sizeof(info),"%s. %s → %s. İlişki %+d / İtibar %+d / Yerel kaynak %d / askıdaki yük %d. Kimlik ve harç ambargoda geçersiz. İnsani geçiş için 1 Hücre + 1 Hurda; ayrıca resmi olmayan bakım tüneli var (çömel).",reason(),name(s.from),name(s.to),p.diplomacy[originFaction()][f],Polity23::reputation(f),p.supply[f],cargo(true));
  snprintf(a,sizeof(a),"Kimlik okut / %s",official()?"uygun":"reddedilir");snprintf(b,sizeof(b),"Geçiş vergisi / %d VK",fee());
  return {-1,"SINIR DENETİMİ",info,a,b,"İnsani yük / 1 Hücre + 1 Hurda","Bakım tüneli / aranma artar"};
 }
 snprintf(info,sizeof(info),"%s. Devriye yolu kapattı; yük arabaları bekliyor. Geçiş için %s el koyma bedeli istiyor. İstersen gerilim yatışana dek arama bölgesinden çekil. Bu olay yerel stok ve itibarı değiştirir.",reason(),Polity23::names[f]);
 return {-1,"YOL BASKINI / BLOKAJ",info,"1 Hurda teslim et","8 VK ceza öde","Yükü göster / itibar 20+","Geri çekil / 12 sn bekle"};
}
void clearRaid(int f){
 s.settled=1;s.raid=2;s.clock=0;message("Baskın dağıldı. Yol açıldı.",4);checkpoint();
}
bool choose(int a){
 if(page!=pg)return false;
 openPage(0);
 if(!active()||s.phase!=2||dxz(hero,target())>=2.0f)return true;
 auto &p=Polity23::s;int f=faction(s.to);
 if(!s.permit){
  if(a==0&&official())s.permit=1;
  else if(a==1&&!Stealth77::permitLock(f)&&p.diplomacy[originFaction()][f]>-45&&!Polity23::rivalPact(f)&&Polity23::reputation(f)>=-15&&!(f==Polity23::Primus&&p.heat>=25)&&g.vk>=fee()&&p.cash[f]<=240-fee()){int n=fee();g.vk-=n;p.cash[f]+=n;s.permit=1;}
  else if(a==2&&rpg.material[1]>0&&rpg.material[2]>0){rpg.material[1]--;rpg.material[2]--;p.supply[f]=Polity23::bounded(p.supply[f]+4,0,100);Polity23::change(f,3);s.permit=1;}
  else if(a==3){s.permit=2;p.heat=Polity23::bounded(p.heat+12,0,100);Polity23::change(f,-4);s.raid=1;auto c=World76::s.cargo;if(c.from>=0&&!Polity23::routeAllowed(c.from,c.to))Stealth77::record(f,15);}
  if(s.permit){message(s.permit==1?"İzin verildi. Orta kapıdan yürü.":"Sol bakım tüneline git; Alt ile çömel.",5);checkpoint();}
  else message("Geçiş reddedildi. Diğer yolları dene.",4);
 }else if(s.raid==1&&!s.settled){
  if(a==0&&rpg.material[1]>0){rpg.material[1]--;p.supply[f]=Polity23::bounded(p.supply[f]+2,0,100);clearRaid(f);}
  else if(a==1&&g.vk>=8&&p.cash[f]<=232){g.vk-=8;p.cash[f]+=8;clearRaid(f);}
  else if(a==2&&Polity23::reputation(f)>=20){clearRaid(f);}
  else if(a==3){message("Arama hattından geri çekil: sarı çizginin kuzeyi.",4);s.clock=0;}
  else message("Talep karşılanamadı.",3);
 }
 return true;
}
void tick(float dt){
 if(!active()||inFight())return;
 if(s.phase==2&&!s.raid&&hero.z>-7&&risk()>=2){s.raid=1;message("Yeni emir / denetim ekibi yolu kapatıyor.",4);checkpoint();}
 if(s.phase==2&&s.raid==1&&!s.settled){
  if(hero.z<-7&&hero.z>-11.8f){s.clock=0;}
  else if(hero.z>=-7&&hero.z<-2&&s.permit){s.clock+=dt;if(s.clock>=12){Polity23::change(faction(s.to),-1);clearRaid(faction(s.to));}}
  else s.clock=0;
 }
 // Road checkpoints are independent of the story timer, including on the source map.
 if((Road::elapsedSave+=dt)>7){Road::elapsedSave=0;checkpoint();}
}
}
