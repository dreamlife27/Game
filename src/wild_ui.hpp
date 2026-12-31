// J opens a top-down view sampled from the actual world, with twelve destinations.
int forestHit(int x,int y){
 int sx,sy;SDL_GetWindowSize(win,&sx,&sy);if(sx<1||sy<1)return -1;
 float u=x*w/sx-(w-1000)*.5f,v=y*h/sy-(h-720)*.5f;
 if(u>=601&&u<960&&v>=124&&v<(Grove::field()?310:496))return int((v-124)/31);
 int best=-1;float closest=400;
 for(int i=0;i<(Grove::field()?6:Grove::mapCount);i++){
  V p=Grove::field()?Grove::port[i]:Grove::goal(i);float dx=u-306-p.x*1.27f,dy=v-367-p.z*1.27f;
  float d=dx*dx+dy*dy;
  if(d<=closest&&d<=(i>=12?110.f:400.f)){closest=d;best=i;}
 }
 for(int i=0;i<6;i++)if(Living::eventActive(i)){
  V p=Living::eventPos(i);float dx=u-306-p.x*1.27f,dy=v-367-p.z*1.27f,d=dx*dx+dy*dy;
  if(d<81&&d<closest){closest=d;best=100+i;}
 }
 return best;
}
void forestMap(){
 bool field=Grove::field();auto &ex=Grove::ex;
 auto &r=Grove::w;float a=(w-1000)*.5,b=(h-720)*.5;
 rect(0,0,w,h,{.007,.019,.027},.86);char buf[200];
 rect(a+11,b+18,978,683,ink,.967);rect(a+11,b+18,978,2,accent);
 text(a+39,b+64,field?"VAPORA":"VARDÜN",33,ivory,0,0,2);
 text(a+191,b+62,field?"KERVAN YOLU    /    400 x 400 m":"KADİM ORMAN    /    400 x 400 m",14,accent,2,0,1.48);
 snprintf(buf,sizeof(buf),"SV %d    /    %d VK     /     %s",g.level,g.vk,paths[route()]);text(a+956,b+61,buf,16,green,2,2);
 float x=a+306,y=b+367,k=1.27;
 auto Xmap=[&](V p){return x+k*p.x;};auto Ymap=[&](V p){return y+k*p.z;};
 rect(a+34,b+92,544,549,{.061,.139,.138});
 for(int i=0;i<10;i++){
  rect(a+34+i*54,b+92,1,549,green,.072);rect(a+34,b+92+i*54,544,1,green,.072);
 }
 for(int i=0;i<Grove::count;i++){
  auto &o=Grove::objects[i];V p=o.p;
  if(fabsf(p.z)>199||fabsf(p.x)>199)continue;
  if(o.type==0){diamond(Xmap(p),Ymap(p),1.7+o.r*2,{.069,.213,.186},.72);diamond(Xmap(p),Ymap(p)-1,1.4,{.122,.274,.215},.88);}
  if(o.type==1)diamond(Xmap(p),Ymap(p),o.r*1.52,muted,.16);
 }
 for(int j=0;j<int((field?sizeof(Grove::silk):sizeof(Grove::road))/sizeof(Grove::Lane));j++){
  auto lane=field?Grove::silk[j]:Grove::road[j];
  fiber(Xmap(lane.a),Ymap(lane.a),Xmap(lane.b),Ymap(lane.b),1.9,{.51,.45,.29},.53);
  fiber(Xmap(lane.a),Ymap(lane.a),Xmap(lane.b),Ymap(lane.b),.68,{1,.77,.47},.49);
 }
 if(!field){
 for(int i=-200;i<200;i+=2){
  float p=x+k*Grove::river(i),q=x+k*Grove::river(i+2);
  fiber(p,y+i*k,q,y+(i+2)*k,5.7,{.087,.29,.331},1);
  fiber(p,y+i*k,q,y+(i+2)*k,1,green,.46);
 }
 for(int s:{-1,1}){
  float p=x+k*Grove::river(s*80),q=y+s*80*k;rect(p-10,q-4,20,8,{.353,.228,.112});
  for(int i=-5;i<6;i++)rect(p+i*1.76,q-4,1,8,accent,.67);
 }
 for(int i=0;i<42;i++)rect(x+201*k,y-254+i*12.16,7,9,{.135,.62,.87},.74);
 // Extra sites use compact selectable map dots; original destination list stays intact.
 for(int j=Grove::originalSites;j<Grove::threatCount;j++){
  V p=Grove::lair[j];float u=Xmap(p),v=Ymap(p);
  V col=Grove::shade(j)?V{.83,.55,1}:V{1,.55,.29};
  bool active=Grove::active(j),sleep=Grove::dormant(j);
  circ(u,v,7.5f,1.15f,col,sleep?.38f:.87f);
  diamond(u,v,active?5:3,col,active?1:sleep?.32f:.73f);
  int index=12+j-Grove::originalSites;
  if(index==Grove::chosen||index==r.waypoint)circ(u,v,12,1.8,ivory,.96f);
  
 }
 for(int i=0;i<6;i++)diamond(Xmap(Grove::obelisk[i]),Ymap(Grove::obelisk[i]),4,(ex.seen>>(i+6)&1)?muted:accent);
 for(int i=0;i<16;i++)if(r.regrow[i]<=r.seconds&&(trained(TRACKER)||r.bonds&4))diamond(Xmap(Grove::caches[i]),Ymap(Grove::caches[i]),3,green);
 }else{
  for(int i=-38;i<=38;i++){
   float t=sqrtf(38*38-i*i);
   rect(Xmap(Grove::lake)-t,Ymap(Grove::lake)+i,2*t,1.3,{.08,.32,.39});
  }
  text(Xmap(Grove::lake),Ymap(Grove::lake)+4,"GÖL",13,ivory,2,1);
 }
 rect(a+48,b+628,63.5,2,ivory);text(a+118,b+634,"50 m",13,ivory,2);
 text(a+550,b+118,"K",17,ivory,2,1);diamond(a+550,b+132,5,accent);
 const V purple={.847,.609,1};
 for(int i=0;i<(Grove::field()?6:12);i++){
  V p=Grove::field()?Grove::port[i]:Grove::goal(i);float u=Xmap(p),v=Ymap(p);
  V col=field?((ex.seen>>i&1)?green:accent):i<3?accent:i<6?green:i<8?V{1,.452,.236}:i<10?purple:V{.87,.47,.13};
  if(i>=6&&i<10)circ(u,v,13,1.2,col,.57);
  if(i==Grove::chosen)circ(u,v,18,1.86,ivory,.95);
  else if(i==(field?ex.selected:r.waypoint))circ(u,v,16,1,accent,.9);
  diamond(u,v,13,ink);diamond(u,v,10,col);
  if(i<3){rect(u-6,v-2,12,8,ink);rect(u-1,v+1,3,6,accent);}
  else if(i<6)diamond(u,v,4,ink);
  else if(i<10){fiber(u-4,v-4,u+4,v+4,1.26,ink);fiber(u+4,v-4,u-4,v+4,1.26,ink);}
  float sl=length((field?Grove::portName[i]:Grove::title(i)),2,13,0);
  u=lim(u,a+42+sl*.5,a+563-sl*.5);v+=i==10||i==4||(!field&&i==8)?-22:23;
  rect(u-sl*.5-6,v-14,sl+12,20,ink,.92);text(u,v+1,(field?Grove::portName[i]:Grove::title(i)),13,col,2,1);
 }
 // Zanaat kaynakları: only mapped if known tracker is trained or close.
 Artisan::ensureNodes();for(int j=0;j<Artisan::nodes;j++)if(Artisan::ready(j)&&(trained(TRACKER)||dxz(hero,Artisan::nodePos[j])<35)){V q=Artisan::nodePos[j];diamond(Xmap(q),Ymap(q),2.8f,V{.74,.95,.43},.92f);}
 // Cyan living-world pips mark inhabited roads, amber squares mark weapon workshops.
 Living::ensure();
 for(int j=0;j<int(Living::people.size());j++){auto a=Living::sample(j,r.seconds);rect(Xmap(a.p)-1.2f,Ymap(a.p)-1.2f,2.4f,2.4f,green,.82);}
 for(int j=0;j<Living::settlements();j++){V q=Living::bench(j);float u=Xmap(q)+10,v=Ymap(q)-9;rect(u-3,v-3,7,7,ink);rect(u-2,v-2,5,5,accent);}
 int tracked=Society::s.tracked[field?1:0];
 for(int j=0;j<6;j++)if(Living::eventActive(j)){
  V q=Living::eventPos(j);float u=Xmap(q),v=Ymap(q);V col=Living::eventColor(j)*.39f;
  diamond(u,v,8,ink);diamond(u,v,5,col);circ(u,v,10,1.3,col,.84f);
  if(tracked==j)circ(u,v,14,1.9,white,1);
 }
 if(Realm86::enabled()&&!field&&story.path>=0){V p=Realm86::gate();diamond(Xmap(p),Ymap(p),7,accent);text(Xmap(p)+10,Ymap(p)-9,"Ruh eşiği",12,accent,2);}
 V lifeTarget;if(Life75::marker(lifeTarget)||World76::marker(lifeTarget)||Age84::marker(lifeTarget)||Spirit85::marker(lifeTarget)){float u=Xmap(lifeTarget),v=Ymap(lifeTarget);diamond(u,v,8,accent);circ(u,v,13,1.5,white,1);}
 float hx=Xmap(hero),hy=Ymap(hero);
 circ(hx,hy,10.8f,2,ivory,.97);
 circ(hx,hy,9,2,ink,1);diamond(hx,hy,7,white);
 fiber(hx,hy,hx+16*sinf(yaw),hy-16*cosf(yaw),2,white);
 text(a+605,b+111,"HEDEF SEÇ",17,ivory,0,0,1.64);
 text(a+952,b+111,"MESAFE",13,muted,2,2,1);
 for(int i=0;i<(Grove::field()?6:12);i++){
  float v=b+124+31*i;bool on=i==Grove::chosen;
  if(on){rect(a+601,v,359,29,{.129,.267,.237});rect(a+601,v,3,29,green);}
  bool done=field?(ex.seen>>i&1):i<3?r.visited>>i&1:i<6?r.bonds>>(i-3)&1:i<10?r.wards>>(i-6)&1:i==11?Road::data.read:r.ritual;
  diamond(a+619,v+14,5,done?green:muted);if(!done)diamond(a+619,v+14,3,ink);
  text(a+633,v+20,(field?Grove::portName[i]:Grove::title(i)),15,on?white:ivory,2);
  const char* status=field?(ex.cargo>=0&&Grove::nextPort[ex.cargo]==i?"Teslim":Grove::carrier[i]):i<3?(done?"Görüldü":"Oba"):i<6?(done?"Bağ kuruldu":"Kadim can"):i==11?"Yarık":i==10?(done?"Tamamlandı":"Ritüel"):i<8?"Rahip":"Duvar";
  if(i>=6&&i<10){
   if(!Grove::active(i-6))snprintf(buf,sizeof(buf),"%d sn",int(ceilf(Grove::left(i-6))));
   else snprintf(buf,sizeof(buf),"%s  /  Etkin",status);
   status=buf;
  }
  text(a+891,v+20,status,13,i>=6&&i<10&&Grove::active(i-6)?accent:muted,1,2);
  snprintf(buf,sizeof(buf),"%.0f m",Grove::dist(hero,field?Grove::port[i]:Grove::goal(i)));text(a+950,v+20,buf,14,green,2,2);
 }
 if(field){
  text(a+605,b+371,"KERVAN DEFTERİ",17,accent,2);
  snprintf(buf,sizeof(buf),"Durak   %d / 6       Teslim   %d",Grove::bits(ex.seen&63),ex.delivered);
  text(a+605,b+410,buf,16,ivory,2);
  if(ex.cargo>=0)snprintf(buf,sizeof(buf),"%s   /   %s yönüne götür. Ödeme %d VK.",Grove::freight[ex.cargo],Grove::portName[Grove::nextPort[ex.cargo]],Grove::payment(ex.cargo));
  else snprintf(buf,sizeof(buf),"Bir kervancıya yaklaş. E ile yük al. Yola çıkmadan önce teslim ücretini görebilirsin.");
  wrap(a+605,b+456,buf,16,337,green);
  auto &t=Society::s.town[Society::townID(true,Grove::chosen)];
  snprintf(buf,sizeof(buf),"İtibar %+d / Üretilen %d / Gelen yük %d",t.rep,t.produced,t.received);text(a+605,b+548,buf,15,green,2);
  snprintf(buf,sizeof(buf),"Lif %d | Hurda %d | Hücre %d | Yankı %d",t.stock[0],t.stock[1],t.stock[2],t.stock[3]);text(a+605,b+575,buf,14,ivory,2);
  wrap(a+605,b+611,"Daireli elmas: yol olayı. Sarı kare: atölye. Açık yeşil: kaynak.",14,333,muted);
  text(a+38,b+676,"Oklar  Seç    Enter  İşaretle    N  Yakın olay    J  Kapat",15,ivory,2);
  text(a+956,b+676,"T    Vardün'e dön",15,green,2,2);
  return;
 }
 rect(a+603,b+501,354,1,muted,.36);
 snprintf(buf,sizeof(buf),"Üç Can   %d/3     Usta   %d/6     Zafer   %d",Grove::bits(r.bonds),Grove::bits(r.met),r.kills/2);
 text(a+605,b+525,buf,15,accent,2);
 int i=Grove::chosen;
 const char* hint[]={"Eren Kün ve Yalın   /   Ses Taşıyıcı ve Norm Gözlemcisi.","İlter ve Tülin   /   El Ustası ve Gölge Yürüyücü.","Ayça ve Batur   /   Şifa Veren ve Toprak Okuyucu."};
 const char* context=i==11?"Doğu yamacındaki mavi yarık. Yaklaş ve E ile dinle. F3 görüntü parazitini kapatır.":i<3?hint[i]:i<6?Grove::boons[i-3]:i<8?"Veri Rahipleri   /   Taş kemerdeki devriyeyi alt et veya sırt yolunu kullan.":i<10?"Kara Duvar   /   Doğu yarığında mor halkanın dışına kaç.":"Üç cana yaklaş. Her biriyle bağ kurduktan sonra burada buluş.";
 if(i>=12){
  int site=Grove::originalSites+i-12;
  snprintf(buf,sizeof(buf),"%s   /   %.0f m",Grove::title(i),Grove::dist(hero,Grove::goal(i)));
  text(a+605,b+552,buf,17,ivory,2);
  const char* state=Grove::active(site)?"Etkin devriye":Grove::dormant(site)?"Yaklaşınca uyanır":"Yeni dalga bekleniyor";
  snprintf(buf,sizeof(buf),"%s   /   %s",Grove::shade(site)?"Kara Duvar":"Veri Rahipleri",state);
  text(a+605,b+575,buf,14,green,2);
 }else if(i<3){
  auto &t=Society::s.town[i];snprintf(buf,sizeof(buf),"İtibar %+d / Üretilen %d / Gelen yük %d",t.rep,t.produced,t.received);text(a+605,b+552,buf,14,green,2);
  snprintf(buf,sizeof(buf),"Lif %d | Hurda %d | Hücre %d | Yankı %d",t.stock[0],t.stock[1],t.stock[2],t.stock[3]);text(a+605,b+575,buf,14,ivory,2);
 }else wrap(a+605,b+552,context,15,347,ivory);
 wrap(a+605,b+611,"Halkalı elmas: yol olayı. Turuncu: devriye. Mor: yarık. Sarı kare: atölye. Açık yeşil: kaynak.",14,347,muted);
 text(a+38,b+676,"Oklar Seç   Enter İşaretle   N Yakın olay   J Kapat   T Vapora",15,ivory,2);
 text(a+956,b+676,Road::s.step?"F    Hikâyeye geri dön":"F    Yol görevlerine başla",15,green,2,2);
}
void wildHUD(){
 if(lookout){
  rect(0,0,w,53,ink,.96);rect(0,h-53,w,53,ink,.96);
  text(37,34,"KARA DUVAR    /    DOĞU SINIRI",15,accent,2,0,1.9);
  text(w-37,34,Grove::campName[Grove::w.last],16,ivory,2,2);
  text(w*.5,h-21,"Gök Kartal     /     H   Arayüzü gizle       F4   Geri dön",15,ivory,2,1);
  return;
 }
 bool field=Grove::field();auto &ex=Grove::ex;
 auto &r=Grove::w;char buf[196];
 int i=field?ex.selected:r.waypoint,c=field?-1:Grove::campAt(hero),danger=-1;
 float near=19;
 if(!field)for(int j=0;j<Grove::threatCount;j++){
  if(Road::s.step==Road::SORTIE&&Road::pact.battle==1&&j!=2)continue;
  float d=Grove::dist(hero,Grove::lair[j]);
  if(d<near){near=d;danger=j;}
 }
 if(inFight()&&Grove::encounter>=0)danger=Grove::encounter;
 int event=Society::s.tracked[field?1:0];bool trackingEvent=event>=0&&Living::eventActive(event);
 V pt=trackingEvent?Living::eventPos(event):field?Grove::port[i]:Grove::goal(i);float d=Grove::dist(hero,pt);
 const char* targetName=trackingEvent?Living::eventName(event):field?Grove::portName[i]:Grove::title(i);
 V lifeTarget;bool trackingLife=Life75::marker(lifeTarget);if(trackingLife){pt=lifeTarget;d=dxz(hero,pt);targetName=Life75::targetLabel();}else if(World76::marker(lifeTarget)){trackingLife=true;pt=lifeTarget;d=dxz(hero,pt);targetName=World76::targetLabel();}else if(Age84::marker(lifeTarget)){trackingLife=true;pt=lifeTarget;d=dxz(hero,pt);targetName=Age84::targetLabel();}else if(Spirit85::marker(lifeTarget)){trackingLife=true;pt=lifeTarget;d=dxz(hero,pt);targetName=Spirit85::targetLabel();}
 float hour=Society::hour(r.seconds);int day=int((r.seconds+210.f)/720.f)+1;
 rect(23,23,289,74,ink,.894);rect(23,23,3,74,accent);
 snprintf(buf,sizeof(buf),"GÜN %d   %02d:%02d    %s",day,int(hour),int(fmodf(hour,1.f)*60),field?"VAPORA":"VARDÜN");text(42,49,buf,13,accent,2);
 text(42,80,field?"Kervan Yolu":c>=0?Grove::campName[c]:danger>=0?Grove::site[danger]:Grove::dist(hero,Grove::shrine)<9?"Ulu Kök":"Kadim Orman",24,ivory,0);
 if(!field&&!inFight()&&Road::s.step==Road::CODA){
  snprintf(buf,sizeof(buf),"Dön    /    Ustaları dinle    %d / 3",Grove::bits(Road::pact.returning));
  rect(23,103,289,34,ink,.9);text(42,125,buf,15,accent,2);
 }
 if(inFight())combatHUD();
 else{
  float u=w*.5;
  rect(u-147,24,294,55,ink,.79);rect(u-124,57,248,1,muted,.42);
  if(!trackingLife&&!trackingEvent&&!field&&i==11)d=Grove::dist(hero,{Grove::wallX,0,0});
  snprintf(buf,sizeof(buf),"%s    /    %.0f m",targetName,d);text(u,48,buf,15,ivory,2,1);
  float delta=turnTo(pt-hero)-yaw;delta=atan2f(sinf(delta),cosf(delta));
  diamond(u+121*lim(delta/1.48f,-1,1),58,7,accent);rect(u-1,62,2,9,white);
  if(Realm86::enabled()&&!field&&story.path>=0&&dxz(hero,Realm86::gate())<40)marker(Realm86::gate()+Y*2.7f,"Ruh eşiği / Kırık Hafıza",accent,false);
  if(trackingLife&&d<40)marker(pt+Y*1.6f,targetName,accent,true);
  if(!trackingLife&&!trackingEvent&&d>4&&d<22&&(field||i!=11)&&!(!field&&i>=3&&i<6&&d<12))marker(Grove::floor(pt)+Y*2.8,targetName,accent,false);
  if(field){
   for(int n=0;n<6;n++)if(Grove::dist(hero,Grove::port[n])<14)marker(Grove::floor(Grove::port[n])+Y*2.25,Grove::carrier[n],green,false);
   rect(w-271,23,248,74,ink,.87);text(w-251,50,World76::s.cargo.from>=0?"MÜHÜRLÜ YÜK":ex.cargo<0?"YÜK YOK":Grove::freight[ex.cargo],15,green,2);
   snprintf(buf,sizeof(buf),"%s    /    %d VK",World76::s.cargo.from>=0?Living::townName(World76::s.cargo.to):ex.cargo>=0?Grove::portName[Grove::nextPort[ex.cargo]]:"Kervancı bul",g.vk);
   text(w-251,78,buf,14,ivory,2);
  }else{
  for(int i=0;i<6;i++)if(Grove::dist(hero,Grove::obelisk[i])<20)marker(Grove::floor(Grove::obelisk[i])+Y*2.23,"Yol taşı",accent,false);
  if(c>=0){
   for(int k=2*c;k<=2*c+1;k++)marker(Grove::master(k)+Y*2.36,Grove::names[k],green,false);
   marker(Grove::fire(c)+Y*1.62,"Ocak",accent,false);
  }
  for(int j=0;j<3;j++)if(Grove::dist(hero,Grove::nest[j])<12)marker(Grove::beastPos(j)+Y*(j==2?4.6:2.47),Grove::beast[j],green,false);
  for(int j=0;j<16;j++)if(r.regrow[j]<=r.seconds&&Grove::dist(hero,Grove::caches[j])<(trained(TRACKER)||r.bonds&4?19:4.5f))marker(Grove::floor(Grove::caches[j])+Y*1.32,parts[j%4],green,false);
  if(wallLevel()>0){
   float f=wallLevel();rect(w-273,23,250,74,ink,.9);
   snprintf(buf,sizeof(buf),"KARA DUVAR     /    %.0f m",Grove::wallX-hero.x);
   text(w-252,49,buf,14,green,2,0,1.05);
   line(w-252,61,205,f,green);
   text(w-252,85,distortion?"F3    Paraziti kapat":"F3    Paraziti aç",13,ivory,2);
  }else{
  rect(w-255,23,232,74,ink,.87);text(w-234,50,"ÜÇ CANIN SESİ",14,green,2,0,1.25);
  snprintf(buf,sizeof(buf),"Bağ %d/3    Oba %d/3     %d VK",Grove::bits(r.bonds),Grove::bits(r.visited),g.vk);text(w-234,78,buf,14,ivory,2); }
  }
  Living::ensure();Artisan::ensureNodes();
  for(int j=0;j<Artisan::nodes;j++)if(Artisan::ready(j)&&dxz(hero,Artisan::nodePos[j])<(trained(TRACKER)?20.f:5.5f))marker(Artisan::nodePos[j]+Y*1.02f,Artisan::materialNames[Artisan::nodeType[j]],green,false);
  for(int j=0;j<6;j++)if(Living::eventActive(j)&&dxz(hero,Living::eventPos(j))<23)marker(Living::eventPos(j)+Y*2.45f,Living::eventName(j),Living::eventColor(j)*.40f,false);
  for(int j=0;j<Living::settlements();j++)if(dxz(hero,Living::bench(j))<17)marker(Grove::floor(Living::bench(j))+Y*2.14f,"Silah atölyesi",accent,false);
  for(int j=0;j<int(Living::people.size());j++){auto a=Living::sample(j,r.seconds);if(dxz(hero,a.p)<(quality==0?7.f:10.f)){snprintf(buf,sizeof(buf),"%s / %s",Living::residentName(j),Living::taskName[a.task]);marker(a.p+Y*2.36f,buf,green,false);}}
  if(Evac25::hasRelief())marker(Evac25::reliefAt()+Y*1.5f,"Oba yardımı",green,false);
  if(auto s=prompt()){
   float lenP=length(s,2,17,0)+83;rect(u-lenP*.5,h-121,lenP,42,ink,.945);
   text(u-lenP*.5+17,h-94,"E",18,accent,2);text(u+14,h-94,s,17,ivory,2,1);
  }
  rect(u-374,h-58,748,35,ink,.847);
  text(u,h-35,"J Harita   E Etkileşim   N Zanaat   I Donanım   F7 Kervan/Şifa   F2 Güvenlik   R Güç   P Yetenekler",14,ivory,2,1);
 }
 if(danger>=0){
  if(Grove::active(danger))snprintf(buf,sizeof(buf),"%s   /   %s",Grove::shade(danger)?"Kara Duvar":"Veri Rahipleri",inFight()?"Çatışma":Stealth77::label(danger));
  else if(Grove::dormant(danger))snprintf(buf,sizeof(buf),"Yankı uykuda");
  else if(Grove::left(danger)<.01f)snprintf(buf,sizeof(buf),"Yarık hazırlanıyor");
  else snprintf(buf,sizeof(buf),"Yeni dalga    /    %d sn",int(ceilf(Grove::left(danger))));
  rect(23,103,289,48,ink,.85);text(41,124,buf,14,accent,2);if(Grove::active(danger)&&!inFight()){line(41,136,145,Stealth77::suspicion(danger),accent);text(298,144,Polity23::crouch?"Gizli":"Görüş / ses",11,muted,2,2);}
 }
 if(showFPS){snprintf(buf,sizeof(buf),"%d FPS",int(fps+.5));text(w-27,119,buf,13,ivory,2,2);}
 if(noticeTime>0&&!tact&&!actionCount){
  float q=length(notice,2,15,0)*.5+21;rect(w/2-q,146,2*q,37,ink,.935);text(w/2,170,notice,15,green,2,1);
 }
}
