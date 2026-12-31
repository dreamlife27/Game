extern bool examine;
namespace Grove {
float detection(int i){
 float base=i<originalSites?10.2f:shade(i)?12.5f:9.4f;
 if(i>=8)base+=Kit::run*2.4f+(Polity23::s.power[Polity23::Primus]>90?1.3f:0.f);
 return base-(trained(QUIET)?2.4f:0)-(Kit::coat()==4?2:0);
}
void crossBorder(){
 if(inFight()||page||!journal||zone!=3||story.path<0)return;
 if(Border74::active()){journal=false;cursorMode();message("Önce sınır yolculuğunu tamamla.");return;}
 if(Border74::enabled()&&Border74::forest(!ex.fields))return;
 journal=false;cursorMode();clean();
 if(ex.fields){ex.marketAt=hero;ex.marketView=yaw;}
 else {ex.forestAt=hero;ex.forestView=yaw;}
 ex.fields=1-ex.fields;loadedZone=-1;layout();
 V dest=ex.fields?ex.marketAt:ex.forestAt;
 if(!pass(dest))dest=ex.fields?port[0]+Z*7:camps[w.last]+Z*3.4f;
 positionAt(dest);
 yaw=bodyAngle=ex.fields?ex.marketView:ex.forestView;camera();
 current=ex.fields?-1:campAt(hero);autoTime=0;
 chosen=ex.fields?ex.selected:w.waypoint;
 message(ex.fields?"Vapora Fields   /   E    Kervancı ile konuş":"Vardün   /   Kadim Orman",3);
 checkpoint();
}
int payment(int id){return 24+int(dist(port[id],port[nextPort[id]])*.07f)+trained(NEGOTIATE)*5;}
Speech talk(){
 static char titleLine[168],line[420],a[154],b[154],d[160];
 switch(page){
 case 69:return Living::speech();
 case 68:{
  int j=talker/2;
  static const char*reply[3][4]={
   {"Luxora'dan tek bir kuş bile gelmedi. İsimleri hâlâ okuyorlarmış.","Kızım bu sabah tapınakta ilk kez gerçek adını söyledi. Kayıtları açan senmişsin.","İsimler gizli. Primus şimdilik kapımızı çalmıyor.","Primus bizim de adımızı istedi. Haberi getiren elçi başını kaldıramadı."},
   {"Kapsüllerin uğultusu karşı yamaçtan hâlâ duyuluyor.","Uyananlar bizimle tarla sürdü. Biri gün batımında ağlamaya başladı. İlk kez görüyormuş.","Dere kıyısını boşalttık. Vapora'ya gidenler bu gece burada kalacak.","Onları tekrar yatırdılar. Sabah gözlerini açtıklarında bugünü hatırlamayacaklar."},
   {"Kai'nin gemileri açıkta bekliyor. Limandan haber yok.","Vapora'da eski bayrağı yeniden astılar. Bu defa ipi kimse kesmedi.","Limanı nöbetçiler tutuyor. Kai hâlâ teknesinde uyuyor.","Meclis dağıldı. Şimdi bütün tüccarlar kendi geçiş vergisini istiyor."}};
  snprintf(line,sizeof(line),"%s %s",j==0?(story.ritual?"Son sabah toprağa birlikte bakmıştık. Dön, demiştim. Döndün.":"Sana dön dedim. O gün acele etmiştin. Bu defa otur. "):"",reply[j][Road::pact.votes[j]]);
  return {faces[talker],names[talker],line,"Dinle.   /   Obanın tanıklığını al."};
 }
 case 67:{
  int i=talker;
  snprintf(titleLine,sizeof(titleLine),"%s    /    %s",carrier[i],portName[i]);
  if(ex.cargo>=0){
   int from=ex.cargo,dest=nextPort[from];bool here=i==dest;
   snprintf(line,sizeof(line),"%s için %s yükünü bekliyorlar. %s",portName[dest],freight[from],here?"Sandığın mührü sağlam. Yol payını saydım.":"Sana yolu işaretleyeyim. Yükün asıl sahibine ulaşmalı.");
   snprintf(a,sizeof(a),here?"Yükü teslim et.    +%d VK, 2 GXP":"Teslim noktasını işaretle.",std::min(payment(from),Relic::s.town[Society::townID(true,i)].treasury));
  }else{
   snprintf(line,sizeof(line),"Gerçek depo stoklarını ve açık ticaret hatlarını inceleyelim. Mühürlü yükler yerel kasadan ödenir.");
   snprintf(a,sizeof(a),"Kervan ve şifa defterini aç");
  }
  snprintf(b,sizeof(b),"Yerel pazarı aç. / %d VK",g.vk);
  return {-1,titleLine,line,a,b,"Yola dön."};
 }
 case 60:return {-1,"Vardün   /   Kadim Orman","Üç oba aynı kökü paylaşır. Batıda rahiplerin taşları, doğuda Kara Duvar'ın yarıkları var. Bir yol seç. J ile haritayı aç. Oba ateşinde dinlenebilir ve yolculuk edebilirsin.","Norm   /   Dalga, savurma ve alan gücü","Künbit   /   Mühürler ve sersemletme","Omnis   /   Tarama ve röleler"};
 case 61:{
  int i=talker,j=jobs[i];auto c=crafts[j];
  snprintf(titleLine,sizeof(titleLine),"%s   /   %s",names[i],c.job);
  snprintf(a,sizeof(a),"%s",rpg.courses[j]?"Birlikte çalış.   /   Üretim ekranı":"Çırak ol.   /   İlk ders ücretsiz");
  snprintf(b,sizeof(b),"%s",rpg.orders>>j&1?(w.favors>>i&1?"Destek kullanıldı. Yol tarifi al.":"Sipariş tamam.   /   Devriyeyi oyalamasını iste."):rpg.bag[j]?"Ürünü teslim et.   /   Ücret ve deneyim":"Tarifi ve siparişi incele.");
  snprintf(d,sizeof(d),"%s",w.gift>>i&1?"Yolumu işaretle.":"Oba payını al ve yolumu işaretle.");
  return {i==5?4:faces[i],titleLine,elders[i],a,b,d};
 }
 case 66:{
  int i=talker;
  snprintf(titleLine,sizeof(titleLine),"%s   /   %s",names[i],site[sentry[i]]);
  snprintf(a,sizeof(a),"İkna   %d / 6     %s",persuade(),persuade()>=6?"Oba için yardım et.":"Daha fazla ikna gerekiyor.");
  snprintf(b,sizeof(b),"Malzeme masrafını öde.   /   12 VK     (Sende %d VK)",g.vk);
  snprintf(line,sizeof(line),"%s Bu bölgede 50 saniye kazanırsın. Bir kez yardım edebilirim.",diversion[i]);
  return {i==5?4:faces[i],titleLine,line,a,b,"Sonra dönerim."};
 }
 case 62:{
  int i=talker;snprintf(titleLine,sizeof(titleLine),"%s   /   Ocak",campName[i]);
  snprintf(a,sizeof(a),"%s    /    %s",campName[(i+1)%3],"Yolunu işaretle");
  snprintf(b,sizeof(b),"%s    /    %s",campName[(i+2)%3],"Yolunu işaretle");
  return {-1,titleLine,"Ateş güvende. Dinlenmek yaralarını sarar ve şifa otlarını tazeler. Diğer obaların yolunu haritada işaretle ve yürüyerek ulaş.","Dinlen.   /   30 saniye geçsin",a,b};
 }
 case 63:{
  int i=talker;return {-1,beast[i],animalLore[i],w.bonds>>i&1?boons[i]:i==0?"Avucunu açık tut.   /   Sürü bağı":i==1?"Teli çıkar.   /   Özgür koşu":"Tüyü al.   /   Tengri'nin Gözü","Uzaklaş."};
 }
 case 64:{
  snprintf(line,sizeof(line),"Üç canın sesi    %d / 3     Oba ateşleri    %d / 3     Ustalar    %d / 6     Susturulan tehditler    %d / 4",bits(w.bonds),bits(w.visited),bits(w.met),bits(w.wards));
  return {-1,"Ulu Kök   /   Gölgeli Söz",line,w.ritual?"Kök seni hatırlıyor.":w.bonds==7?"Üç sesi birleştir.   /   +60 VK ve 2 seviye":"Eksik bir canın izini göster.","Bir tehlike bölgesini işaretle.","Ormana dön."};
 }
 case 65:if(Road::s.step==Road::SORTIE&&Road::pact.battle==1)return {-1,"Kuzey hattı","Oba nöbetçileri seni yarıktan çekti. Mataranı doldurup geri verdiler.","Yarığın önünde uyan."};return {-1,"Kırık yankı","Oba nöbetçileri seni geri getirdi. Öğrendiğin beceriler ve eşyaların sende. Devriyeler bulundukları bölgeyi korumayı sürdürüyor.","Son obanın ateşinde uyan."};
 default:return {-1,"Vardün","Ormanın sesi.","Dön."};
 }
}
void clean(){
 clearSequence105();
 Age84::finishFight();
 Defense22::clear();
 encounter=-1;leash=0;story.stage=5;story.phase=0;
 foes[0]=foes[1]=Foe{};skill=Effects{};fight=Trial{};plus=CombatPlus{};
 tact=tracking=connecting=false;signal=stamina=100;guardBuff=0;
 swing=castTimer=hitTimer=evade=slowFx=redHit=attackCD=dashCD=faceLock=actionCount=0;Motion26::reset();
}
void begin(bool resume){
 zone=3;layout();openPage(0);book=journal=help=examine=false;
 if(!resume){
  story=Memory{};w=Record{};frontier=Frontier{};story.origin=0;story.ritual=1;
  g.level=8;g.gxp=28;g.vk=60;g.bp=16;for(auto &x:g.yp)x=36;
  w.life=hpMax();
 }
 clean();current=field()?-1:w.last;autoTime=0;chosen=field()?ex.selected:w.waypoint;
 if(!pass(w.location))w.location=field()?port[0]+Z*7:camps[w.last]+Z*3.4f;
 positionAt(w.location);yaw=bodyAngle=w.view;pitch=-.139f;camera();hp=lim(w.life,1,hpMax());potions=w.stock;
 if(story.path<0)openPage(60);
 else message("J   Orman haritası     /     E   Etkileşim     /     U   Karakter     O   Meslekler",4.5);
}
void use(int k){
 if(k>=500){Artisan::gather(k-500);return;}
 if(k>=200){Living::open(k);return;}
 if(k<0){message("J   /   Haritada bir hedef seç.");return;}
 if(k>=100&&k<100+extraCount){
  int i=k-100+originalSites;
  if(active(i)||quieted(i))return;
  if(rpg.material[3]<1){message("Yankıyı susturmak için 1 Yankı gerekiyor.");return;}
  rpg.material[3]--;Spirit85::deed(2,i);quieted(i)=1;nextTime(i)=mx(w.seconds,nextTime(i))+45;emerged(i)=-1;
  Audio::event(3);message("Yankı kesildi. Yeni dalga 45 sn gecikecek.");checkpoint();return;
 }
 if(k==90){openPage(76);return;}
 if(k>=50){
  int n=k-50;
  if(!(ex.seen>>(n+6)&1)){
   ex.seen|=1<<(n+6);rpg.material[3]+=2;g.vk+=6;
   Audio::event(1);checkpoint();message("Taşın yankısı    /    +6 VK    +2 Yankı",3);
  }else message("Yol taşı sessiz. Bu yankıyı daha önce okudun.");
  return;
 }
 if(k>=40){talker=k-40;ex.seen|=1<<talker;openPage(67);return;}
 if(k<6){
  talker=k;if(!(w.met>>k&1)){w.met|=1<<k;g.gxp+=2;if(w.met==63)earn(25,1,8,5);checkpoint();}
  if(Road::s.step==Road::CODA&&!(Road::pact.returning>>(k/2)&1))openPage(68);
  else openPage(61);
 }else if(k<9){talker=k-6;openPage(62);}
 else if(k<12){talker=k-9;openPage(63);}
 else if(k==12)openPage(64);
 else if(k<17){
  int i=k-13;
  if(w.silenced[i]){message("Bu taş zaten susturuldu.");return;}
  if(rpg.material[3]<1){message("Taşı susturmak için 1 Yankı gerekiyor.");return;}
  rpg.material[3]--;Spirit85::deed(2,i);w.silenced[i]=1;w.next[i]+=45;w.emergence[i]=w.next[i];Audio::event(3);
  message("Yankı kesildi. Düşmanlar 45 sn gecikecek.");checkpoint();
 }else{
  int i=k-20,n=i%4;int qty=2+trained(LOOT)+2*(n==0&&trained(BOTANY));
  rpg.material[n]+=qty;Spirit85::deed(1,i);w.regrow[i]=w.seconds+78;
  char s[120];snprintf(s,sizeof(s),"%s   +%d     /     O   Üretim",parts[n],qty);message(s);Audio::event(1);checkpoint();
 }
}
void mark(int i){
 if(field()){ex.selected=chosen=i;message(portName[i]);return;}
 w.waypoint=chosen=i;char s[142];snprintf(s,sizeof(s),"İşaretlendi    /    %s",title(i));message(s);
}
void resolve(int code,int a){
 if(code==69){Living::resolve(a);return;}
 int i=talker;
 if(code==68){
  int &mask=Road::pact.returning;
  if(!(mask>>(i/2)&1)){
   mask|=1<<(i/2);g.gxp+=3;
   if(mask==7){g.vk+=40;g.bp+=2;Audio::event(3);message("Dön   /   Üç oba tanıklık etti.    +40 VK    +2 BP",5);}
   else{int dest=0;while(mask>>dest&1)dest++;mark(dest);message("Tanıklık alındı.   /   Sonraki obayı haritada işaretledim.",4);}
  }
 }
 if(code==67){
  if(!a){
   if(ex.cargo<0){World76::open();return;}
   else if(nextPort[ex.cargo]==i){
    int t=Society::townID(true,i),from=Society::townID(true,ex.cargo),m=ex.cargo%4;
    int pay=std::min(payment(ex.cargo),Relic::s.town[t].treasury);
    if(!Polity23::routeAllowed(from,t)||!Polity23::tradeAllowed(t)||Society::s.town[t].stock[m]+3>30||pay<=0){message("Eski yük için açık hat, boş depo ve kasa gerekir.",4);return;}
    Relic::s.town[t].treasury-=pay;g.vk+=pay;g.gxp+=2;ex.delivered++;Society::addStock(t,m,3);Society::reputation(t,1);ex.cargo=-1;
    char s[128];snprintf(s,sizeof(s),"Mühür teslim edildi    /    +%d VK    +2 GXP",pay);message(s);Audio::event(3);
   }else mark(nextPort[ex.cargo]);
  }
  if(a==1){
   Living::marketTown=Society::townID(true,i);Living::talkID=-1;Living::go(3);return;
  }
 }
 if(code==60){story.path=a;message("Güney Vardün    /    E   Konuş     J   Harita     F4   Kartal bakışı",5);}
 if(code==61){
  int j=jobs[i];
  if(!a){
   bool free=!(rpg.courses[j]&1);rpg.courses[j]|=1;folio.profession=j;folio.step=0;folioMode(2);
   lifeInfo(free?"İlk ders tamam. Space ile üret.":"Ustanın tezgâhı. Space ile üret.",true);
  }else if(a==1&&!(rpg.orders>>j&1)){
   if(rpg.bag[j]){submitOrder(j);message(folio.note);}
   else{folio.profession=j;folio.step=0;folioMode(2);lifeInfo("Önce üret. Teslim için T kullan veya ustaya getir.",true);}
  }else if(a==1&&!(w.favors>>i&1)){
   openPage(66);
  }else{
   int picks[]={3,6,4,7,9,10};mark(picks[i]);
   if(a==2&&!(w.gift>>i&1)){auto c=crafts[j];rpg.material[c.a]+=3;rpg.material[c.b]+=2;w.gift|=1<<i;
    char t[128];snprintf(t,sizeof(t),"Oba payı   /   3 %s, 2 %s     /     Hedef   %s",parts[c.a],parts[c.b],title(w.waypoint));message(t,4);}
  }
 }
 if(code==66&&a!=2&&!(w.favors>>i&1)){
  if(a==0&&persuade()<6){message("U   /   Hitabet dalından Söz Sanatı ve İkna öğren.",4);return;}
  if(a==1&&g.vk<12){message("Destek için 12 VK gerekiyor.");return;}
  if(a==1)g.vk-=12;
  int k=sentry[i];w.favors|=1<<i;
  w.next[k]=w.emergence[k]=mx(w.seconds,w.next[k])+50;
  w.waypoint=chosen=k+6;
  char note[152];snprintf(note,sizeof(note),"%s    /    %s devriyeyi oyaladı.  +50 sn",site[k],names[i]);message(note,4);Audio::event(3);
 }
 if(code==62){
  int dest=(i+a)%3;
  if(!a){World76::rest();w.seconds+=30;Society::advance(w.seconds);Artisan::advance(w.seconds);hp=hpMax();potions=3+trained(BOTANY);message("Dinlendin. Canın ve şifa otların tazelendi.");}
  else if(w.visited>>dest&1){mark(dest);}
  else mark(dest);
 }
 if(code==63&&!a){
  if(!(w.bonds>>i&1)){w.bonds|=1<<i;earn(20+i,1,5,4);g.vk+=14;Audio::event(3);}
  message(boons[i],4);if(w.bonds==7)w.waypoint=10;
 }
 if(code==64){
  if(!a){
   if(w.bonds!=7){for(int j=0;j<3;j++)if(!(w.bonds>>j&1)){mark(j+3);break;}}
   else if(!w.ritual){w.ritual=1;flash=.35;earn(23,2,12,7);g.vk+=60;Audio::event(8);message("Gölgeli Söz tamamlandı.   +60 VK   /   +2 seviye",4);}
   else message("Ulu Kök üç canın sesini taşıyor.");
  }
  if(a==1){int j=0;while(j<4&&(w.wards>>j&1))j++;mark(6+j%4);}
 }
 if(code==65&&Road::s.step==Road::SORTIE&&Road::pact.battle==1){clean();positionAt({179,0,-80});yaw=bodyAngle=PI*.5;camera();hp=hpMax();potions=3;message("Kuzey hattına döndün.   /   Geri çekilmek için J ve F.");}
 else if(code==65){clean();positionAt(camps[w.last]+Z*3.4f);hp=hpMax();potions=2+trained(BOTANY);w.seconds+=12;Society::advance(w.seconds);Artisan::advance(w.seconds);message("Ocakta uyandın.");}
 checkpoint();
}
void engage(int i){
 Stealth77::start(i);Defense22::clear();
 encounter=i;story.stage=6;phaseStart=story;leash=0;
 attackCD=evade=iFrames=swing=comboTime=castTimer=hitTimer=faceLock=waitAction=0;combo=actionCount=0;
 charge=88;guardBuff=(w.bonds&1?18:0)+(w.ritual?12:0);signal=stamina=100;
 skill=Effects{};fight=Trial{};int before=potions;freshPlus();potions=before;
 for(int j=0;j<2;j++){
  V p=Stealth77::point(i,j);float life=shade(i)?(j?120:166):(j?94:127);
  if(i>=originalSites)life*=shade(i)?1.f:.82f;
  foes[j]={p,{},life*Stealth77::fraction(i,j),life,1.55f+j*.42f,0,0,0,0,0,turnTo(hero-p),0};
 }
 message(!shade(i)?"Veri Rahipleri   /   Altın atış çizgisinden kaç.":"Kara Duvar   /   Mor halka kapanmadan dışarı çık.",2.65);
}
void leave(int outcome){
 int i=encounter;Stealth77::finish(i,outcome);clean();
 Kit::burst=0;
 if(outcome==1){
  bool original=i<originalSites;
  int n=original?(shade(i)?23:18):(shade(i)?16:12);
  w.kills+=2;if(original)w.wards|=1<<i;
  clearCount(i)++;Spirit85::deed(shade(i)?3:0,i);quieted(i)=0;
  nextTime(i)=w.seconds+timeouts[i];emerged(i)=original?nextTime(i):-1;
  g.vk+=n;g.gxp+=original?5:3;g.yp[route()]+=original?4:2;
  rpg.material[shade(i)?3:1]+= (original?3:1)+trained(LOOT);rpg.material[2]+=original?2:1;
  int plan=Artisan::loot(i,shade(i),clearCount(i));
  if(original&&clearCount(i)==1)earn(26+i,1,3,3);
  char s[155];snprintf(s,sizeof(s),"%s temizlendi    /    +%d VK     /     Sonraki dalga %d sn",site[i],n,timeouts[i]);
  if(plan>=0){snprintf(s,sizeof(s),"Nadir plan: %s / Ganimet toplandı",Artisan::recipes[plan].name);}message(s,3.65);Audio::event(3);
  if(i==2&&Road::s.step==Road::SORTIE&&Road::pact.battle==1)Road::breachWon();
 }else message("Takip kesildi. Nöbetçiler bölgelerine döndü.");
 checkpoint();
}
void pulse(float dt){
 if(field()){
  w.seconds+=dt;Society::advance(w.seconds);Artisan::advance(w.seconds);
  for(int i=0;i<6;i++)if(dist(hero,port[i])<10)ex.seen|=1<<i;
  if((autoTime+=dt)>=7){autoTime=0;checkpoint();}return;
 }
 float prev=w.seconds;w.seconds+=dt;Society::advance(w.seconds);Artisan::advance(w.seconds);
 int c=campAt(hero);
 if(c>=0&&c!=current){
  if(encounter>=0)leave(0);
  w.last=c;if(!(w.visited>>c&1)){w.visited|=1<<c;g.vk+=10;if(w.visited==7)earn(24,1,8,4);message(campName[c],3.2);checkpoint();}
 }
 current=c;
 // Keep the scripted AHG-10 duel at the original north rift isolated.
 bool scripted=Road::s.step==Road::SORTIE&&Road::pact.battle==1;
 for(int i=0;i<threatCount;i++){
  if(scripted&&i!=2)continue;
  float d=dist(hero,lair[i]);
  if(i>=originalSites){
   // A fresh/re-armed site waits for exploration. No wave materializes beside the hero.
   float watch=i>=8?42.f:31.f;
   if(d<watch&&c<0&&dormant(i)){
    nextTime(i)=w.seconds+(shade(i)?3.8f:3.0f)+.2f*(i%3);
    message(shade(i)?"Kara Duvar titriyor. Yarık açılmak üzere.":"Patikada mühürler çınlıyor. Devriye geliyor.",2.8);
   }
   if(emerged(i)<0&&nextTime(i)>=0&&w.seconds>=nextTime(i)&&d<watch&&c<0){
    if(dist(hero,portal(i))<4.8f){nextTime(i)=w.seconds+1.2f;continue;}
    emerged(i)=w.seconds;Audio::event(8);
   }
  }
  if(prev<nextTime(i)-4&&w.seconds>=nextTime(i)-4&&d<21)
   message(shade(i)?"Kara Duvar çatlıyor. Yarık açılacak.":"Taşlar çınlıyor. Rahipler yaklaşıyor.",2.8);
  if(i<originalSites&&prev<nextTime(i)&&active(i)&&d<20)Audio::event(8);
 }
 int detection77=Stealth77::tick(dt);
 if(encounter>=0){
  if(Stealth77::combatLost(dt)||dist(hero,lair[encounter])>(encounter<originalSites?16.f:19.f)||c>=0)leave(0);
 }else if(c<0){
  if(Stealth77::enabled()&&!scripted){if(detection77>=0)engage(detection77);}
  else {int best=-1;float nearest=1000;
  for(int i=0;i<threatCount;i++){
   if(scripted&&i!=2)continue;
   if(!active(i)||w.seconds-emerged(i)<(i<originalSites?.64f:2.2f))continue;
   float d=i<originalSites?dist(hero,lair[i]):mn(dist(hero,patrol(i,0)),dist(hero,patrol(i,1)));
   float range=detection(i);if(!scripted&&Polity23::crouch)range*=.58f;
   if(d<range&&d<nearest){nearest=d;best=i;}
  }
  if(best>=0)engage(best);}
 }
 if((autoTime+=dt)>=7&&!inFight()){autoTime=0;checkpoint();}
}
}
