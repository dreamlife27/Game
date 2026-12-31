void checks74(bool save){
 namespace B=Border74;namespace P=Polity23;
 Slice58::active=false;woodland=arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;Scenes48::testMode=false;Chronicle49::testMode=false;reset();B::testMode=true;
 menu=false;showHUD=true;story.origin=0;story.path=0;story.stage=9;story.link=1;story.ritual=1;Road::s.step=Road::PRICE_N;
 arrive(10);positionAt({0,.323f,7.2f});P::s.rep[P::Primus]=15;g.vk=80;
 Road::enter(Road::GATE,true);expect(B::s.phase==1&&zone==10&&Road::s.step==Road::GATE,"V74 quest advances but does not teleport");
 activate();expect(zone==10,"V74 remote gate rejected");
 positionAt(B::target());expect(legal(hero)&&nearObject()==B::object,"V74 source gate reachable");activate();expect(zone==20&&B::s.phase==2,"V74 corridor enters");
 expect(!legal({0,.323f,0})&&!legal({-5.2f,.323f,0}),"V74 locked barrier collision");
 screen("v74-kara-yolu.ppm",save);
 positionAt(B::target());activate();expect(page==B::pg,"V74 real guard dialogue");screen("v74-kimlik.ppm",save);
 // hostile pact/embargo cannot buy a permit, but humanitarian route consumes inputs.
 P::bond(P::Outnodes,P::Primus,-35);P::s.supply[P::Primus]=20;int cash=g.vk;
 decide(1);expect(!B::s.permit&&g.vk==cash,"V74 embargo refuses paid entry without debit");
 rpg.material[1]=2;rpg.material[2]=2;activate();decide(2);expect(B::s.permit==1&&rpg.material[1]==1&&rpg.material[2]==1&&P::s.supply[P::Primus]==24,"V74 humanitarian supply and inventory");
 expect(legal({0,.323f,0})&&!legal({-5.2f,.323f,0}),"V74 licensed lane collision");
 B::s.raid=1;positionAt({0,.323f,-8});expect(!legal({0,.323f,-12}),"V74 physical raid blockade");
 screen("v74-baskin.ppm",save);
 positionAt(B::target());activate();expect(page==B::pg,"V74 blockade interaction");decide(3);
 positionAt({0,.323f,-5});for(int i=0;i<130;i++)B::tick(.1f);expect(B::s.settled&&legal({0,.323f,-12}),"V74 retreat resolves without double cost");
 // Persist while physically on the highway, not destination.
 char original[4096];snprintf(original,sizeof(original),"%s",saveFile);
 snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v74-check-%ld.dat",long(getpid()));
 bool old=testing;testing=false;saveHealth=0;expect(writeGame(false),"V74 route save");testing=old;
 B::s=B::State{};expect(readGame(saveFile,false)&&B::s.phase==2&&B::s.settled,"V74 route CRC read");
 resumeGame();expect(zone==20&&fabsf(hero.z+5)<.02f,"V74 road restored");
 unlink(saveFile);char lock[4150];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 u8 keys[512]={};keys[26]=1;keys[225]=1;for(int i=0;i<1600&&dxz(hero,B::target())>=1.6f;i++)update(1.f/60,keys);expect(dxz(hero,B::target())<1.6f&&zone==20,"V74 actual road input walk");activate();expect(zone==8&&!B::active()&&Road::s.step==Road::GATE,"V74 arrival and quest resumed");
 expect(!P::permit()&&!legal({0,.323f,3.3f}),"V74 inner Primus checkpoint preserved");
 // Optional travel uses gate, cannot teleport from journal.
 journal=true;Road::travel();expect(B::s.phase==1&&zone==8&&B::s.to==3,"V74 forest travel schedules gate");
 positionAt(B::target());activate();positionAt(B::target());activate();decide(3);
 expect(B::s.permit==2&&P::s.heat>=12&&!legal({-5.2f,.323f,0}),"V74 tunnel requires crouch");
 P::crouch=true;expect(legal({-5.2f,.323f,0})&&!legal({0,.323f,0}),"V74 crouch lane only");P::crouch=false;
 positionAt(B::target());activate();decide(0);if(!B::s.settled){positionAt({0,.323f,-5});for(int i=0;i<130;i++)B::tick(.1f);}
 positionAt(B::target());activate();expect(zone==3&&Road::s.forest&&Grove::pass(hero),"V74 forest arrived safely");
 journal=true;Grove::crossBorder();expect(B::s.phase==1&&zone==3&&B::s.kind==2,"V74 field travel physically scheduled");
 expect(Grove::pass(B::target()),"V74 forest departure navigable");
 // Verify early campaign exits before the player has selected a power path.
 B::s=B::State{};Road::s=Road::State{};story=Memory{};story.origin=0;story.stage=2;arrive(0);positionAt(exitPoint);
 expect(B::early(1)&&zone==20&&story.path==-1,"V74 early campaign physical entry");
 positionAt(B::target());activate();expect(page==B::pg,"V74 pre-path checkpoint");decide(3);expect(B::s.permit==2,"V74 pre-path tunnel");
 positionAt({-5.2f,.323f,.8f});P::crouch=true;expect(legal({-5.2f,.323f,0}),"V74 early crouch passage");P::crouch=false;
 puts("PASS V74: physical quest exit, barrier, embargo/no debit, humanitarian stock, checkpoint dialogue, blockade, retreat, CRC road resume, Primus inner security, wilderness travel, crouch lane and field gate.");
}
