void checks66(bool save){
 namespace Q=Frontier66;
 Slice58::active=false;woodland=arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;Scenes48::testMode=false;Chronicle49::testMode=false;
 reset();menu=false;openPage(0);story.origin=0;story.stage=3;arrive(1);g.receipt=1;
 // V60: phase follows displacement, and every place remains reachable.
 for(int i=0;i<City59::count;i++)for(int t=0;t<680;t++){
  auto a=City59::sample(i,t*.1f),b=City59::sample(i,(t+1)*.1f);
  expect(legal(a.p)&&std::isfinite(a.stride)&&dxz(a.p,b.p)<.16f,"V60 legal smooth NPC motion");
  if(a.phase!=1&&b.phase==a.phase)expect(fabsf(Motion26::angleDelta(b.stride,a.stride))<.002f,"V60 idle stable gait phase");
 }
 // V61: exact new layer count is already checked by pbr19 and shader compile.
 for(const char* n:{"data/pbr19.rgb","data/pbr19-nr.rgb"}){FILE*f=fopen(n,"rb");expect(f!=nullptr,"V61 PBR file");fseek(f,0,SEEK_END);expect(ftell(f)==63L*512*512*3,"V61 63 independent layers");fclose(f);}
 auto captureAt=[&](const char* name,V from,V to){eye=from;V v=norm(to-from);yaw=turnTo(v);pitch=asinf(v.y);fov=58;shadowDirty=true;screen(name,save);};
 Art50::enabled=true;Art50::forced=1;Weather30::preset=0;Weather30::advance(zone,12,0,true);
 positionAt({0,0,7.6f});showHUD=false;noticeTime=sceneTitle=0;
 captureAt("v66-pazar.ppm",hero+V{.4f,2.1f,3.1f},hero+V{0,1.3f,-8.f});
 captureAt("v66-malzeme.ppm",V{2.15f,1.9f,1.0f},V{4.85f,1.44f,-.15f});
 captureAt("v66-karakter.ppm",hero+V{.52f,1.55f,-1.30f},hero+Y*1.43f);
 showHUD=true;
 // V65: real prompts, staged evidence and choices. User can defer with no reward.
 for(int i=0;i<4;i++){
  positionAt(Q::target());expect(legal(hero)&&nearObject()==Q::first+i,"V65 quest point accessible");activate();expect(page==Q::pg+i,"V65 actual evidence dialogue");
  if(i==0){decide(1);expect(Q::s.stage==0,"V65 decline no progress");activate();}
  if(i==3&&save)screen("v66-karar.ppm",true);
  decide(0);expect(Q::s.stage==i+1,"V65 progression");
 }
 expect(Q::s.choice==1&&Polity23::reputation(Polity23::Cogs)>=12&&Polity23::reputation(Polity23::Primus)<=-10,"V65 choice political consequence");
 // Save and re-open an early city without altering existing player save.
 Grove::w.seconds=94.5f;Society::advance(Grove::w.seconds);char original[4096];snprintf(original,sizeof(original),"%s",saveFile);
 snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v66-check-%ld.dat",long(getpid()));
 bool old=testing;testing=false;saveHealth=0;expect(writeGame(false),"V66 write");testing=old;
 Q::s=Q::State{};Grove::w.seconds=0;expect(readGame(saveFile,false),"V66 read CRC");
 expect(Q::s.stage==4&&Q::s.choice==1&&fabsf(Grove::w.seconds-94.5f)<.01,"V66 early clock + quest restore");
 unlink(saveFile);char lock[4150];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 story.stage=4;arrive(2);positionAt(Q::target());expect(legal(hero)&&nearObject()==Q::first+4,"V65 witness accessible");activate();decide(0);expect(Q::s.stage==5&&Q::s.valid(),"V65 durable completion");
 // V63 pact conflict actually prevents official entry and rejects a fee.
 arrive(8);Polity23::s.pledge[Polity23::Obscura]=1;Polity23::s.heat=0;Polity23::s.rep[Polity23::Primus]=30;Polity23::s.permit=1;
 expect(!Polity23::permit()&&Polity23::rivalPact(Polity23::Primus),"V63 rival treaty suspends central permission");
 g.vk=60;Polity23::routeDesk=0;Polity23::apply(77,1);expect(g.vk==60&&!Polity23::permit(),"V63 no charge for rejected permit");
 Polity23::s.pledge[Polity23::Obscura]=0;expect(Polity23::permit(),"V63 neutral permit restores");
 // V62: wall sentinels schedule outside V59 range, cannot spawn on top of player.
 woodland=true;reset();decide(0);Grove::w.seconds=100;for(int i=0;i<4;i++)Grove::w.next[i]=Grove::w.emergence[i]=10000;
 V entry=Grove::lair[10]-X*36;for(int i=0;i<12&&!Grove::pass(entry);i++)entry=Grove::lair[10]-X*36+Z*(i+1);
 expect(Grove::pass(entry),"V62 approach");positionAt(entry);Grove::pulse(.05f);
 expect(!Grove::dormant(10)&&!Grove::active(10),"V62 expanded warning perimeter");
 positionAt(Grove::portal(10));Grove::pulse(5.f);expect(!Grove::active(10),"V62 spawn safety");
 positionAt(entry);Grove::pulse(2.f);expect(Grove::active(10),"V62 wall activates");
 for(int i=0;i<50;i++){Grove::w.seconds+=.1f;for(int j=0;j<2;j++)expect(Grove::pass(Grove::patrol(10,j)),"V62 patrol navigable");}
 positionAt(Grove::lair[10]);Grove::pulse(.02f);expect(inFight(),"V62 real fight");
 // V64: actual feedback pool is bounded and contact creates visible ring.
 CombatFX::clear();Feel21::contact(foes[0].pos+Y,Feel21::Spirit,Feel21::Magic,true,true);
 int rings=0,particles=0;for(auto v:CombatFX::w)rings+=v.life>0;for(auto v:CombatFX::p)particles+=v.life>0;
 expect(rings>0&&particles>0&&particles<=CombatFX::budget(),"V64 feedback bounded");
 V look=foes[0].pos;captureAt("v66-duvar.ppm",hero+V{-2.3f,2.9f,3.f},look+Y);
 // V66 governor remains bounded; real captures exercised render and GL checks above.
 Tech33::Governor governor;for(int i=0;i<300;i++)governor.sample(90,33.3);
 expect(governor.scale>=.65&&governor.scale<1,"V66 adaptive quality floor");
 printf("PASS V60–V66 / distance NPC gait, 63 PBR layers, 5 quest stages, politics, CRC save + clock, wall warnings/patrol, feedback budget, GL, adaptive floor\n");
}
