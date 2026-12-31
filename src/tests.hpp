// Deterministic integration pass. No write access to player progress in this mode.
void checkGL(){if(u32 e=glGetError()){fprintf(stderr,"GL: 0x%x\n",e);fail("OpenGL");}}
void expect(bool truth,const char*context){if(!truth)fail(context);}
void march(float x,float z){
 V to={x,0,z};int n=0;
 while(dxz(hero,to)>.048&&n++<1200)move(norm(planar(to-hero))*.042,.016);
 if(dxz(hero,to)>.06){printf("Position %.3f %.3f => %.3f %.3f\n",hero.x,hero.z,x,z);fail("Rota engellendi");}
 camera();
}
// Flood fill on the walkable grid, then traverse with the same collisions as live input.
void approach(V goal){
 if(zone==8&&hero.z>3.61f&&goal.z<2.8f&&!Polity23::permit()){
  approach(Polity23::desks[0]);keyDown(8);expect(page==77,"V23 terminal before interior objective");
  if(Polity23::reputation(Polity23::Primus)>=10&&Polity23::s.heat<25)decide(0);else decide(1);
  expect(Polity23::permit(),"V23 paid or reputation passage");
 }

 constexpr int nx=75,nz=106,total=nx*nz;
 int seen[total]={},queue[total],path[total];
 auto at=[](int i){return V{(i%nx-37)*.25f,0,(i/nx-48)*.25f};};
 int s=0;float best=50;
 for(int i=0;i<total;i++)if(legal(at(i))&&dxz(at(i),hero)<best){s=i;best=dxz(at(i),hero);}
 int front=0,end=1,final=-1;
 queue[0]=s;seen[s]=-1;
 while(front<end){
  int a=queue[front++];
  if(dxz(at(a),goal)<1.42){final=a;break;}
  for(int step:{1,-1,nx,-nx}){
   int b=a+step;if(b<0||b>=total||seen[b]||dxz(at(a),at(b))>.28||!legal(at(b))||!legal(mix(at(a),at(b),.5)))continue;
   seen[b]=a+1;queue[end++]=b;
  }
 }
 expect(final>=0,"Yürünebilir güzergah");
 int n=0;
 while(final!=s){path[n++]=final;final=seen[final]-1;}
 while(n){V p=at(path[--n]);march(p.x,p.z);}
}
void screen(const char*name,bool save){
 if(!name)return;
 render();UI::draw();checkGL();if(save)capture(name);
}
void logicPath(int result,bool save){
 reset();u8 keys[512]={};activate();expect(page==0,"Uzaktan konuşma");
 if(result==0){
  screen("camp.ppm",save);
  float old=yaw;V p=hero;
  keyDown(6);expect(examine,"Karakter inceleme");
  screen("armor.ppm",save);
  keys[29]=1;for(int i=0;i<25;i++)update(.018,keys);
  keys[29]=0;orbit=-.48;
  screen("features.ppm",save);
  orbit=PI-.26;zoomFace=0;screen("weave.ppm",save);
  keyDown(6);expect(!examine&&yaw==old&&dxz(hero,p)==0,"İnceleme sonrası konum");
 }
 march(2.81,4.63);activate();expect(page==1,"Eren");
 if(!result)screen("eren.ppm",save);
 decide(result);decide(result%2);decide(0);
 expect(story.stage==1&&story.origin==result&&story.ritual==!(result%2),"Ritüel");
 march(3.21,2.75);activate();expect(story.herb,"Şifa");
 march(2.76,-4);march(0,-7.28);activate();expect(story.stage==2,"Vapora");
 if(!result)screen("market.ppm",save);
 march(.38,3.24);activate();expect(page==31,"Masa");
 for(int i=0;i<54;i++)update(.02,keys);
 if(!result)screen("cups.ppm",save);
 decide(0);expect(page==3,"Kai");
 if(!result)screen("kai.ppm",save);
 decide(result);decide(0);decide(result%2);decide(0);expect(story.stage==3,"Kai güveni");
 if(result==1){
  for(int i=0;i<3;i++){activate();decide(0);decide(i);}
  expect(page==19,"Takas");decide(0);expect(story.debt==1,"Borç");
 }
 approach(relayPoint);activate();expect(page==34,"Aktarıcı");
 if(!result)screen("signal.ppm",save);
 decide(0);expect(!page&&!g.trace,"Frekans hatası");activate();
 decide(1);decide(2);decide(0);expect(page==35,"Üç alıcı");decide(result);decide(0);
 expect(g.receipt==result+1,"Kopya");approach(exitPoint);activate();expect(story.stage==4,"Sınır");
 if(!result)screen("threshold.ppm",save);
 march(-1,10.8);activate();expect(page==5,"Uyanan");
 decide(result);march(-1.3,4.81);activate();expect(page==6,"İz");
 decide(result%2);decide(2);decide(1);expect(page==7&&story.path<0,"Yol onayı");
 decide(result);decide(0);expect(story.path==result&&page==9,"Yol");
 if(!result)screen("sarka.ppm",save);
 decide(0);
 for(int k=0;k<2400&&page!=11;k++)update(.02,keys);
 expect(page==11&&hp==0,"Yenilgi");
 decide(0);expect(hp==hpMax(),"Yeniden başlama");
 for(int k=0;k<64;k++)update(.02,keys);
 if(!result)screen("duel.ppm",save);
 keyDown(43);keyDown(21);keyDown(12);keyDown(14);
 expect(tact&&actionCount==3,"Taktik plan");
 for(int k=0;k<20;k++)update(.02,keys);
 expect(signal<100,"Sinyal");
 if(!result)screen("tactics.ppm",save);
 keyDown(43);
 int count=0,cleared=0;bool single=false,sealBroken=false,sawRing=false;
 for(;count<7000&&story.stage==6;count++){
  if(testimony()){
   expect(story.phase==cleared+1&&options()==4,"Aşama sırası");
   expect(single&&foes[1].hp==0,"İki Primus");
   if(!result)screen(story.phase==1?"question.ppm":story.phase==2?"identity.ppm":"erasure.ppm",save);
   decide(result==2?3:result);cleared++;tracking=false;
  }
  if(page)break;
  if(!boss()&&(foes[0].hp>0)!=(foes[1].hp>0))single=true;
  int id=closest();if(id<0){update(.02,keys);continue;}
  V goal=fight.seal?links[fight.rune]:foes[id].pos;
  V to=planar(goal-hero);yaw=turnTo(to);keys[26]=len(to)>(fight.seal?.87f:1.68f);
  if(fight.seal&&len(to)<1.26f){keyDown(8);if(!fight.seal)sealBroken=true;}
  if(fight.shock>0)sawRing=true;
  if(hp<hpMax()-38&&potions>0)act(4);
  if(route()!=0&&skill.recharge<=0&&!fight.seal&&charge<=65)keyDown(8);
  if(!fight.seal&&!actionCount&&attackCD<.009&&fight.spawn<=0){
   if(story.phase==3&&fight.pattern==4)act(1);
   else if(charge>=70&&skill.cd[2]<=0&&len(to)<8.9)act(7);
   else if(skill.cd[3]<=0&&charge>=kit[route()][3].cost&&len(to)<7.8)act(3);
   else if(len(to)<2.5)act(stamina>28?1:0);
  }
  update(.02,keys);
 }
 if(page!=12)fprintf(stderr,"path %d step %d phase %d page %d hp %.1f enemy %.1f %.1f, seal %d\n",result,count,story.phase,page,hp,foes[0].hp,foes[1].hp,int(fight.seal));
 expect(cleared==3&&sealBroken&&sawRing,"Karşılaşma zinciri");
 expect(honest()==(result==2),"Üç cevap hatırlandı");
 expect(story.stage==7&&page==12,"Zafer");
 for(int j=0;j<25;j++)update(.02,keys);
 expect(Kit::draw==0,"Bekçi zaferinden sonra silah");
 decide(result);
 approach(teacher);activate();expect(page==21+result*2,"Yol sınavı");
 decide(result==0?1:0);decide(0);expect(story.link==1,"Yol başlangıcı");
 if(result==1){approach(pillars[1]);activate();decide(0);expect(story.debt==2,"Kai kaydı");}
 if(!result){journal=true;screen("log.ppm",save);journal=false;}
 approach(finishSpot);activate();expect(page==13&&story.stage==9,"Final");
 if(!result)screen("outcome.ppm",save);
 decide(0);expect(Road::s.step==(!result?Road::POOL:result==1?Road::ELDER:Road::VERENA),"Yeni bölüm");printf("Tamamlandı | %s | Kai %+d | Can %.0f | %.2f s\n",paths[result],story.trust,hp,count*.02);
}
// Verify combat rules separately from the continuous route tests below.
void progressionChecks(bool save){
 u8 keys[512]={};
 for(int path=0;path<3;path++){
  practice();decide(path);keyDown(19);expect(tree.open,"Ağaç");
  float before=foes[0].delay;update(.2,keys);expect(foes[0].delay==before,"Beceri ekranı duraklatır");
  keyDown(30+(path+1)%3+1);int left=g.bp;keyDown(40);expect(g.bp==left,"Kapalı yol");
  treeTab(path+1);tree.focus=4;learn();expect(g.bp==left,"Ön koşul");
  for(int t:{0,path+1}){
   treeTab(t);for(int i=0;i<20;i++){
    tree.focus=i;int id=t*20+i;
    expect(!barrier(id),"Sıralı erişim");int first=g.bp+g.gxp+g.yp[path];keyDown(40);
    expect(has(id)&&g.bp+g.gxp+g.yp[path]==first-costBP(id)-costG(id)-costY(id),"Düğüm maliyeti");
    int v=g.bp+g.gxp+g.yp[path];keyDown(40);expect(v==g.bp+g.gxp+g.yp[path],"Çift ödeme engeli");
   }
  }
  expect(g.bp==6&&counted(0)==20&&counted(path+1)==20,"Evrensel ve özel 40 beceri");
  if(save){tree.focus=14;screen(path==0?"norm.ppm":path==1?"kunbit.ppm":"omnis.ppm",true);}
  keyDown(19);expect(!tree.open,"Ağaç kapanışı");
  keyDown(23);if(path==1){expect(plus.confirm>0&&!plus.deep,"Onay");keyDown(23);}
  expect(plus.deep,"Ustalık etkin");
  if(path==0){
   float old=hp;hurt(40,true);expect(fabsf(old-hp-17)<.01,"Demir Deri ve Norm Biçimi");
   iFrames=0;hurt(2000);expect(g.spentLife==1&&hp>0,"Darbe Emici");
  }else if(path==1){
   keyDown(28);keyDown(28);expect(g.tradeoff==1,"Beden takası");
   keyDown(30);expect(charge==62,"Sembol maliyeti");
  }else{
   keyDown(21);expect(plus.drones==2&&g.terminals==1&&g.erosion==0,"Çift röle ve özerklik");
  }
  startTrial(2);decide(path);hp=1;guardBuff=iFrames=0;g.spentLife=1;hurt(900);decide(0);
  expect(counted(path+1)==20&&story.phase==2,"Aşama öğrenimi");
 }
 arena=false;
 int expected[]={5,15,0,5,-5,10};
 for(int i=0;i<6;i++){
  newMarket();approach(bookseller);activate();expect(page==30,"Sahaf");decide(1);expect(g.book&&g.vk==25,"Beceri kitabı");
  approach(kai);activate();expect(page==31,"Bardak");decide(i%2);decide(i/2);decide(0);decide(i%2);decide(0);
  expect(story.stage==3&&g.recipients==7&&story.trust==expected[i]&&clues()==1-i%2,"Altı güven sonucu");
  if(i==5){approach(exitPoint);activate();expect(page==33,"İsteğe bağlı kayıt");decide(1);expect(story.stage==4,"Pazar çıkışı");}
 }
 reset();keyDown(19);keyDown(40);expect(g.bp==1,"İlk beceri");
 tree.focus=1;learn();tree.focus=2;learn();expect(!has(HK3)&&g.bp==0,"Yetersiz puan");keyDown(19);reset();
 puts("PASS | 80 düğüm, 3 ustalık, puan ve kilitler, 6 Kai sonucu, kitap, pazar çıkışı");
}

