#include "last_ui.hpp"
#include "fault_ui.hpp"
void questHUD(){
 auto &r=Road::s;
 float m=w*.5f;char buf[175],noticeClock[120];
 rect(24,22,394,81,ink,.91);rect(24,22,3,81,accent);
 text(45,51,Chronicle49::projection()?"EREN / YENİDEN CANLANDIRMA":Road::title(),15,accent,2,0,1.1);text(45,82,Chronicle49::projection()?Chronicle49::guide(3):Road::guide(),16,ivory,2);
 rect(w-327,22,302,81,ink,.89);
 text(w-47,50,Road::location(),13,green,2,2,.96);
 snprintf(buf,sizeof(buf),"Sv %d    /    %s    /    %d VK",g.level,paths[route()],g.vk);
 if(r.step==Road::WOMAN)snprintf(buf,sizeof(buf),"Su + Ot    %d / 3     Kün   %d",r.round,r.kun);
 if(r.step==Road::POOL)snprintf(buf,sizeof(buf),"Basınç %d    /    Giriş %d",story.pressure,r.visits);
 if(r.step==Road::PROOF)snprintf(buf,sizeof(buf),"Kanıt    %d / 3",r.pieces);
 if((zone==14||zone==15)&&r.step<=Road::DONE)snprintf(buf,sizeof(buf),"İpucu %d/5     Sarka %d     %d VK",Road::evidence(),Road::data.sarka,g.vk);
 if(zone>=16&&zone<=18){
  int i=zone-16;float t=Road::data.hours[i];
  snprintf(buf,sizeof(buf),"Basınç %d     Kimlik kaybı %d",story.pressure,r.loss);
  rect(w-327,105,302,35,ink,.91);
  snprintf(noticeClock,sizeof(noticeClock),i==2?"Kalan süre   %.0f sn":"Katman süresi   %.2f saat",i==2?mx(0,120-t*60):t);
  text(w-47,128,noticeClock,15,accent,2,2);
 }
 if(zone==19){auto &p=Road::pact;snprintf(buf,sizeof(buf),"Röle   %d / 3     Tespit   %d",p.picks,p.attempts);
  if(r.step==Road::GRID){rect(m-172,29,344,60,ink,.88);snprintf(noticeClock,120,"R    %s    /    %s",!route()?"Perde":route()==1?"Genişlet":"Kesinti",p.power>0?"Etkin":p.cooldown>0?"Doluyor":"Hazır");text(m,59,noticeClock,16,p.power>0?green:ivory,2,1);line(m-149,71,298,p.power>0?p.power/4.5f:1-p.cooldown/6.25f,green);}}
 text(w-47,82,buf,15,ivory,2,2);
 if(zone==8){
  rect(w-327,106,302,83,ink,.9);rect(w-327,106,3,83,Polity23::permit()?green:accent);
  snprintf(buf,sizeof(buf),"PRIMUS   /   %s",Polity23::permit()?"İZİNLİ":Polity23::stateName());
  text(w-47,130,buf,15,Polity23::alertTime>0?V{1,.28,.18}:ivory,2,2);
  snprintf(buf,sizeof(buf),"İtibar %+d   Aranma %d   %s",Polity23::reputation(Polity23::Primus),Polity23::s.heat,Polity23::crouch?"Çömel":"Ayakta");
  text(w-47,153,buf,14,muted,2,2);line(w-303,166,255,Polity23::detection(),accent);
  if(hero.z>3.6f&&!Polity23::permit())for(int j=0;j<3;j++)marker(Polity23::desks[j]+Y*1.1f,j==0?"Kimlik":j==1?"Bakım":"Kargo",green,false);
 }

 if(r.silence>0){
  rect(m-206,h-145,412,82,ink,.92);snprintf(buf,sizeof(buf),"Dinle    /    %.0f sn",ceilf(r.silence));
  text(m,h-103,buf,22,ivory,0,1);line(m-175,h-86,350,1-r.silence*.1,green);return;
 }
 if(showFPS){snprintf(buf,sizeof(buf),"%d FPS",int(fps+.5));text(w-44,125,buf,13,ivory,2,2);}
 if(zone==17&&r.step==Road::IMAGE&&dxz(hero,Road::echoPos)<2.2f)
  marker(Road::amberPos+Y*2.74,"Bilgi Kristali",green,false);
 if(Chronicle49::projection())marker(Chronicle49::target(3)+Y*1.75,Chronicle49::label(3),accent,true);
 else{marker(Road::focus()+Y*2.52,Road::name(),accent,true);if(Chronicle49::memoryAvailable())marker(Chronicle49::terminal+Y*1.3,"Eren / yankı",green,false);}
 if(!Chronicle49::projection()&&(r.step==Road::HUNT||r.step==Road::PORT)){
  for(int i=zone==14?Road::ASK:Road::BUY;i<=(zone==14?Road::LAUNCH:Road::LEAVE);i++){
   if(!Road::activeNode(i)||i==Road::stationIndex()||(i==Road::LAUNCH&&Road::evidence()<5))continue;
   marker(Road::stationAt(i)+Y*2.47,Road::nodeName(i),green,false);
  }
 }
 if(Road::canWhisper())marker(Road::whisper+Y*2.51,"Genç Synaptik",green,false);
 if(auto p=prompt()){
  snprintf(buf,sizeof(buf),"E    /    %s",p);float x=length(buf,2,18,0)*.5f+33;
  rect(m-x,h-129,2*x,47,ink,.94);text(m,h-98,buf,18,accent,2,1);
 }
 rect(m-342,h-63,684,38,ink,.87);
 text(m,h-38,"J  Günlük    E  Etkileşim    Shift  Koş    Alt  Gizlilik    F12  Siyaset    U  Karakter    P  Güçler",14,ivory,2,1);
 if(noticeTime>0){float a=length(notice,2,15,0)*.5+24;rect(m-a,139,a*2,42,ink,.92);text(m,166,notice,15,green,2,1);}
}
void questLog(){
 if(Road::s.step>Road::DONE){recordPage();return;}
 if(Road::s.step>Road::END){traceLog();return;}
 using namespace Road;
 float x=w*.5-470,y=h*.5-315;char buf[190];
 rect(0,0,w,h,{.01,.017,.024},.8);rect(x,y,940,630,ink,.965);rect(x,y,940,2,accent);
 text(x+37,y+61,"YOL GÜNLÜĞÜ",34,ivory,0,0,1.74);
 text(x+900,y+55,Road::location(),15,green,2,2,1.22);
 const char* phases[]={"Yol eğitimi","İkinci görev","Üçüncü görev","İlk Bedeli","Luxora","Genç Kanat"};
 int cur=s.step==END?6:s.step>=CIRCLE?5:s.step>=GATE?4:(s.step==PRICE_K||s.step==PRICE_O||s.step==PRICE_N)?3:
 (s.step==LISTEN||s.step==NYRA||s.step>=MEMORY)?2:1;
 rect(x+37,y+105,838,2,muted,.29);
 for(int i=0;i<6;i++){
  float p=x+44+i*156;V c=i<cur?(i==5&&s.side!=3?muted:green):i==cur?accent:muted;
  diamond(p,y+106,9,c);if(i>=cur)diamond(p,y+106,5,ink);
  text(p-6,y+144,phases[i],14,c,2);
 }
 text(x+39,y+199,title(),24,accent,0,0,.7);text(x+39,y+231,Road::guide(),17,ivory,1);
 rect(x+37,y+253,866,1,muted,.33);
 auto row=[&](int i,const char* label,int val,int side=0){
  float px=x+39+side*454,py=y+297+i*32;snprintf(buf,sizeof(buf),"%d",val);
  text(px,py,label,15,muted);text(px+401,py,buf,16,ivory,2,2);
 };
 row(0,"Kimlik kaybı  /  Yol görevleri",s.loss);
 if(!route()){
  row(1,"Norm Basıncı",story.pressure);row(2,"Havuz girişleri",s.visits);row(3,"Eren Kün güveni",erenTrust());row(4,"Akım niteliği",stat(CURRENT));row(5,"Geçen ek gün",s.days);
 }else if(route()==1){
  row(1,"Kurtarılan hasta",s.saved);row(2,"Çarkhalk",s.cogs);row(3,"Künmelek güveni",s.healer);row(4,"Nyra güveni",s.nyra);row(5,"Çapa niteliği",stat(ANCHOR));
 }else{
  row(1,"Sistem Erozyonu",g.erosion);row(2,"Verena güveni",s.faith);row(3,"Omnis itibarı",s.overrideChoice==1?10:0);row(4,"Veri havuzu",int(energyCap()));row(5,"Veri niteliği",stat(INTEL));
 }
 row(0,"Primus",g.primus,1);row(1,"Synaptik",s.syn,1);row(2,"Obscura",g.obscura,1);row(3,"Genç Kanat",s.wing,1);row(4,"AHG-08 ipuçları",Road::evidence(),1);row(5,"AHG-12 kişisel kayıt",s.self,1);
 rect(x+38,y+480,865,67,{.056,.127,.142},.84);
 const char*note="Kazanımların Vardün'deki savaşlarda da geçerli. Ormandan J ve F ile kaldığın yere dön.";
 if(s.step==POOL)note="Her giriş basıncı yükseltir. 40'ı geçip yankıyla karşılaştığında eğitim açılır.";
 if(s.step==WOMAN)note="E ile yatağa yaklaş. Su ve Ot işaretlerini sırayla uygula. Üç tur sonunda son hastaya geçebilirsin.";
 if(s.cost){
  if(!route())note="Akım dolumu +%20. Basınç daha hızlı artar. Kontrollü Akış 60 üzerindeki basıncı iki saniyede 5 azaltır.";
  if(route()==1){snprintf(buf,sizeof(buf),"%s -1 kalıcı. Derin Sembol +20 taban hasar. Nyra'nın teklifi %s.",stats[s.offered],s.contract==1?"kabul edildi":"ertelendi");note=buf;}
  if(route()==2)note=s.overrideChoice==1?"Omnis'in önerisini izledin. Müdahale eşiği 15. Veri havuzu +2.":"Omnis kendi kararını verdiğini kaydetti. Müdahale eşiği 15. Veri havuzu +2.";
 }
 wrap(x+60,y+510,note,15,824,ivory);
 text(x+39,y+595,s.silence>0?"J    Dinlemeye dön":"F    Vardün'e dön       /       J    Kapat",15,accent,2);
 text(x+902,y+595,s.side==3?"Genç Kanat    /    Kanıt teslim edildi":s.primusWatch?"Primus    /    İzleme listesi":"Otomatik kayıt",14,green,2,2);
}
