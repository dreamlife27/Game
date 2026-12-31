void checks77(bool save){
 namespace S=Stealth77;namespace P=Polity23;
 S::testMode=true;Slice58::active=false;Scenes48::testMode=true;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Grove::w.seconds=45;int site=0;
 Grove::nextTime(site)=Grove::emerged(site)=8;S::ensure(site);
 V a{},b{};bool found=false;
 for(int x=-5;x<=5&&!found;x++)for(int z=-5;z<=5&&!found;z++){
  V q=Grove::floor(Grove::lair[site]+X*float(x)+Z*float(z));
  V r=Grove::floor(q+Z*3);if(Grove::pass(q)&&Grove::pass(r)&&Grove::campAt(r)<0&&S::clear(q,r,1.55f,1.35f)){a=q;b=r;found=true;}
 }
 expect(found,"V77 clear sight fixture");float face=turnTo(b-a);
 expect(S::sees(a,face,b,false,8)&&!S::sees(a,face+PI,b,false,8)&&!S::sees(a,face,b,false,2),"V77 cone and range");
 bool covered=false;for(int i=0;i<Grove::count&&!covered;i++){auto o=Grove::objects[i];if(o.h<1.6f||o.r<.35f)continue;V l=Grove::floor(o.p-X*(o.r+.8f)),r=Grove::floor(o.p+X*(o.r+.8f));if(Grove::pass(l)&&Grove::pass(r)&&!S::clear(l,r,1.55f,1.35f))covered=true;}
 expect(covered,"V77 actual obstacle blocks vision");
 P::crouch=false;S::movement(4,false);float loud=S::noise;P::crouch=true;S::movement(1,false);expect(S::noise<loud*.5f,"V77 crouch noise");P::crouch=false;S::movement(0,false);expect(S::noise==0,"V77 silent idle");S::sound(17);expect(S::audible()==17,"V77 shot impulse");
 positionAt(b);auto &brain=S::brains[site];brain.pos[0]=brain.pos[1]=a;brain.yaw[0]=brain.yaw[1]=face+PI;brain.score=0;brain.mode=S::Patrol;
 expect(S::tick(.1f)<0&&brain.score>0&&brain.score<.99f,"V77 noise only suspicion");expect(Grove::encounter<0,"V77 no instant distance attack");
 brain.pos[0]=brain.pos[1]=a;brain.yaw[0]=brain.yaw[1]=face;brain.score=.60f;S::impulse=0;
 expect(S::tick(.1f)<0&&brain.score>.60f,"V77 visible suspicion increases");screen("v77-suphe.ppm",save);
 brain.pos[0]=brain.pos[1]=a;brain.yaw[0]=brain.yaw[1]=face;brain.score=.97f;
 Grove::pulse(.1f);expect(Grove::encounter==site,"V77 actual pulse engages on sight");
 foes[0].hp=foes[0].maxHP*.42f;foes[1].hp=0;Grove::leave(0);
 expect(fabsf(S::s.health[site][0]-.42f)<.001f&&S::s.health[site][1]==0,"V77 flee persists enemy injury");
 Grove::engage(site);expect(fabsf(foes[0].hp/foes[0].maxHP-.42f)<.001f&&foes[1].hp==0,"V77 same patrol retains health");
 V target;expect(S::search(0,.1f,false,target),"V77 uses last seen not live player");Grove::leave(0);
 woodland=false;story.stage=3;arrive(1);menu=false;openPage(0);g.vk=80;Grove::w.seconds=0;
 V guard=City59::sample(City59::Guard,0).p;bool witness=false;
 for(int j=0;j<12&&!witness;j++){positionAt(guard+flat(j*PI/6)*.65f);witness=S::witness()&&S::atDesk();}
 expect(witness,"V77 witnessed guard fixture");Kit::draw=1;S::threatCD=0;S::s.last=Society::s.tick;
 act(1);expect(S::s.warnings[P::Vapora]==1&&S::s.wanted[P::Vapora]==0,"V77 first warning");
 for(int j=0;j<2;j++){S::clock(1);act(1);}
 printf("V77 law: warning=%d wanted=%d reports=%d rep=%d tick=%d\n",S::s.warnings[P::Vapora],S::s.wanted[P::Vapora],S::s.reports,P::reputation(P::Vapora),Society::s.tick);
 expect(S::s.wanted[P::Vapora]==40&&S::risk(P::Vapora)&&!P::tradeAllowed(3)&&S::permitLock(P::Vapora),"V77 repeated offence restricts trade and permit");
 int cash=g.vk,treasury=P::s.cash[P::Vapora],fee=S::cost(P::Vapora);V desk=hero;
 positionAt({0,.32f,12});expect(!S::atDesk()&&!S::fine()&&g.vk==cash,"V77 no remote fine");positionAt(desk);
 keyDown(59);expect(page==S::lawPage,"V77 F2 security ledger");screen("v77-guvenlik.ppm",save);decide(0);
 expect(S::s.wanted[P::Vapora]==0&&P::tradeAllowed(3)&&g.vk==cash-fee&&P::s.cash[P::Vapora]==treasury+fee,"V77 finite payment");expect(!S::fine(),"V77 no duplicate fine");openPage(0);
 S::s.wanted[P::Vapora]=20;World76::s.strain=43;
 char original[4096];snprintf(original,sizeof(original),"%s",saveFile);snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v77-check-%ld.dat",long(getpid()));
 bool old=testing;testing=false;saveHealth=0;expect(writeGame(false),"V77 save");testing=old;S::s=S::State{};
 expect(readGame(saveFile,false)&&S::s.wanted[P::Vapora]==20&&S::s.health[site][1]==0&&World76::s.strain==43&&S::s.valid(),"V77 CRC restore");
 FILE *f=fopen(saveFile,"rb");expect(f!=nullptr,"V77 migration fixture");fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);std::vector<u8> bytes(size);expect(fread(bytes.data(),1,size,f)==size_t(size),"V77 migration read");fclose(f);
 long tail=sizeof(Road::data)+sizeof(Road::pact)+4+sizeof(Road::s),at=size-tail-sizeof(S::State)-sizeof(Age84::State)-sizeof(Spirit85::State)-sizeof(Realm86::State);bytes.erase(bytes.begin()+at,bytes.begin()+at+sizeof(S::State)+sizeof(Age84::State)+sizeof(Spirit85::State)+sizeof(Realm86::State));long crcAt=bytes.size()-4-sizeof(Road::s);u32 crc=crc32(0,bytes.data(),crcAt);crc=crc32(crc,bytes.data()+crcAt+4,sizeof(Road::s));memcpy(bytes.data()+crcAt,&crc,4);
 char prior[4150];snprintf(prior,sizeof(prior),"%s-v76-fixture",saveFile);f=fopen(prior,"wb");expect(f&&fwrite(bytes.data(),1,bytes.size(),f)==bytes.size(),"V77 migration write");fclose(f);
 expect(readGame(prior,false)&&S::s.wanted[P::Vapora]==0&&S::s.valid()&&World76::s.strain==43,"V76 migrates without losing wounds");unlink(prior);unlink(saveFile);char lock[4150];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 puts("PASS V77: cone, cover, movement sound, suspicion, actual encounter, persistent enemy damage, last-seen memory, witnessed offences, restrictions, limited payment, CRC and V76 migration.");
}
