// Each successful decision is checkpointed in apply(). Travel uses the same Vardün instance.
void preview(){
 story=Memory{};story.origin=0;story.ritual=1;g.vk=90;g.bp=32;g.level=16;g.gxp=55;
 for(auto&v:g.yp)v=50;
 Grove::clean();hp=hpMax();zone=13;positionAt({0,.323,10.72});openPage(75);
}
void approachWall(){
 if(s.step!=WAIT)enter(WAIT,true);
 savePosition();
 s.forest=1;Grove::ex.fields=0;
 Grove::w.location={118,0,0};Grove::w.view=PI*.5;Grove::w.life=hpMax();Grove::w.waypoint=11;
 Grove::begin(true);pitch=.076;camera();shadowDirty=true;
 message("Mavi yarığa ilerle.    /    Shift   Koş     F3   Parazit     F4   Kartal bakışı",4);
}
void descend(int k){
 data.access=k;data.upper=k==1?5:k==2?-5:0;data.lower=k==1?-5:k==2?15:10;
 data.sarka=k==1?0:k==2?10:15;
 enter(SARKA);message(k==1?"Üst kademe +5    /    Alt kademe -5":k==2?"Alt kademe +15    /    Sarka +10":"Gizli geçiş    /    Alt kademe +10    /    Sarka +15");
}
void pressureAdd(int n){story.pressure=std::min(100,story.pressure+n);}
void lossAdd(int n){s.loss=std::min(100,s.loss+n);}
void surface(){
 data.left=data.eye?4:data.crystal==1?3:data.reflection==2?2:1;
 data.fragment=1;
 enter(BACK,true);message("Sarka seni çalışma odasında bekliyor.");
}
void depthTick(float dt){
 int n=zone-16;if(n<0||n>2)return;
 const int load[]={5,10,20},loss[]={2,5,10};
 float t=dt/60.f,prev=data.hours[n];data.hours[n]+=t;
 data.pressure+=t*load[n];data.loss+=t*loss[n];
 int a=int(data.pressure),b=int(data.loss);
 if(a){pressureAdd(a);data.pressure-=a;}
 if(b){lossAdd(b);data.loss-=b;}
 if(n==1){
  for(int i=0;i<3;i++){
   if((data.burns>>i&1)||storm(i)<2.52f||storm(i)>4.54f||Grove::dist(hero,breach[i])>1.43)continue;
   data.burns|=1<<i;lossAdd(3);Audio::event(9);
   message("Silinme noktası   /   Kimlik kaybı +3. Açık renkli geçişi bekle.",4);
  }
 }
 if(n==1&&prev<4&&data.hours[n]>=4)message("Dört saat doldu. Şehir anılarını almaya başladı.",5);
 if(n==2&&data.hours[n]>=2){
  surface();message("İki saat doldu. Orman seni geri bıraktı.",5);checkpoint();
 }
}
void beyondApply(int old,int a){
 int u=s.sub;
 if(old==75){
  story.path=a;story.perk=1;story.lesson=1;story.style=1;story.link=1;
  s.initial=erenTrust();s.guest=2;s.invite=1;
  if(jump==3){data.asked=data.log=data.smoke=data.fragment=data.passed=1;data.sarka=30;story.clue=1;g.level=18;enter(LETTERS,true);message("Sarka sol tarafta. E ile mektupları aç.");return;}
  if(jump==2){
   data.asked=data.log=data.smoke=1;story.clue=1;data.sarka=30;data.access=2;data.upper=-5;data.lower=15;data.passed=1;
   approachWall();
  }else enter(NORTH,true);
  return;
 }
 if(old==76){
  if(a)return;
  if(s.step==WAIT){
   checkpoint();Grove::clean();s.forest=0;enter(SOUND,true);pitch=.017;camera();
   message("Ses kırılması    /    Rüzgâr kesildi. Adımların bir saniye geride.",4);
  }else if(!data.read){data.read=1;Audio::event(9);message("Kara Duvar   /   Silme emri kaydedildi.   +1 ipucu");}
  return;
 }
 switch(s.step){
 case NORTH:
  if(Grove::dist(hero,secret)<2.32){
   if(a)return;
   if(!bypass()&&rpg.material[2]<2){message("İki hücre veya sessizlik eğitimi gerekiyor.");return;}
   if(!bypass())rpg.material[2]-=2;
   descend(3);
  }else if(!a){s.days++;enter(VENT);message("Bir gün sonra   /   Başvurun reddedildi. Notta 7. bölme yazıyor.",5);}
  else if(a==1)enter(WORKER);
  break;
 case VENT:if(a==1)descend(1);else message("Menfez kapalı. Vardiya 4, bölme 7.");break;
 case WORKER:descend(2);break;
 case SARKA:
  if(!u){data.choice=a+1;data.sarka+=a==1?5:a==0?15:20;again(1);}
  else{reward(5);enter(HUNT);message("AHG-08    /    Sarka'dan silme emrini sor. J ile tüm izlere bak.",5);}
  break;
 case HUNT:{
  int k=stationIndex();
  if(k==ASK){
   if(!data.asked){data.asked=1;data.sarka+=10;message("Sarka +10    /    04.17   Bir ipucu");}
   else if(u==2){data.heard=1;pressureAdd(10);data.sarka+=5;s.sub=0;message("Altıncı giriş   /   Sarka +5    Basınç +10");}
   else if(!a)again(2);
  }else if(k==LOG){
   if(a==2){data.log=1;data.sarka+=5;message("04.18    /    Silme işlemi bulundu.   Bir ipucu");}
   else message("Kayıt eksik. Dolu satırların arasını araştır.");
  }else if(k==SMOKE){
   if(u){s.sub=0;data.smoke=1;g.gxp+=4;data.sarka+=5;message("YG-12 tamamlandı.    /    İki ipucu    +4 GXP");}
   else if(!a)again(1);
   else if(a==1)message("İs dağıldı. Kâğıdı ışığa tutmayı dene.");
  }else if(k==CAR&&!a)enter(PORT,true);
  else if(k==LAUNCH&&!a&&evidence()>=5){
   data.passed=1;reward(6);approachWall();
  }
  break;
 }
 case PORT:{
  int k=stationIndex();
  if(k==BUY){
   if(u){g.vk-=price();story.trust-=5;data.kai=1;s.sub=0;message("Kai -5    /    İki ipucu");}
   else if(!a){if(g.vk>=price())again(1);else message("VK yetersiz. Obscura ile görüş ya da arşive dön.");}
  }else if(k==MASK){
   if(!u){data.reason=a+1;again(1);}
   else if(u==1&&a==1)again(2);
   else if(u==2&&a)again(1);
   else if((u==1&&!a)||(u==2&&bargain())){
    data.pact=u;s.sub=0;g.obscura+=u==1?30:15;g.gxp+=4;
    message(u==1?"İzleyici açık.    /    Obscura +30    Üç ipucu":"Kısmi anlaşma    /    Obscura +15    İki ipucu");
   }else{s.sub=0;data.pact=3;message("Teması reddettin. Kararını değiştirmek için geri gelebilirsin.");}
  }else if(!a)enter(HUNT,true);
  break;
 }
 case WAIT:if(!a)approachWall();break;
 case SOUND:enter(RESIST);break;
 case RESIST:
  if((!a&&stat(ROOT)<7)||(a==1&&stat(INSIGHT)<7)){positionAt({0,.323,-45});message("Duvar seni geri itti. Başka bir bağ dene.");}
  else{if(a==2)pressureAdd(5);data.seat=a+1;enter(CITY);}break;
 case CITY:enter(IMAGE,true);message("Silinme noktaları    /    Kırmızı halkalardan uzak dur.",4);break;
 case IMAGE:
  data.reflection=a+1;
  if(!a){s.mods[INSIGHT]+=2;lossAdd(10);message("Yüzünü hatırladın.   /    Yankı +2    Kimlik kaybı +10");}
  if(a==1){pressureAdd(5);message("Gizli yol açıldı.    /    Basınç +5");}
  if(a==2)surface();else enter(GLASS);
  break;
 case GLASS:
  data.crystal=a+1;
  if(!a){lossAdd(20);message("Başkasının vedası.    /    Kimlik kaybı +20    Bir ipucu",4);}
  enter(FORK);break;
 case FORK:
  if(!a)surface();
  else{if(data.reflection!=2)pressureAdd(10);enter(FOREST,true);message("Norm Ormanı   /   İki saat içinde çıkmalısın.",4);}
  break;
 case FOREST:data.eye=!a;if(!a)lossAdd(5);surface();break;
 case BACK:reward(7);enter(DONE);journal=true;cursorMode();break;
 case DONE:if(!a){enter(LETTERS);again(0);}else if(a==1)travel();else{journal=true;cursorMode();}break;
 }
}
