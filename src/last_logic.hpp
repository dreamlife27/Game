void settle(int i,int a){
 pact.votes[i]=a+1;
 if(i==0){if(!a){s.wing+=30;g.primus-=20;s.primusWatch=1;if(s.side!=3)s.tension+=2;}else if(a==2)s.syn+=10;}
 if(i==1){s.cogs+=a==0?30:a==1?15:-10;if(Chronicle49::s.choices[2]&&a<2)s.cogs+=5;}
 if(i==2){if(!a){story.trust+=3;if(Chronicle49::s.choices[1]==1){story.trust+=5;Polity23::change(Polity23::Vapora,4);}}else if(a==1)g.vk+=18;}
 enter(voted()<2?LETTERS:SORTIE,true);message(outcome(i));
}
void breachWon(){
 pact.battle=2;s.forest=0;reward(8);enter(TRIAL1,true);hp=hpMax();
 message("Muhafızlar düştü.   /   +23 VK     Yola özel sınamalar açıldı.",4);
}
void lastApply(int a){
 auto &p=pact;
 switch(s.step){
 case LETTERS:enter(WING+district(a),true);break;
 case WING:case COGS:case VOTE:settle(s.step-WING,a);break;
 case SORTIE:
  if(!a){
   savePosition();s.forest=1;Grove::ex.fields=0;p.battle=1;
   auto &w=Grove::w;
   w.location={179,0,-80};w.view=PI*.5;w.life=hpMax();w.stock=std::max(3,w.stock);w.waypoint=8;
   w.next[2]=w.emergence[2]=w.seconds;Grove::begin(true);
   message("Yarığa ilerle.   /   Sol tık vur    Boşluk kaç    R güç    G iyileş    J ardından F geri çekil",7);
  }else if(routePass()){p.battle=3;reward(8);enter(TRIAL1,true);message("Hattı çatışma çıkmadan kestin.");}
  else message("U ile Pazarlık öğren veya muhafızlarla yüzleş.",4);
  break;
 case TRIAL1:
  p.task[0]=a+1;
  if(!route()&&!a)data.sarka+=10;
  if(route()==1&&!a)pressureAdd(10);
  if(route()==2){if(a==2)story.trust+=5;s.cogs+=a?10:-10;}
  enter(TRIAL2,true);break;
 case TRIAL2:
  p.task[1]=a+1;
  if(!route())s.mods[a?CURRENT:ANCHOR]+=3;
  if(route()==1)message(a?"Tam onay çıkmadı.":"Konsey tam onay verdi.");
  enter(OATH,true);break;
 case OATH:
  if(route()==1&&!a&&p.task[0]!=1&&p.task[1]!=1){enter(TRIAL2,true);message("İpucu   /   Bitig, Kün, Tört, Su");break;}
  p.task[2]=a+1;enter(VOICE,true);break;
 case VOICE:
  p.voice=a+1;
  if(!route()&&a==2)pressureAdd(30);
  if(route()==1&&!a)s.mods[ANCHOR]+=2;
  if(route()==2)g.erosion=std::clamp(g.erosion+(a==1?20:a==0?-10:0),0,100);
  reward(9);enter(GRID,true);message("Kırmızı ışınlara yakalanma.    /    R   Yol gücü     E   Röle",6);break;
 case FILEZERO:
  if(!s.sub){if(!a)again(1);}
  else if(s.sub==1){
   if(unlocked(a))again(2+a);
   else{s.sub=0;message("Bu son kapalı. J ile önceki kararlarını incele.",4);}
  }else if(a)again(1);
  else{p.ending=s.sub-1;reward(10);
   Grove::ex.fields=0;Grove::w.waypoint=0;Grove::w.location=Grove::camps[0]+Z*3.4f;Grove::w.view=0;Grove::w.life=hpMax();enter(CODA);journal=true;cursorMode();Audio::event(3);}
  break;
 case CODA:if(!a){journal=true;cursorMode();}else if(a==1)travel();break;
 }
}
float width(){return 1.56f+.6f*(pact.voice==2)+.35f*(pact.votes[1]==1)+.28f*std::min(5,pact.attempts)+(difficulty==0?.72f:difficulty==2?-.36f:0)+(pact.power>0&&route()==1?3.8f:0);}
void signalPower(){
 if(pact.cooldown>0){message("Yol gücü doluyor.",.75);return;}
 pact.power=(route()==2?1.74f:route()==1?3.5f:2.55f)+(pact.voice==1?1.f:0.f);
 pact.cooldown=6.25f-(pact.voice==3?2:0)-(pact.votes[0]==1?.75f:0);
 Audio::event(1);message(!route()?"Norm perdesi   /   Işınlar içinden geç.":route()==1?"Tört   /   Açıklıklar genişledi.":"Kesinti   /   Tüm tarayıcılar durdu.",1.25);
}
void siegeTick(float dt){
 pact.power=mx(0,pact.power-dt);pact.cooldown=mx(0,pact.cooldown-dt);
 if(route()==2&&pact.power>0)return;
 pact.cycle=fmodf(pact.cycle+dt*(difficulty==0?.71f:difficulty==2?1.19f:1.f),TAU*10);
 if(!route()&&pact.power>0)return;
 for(int i=pact.picks;i<3;i++)if(fabsf(hero.z-planeAt(i))<.37&&fabsf(hero.x-slit(i))>width()){
  pact.attempts++;pact.cooldown=0;Audio::event(9);redHit=.55f;
  positionAt(pact.picks?relays[pact.picks-1]+Z*.71:V{0,.323,10.72});
  message("Tarama seni gördü.   /   Son röleye döndün. Geçişte R kullan.",2.5);break;
 }
}
void takeRelay(){
 pact.picks++;pact.cooldown=0;pact.power=0;flash=.14f;Audio::event(3);
 if(pact.picks==3){
  pact.clean=pact.attempts==0;g.vk+=pact.clean?30:10;enter(FILEZERO);
  message(pact.clean?"İzsiz geçiş   /   +30 VK     E ile dosyayı aç.":"Arşiv açıldı.   /   +10 VK     E ile dosyayı aç.");
 }else message("Röle bağlandı.    /    R yeniden hazır.",1.6);
 checkpoint();
}