void combatChecks(bool save){
 u8 keys[512]={};
 auto run=[&](int n){for(int i=0;i<n;i++)update(.02f,keys);};
 int codes[]={30,31,32,21};
 for(int path=0;path<3;path++){
  for(int i=0;i<4;i++){
   practice();decide(path);expect(inFight()&&!boss(),"Antrenman yolu");
   float before=charge;
   keyDown(codes[i]);
   expect(skill.cd[i]>0&&charge==(i==2?0:before-kit[path][i].cost),"Yetenek maliyeti");
   float cd=skill.cd[i];keyDown(5);run(40);expect(book&&cd==skill.cd[i],"Yetenek rehberi duraklatma");
   if(!path&&!i)screen("guide.ppm",save);
   keyDown(5);run(40);expect(!book&&skill.cd[i]<cd,"Bekleme süresi");
   float after=charge;keyDown(codes[i]);expect(charge==after,"Çift kullanım");
   if(path&&charge<98){keyDown(8);expect(charge>after,"Kaynak yenileme");}
  }
 }
 practice();decide(1);keyDown(59);expect(showBones,"İskeleti göster");
 if(save)screen("rig.ppm",save);
 keyDown(59);
 // Test pose hierarchy and constant IK segment lengths at several angles.
 for(int role=0;role<8;role++)for(int n=0;n<40;n++){
  Rig::Pose p{};p.build(hero,n*.13f,role,n*.29f,.97f,0,1);
  for(int j=1;j<Rig::Count;j++){
   auto &a=p.j[j];expect(a.parent<j&&a.parent>=0,"Kemik sırası");
   auto &par=p.j[a.parent];
   expect(len(par.p+par.world.world(a.delta)-a.p)<.0001,"Eklem uzayı");
  }
  expect(fabsf(len(p.pt(Rig::LKnee)-p.pt(Rig::LHip))-.427f)<.0001,"Diz bağı");
  expect(fabsf(len(p.pt(Rig::RWrist)-p.pt(Rig::RElbow))-.302f)<.0001,"Dirsek bağı");
 }
 startTrial(1);decide(3);float initial=hp;run(104);
 expect(hp==initial-17&&fight.pattern==1,"Birinci yankı");if(save)screen("time.ppm",save);
 run(35);expect(hp==initial-35,"İkinci yankı");
 startTrial(2);decide(3);run(57);float old=foes[0].hp;
 impact(foes[0],126);expect(foes[0].hp==old&&fight.seal,"Kimlik kalkanı");
 hero=links[(fight.rune+1)%3];keyDown(8);expect(fight.seal,"Yanlış mühür");
 if(save)screen("seal.ppm",save);
 hero=links[fight.rune];keyDown(8);expect(!fight.seal&&fight.wall>11,"Altın mühür");
 keyDown(32);expect(story.scar==3,"Künbit izi");
 int oldRune=fight.rune;
 run(605);expect(fight.seal&&fight.rune!=oldRune,"Mühür yenileme");
 iFrames=0;hurt(1000);expect(page==11,"Bekçi yenilgisi");
 decide(0);expect(story.scar==0&&testimony()&&story.phase==2&&story.answers==3,"Aşama kaydı ve tekrar");
 decide(3);startTrial(3);decide(3);expect(honest()&&foes[0].stun>3,"Dürüst cevap");
 startTrial(3);decide(0);run(135);expect(fight.shock>0,"Şok dalgası");if(save)screen("wave.ppm",save);
 run(54);expect(fight.pattern==4&&fight.hit&&hp==hpMax()-22,"Silinme başladı");if(save)screen("erase.ppm",save);
 hero=foes[0].pos+Z*1.63;keyDown(14);run(22);
 expect(fight.pattern==0&&foes[0].stun>0&&foes[0].hp<healthFor(3)-70,"Silinme kesme");
 startTrial(3);decide(0);run(353);
 expect(hp==hpMax()-71,"Silinme ve halka hasarı");
 arena=false;reset();
 puts("PASS | 12 güç, 8 rol, 320 poz, mühür, yankılar, halka, Silinme, tekrar");
}

