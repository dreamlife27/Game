void scenes48Checks(bool save){
 namespace S=Scenes48;
 woodland=arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;
 Polity23::preview=Raid24::preview=Motion26::preview=false;menu=Hub::open=false;S::testMode=true;Evac25::liveTest=true;
 reset();S::startOrResume();expect(S::morning()&&!Raid24::active,"V48 peaceful prologue");
 auto use=[](int k){approach(S::target());expect(nearObject()==k,"V48 reachable objective");keyDown(8);};
 use(880);expect(page==87,"V48 Yalin dialogue");screen("v48-yalin.ppm",save);decide(0);
 use(881);expect(page==88,"V48 physical lens");screen("v48-mercek.ppm",save);decide(0);expect(page==88&&S::s.intro==1,"V48 lens wrong answer retry");decide(1);
 use(882);expect(page==89,"V48 provision");decide(1);
 use(883);expect(page==90,"V48 Eren encounter");decide(0);expect(!Raid24::active&&S::s.intro==4,"V48 manual transition");
 use(884);expect(Raid24::active&&S::s.intro==5,"V48 bed triggers original cinematic");
 int stock=rpg.material[1];Raid24::finish();expect(Raid24::s.seen&&Evac25::s.enabled&&rpg.material[1]==stock+2,"V48 supplies survive raid");
 story.origin=0;story.stage=3;g.receipt=1;arrive(1);expect(S::marketTask(),"V48 market opens");
 approach(exitPoint);expect(nearObject()==895,"V48 market cannot skip evidence");keyDown(8);expect(story.stage==3,"V48 market gate");
 use(885);expect(S::s.market==1,"V48 first physical cargo");
 use(886);expect(S::s.market==3,"V48 second physical cargo");
 use(887);expect(page==91,"V48 ledger");screen("v48-sevk.ppm",save);decide(0);expect(page==91&&!S::s.ledger,"V48 freight false answer");decide(1);expect(S::s.ledger,"V48 verified freight");
 approach(exitPoint);keyDown(8);expect(story.stage==4&&zone==2,"V48 original Node entry");
 approach(border);expect(nearObject()==896,"V48 rescue gate");keyDown(8);expect(story.stage==4,"V48 rescue cannot skip");
 use(888);use(889);expect(page==92,"V48 capsule authorization");
 decide(2);expect(page==92&&S::s.rescue==1,"V48 no fabricated consent");decide(0);expect(S::s.rescue==2&&S::s.method==1,"V48 quiet release");
 use(890);expect(page==93,"V48 meet Ilkin");screen("v48-ilkin.ppm",save);decide(0);
 expect(S::s.rescue==3,"V48 escort on foot");
 positionAt({0,0,11.6f});for(int i=0;i<240;i++)S::tick(1.f/60);expect(S::s.progress==0,"V48 Ilkin waits for player");
 int rep=Polity23::reputation(Polity23::Cogs);Polity23::crouch=true;
 for(int i=0;i<3;i++)expect(legal(S::route[i])&&legal(mix(S::route[i],S::route[i+1],.5f)),"V48 escort path walkable");
 // Real collision traversal to every waypoint; the companion progresses on fixed ticks.
 for(int i=1;i<=3;i++){
  march(S::route[i].x,S::route[i].z);
  for(int n=0;n<360&&S::s.progress<float(i)-.012f;n++)S::tick(1.f/60);
  if(i==1){yaw=turnTo(S::ilkin()-hero);camera();screen("v48-refakat.ppm",save);}
 }
 // The last .6 m is completed by leaving room ahead of the companion.
 march(4.55f,12.65f);for(int n=0;n<180&&S::s.rescue!=4;n++)S::tick(1.f/60);
 expect(S::s.rescue==4&&S::s.progress==3&&Polity23::reputation(Polity23::Cogs)==rep+10&&!S::s.alarm,"V48 quiet escort completes / reputation");
 yaw=turnTo(S::ilkin()-hero);camera();screen("v48-guvenli.ppm",save);expect(strstr(Lore47::fact(2),"sessizce"),"V48 journal records result");
 approach(border);keyDown(8);expect(page==6,"V48 original wall encounter available");openPage(0);
 // Isolated actual serialization + migration (current state). Existing saves never touched.
 char old[4096];snprintf(old,sizeof(old),"%s",saveFile);snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-scenes48-%ld.dat",long(getpid()));
 Evac25::s=Evac25::State{};bool prev=testing;testing=false;saveHealth=0;bool wrote=writeGame(false);testing=prev;expect(wrote,"V48 save");
 auto data=S::s;S::s=S::State{};expect(readGame(saveFile,false)&&S::s.rescue==4&&S::s.ledger==1&&S::s.provision==2,"V48 state CRC restoration");
 expect(S::s.valid()&&data.valid(),"V48 valid state");
 FILE*f=fopen(saveFile,"rb");expect(f,"V48 save file");fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);std::vector<u8> b(size);expect(fread(b.data(),1,b.size(),f)==b.size(),"V48 read save");fclose(f);
 size_t at=b.size()-sizeof(Road::State)-4-sizeof(Road::Pact)-sizeof(Road::Trace)-sizeof(S::State)-sizeof(Chronicle49::State);b.erase(b.begin()+at,b.begin()+at+sizeof(S::State)+sizeof(Chronicle49::State));
 size_t footer=b.size()-sizeof(Road::State)-4;u32 crc=crc32(0,b.data(),footer);crc=crc32(crc,b.data()+footer+4,sizeof(Road::State));memcpy(b.data()+footer,&crc,4);
 char legacy[4096];snprintf(legacy,sizeof(legacy),"/tmp/veraxis-scenes48-legacy-%ld.dat",long(getpid()));f=fopen(legacy,"wb");expect(f&&fwrite(b.data(),1,b.size(),f)==b.size()&&!fclose(f),"V48 synthetic V47 envelope");
 expect(readGame(legacy,false)&&S::s.intro==0&&S::s.rescue==0&&story.stage==4,"V48 legacy migration");
 unlink(legacy);unlink(saveFile);char lock[4140];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",old);saveHealth=0;
 // Separate legitimate alternate branch and caught stealth: never grind reputation twice.
 S::s=S::State{};story.stage=4;arrive(2);int primus=Polity23::reputation(Polity23::Primus);
 use(888);use(889);decide(1);expect(S::s.method==2&&Polity23::reputation(Polity23::Primus)==primus-3,"V48 open evacuation political cost");
 use(890);decide(0);Polity23::crouch=false;positionAt(S::route[1]);
 for(int i=0;i<180;i++)S::tick(1.f/60);expect(S::s.progress>0&&!S::s.alarm,"V48 public route no hidden alarm");
 expect(S::s.valid(),"V48 mid-escort state valid");
 S::testMode=false;Evac25::liveTest=false;Polity23::crouch=false;printf("V48 PASS / 3 playable sequences / evidence retry / escort / faction / saves / V47 migration\n");checkGL();reset();
}
