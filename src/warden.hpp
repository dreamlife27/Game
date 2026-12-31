// Echo of the AHG-09 encounter. Each threshold is a checkpoint before its answer.
void practice(){
 Drill111::run={};
 story=Memory{};for(auto &m:rpg.material)m=100;g.level=30;g.bp=60;g.gxp=120;for(auto &v:g.yp)v=60;story.stage=5;arena=true;skill=Effects{};fight=Trial{};book=false;
 hp=hpMax();guardBuff=0;charge=60;hitTimer=castTimer=evade=swing=redHit=slowFx=0;
 tact=tracking=journal=help=false;foes[0]=foes[1]=Foe{};
 arrive(2);positionAt({0,0,7.73});openPage(28);
}
void startTrial(int phase){
 story.phase=phase;story.stage=6;zone=2;opened=0;
 fight=Trial{};skill=Effects{};book=false;
 attackCD=dashCD=evade=iFrames=swing=comboTime=castTimer=hitTimer=faceLock=waitAction=0;
 tact=tracking=connecting=false;redHit=slowFx=flash=0;combo=actionCount=0;
 guardBuff=0;hp=hpMax();charge=story.clue?76:62;potions=1+story.herb;signal=stamina=100;
 positionAt({0,0,7.58});
 float life=healthFor(phase);
 foes[0]={{0,-.12f,.41f},{},life,life,0,0,0,0,0,0,PI,0};foes[1]=Foe{};
 for(auto &p:fight.trail)p=hero;
 fight.rune=(phase+route())%3;fight.wait=.72;fight.seal=phase==2;
 story.answers&=(1<<(2*(phase-1)))-1;
 freshPlus();phaseStart=story;openPage(27);Audio::event(8);checkpoint();
}
void verdict(int response){
 story.answers|=response<<(2*(story.phase-1));
 if(response==route()){
  guardBuff+=25;energy(16);message("Yolunu hatırladın    /    +25 kalkan    +16 enerji",2.2);
 }else if(honest()){
  foes[0].stun=3.5;guardBuff+=36;message("İlk dürüst cevap.    /    Bekçi 3 saniye duraksadı.",2.9);
 }else message(advice[story.phase],2.75);
 tracking=true;fight.spawn=.53;flash=.096;Audio::event(8);shadowDirty=true;
}
void bindRune(){
 if(has(WHISPER))guardBuff+=10;
 fight.seal=false;fight.loss=0;if(has(DN3)&&plus.prime>0){impact(foes[0],plus.prime);plus.prime=0;}fight.wall=12;fight.pattern=0;
 fight.clock=0;fight.wait=1.48;foes[0].stun=1.25;energy(35);signal=mn(100,signal+18);
 flash=.08;Audio::event(3);message("Kimlik geri alındı. Kalkan 12 sn devre dışı.",1.9);
}
void invokeSeal(){
 if(page||book||fight.spawn>0)return;
 if(boss()&&fight.seal){
  for(int i=0;i<3;i++)if(dxz(hero,links[i])<1.48){
   if(i==fight.rune){bindRune();return;}
   message("Bu başkasının anısı. Altın mührü bul.",1.4);return;
  }
 }
 if(!route()&&zone==3&&!boss()){if(skill.recharge>0)return;energy(24);skill.recharge=2.1f;CombatFX::wave(hero+Y*.09,pathGlow(),1.8f,.55f,0);message("Norm nefesi / +24 Akım");return;}
 if(!route()){message(fight.seal?"Altın mühre yaklaş ve E kullan.":"Akım için vur veya kaçın.",1);return;}
 if(skill.recharge>0){message("Bağ yenileniyor.",.75);return;}
 if(charge>=99){message("Havuz dolu.",.68);return;}
 float n=route()==1?(has(SM4)&&skill.sigil>0?22:31):26+(has(VOICE)?12:0);
 energy(n);skill.recharge=(route()==1?2.55:(has(EN1)?2.044:2.92))*(trained(DEVICE)?.8f:1.f);skill.burst=.42;skill.fx=4;
 castTimer=.36;pulseCenter=hero;Audio::event(1);
 message(route()==1?"Sembol işlendi":"Sinyal okundu",.84);
}
void usePower(int k,int id){
 if(k<0||k>=4||id<0)return;
 int path=route();auto &p=kit[path][k];auto &e=foes[id];
 bool linked=path==2&&k==1&&skill.prime>0;
 int cost=powerCost(k);
 bool second=has(SM3)&&k==0&&skill.cd[0]>.01&&!plus.twice;
 if(skill.cd[k]>.01&&!second){message("Yetenek yenileniyor.",.67);return;}
 if(charge<cost&&!linked){message(path==0?"Akım için vur veya kaçın.":path==1?"E ile sembol işle.":"E ile veri topla.",.88);return;}
 if(boss()&&fight.seal&&(k==2||k==3||(k==1&&path==1))){message("Altın mührün içinde E kullan.",1.1);return;}
 float extent=has(AK3)&&charge>=99.99?1.25f:1.f;
 if((k==2||(!path&&k==3))&&dxz(hero,e.pos)>(k==2?9.f:8.f)*extent){
  message("Hedef menzil dışında.",.75);return;
 }
 float pool=charge;
 if(!Feel21::casting&&path==1&&(k==2||(k==1&&skill.sigil<=0))&&!confirmPower(k))return;
 if(!Feel21::casting&&(!testing||Feel21::liveTest)){Feel21::startCharge(k,id);return;}
 if(k==0)plus.twice=second;
 if(!linked&&!freeFlow())energy(k==2?-energyCap():-cost);
 if(has(AK5)&&charge<=0&&!plus.freeSpent){plus.freeSpent=true;plus.freeTime=6;}
 if(has(BS5)&&story.pressure>=80){loss(5);if(page)return;}
 if(path==2&&plus.morph<=0){erode(k==2?15:k==3?10:4);g.threat+=k==3?24:8;}
 if(plus.comboTimer<=0)plus.chain=0;
 plus.chain=(plus.chain*10+k+1)%10000;plus.comboTimer=9;
 skill.cd[k]=p.cooldown;skill.fx=k;skill.burst=k==2?1.03:.67;
 skill.destination=e.pos;castTimer=.69;attackCD=(k==2?.72:.42)*(has(SM1)?(k==0?.6f:.8f):1.f)*(plus.fast>0?.7f:1.f);flash=k==2?.143:.042;pulseCenter=hero;
 CombatFX::cast(path,k,hero,e.pos);
 Feel21::released(k,e.pos);
 // Keep the original damage/rules. Physical field effects are supplemental,
 // non-boss and use the same walkability collision as ordinary movement.
 if(!boss()&&(!testing||Feel21::liveTest)){
  if(path==1&&(k==2||k==3)){for(auto &f:foes)if(f.hp>0&&dxz(f.pos,e.pos)<5.0f){shift(f.pos,norm(planar(e.pos-f.pos))*.85f);Feel21::reactions[&f-foes].drag=2.2f;}}
  if(path==2&&(k==1||k==3)){Feel21::reactions[id].drag=2.5f;}
 }
 auto lock=[&](Foe&f,float seconds){f.stun=mx(f.stun,boss()?seconds*.43f:seconds);f.wind=0;};
 auto area=[&](float n,float seconds,float push,float r){
  for(auto &f:foes)if(f.hp>0&&dxz(f.pos,hero)<=r){if(seconds>0)lock(f,seconds);Hybrid90::spell(f,n,push);}
 };
 if(k==0&&path!=1){
  skill.focus=7;
  if(has(DN3)&&fight.loss>=25){if(fight.seal)plus.prime=fight.loss*1.5f;else Hybrid90::spell(e,fight.loss*1.5f);}
  if(has(SCAN))area(16,0,0,40);
  if(path==2&&foes[0].hp>0&&foes[1].hp>0){skill.doubleScan=true;message("Tarama Zinciri    /    İlk vuruş +%50",1.55);}
  else message(has(DN1)?"Açık bulundu    /    7 sn boyunca +%65 hasar":"Açık bulundu    /    7 sn boyunca +%35 hasar",1.46);
  return;
 }
 if(k==2){
  if(path==0){
   story.anchor+=has(OVERFLOW)?14:20;pressure(7);
   bool storm=has(IDENTITY)&&plus.streak>0&&plus.light>=2&&plus.chain%100==43;
   area(75+pool*.88+(storm?85:0),1,0,9*extent);
   if(!boss()&&(!testing||Feel21::liveTest))for(auto &f:foes)if(f.hp>0&&dxz(f.pos,hero)<=9*extent)shift(f.pos,norm(planar(f.pos-hero))*.72f);
   V recoil=flat(elapsed*31.37f);shift(hero,recoil*.64f);
   message(storm?"Norm Fırtınası":has(OVERFLOW)?"Serbest Akış    /    Çapa -1,4":"Serbest Akış    /    Çapa -2",1.3);
  }else if(path==1){
   g.halfScar+=int(roundf(24*(has(SM5)?.5f:1)*(has(RESIST)?.75f:1)));
   story.scar=std::min(18,story.scar+g.halfScar/8);g.halfScar%=8;
   hp=mn(hp,hpMax());fight.exposed=true;
   bool tempest=has(STORM)&&plus.chain%1000==123,chain=has(CHAIN)&&plus.chain==1143;
   area(75+20*Road::s.cost+.74f*pool+(tempest?60:chain?80:0),tempest?3.7:1.7,0,9);plus.boost=4;
   if(chain)guardBuff+=30;
   if(has(TENTH)){energy(40);skill.cd[3]=0;guardBuff+=20;}
   message(tempest?"Sembol Fırtınası":chain?"Derin Zincir":"Derin Sembol    /    İz kaldı",1.28);
  }else{
   if(plus.morph<=0)story.erased++;
   float dmg=boss()?72.f+pool*.89f:e.hp;
   if(has(SCAN)&&plus.chain%1000==143)area(dmg+32,0,0,40);
   else Hybrid90::spell(e,dmg);
   message(boss()?"Bekçi'nin belleği parçalandı.":"Hedefin kimliği silindi.",1.18);
  }
  return;
 }
 if(!path){
  if(k==1){skill.absorb=48;skill.armor=has(ARMOR2)?12:6;story.anchor+=3;message("Norm Zırhı    /    48 emilim",.95);return;}
  bool chain=skill.quick>0;
  for(auto &f:foes)if(f.hp>0&&dxz(f.pos,hero)<=8*extent){
    lock(f,chain?1.64f:.92f);Hybrid90::spell(f,(43+(story.origin==0?6:0))*(chain?1.4f:1.f)*(has(AK2)?1.15f:1.f));
    if(!boss())shift(f.pos,norm(planar(f.pos-hero))*1.12f);
   }
  if(chain)message("Akış Kırıcı    /    +%40",1.04);
  skill.quick=0;story.anchor+=has(AK2)?3:5;pressure(2);
 }else if(path==1){
  if(k==0){
   bool pair=skill.sigil>0;skill.sequence++;
   if(has(SM4)){guardBuff=mn(65,guardBuff+16);Hybrid90::spell(e,41);}
   else if(skill.sequence%2){guardBuff=mn(65,guardBuff+16);Hybrid90::spell(e,13);}
   else Hybrid90::spell(e,28);
   if(pair&&e.hp>0){Hybrid90::spell(e,25);message("Çift Sembol    /    +25",1.21);}
   else message(skill.sequence%2?"Taş    /    +16 kalkan":"Ok    /    28 hasar",1);
   skill.sigil=4.25;
  }else if(k==1){
   if(skill.sigil>0||(has(KB1)&&((++plus.number*37)%100<10))){Hybrid90::spell(e,(60+(has(KB3)?26:0))*(has(KB4)&&plus.mem>0?1.2f:1.f));plus.mem=6;guardBuff=mn(65,guardBuff+22);message("Taş ve Ok    /    +22 kalkan",1.1);}
   else{Hybrid90::spell(e,31);hp=mx(1,hp-6*(has(KB2)?.7f:1)*(has(FK2)?.8f:1));plus.boost=4;redHit=.4;message("Geri tepme    /    Önce Tek Sembol kullan.",1.48);}
   skill.sigil=0;
  }else{
   bool chained=skill.dodged>0;area(31,chained?4.65f:2.45f,0,30);guardBuff=mn(65,guardBuff+12);
   if(chained)message("Kanal Barikatı    /    Kilit uzadı.",1.16);
  }
 }else{
  if(k==1){
   if(skill.focus>0){skill.shield=7;message("Veri Zırhı    /    İlk darbe engellenecek",1.5);}
   if(linked){message("Sistem Ele Geçirme    /    Ücretsiz kilit",1.1);skill.prime=0;}
   lock(e,has(ST2)?5.5:3.5);Hybrid90::spell(e,22);
  }else{
   if(plus.morph<=0)story.hacks++;
   if(plus.morph<=0&&g.threat>=(has(ST4)?80:60)&&(story.hacks*31)%100>=(has(ST1)?90:75)){
    hurt(has(ST1)?8:10);message("Omnis karşılık verdi.",1);return;
   }
   plus.drones=cost==45?2:1;
   if(has(ST5))g.terminals=std::min(2,g.terminals+1);
   if(has(ARCHIVE)&&plus.chain%1000==124){lock(e,4);Hybrid90::spell(e,35);g.obscura+=15;}
   skill.device=hero.x>0;skill.relay=6;skill.nextShot=.18;skill.prime=3.2;
   lock(e,1);Hybrid90::spell(e,15);message("Omnis rölesi ele geçirildi. 6 sn.",1.38);
  }
 }
}
void tickEffects(float dt){
 tickPlus(dt);
 for(float& x:skill.cd)x=mx(0,x-dt);
 for(float* x:{&skill.focus,&skill.armor,&skill.relay,&skill.beam,&skill.prime,&skill.shield,&skill.recharge,&skill.quick,&skill.dodged,&skill.sigil,&skill.burst,&skill.injury})*x=mx(0,*x-dt);
 if(!skill.armor)skill.absorb=0;
 if((skill.relay>0||g.terminals)&&fight.spawn<=0&&(skill.nextShot-=dt)<=0){
  int id=closest();
  if(id>=0){skill.destination=foes[id].pos;skill.beam=.16;impact(foes[id],11*std::max(g.terminals,skill.relay>0?plus.drones:0));}
  skill.nextShot=.91;
 }
}
float ringRadius(){return (1.92f-fight.shock)*6.5f+.37f;}
void identityPulse(){
 if(!fight.seal)return;
 loss(20);
}
void trialAI(float dt){
 auto &e=foes[0];if(e.hp<=0)return;
 fight.age+=dt;e.hit-=dt;e.slash-=dt;fight.blast-=dt;fight.echo-=dt;
 if(fight.spawn>0){fight.spawn=mx(0,fight.spawn-dt);return;}
 float dist=dxz(hero,e.pos);
 V dir=norm(planar(hero-e.pos));
 if(dist>.2)e.yaw=turnTo(dir);
 fight.time+=dt;
 while(fight.time>=.025f){
  fight.time-=.025;fight.trail[fight.index]=hero;fight.index=(fight.index+1)%60;
 }
 if(fight.shock>0){
  fight.shock-=dt;float r=ringRadius();
  if(!fight.hit&&fabsf(dxz(hero,fight.center)-r)<.41f){
   fight.hit=true;hurt(22,true);
   if(page)return;
  }
 }
 if(story.phase==2&&!fight.seal){
  fight.wall-=dt;
  if(fight.wall<=0){
   fight.seal=true;fight.rune=(fight.rune+1)%3;fight.round++;fight.loss=0;fight.pulse=0;
   fight.clock=0;fight.pattern=0;fight.wait=.8;Audio::event(8);
   message("Kalkan geri döndü. Altın mühre git.",1.6);
  }
 }
 if(fight.seal){
  fight.pulse+=dt;
  if(fight.pulse>2.55){fight.pulse-=2.55;identityPulse();if(page)return;}
 }
 e.stun-=dt;
 if(e.stun>0)return;
 if(fight.pattern==0){
  fight.wait-=dt;
  if(!fight.seal&&dist>2.09){
   float pace=story.phase==3?2.76:1.61;
   V goal=e.pos+dir*(dt*pace);
   if(fabsf(goal.x)<3.17&&goal.z> -2.85&&goal.z<8.8&&legal(goal)){
    e.pos=goal;e.stride+=dt*6;
   }
  }
  if(fight.wait>0)return;
  fight.now=hero;fight.past=fight.trail[fight.index];fight.source=e.pos;
  if(story.phase==1){fight.pattern=1;fight.limit=1.38;fight.echo=0;}
  else if(story.phase==2){fight.pattern=2;fight.limit=1.21;}
  else if((fight.round++%2)==0){fight.pattern=3;fight.limit=1.07;}
  else{fight.pattern=4;fight.limit=3.38;}
  fight.clock=fight.limit;Audio::event(10);return;
 }
 float before=fight.clock;fight.clock-=dt;
 if(fight.pattern==1&&before>.65&&fight.clock<=.65){
  fight.echo=.36;fight.last=fight.now;Audio::event(9);
  if(dxz(hero,fight.now)<1.54)hurt(17);
  if(page)return;
 }
 if(fight.clock>0)return;
 e.slash=.295;fight.blast=.46;Audio::event(9);
 if(fight.pattern==1){
  fight.last=fight.past;
  if(dxz(hero,fight.past)<1.88){if(has(AK4)&&((++fight.round)%2))energy(30);else hurt(18);}
 }else if(fight.pattern==2){
  fight.last=fight.now;
  if(dxz(hero,fight.now)<1.57){hurt(16);if(!page)identityPulse();}
 }else if(fight.pattern==3){
  fight.shock=1.92;fight.center=e.pos;fight.hit=false;fight.last=e.pos;
 }else{
  fight.last=hero;hurt(49);
 }
 fight.wait=story.phase==3?.89:1.14;fight.pattern=0;fight.clock=0;
}