// The RPG overlays share the pause state, never the power-point pool.
void lifeChecks(bool save){
 practice();decide(0);int initial=g.bp;
 keyDown(24);expect(folio.mode==1&&tree.open,"Karakter ekranı");keyDown(79);keyDown(40);
 expect(!trained(PERSUADE)&&skillPoints()==40,"Hitabet ön koşulu");
 keyDown(80);keyDown(40);keyDown(79);keyDown(40);
 screen("hitabet.ppm",save);
 keyDown(34);screen("nitelikler.ppm",save);keyDown(18);expect(folio.mode==2,"Meslekler ekranı");
 keyDown(32);keyDown(81);keyDown(40);keyDown(44);
 expect(rpg.bag[ENGINEER]==1&&equipped(ENGINEER)==10,"Röle üretimi");
 screen("meslekler.ppm",save);
 keyDown(33);expect(folio.inventory,"Çanta");keyDown(10);expect(!equipped(ENGINEER),"Çıkar");keyDown(10);
 screen("canta.ppm",save);
 keyDown(41);keyDown(19);expect(tree.open&&folio.mode==0,"Güçlere geçiş");keyDown(19);
 expect(!tree.open&&g.bp==initial&&skillPoints()==38&&workPoints()==47,"Bağımsız puanlar");
 practice();decide(0);
 for(int i=0;i<24;i++){
  int k=skillPoints();spendLife(i);spendLife(i);
  expect(trained(i)&&skillPoints()==k-lifeCost(i),"24 beceri ve tek ödeme");
 }
 expect(skillPoints()==0&&potions==3,"Karakter puanı ve Otacılık");
 for(int i=0;i<12;i++){
  learnWork(i,0);learnWork(i,2);expect(rpg.courses[i]==1,"Üretim ön koşulu");
  produce(i);learnWork(i,1);learnWork(i,2);learnWork(i,3);
  expect(rpg.courses[i]==7&&equipped(i)==craftScale[i]*2,"İnce işçilik");
  produce(i);learnWork(i,3);expect(equipped(i)==craftScale[i]*3,"Ustalık bonusu");
  int before=g.vk;submitOrder(i);submitOrder(i);
  expect(rpg.bag[i]==1&&g.vk==before+24&&rpg.courses[i]==15,"Tek sipariş ve ödeme");
 }
 expect(workPoints()==0&&ordersDone()==12,"48 meslek düğümü");
 arena=false;
 for(int i=0;i<6;i++){
  newMarket();folio.choice=i;remember();folio.choice=(i+1)%6;remember();
  expect(rpg.background==i&&stat(backstories[i].a)==foundations[backstories[i].a]+2,"Kalıcı geçmiş");
  for(int j=0;j<8;j++)for(int z=0;z<5;z++)addStat(j);
  expect(!spare()&&stat(ROOT)<=10&&rpg.attr[BODY]<=3,"Nitelik sınırları");
 }
 newMarket();spendLife(SPEECH);spendLife(PERSUADE);spendLife(NEGOTIATE);expect(bookPrice()==20,"Pazarlık");
 approach(kai);activate();decide(0);decide(0);expect(page==32&&options()==3,"Kai ek seçenek");
 decide(2);decide(0);decide(0);decide(0);expect(story.trust==10&&rpg.word==5,"Kai ikna");
 approach(arbitrator);activate();decide(0);decide(0);expect(page==44,"Başarısız ikna");
 decide(1);approach(exitPoint);activate();expect(page==51,"Esma çıkış uyarısı");
 decide(0);expect(zone==1&&!page,"Pazara dön");
 for(int i=2;i<=6;i++){
  newMarket();int purse=g.vk;
  if(i==2){spendLife(SPEECH);spendLife(PERSUADE);learnWork(MEDIATOR,0);}
  if(i==3){spendLife(SPEECH);spendLife(BLUFF);spendLife(STUDY);}
  if(i==4){spendLife(SPEECH);spendLife(BLUFF);spendLife(THREATS);}
  if(i==5){learnWork(ENGINEER,0);produce(ENGINEER);}
  if(i==6){
   approach(caches[1][2]);march(-2.36,.41);activate();
   expect(rpg.lead&&rpg.material[2]==8,"Hücre kanıtı");
   activate();expect(rpg.material[2]==8,"Tek seferlik hasat");
  }
  approach(arbitrator);activate();expect(page==40,"Esma");decide(0);expect(page==41,"Defter");
  if(i==2)screen("denge.ppm",save);
  if(i==2)decide(0);else if(i<5){decide(1);decide(i-3);}else{decide(2);decide(i==5);}
  int pay[]={0,0,27,27,18,34,12};
  expect(page==47&&rpg.quest==i&&g.vk==purse+pay[i]&&!rpg.bag[ENGINEER]&&!equipped(ENGINEER),"Denge Borcu çözümü");
  decide(0);activate();expect(page==47&&g.vk==purse+pay[i],"Borç iki kez ödenmez");decide(0);
 }
 for(int i=0;i<6;i++)spendLife(i);
 expect(trained(ORATOR),"Usta Hatip");
 story.stage=4;arrive(2);march(-1,10.8);activate();expect(page==5&&options()==3,"Uyanan");
 decide(2);expect(page==49,"Teskin");decide(0);expect(rpg.pledge==1,"Teskin ödülü");
 reset();
 puts("PASS | 24 RPG becerisi, 6 geçmiş, 48 meslek düğümü, 12 sipariş, çanta, Kai, 5 borç çözümü, Uyanan");
}

