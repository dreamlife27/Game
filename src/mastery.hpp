// One turn of the tabletop effects lasts two seconds in the real-time demo.
bool marked(){return skill.focus>0||has(READ)||(has(BS1)&&story.pressure>=40);}
bool freeFlow(){return plus.freeTime>0&&route()==0;}
int powerCost(int k){
 int n=kit[route()][k].cost;
 if(freeFlow()||(route()==2&&k==1&&skill.prime>0))return 0;
 if(k==0&&has(SM2))n=10;
 if(k==0&&has(SM3)&&skill.cd[0]>0&&!plus.twice)n*=2;
 if(k==1&&has(SM3))n=24;
 if(k==3&&has(ST3)&&charge>=45)n=45;
 return n;
}
void erode(int n){
 if(plus.morph>0)return;
 g.erosion=std::min(100,g.erosion+int(roundf(n*(has(KN1)?.9f:1)*(has(ADAPT)?.8f:1))));
}
bool confirmPower(int n){
 if(!has(FK1))return true;
 if(plus.confirm>0&&plus.queued==n){plus.confirm=0;plus.queued=-1;return true;}
 plus.confirm=1;plus.queued=n;message("Bedeli onaylamak için aynı tuşa yeniden bas.",1);return false;
}
void loss(int n){
 n=std::max(1,n-(stat(ANCHOR)-7));
 fight.loss+=int(roundf(n*(has(KN2)&&g.erosion>=40?.7f:1)));
 if(has(REFLEX)&&!plus.reflex&&fight.loss>=80){story.anchor-=20;guardBuff+=20;plus.reflex=true;}
 if(has(DN4)&&fight.loss>=100&&!plus.steady){fight.loss-=10;plus.steady=true;}
 if(fight.loss>=(has(DN4)?120:100)){fight.loss=0;hurt(36);if(!page)message("Kimlik kaybı    /    Altın mühre koş.",1.48);}
}
void master(int code){
 if(!inFight()||fight.spawn>0||hp<=0||page)return;
 if(code==28){
  if(!has(FK5)||g.tradeoff){message(g.tradeoff?"Bu bedeli zaten ödedin.":"Önce Nihai Fedakârlık öğren.",1);return;}
  if(!confirmPower(5))return;
  g.tradeoff=1;hp=mn(hp,hpMax());plus.boost=4;message("Nihai Fedakârlık    /    Beden +5    Kök -3");return;
 }
 if(!(has(DN5)||has(KB5)||has(KN5))){message("T    /    P ile yolunun son gücünü öğren.");return;}
 if(plus.deep){message("Her aşamada bir kez kullanılabilir.");return;}
 if(has(KB5)){
  float price=12*(has(FK2)?.8f:1)*(has(FK4)?.6f:1);
  if(fight.seal||hp<=price){message("Kalkanı çöz ve canını koru.");return;}
  if(!confirmPower(4))return;
  hp-=price;plus.boost=4;
  for(auto &e:foes)if(e.hp>0){impact(e,105);e.stun=boss()?1.3f:3.f;}
  message("Uçmag    /    Kapı açıldı",1.6);
 }else{
  plus.morph=6;
  if(!route()){story.anchor+=20;message("Norm Biçimi    /    6 sn",1.4);}
  else message("Özerk Modül    /    Kayıt durdu",1.4);
 }
 plus.deep=true;skill.burst=1;skill.fx=2;castTimer=.63;Audio::event(9);
}
void tickPlus(float dt){
 if(plus.morph>0&&(plus.morph=mx(0,plus.morph-dt))==0&&route()==2)erode(15);
 if(plus.freeTime>0&&(plus.freeTime=mx(0,plus.freeTime-dt))==0)energy(-50);
 for(auto p:{&plus.confirm,&plus.boost,&plus.mem,&plus.fast,&plus.invisible,&plus.streak,&plus.comboTimer})*p=mx(0,*p-dt);
 if(has(EN4)&&(plus.scan+=dt)>=30){plus.scan=0;energy(12);message("Omnis    /    Paket çözüldü. +12 Veri");}
 if((plus.tick+=dt)>=2){
  plus.tick-=2;
  if(has(HK5)&&hp<hpMax()*.10f)story.anchor+=10;
  if(has(BS4)&&story.pressure>=50)pressure(2);
  if(!route()&&Road::s.control&&story.pressure>60)story.pressure-=5;
  if(route()==2&&g.erosion>=(Road::s.cost?15:20)&&plus.morph<=0){
   g.breach++;
   if(has(KN4)&&(g.breach*37)%100<40)message("Sistem Bariyeri    /    Müdahale önlendi",1);
   else{energy(-5);erode(has(KN4)?3:5);message("Omnis müdahalesi    /    -5 Veri",1);}
  }
 }
}
