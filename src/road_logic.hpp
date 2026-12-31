namespace Road {
void takeRelay();
void enter(int k,bool force=false){
 s.step=k;s.sub=0;s.silence=0;story.stage=9;story.phase=0;story.link=1;
 if(data.pact==1&&zone!=area())data.logsSent++;
 if(zone!=area()&&Border74::enabled()&&!Chronicle49::projection()&&((Border74::regional(zone)&&Border74::regional(area()))||(zone==2&&Border74::regional(area())))){if(Border74::request(area()))return;}
 if(force||zone!=area()){
  zone=area();positionAt({0,.323,10.72});if((zone==8||zone==11)&&cameraMode==0){pitch=.089f;fov=62;camera();}shadowDirty=true;
 }
 elapsedSave=0;flash=.109;Audio::event(1);
}
void start(){
 s.initial=erenTrust();
 enter(route()==0?POOL:route()==1?ELDER:VERENA,true);
 if(route()==2)s.faith=(story.lesson==1?25:20);
 message("J   Yol günlüğü     /     E   Etkileşim     /     J ardından F   Ormana git",4);
 checkpoint();
}
void lesson(bool resume=false){
 s.step=LESSON;story.stage=8;story.phase=0;story.link=0;
 story.perk=1;arrive(2);hp=hpMax();positionAt(teacher+Z*1.85f);
 openPage(21+route()*2+(resume&&story.style>0));checkpoint();
}
void initial(){
 story=Memory{};story.stage=0;story.origin=0;story.ritual=1;g.level=12;g.bp=24;g.gxp=45;
 for(auto&v:g.yp)v=42;
 g.vk=72;arrive(2);hp=hpMax();openPage(70);
}
void savePosition(){if(!Border74::active()&&!Realm86::active()&&zone>=4&&s.step>=POOL&&!s.forest){s.place=hero;s.view=yaw;}}
void restore(){
 openPage(0);journal=help=book=examine=tracking=tact=false;flash=0;
 if(s.step==LESSON){lesson(true);return;}
 if(s.forest){Grove::begin(true);return;}
 zone=area();story.stage=9;positionAt(s.place);yaw=bodyAngle=s.view;camera();hp=hpMax();elapsedSave=0;
 if(s.silence>0)s.silence=mn(10,s.silence);
 else if(!Chronicle49::projection()&&s.sub&&Grove::dist(hero,focus())<2.32)openPage(71);
 cursorMode();
}
void travel(){if(Realm86::active())return;
 if(Border74::active()){journal=false;cursorMode();message("Önce sınır yolculuğunu tamamla.");return;}
 if(Chronicle49::projection()){message("Önce yeniden canlandırmayı tamamla.");return;}
 if(inFight()||page||tree.open||s.silence>0||story.path<0)return;
 journal=false;cursorMode();
 if(zone==3&&!s.step){openPage(73);return;}
 if(s.step<POOL)return;
 if(zone>=16&&zone<=18){message("Duvarın içinden doğrudan yolculuk yapılamaz.");return;}
 if(Border74::enabled()&&Border74::request(zone==3?area():3,1))return;
 checkpoint();
 if(zone==3){
  Grove::clean();s.forest=0;restore();message(guide());
 }else{
  s.forest=1;story.stage=5;
  Grove::begin(true);message("Vardün    /    J ardından F ile görevine dön.",4);
 }
 checkpoint();
}
void interact(){
 if(s.step==GRID&&hit()==71){takeRelay();return;}
 int k=hit();
 if(k<0){message(guide());return;}
 if(s.step==LISTEN&&!s.sub)s.sub=1;
 if(s.step==POOL&&s.visits>=2&&!s.sub)s.sub=1;
 openPage(k);
}
void tick(float dt){
 if(s.step==GRID)siegeTick(dt);
 if(zone>=16)depthTick(dt);
 if(s.silence>0){
  s.silence=mx(0,s.silence-dt);
  if(s.silence==0){s.sub=2;openPage(71);checkpoint();Audio::event(3);}
 }
 if((elapsedSave+=dt)>6){elapsedSave=0;checkpoint();}
}
void reward(int){
 // Progress moves forward once per step. Do not consume the Vardün award bits.
 if(g.level<30){g.level++;g.bp+=2;}
 g.gxp+=5;g.yp[route()]+=4;g.vk+=10;
}
void complete(){s.temp=0;reward(3);enter(END);openPage(71);}
void pay(){
 s.cost=1;reward(2);enter(GATE);
 if(!route())message("Akım dolumu +%20    /    Basınç daha hızlı birikiyor.",4);
 if(route()==1){char row[164];snprintf(row,sizeof(row),"%s -1    /    Derin Sembol güçlendi.   J   Yol günlüğü",stats[s.offered]);message(row,5);}
 if(route()==2)message("Veri havuzu +2    /    Müdahale eşiği 15'e indi.",4);
}
void again(int sub){s.sub=sub;openPage(71);}
#include "fault_logic.hpp"
#include "last_logic.hpp"
void apply(int old,int a){
 if(old==71&&s.step>DONE){lastApply(a);checkpoint();return;}
 if(old==75||old==76||(old==71&&s.step>END)){beyondApply(old,a);checkpoint();return;}
 int u=s.sub;
 if(old==70){story.path=a;story.pressure=!a?10:0;lesson();return;}
 if(old==73){if(!a){checkpoint();lesson();}return;}
 if(old==74){if(!a)travel();return;}
 if(old==72){
  if(s.young)return;
  s.young=a+1;
  if(a==1){s.primusWatch=1;s.side=1;message("YG-03   /   Genç Kanat seni kuzeyde bekliyor.",4);if(s.step==CROSSING)enter(CIRCLE);}
  else if(a==2){s.tension++;message("Synaptik iç gerilimi +1");}
  else message("Genç başını eğdi. “Kimse bilmiyor.”");
  checkpoint();return;
 }
 switch(s.step){
 case POOL:{
  if(u==1&&a==1)a=2;
  if(a==2){
   story.pressure=std::min(100,story.pressure+5);
   if(s.visits>=2&&story.pressure>40){reward(0);enter(LISTEN);}
   else{positionAt(basin+Z*4.4f);s.sub=0;message("Kıyıdasın. Havuz seni bekliyor.");}
   break;
  }
  ++s.visits;s.first=s.first?s.first:a+1;s.sub=0;charge=100;
  int n=s.visits;
  story.pressure=std::min(100,story.pressure+(n==1?(a?20:15):n>3?15:10));
  s.mods[CURRENT]+=n==1?(a?1:2):n<4?1:0;
  s.loss+=n==1?(a?10:0):n==2?5:n==3?10:15;
  if(n==2){enter(ECHO);message("İkinci giriş    /    Halkanın öbür ucunda bir el belirdi.");}
  else if(n>1&&story.pressure>40){reward(0);enter(LISTEN);message("Basınç 40'ı geçti. Rüzgâr Sırtı'na çıktın.");}
  else{positionAt(basin+Z*4.4f);message("Havuza tekrar gir. Eğitime başlamak için basınç 40'ı geçmeli.",4);}
  break;
 }
 case ECHO:
  s.echo=!a;if(!a)s.loss+=10;
  if(story.pressure>40){reward(0);enter(LISTEN);}
  else {enter(POOL);positionAt(basin+Z*4.4f);message("Basınç 40'ı geçmedi. Bir kez daha havuza gir.");}
  break;
 case LISTEN:
  if(u==1){
   s.sub=0;
   if(!a){s.silence=10;message("On saniye. Yalnızca dinle.",1.8);}
   else if(a==1)message("Dur. Kendini bırakırsan Erlik'e kapı açarsın. Tekrar dene.",4);
  }else if(u==2){
   if(!a)again(4);
   else if(a==1){s.days++;s.sub=0;positionAt({0,.323,3});message("Bir gün geçti. Bugün yeniden dinleyebilirsin.");}
   else again(3);
  }else if(u==3){s.practices++;if(a==2)again(4);else again(3);}
  else{s.control=1;reward(1);enter(PRICE_N);message("Kontrollü Akış    /    Basınç 60 üstünde her tur 5 azalır.",4);}
  break;
 case PRICE_N:s.choice=a;s.temp=a==0?1:a==2?2:0;pay();break;
 case ELDER:
  if(!u){if(!a)again(1);}
  else if(a){s.sub=0;message("Adam yeniden simülasyona çekildi. Su ile tekrar dene.");}
  else{s.saved=1;enter(WOMAN);message("İlk hasta güvende. İkinci yatakta Su ve Ot gerekiyor.");}
  break;
 case WOMAN:
  if(a==2){s.kun=std::min(100,s.kun+30);message("Nefesini topladın.");break;}
  if(!a){s.pair=1;message("Su   /   Şimdi Ot işaretini işle.");}
  else if(s.pair){
   s.pair=0;s.kun=std::min(100,s.kun+5);s.round++;
   if(s.round==3){s.saved=2;enter(CHILD);message("Kadın gözlerini açtı. “Adın ne?”   /   İki hasta güvende.");}
   else message("Nabız dengeleniyor.   /   Yeniden Su, sonra Ot.");
  }else message("Önce Su gerekli. Tamamlanan turlar korunuyor.");
  break;
 case CHILD:
  if(a==2){s.kun=std::min(100,s.kun+30);message("Kün topladın. Şansını yeniden kontrol et.");break;}
  if(!a){s.child=1;s.cogs=10;s.healer=5;message("İki kişi kurtuldu. Künmelek kararını onayladı.",4);}
  else{
   if(s.roll<0)s.roll=int(SDL_GetPerformanceCounter()%100);
   if(s.roll<(s.kun>=70?60:30)){s.child=2;s.saved=3;s.mods[BODY]++;s.cogs=15;s.healer=-5;message("Üç hasta da güvende. Beden +1",4);}
   else{s.child=3;s.mods[ANCHOR]-=2;s.cogs=-10;s.healer=-10;message("Müdahale başarısız. Kalıcı Çapa -2",4);}
  }
  reward(0);enter(NYRA);break;
 case NYRA:
  if(!u){s.choice=a;again(1);}
  else if(u==1){s.nyra=(s.choice==1||(!a&&s.choice==0))?15:10;again(2);}
  else if(a==1&&u==2)again(3);
  else{s.contract=!a?1:2;reward(1);enter(PRICE_K);message(!a?"Nyra bir haber bekliyor. Teklifi kaydedildi.":"Nyra'nın teklifi ertelendi.");}
  break;
 case PRICE_K:
  if(!u){if(a<2){s.choice=0;again(a+1);}}
  else if(u==1){if(a==1){s.choice=(s.choice+1)%8;again(1);}else if(!a)again(3);else again(0);}
  else if(!a){
   s.offered=u==2?int(SDL_GetPerformanceCounter()%8):s.choice;
   s.mods[s.offered]--;hp=mn(hp,hpMax());pay();
  }else if(a==1)again(1);else s.sub=0;
  break;
 case VERENA:
  if(!u){s.choice=a;if(a==2)s.faith+=10;again(1);}
  else if(u==1&&!a){s.faith+=10;again(2);}
  else if(u==2&&!a){s.doubt=1;again(3);}
  else enter(OFFER);
  break;
 case OFFER:
  if(!u&&a==1){again(1);break;}
  if(u==2){s.belief=a+1;s.faith+=a==1?20:a==2?15:0;again(3);break;}
  if(u!=3){
   s.ritual=!a;
   if(!a){g.erosion=std::min(100,g.erosion+15);s.syn+=30;s.faith+=5;}
   if(s.faith>=40){again(2);break;}
  }
  enter(UPLINK);break;
 case UPLINK:
  if(!a){
   if(g.erosion<30)g.erosion=std::min(100,g.erosion+10);
   if(g.erosion>=30){reward(0);enter(MEMORY);message("Arşiv açıldı. Beyaz sütunların arasında yürü.");}
   else again(0);
  }break;
 case MEMORY:s.profiles=!a;if(!a)s.mods[INTEL]++;enter(QUESTIONS);break;
 case QUESTIONS:s.questions=!a;if(!a){s.mods[INTEL]+=2;s.loss+=5;}enter(SELF);break;
 case SELF:
  if(!u){s.self=!a;if(!a)s.loss+=20;again(1);}
  else {reward(1);enter(PRICE_O);message(s.self?"Dosya   /   Vardün'den ayrılış. Sınıfın potansiyel varlık.":"Sistem kendi adını aradığını kaydetti.",4);}
  break;
 case PRICE_O:
  if(!u){s.choice=a;again(1);}
  else{s.overrideChoice=a+1;if(!a)g.erosion=std::min(100,g.erosion+5);pay();}
  break;
 case GATE:
  Polity23::registration(a);
  s.guest=a+1;g.primus+=a==0?5:a==2?-15:0;g.obscura+=a==0?-5:a==2?20:5;
  if(a==1)s.primusWatch=1;
  enter(INVITE);message(a==0?(Polity23::permit()?"Primus +5 / Geçiş kaydı geçerli":"Primus +5 / Kimlik terminalinden geçiş izni al"):a==1?"Bağımsız    /    Primus izleme listesi":"İtiraz kuleye ulaştı. Primus -15    /    Obscura +20");break;
 case INVITE:
  s.invite=a+1;s.syn+=a?5:s.guest==2?10:15;
  enter(a?CROSSING:AUDIENCE);message("İsteğe bağlı   /   Sol koridorda genç bir Synaptik bekliyor.",4);break;
 case AUDIENCE:
  if(!u){s.motive=a+1;again(1);}
  else {s.agreement=a+1;s.faith+=s.motive==3?10:5;enter(s.young==2?CIRCLE:CROSSING);}
  break;
 case CROSSING:if(!a){if(s.young==2)enter(CIRCLE);else complete();}break;
 case CIRCLE:
  if(!a){s.side=2;enter(PROOF);message("Mühendis   /   Aynı gönderinin üç kaydını doğrula.");}
  else if(a==2){s.side=-1;complete();}
  else if(!u)again(1);else s.sub=0;
  break;
 case PROOF:{
  int answerKey[]={1,0,2};
  if(a!=answerKey[s.pieces]){message("Aynı aktarım değil. Bu masadaki kaydı yeniden oku.");break;}
  s.pieces++;if(s.pieces==3){enter(REPORT);message("Kayıt kopyalandı. Genç Kanat liderine götür.");}
  else message("Kayıt eşleşti. Sıradaki masayı bul.");
  break;
 }
 case REPORT:s.side=3;g.primus-=25;s.wing+=30;reward(4);complete();break;
 case END:
  if(a==1){travel();return;}
  if(!a){journal=true;cursorMode();}else if(a==2)enter(NORTH,true);break;
 }
 hp=mn(hpMax(),hp);checkpoint();
}
}