// Integration checks for the optional Vardün save slot. Exercise real interaction handlers.
void groveChecks(bool save){
 using namespace Grove;
 woodland=true;arena=false;reset();u8 keys[512]={};
 expect(page==60&&zone==3,"Vardün girişi");decide(0);noticeTime=0;
 screen("south.ppm",save);keyDown(13);float stamp=w.seconds;
 update(.04,keys);expect(journal&&stamp==w.seconds,"Haritada dünya zamanı");
 screen("vardun.ppm",save);keyDown(79);keyDown(40);expect(!journal&&w.waypoint==5,"Orman hedefi");
 for(int i=0;i<6;i++){
  positionAt(Grove::master(i)+Z*1.13f);pulse(.01);activate();
  expect(page==61&&talker==i,"Usta iletişimi");decide(2);
  activate();decide(0);int j=jobs[i];
  expect(folio.profession==j&&tree.open&&folio.mode==2&&(rpg.courses[j]&1),"Oba çıraklığı");
  keyDown(44);expect(rpg.bag[j]>0,"Oba üretimi");keyDown(18);
  int old=g.vk;activate();decide(1);expect(!tree.open&&(rpg.orders>>j&1)&&g.vk>old,"Usta siparişi");
 }
 expect(w.visited==7&&w.met==63&&w.gift==63,"Üç oba ve altı usta");
 positionAt(fire(2)+Z*1.32f);activate();expect(page==62,"Ocak");decide(1);
 expect(campAt(hero)==2&&w.waypoint==0,"Keşfedilmiş obaya yürüyüş hedefi");
 for(int i=0;i<3;i++){
  positionAt(nest[i]);activate();expect(page==63&&talker==i,"Kadim can");decide(0);
  int old=g.vk;activate();decide(0);expect(g.vk==old,"Tek seferlik bağ ödülü");
 }
 positionAt(shrine+Z*4);activate();expect(page==64&&w.bonds==7,"Üç can");decide(0);expect(w.ritual,"Ulu Kök");
 w.seconds=36;
 for(int i=0;i<4;i++){
  positionAt(lair[i]+Z*5.3f);pulse(.02);expect(inFight()&&encounter==i&&guardBuff>=30,"Bölge savaşı");
  if(i>=2){
   foes[1].wind=.02;foes[1].aim=hero;float old=hp+guardBuff;
   combat(.03);expect(hp+guardBuff<old,"Mor halka hasarı");
  }
  for(auto &e:foes)impact(e,1400);
  combat(.03);expect(!inFight()&&w.clears[i]==1&&!active(i),"Devriye zaferi");
  positionAt(portal(i)-X*.95f);activate();expect(w.silenced[i],"Yankı taşı");
  positionAt(camps[2]+Z*3.4f);pulse(timeouts[i]+44.5f);expect(!active(i),"Dalga gecikmesi");
  pulse(1);expect(active(i)&&!inFight(),"Güvenli oba ve devriye dönüşü");
 }
 expect(w.kills==8&&w.wards==15,"Dört farklı tehdit");
 positionAt(lair[0]);pulse(1);expect(inFight(),"Yeniden karşılaşma");
 positionAt(lair[0]+Z*17);pulse(.05);expect(!inFight()&&w.kills==8,"Takibin bitişi");
 positionAt(lair[0]);pulse(.02);iFrames=guardBuff=0;hurt(999);expect(page==65,"Obaya dönüş");
 decide(0);expect(!inFight()&&hp==hpMax()&&campAt(hero)==w.last,"Ocakta uyanış");
 positionAt(Grove::caches[0]);activate();expect(w.regrow[0]>w.seconds&&nearObject()!=20,"Toplama");
 pulse(79);expect(nearObject()==20,"Tohum yenilenmesi");
 for(int i=0;i<6;i++){
  int k=sentry[i];positionAt(Grove::master(i)+Z*1.12);pulse(.01);
  activate();decide(1);expect(page==66,"Nöbet desteği");
  if(!i){
   decide(0);expect(!w.favors,"İkna eşiği");
   spendLife(SPEECH);spendLife(PERSUADE);expect(persuade()>=6,"İkna eğitimi");
   activate();decide(1);
  }
  float start=left(k);int old=g.vk;decide(i%2);
  expect((w.favors>>i&1)&&fabsf(left(k)-start-50)<.003&&g.vk==old-i%2*12,"Oba desteği");
  activate();decide(1);expect(!page&&fabsf(left(k)-start-50)<.003,"Tek destek");
 }
 woodland=false;arena=false;reset();
 puts("PASS | Vardün, altı usta ve sipariş, üç bağ, Ulu Kök, dört devriye, gecikme, takip, ocak, toplama");
}

