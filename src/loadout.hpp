namespace Kit {
bool wanted(){return (inFight()||practiceTime>0||Motion26::manualDraw)&&hp>0&&!page&&story.path>=0&&!Evac25::carrying();}
void tick(float dt,bool sprint){
 draw=lim(draw+(wanted()?dt/.32f:-dt/.44f));
 run=lerp(run,sprint?speedMix:0,lim(dt*9));
 gesture=mx(0,gesture-dt);
 lock=mx(0,lock-dt);burst=mx(0,burst-dt);
}
void key(int code){
 if(!open){
  if(inFight()){message("Donanımı savaş bittikten sonra değiştir.");return;}
  CombatFX::clear();practiceTime=0;swing=faceLock=0;connecting=false;Motion26::reset();open=examine=true;tab=0;row=bag.wear[0];orbit=-.55f;elevation=.08f;zoomFace=0;noticeTime=0;
 }else if(code==12||code==41){
  open=examine=false;noticeTime=0;draw=0;
 }else if(code==40||code==44){
  if(!owned(row)){
   if(tab==0&&ranged(row)){message("Silah ustası veya üretim tezgâhına git.",3);return;}
   int cost=price(row);
   if(cost>g.vk){message("Yeterli VK yok. Devriyeleri yen veya yük taşı.",2.7);return;}
   g.vk-=cost;bag.own[tab]|=1<<row;
  }
  bag.wear[tab]=row;hp=mn(hp,hpMax());checkpoint();Audio::event(1);message("Kuşanıldı",1.5);
 }else if(code==82||code==26)row=(row+size()-1)%size();
 else if(code==81||code==22)row=(row+1)%size();
 else if(code==43||(code>=30&&code<=32)){
  tab=code==43?(tab+1)%3:code-30;row=bag.wear[tab];noticeTime=0;
 }else if(code==59)showBones=!showBones;
 shadowDirty=true;cursorMode();
}
// A marked heavy hit can discharge one engraving once, including on a cleave.
void fire(Foe &e,float& amt){
 int k=sign();if(!k||lock>0||!attackType||(boss()&&(fight.seal||fight.spawn>0)))return;
 lock=6;burst=.78;point=e.pos;
 switch(k){
  case 1:hp=mn(hpMax(),hp+12);break;
  case 2:guardBuff=mn(100,guardBuff+16);break;
  case 3:story.pressure=std::max(0,story.pressure-9);break;
  case 4:hp=mn(hpMax(),hp+26);pressure(4);break;
  case 5:amt+=18;stamina=mx(0,stamina-4);break;
  case 6:for(auto &a:foes)if(&a!=&e&&a.hp>0&&dxz(e.pos,a.pos)<5.5f)impact(a,19,.05f);
   stamina=mx(0,stamina-6);break;
 }
 Audio::event(3);
}
}
