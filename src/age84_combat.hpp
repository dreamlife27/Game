namespace Age84 {
bool confused(int j){return enabled()&&confuse[j]>0;}
float enemyScale(int j){return enabled()&&weak[j]>0?.65f:1.f;}
void finishFight(){linkTime[0]=linkTime[1]=0;rhythm=false;activeProp=-1;showProp=allyTime=allyPulse=ward=focus=0;for(float &n:weak)n=0;for(float &n:confuse)n=0;combatZone=-1;}
bool readyFight(){return enabled()&&story.path>=0&&inFight()&&!page&&!menu&&!tact&&hp>0&&fight.spawn<=0&&!(boss()&&fight.seal)&&!Evac25::carrying();}
bool visible(int j,float lo,float hi,V origin){
 if(foes[j].hp<=0)return false;float d=dxz(origin,foes[j].pos);V end;
 return d>=lo&&d<=hi&&shotClear(origin+Y*1.25f,foes[j].pos+Y*1.25f,end)&&(!Stealth77::tactical()||Stealth77::clear(origin,foes[j].pos,1.25f,1.25f));
}
int target(float lo,float hi,V at){int pick=-1;float d=1e6f;for(int j=0;j<2;j++)if(visible(j,lo,hi,at)&&dxz(at,foes[j].pos)<d){pick=j;d=dxz(at,foes[j].pos);}return pick;}
float cost(int i){return Spirit85::cost()*tools[i].cost*(specialization()==0&&route()==0?1.f-.06f*rank():1.f);}
float power(int i){return Spirit85::power()*(1.f+.20f*(s.grade[i]-1))*damageScale()*(specialization()==0&&route()==1?1.08f:1.f);}
float duration(float base){return Spirit85::duration()*base*(specialization()==1?1.f+.15f*rank():1.f);}
void visual(int i,V pos,float radius){
 auto c=tools[i].color;CombatFX::emit(pos+Y*1.15f,c,22,2.5f,.75f,1);CombatFX::wave(pos+Y*.08f,c,radius,.65f,1);Feel21::light(pos+Y*1.2f,c,.20f);
}
void mark(int i,int j,float dmg,float slow,float w,float c){
 auto &e=foes[j];V tint=tools[i].color;CombatFX::beam(hero+Y*1.3f,e.pos+Y*1.25f,tint,.36f,.06f,1);
 if(dmg>0)impact(e,dmg*power(i),0,false);
 if(!boss()){if(slow>0){e.stun=mx(e.stun,slow);e.wind=0;Feel21::reactions[j].drag=mx(Feel21::reactions[j].drag,duration(2.5f));}weak[j]=mx(weak[j],duration(w));confuse[j]=mx(confuse[j],duration(c)*(route()==2&&specialization()==0?1.f+.18f*rank():1.f));}
 visual(i,e.pos,1.6f);
}
float interval(){return 60.f/Raid24::s.tempo;}
int expected(){return noteIndex%4;}
void summon(){
 // A bounded autonomous companion, not a third slot in the enemy array.
 if(cooldown[0]>0||allyTime>0||target(0,8,hero)<0||charge<12)return;
 energy(-12);allyTime=duration(9+Spirit85::summonTime()+(route()==1?rank()*2:0));allyPulse=.3f;allyPos=hero+flat(yaw)*1.2f;allyPos.y=floorY(allyPos);cooldown[0]=22;visual(0,allyPos,2.8f);Spirit85::rite(0,1);message("Kara Duvar yankısı müttefik oldu!",2);
}
void strike(int n){
 if(!rhythm||!readyFight())return;
 float window=interval()*.23f;if(n!=expected()||fabsf(ritualClock-beat)>window){combo=0;message("Ritim kaçtı / sıradaki notayı izle.",.65f);return;}
 if(charge<cost(0)||stamina<3){combo=0;message("Davul için enerji veya nefes eksik.",.8);return;}
 energy(-cost(0));stamina-=3;combo++;lastNote=n;noteIndex++;beat+=interval();Drum24::lane=n;Drum24::swing=1;Audio::Samples::play(n);Stealth77::sound(10);showProp=.75f;activeProp=0;visual(0,hero,8);
 if(n==0){guardBuff=mn(65,guardBuff+12*power(0));ward=duration(3.5f);}
 if(n==1)for(int j=0;j<2;j++)if(visible(j,0,8,hero))mark(0,j,0,.26f,4,0);
 if(n==2)for(int j=0;j<2;j++)if(visible(j,0,8,hero))mark(0,j,14,.22f,0,0);
 if(n==3&&combo>=4){summon();combo=0;}Spirit85::rite(0);
}
void start(){
 if(!inFight()&&enabled()&&zone==3&&!Grove::field()&&Grove::campAt(hero)<0&&story.path>=0&&!overlay()&&s.selected>0&&s.selected!=6&&s.selected!=7&&!Evac25::carrying()&&Road::s.step!=Road::SORTIE){
  int i=s.selected;auto d=tools[i];int pick=-1;float best=1e6f;
  if(cooldown[i]>0||charge<cost(i)||stamina<5||attackCD>.01f)return;
  for(int k=0;k<Grove::threatCount;k++)if(Grove::active(k)&&Grove::w.seconds-Grove::emerged(k)>2.2f)for(int j=0;j<2;j++)if(Stealth77::fraction(k,j)>0){
   V p=Stealth77::point(k,j);float range=dxz(hero,p);
   if(range>=d.min&&range<=d.max&&range<best&&Stealth77::clear(hero,p,1.25f,1.25f)){best=range;pick=k;}
  }
  if(pick>=0)Grove::engage(pick);else {message("Görüş hattında, ritüel menzilinde devriye yok.",2);return;}
 }
 if(!readyFight()||connecting||evade>0||Defense22::guard||Feel21::pending>=0)return;
 int i=s.selected;auto d=tools[i];
 if(i==0){if(rhythm){rhythm=false;activeProp=-1;showProp=0;return;}if(charge<6)return;rhythm=true;combatZone=zone;activeProp=0;showProp=1;ritualClock=0;beat=interval();noteIndex=combo=0;lastNote=-1;message("1 merkez / 2 kenar / 3 tok / 4 çağrı. İşaret çizgisini izle.",3);return;}
 if(cooldown[i]>0||charge<cost(i)||stamina<5||attackCD>.01f){message("Ritüel soğuyor veya enerji eksik.",1);return;}
 int j=target(d.min,d.max,hero);
 if(i!=6&&i!=7&&j<0){message("Ritüel menzilinde, görüş hattında hedef yok.",1.5);return;}
 if(i==7&&hp>=hpMax()&&guardBuff>=50){message("Can ve koruma dolu.",1.4);return;}
 rhythm=false;combatZone=zone;energy(-cost(i));stamina-=5;cooldown[i]=d.cd* (specialization()==0&&route()==0?1.f-.06f*rank():1.f);activeProp=i;showProp=1.5f;attackCD=.55f;castTimer=.55f;
 Audio::Samples::play(i%4,.9f);visual(i,hero,mx(1,d.max*.5f));Stealth77::sound(i==1?3:8);
 switch(i){
 case 1:mark(i,j,8,.2f,4,5.5f);break;
 case 2:mark(i,j,10,0,7,0);break;
 case 3:for(int k=0;k<2;k++)if(visible(k,0,5,hero))mark(i,k,12,.85f,2,0);break;
 case 4:{mark(i,j,32,.45f,0,0);if(!boss())shift(foes[j].pos,norm(planar(foes[j].pos-hero))*1.15f);break;}
 case 5:{mark(i,j,15,.45f,0,0);if(!boss())shift(foes[j].pos,norm(planar(hero-foes[j].pos))*mn(1.2f,mx(0,dxz(hero,foes[j].pos)-1.3f)));break;}
 case 6:ward=duration(7);guardBuff=mn(65,guardBuff+18*power(i));for(int k=0;k<2;k++)if(visible(k,0,5,hero))mark(i,k,5,0,3,3);break;
 case 7:hp=mn(hpMax(),hp+26*power(i));ward=duration(8);guardBuff=mn(65,guardBuff+10*power(i));break;
 case 8:mark(i,j,12,.7f,6,3.5f);break;
 case 9:mark(i,j,30,1.05f,0,0);break;
 }
 Spirit85::rite(i);message(d.name,1.5f);
}
void tick(float dt){
 if(!enabled())return;for(float &v:cooldown)v=mx(0,v-dt);
 if(!inFight()||hp<=0||combatZone!=zone&&combatZone>=0){finishFight();return;}
 for(float &v:linkTime)v=mx(0,v-dt);
 for(float &v:weak)v=mx(0,v-dt);for(float &v:confuse)v=mx(0,v-dt);
 ward=mx(0,ward-dt);showProp=mx(0,showProp-dt);
 if(rhythm){
  ritualClock+=dt;Drum24::swing=mx(0,Drum24::swing-dt*4);
  if(ritualClock>beat+interval()*.23f){noteIndex++;beat+=interval();combo=0;lastNote=-1;}
  showProp=1;
 }
 if(allyTime>0){allyTime=mx(0,allyTime-dt);allyPulse-=dt;
  int j=target(0,11,allyPos);V dest=j<0?hero:foes[j].pos;V d=planar(dest-allyPos);
  if(len(d)>1.6f){V p=allyPos+norm(d)*mn(dt*3.5f,len(d)-1.6f);if(legal(p))allyPos=p;else{V q=allyPos+norm(cross(d,Y))*dt*2.3f;if(legal(q))allyPos=q;}}allyPos.y=floorY(allyPos);
  if(allyPulse<=0){allyPulse=1.25f;if(j>=0&&visible(j,0,4.5f,allyPos)){CombatFX::beam(allyPos+Y*.8f,foes[j].pos+Y,tools[0].color,.33f,.07f,1);impact(foes[j],9*power(0)*Spirit85::allyDamage(),0,false);CombatFX::emit(foes[j].pos+Y,tools[0].color,12,2,.45f,1);}}
 }
}
}