// Walk the navigable grid between objectives, then feed the normal dialogue handlers.
void roadChecks(bool save){
 using namespace Road;
 arena=woodland=directMarket=directRPG=false;shortcut=true;
 u8 keys[512]={};
 auto meet=[&](int step){
  if(s.step!=step||page){printf("expected %d got %d page %d\n",step,s.step,page);fail("Görev sırası");}
  approach(focus());keyDown(8);expect(page==71,"Görev etkileşimi");
 };
 auto pick=[](int n){expect(page&&n<options(),"Görev seçeneği");keyDown(30+n);};
 auto begin=[&](int k){
  reset();expect(page==70,"Kısayol");pick(k);pick(k==0?1:0);pick(0);expect(!page&&s.step>=POOL,"İlk eğitim");
  noticeTime=0;flash=0;
 };
 auto wait=[&](){for(int i=0;i<202;i++)update(.05,keys);expect(s.silence<=0&&page==71&&s.sub==2,"Sessizlik");};
 auto trip=[](){keyDown(13);keyDown(9);};
 auto woman=[&](){
  meet(ELDER);pick(0);pick(1);expect(!s.saved,"Tekrar dene");
  meet(ELDER);pick(0);pick(0);meet(WOMAN);pick(1);expect(!s.round,"Ot önce uygulanamaz");
  for(int j=0;j<3;j++){meet(WOMAN);pick(0);meet(WOMAN);pick(1);}
  expect(s.saved==2&&s.kun==65,"Üç tur");
 };
 begin(0);screen("amber8.ppm",save);
 meet(POOL);pick(0);meet(POOL);pick(0);meet(ECHO);pick(0);
 expect(s.echo&&s.loss==15&&s.mods[CURRENT]==3,"Havuz");
 meet(POOL);pick(0);meet(LISTEN);pick(0);
 keyDown(13);float remain=s.silence;update(.05,keys);expect(remain==s.silence,"Günlük zamanı");keyDown(13);
 wait();pick(1);expect(s.days==1,"Ertesi gün");meet(LISTEN);pick(0);wait();pick(2);pick(2);pick(0);
 meet(PRICE_N);pick(2);expect(s.cost&&s.control&&s.temp==2,"İlk bedel Norm");
 trip();expect(zone==3&&s.forest,"Vardün molası");story.pressure=69;Grove::engage(0);float start=charge;
 energy(10);expect(fabsf(charge-start-12)<.01,"Akım bonusu");tickEffects(2.02);expect(story.pressure==64,"Basınç düşüşü");
 Grove::leave(0);trip();expect(zone==8&&!s.forest,"Luxora dönüş");
 meet(GATE);pick(2);meet(INVITE);pick(1);meet(CROSSING);pick(0);
 expect(s.step==END&&s.syn==5&&g.primus==-15&&g.obscura==20&&!s.temp,"İtiraz, ret");pick(2);
 begin(1);screen("korucular8.ppm",save);woman();meet(CHILD);pick(2);s.roll=59;meet(CHILD);pick(1);
 expect(s.child==2&&s.saved==3&&s.mods[BODY]==1,"Riskli tedavi");
 meet(NYRA);pick(1);pick(0);pick(1);pick(0);expect(s.nyra==15&&s.contract==1,"Nyra");
 meet(PRICE_K);pick(0);pick(1);pick(1);pick(0);pick(0);
 expect(s.cost&&s.offered==2&&s.mods[2]==-1,"Künbit bedeli");
 meet(GATE);pick(1);meet(INVITE);pick(0);meet(AUDIENCE);pick(1);pick(1);
 approach(whisper);activate();expect(page==72,"Genç");pick(2);meet(CROSSING);pick(0);pick(2);
 expect(s.tension==1&&s.syn==10&&s.primusWatch&&g.obscura==5,"Eksik bilgi");
 begin(1);woman();s.roll=30;meet(CHILD);pick(1);expect(s.child==3&&s.mods[ANCHOR]==-2,"Başarısız tedavi");
 begin(1);woman();meet(CHILD);pick(0);expect(s.child==1&&s.saved==2,"İki kişi");
 begin(2);meet(VERENA);pick(2);pick(0);pick(0);pick(0);meet(OFFER);pick(1);pick(0);pick(1);pick(0);
 expect(s.faith>=50&&s.belief==2&&s.ritual&&s.syn==30,"Verena sırrı");
 meet(UPLINK);pick(0);expect(g.erosion>=30&&s.step==MEMORY,"Derin bağlantı");screen("archive8.ppm",save);
 meet(MEMORY);pick(0);meet(QUESTIONS);pick(0);meet(SELF);pick(0);pick(0);
 expect(s.loss==25&&s.questions&&s.self&&s.mods[INTEL]==3,"Dosya izleri");
 meet(PRICE_O);pick(1);pick(1);expect(s.overrideChoice==2&&energyCap()==102,"Override");
 noticeTime=0;flash=0;screen("city8.ppm",save);meet(GATE);pick(0);meet(INVITE);pick(0);
 approach(whisper);activate();pick(1);meet(AUDIENCE);pick(2);pick(0);meet(CIRCLE);pick(0);
 expect(g.primus==5&&g.obscura==-5&&s.syn==45,"Dürüst kayıt");meet(PROOF);pick(0);expect(!s.pieces,"Hatalı kayıt");
 for(int n:{1,0,2}){meet(PROOF);pick(n);}
 meet(REPORT);pick(0);pick(0);expect(s.step==END&&s.side==3&&s.wing==30&&g.primus==-20&&journal,"Kanıt");
 screen("decisions8.ppm",save);keyDown(13);
 shortcut=false;woodland=true;reset();pick(1);trip();expect(page==73,"Orman girişi");pick(0);pick(0);pick(1);
 expect(s.step==ELDER&&zone==6,"Vardün ve Künbit");trip();expect(zone==3,"Serbest dolaşım");
 woodland=false;reset();
 puts("PASS | Yol 02 ve 03, üç bedel, üç Luxora kaydı, YG-03, tedavi sonuçları, Vardün dönüşü");
}

#include "checks9.hpp"
#include "checks10.hpp"
#include "checks11.hpp"
#include "checks12.hpp"
#include "checks13.hpp"
#include "checks14.hpp"
#include "checks15.hpp"
#include "checks16.hpp"
#include "checks17.hpp"
#include "checks18.hpp"
#include "checks19.hpp"
#include "checks21.hpp"
#include "checks22.hpp"
#include "checks23.hpp"
#include "checks24.hpp"
#include "checks25.hpp"
#include "checks26.hpp"
#include "checks27.hpp"
#include "checks28.hpp"
#include "checks29.hpp"
void tests(bool save){
 pigmentChecks(save);
 visualChecks(false);
 feelChecks(false);
 defenseChecks(false);
 politicsChecks(false);
 raidChecks(false);
 evacChecks(false);
 motionChecks(false);
 frontierChecks(save);
 livingChecks(save);
 societyChecks(save);
 artisanChecks(save);
 relicChecks(save);
 costumeChecks(save);
 finaleChecks(save);
 faultChecks(save);
 gearChecks(save);
 roadChecks(save);
 groveChecks(save);
 lifeChecks(save);
 progressionChecks(save);combatChecks(save);
 for(int i=0;i<3;i++)logicPath(i,save);
 reset();menu=true;screen("options.ppm",save);menu=false;
 for(int i=0;i<3;i++){
  quality=i;resize();cameraMode=i;positionAt({0,0,11.42});
  screen(i==0?"lite.ppm":i==1?"highview.ppm":"fps.ppm",save);
 }
 puts("PASS");
}
#include "checks30.hpp"
#include "checks31.hpp"
#include "checks32.hpp"
#include "checks33.hpp"

#include "checks34.hpp"

#include "checks35.hpp"

#include "checks36.hpp"

#include "checks47.hpp"
#include "checks48.hpp"
#include "checks49.hpp"
#include "checks50.hpp"
#include "checks58.hpp"

#include "checks59.hpp"

#include "checks66.hpp"

#include "checks67.hpp"

#include "checks72.hpp"
#include "checks74.hpp"

#include "checks75.hpp"
#include "checks76.hpp"
#include "checks77.hpp"
#include "checks84.hpp"
#include "checks85.hpp"
#include "checks86.hpp"
#include "checks87.hpp"
#include "checks90.hpp"
#include "checks93.hpp"
#include "checks96.hpp"
#include "checks97.hpp"
#include "checks98.hpp"
#include "checks99.hpp"
#include "checks100.hpp"
#include "checks101.hpp"
#include "checks102.hpp"
#include "checks105.hpp"
#include "checks108.hpp"
#include "checks111.hpp"
#include "checks114.hpp"
#include "checks117.hpp"
#include "checks120.hpp"
#include "checks123.hpp"
#include "checks126.hpp"
