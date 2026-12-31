void checks86(bool save){
 namespace R=Realm86;namespace S=Spirit85;using namespace Realm86Geo;
 R::testMode=S::testMode=Age84::testMode=true;Slice58::active=false;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(1);menu=false;Grove::clean();Living::ensure();
 S::s.active=0;S::s.stage[0]=2;S::s.proof[0]=3;S::s.favor[0]=70;rpg.material[3]=10;
 positionAt(Grove::floor(Grove::camps[0]+Z*3));expect(!R::gateNear(),"V86 remote portal rejected");
 V anchor=R::gate();expect(Grove::pass(anchor),"V86 gate accessible");positionAt(anchor);keyDown(8);expect(page==R::gatePage,"V86 interact portal");screen("v86-esik.ppm",save);decide(0);
 expect(R::active()&&rpg.material[3]==8&&S::s.favor[0]==65&&S::s.resonance==5,"V86 passage cost");
 expect(legal(arrival)&&!legal({0,.323f,-5})&&!legal({9,.32f,0}),"V86 locked barrier and border");
 R::interact();expect(!R::active(),"V86 walking back through entrance");positionAt(anchor);keyDown(8);decide(0);expect(R::active(),"V86 repeat visit");positionAt({0,.323f,9.5f});screen("v86-alem.ppm",save);
 R::interact();expect(R::s.progress==0,"V86 no remote progression");positionAt(first);keyDown(8);expect(R::s.progress==1,"V86 first echo");
 positionAt(battleAt);keyDown(8);expect(inFight()&&foes[0].hp==125&&foes[1].hp==95,"V86 two enemies");screen("v86-muhafizlar.ppm",save);
 float before=foes[0].hp;impact(foes[0],22,.15f,true);expect(foes[0].hp<before,"V86 existing damage pipeline");
 positionAt(exitAt);R::tick(.1f);expect(zone==3&&R::s.progress==1&&R::s.retreats==1&&dxz(hero,anchor)<.1f,"V86 physical retreat and persistence");
 keyDown(8);decide(0);positionAt(battleAt);keyDown(8);expect(inFight(),"V86 re-engage after retreat");foes[0].hp=foes[1].hp=0;combat(.1f);expect(R::s.progress==2&&!inFight()&&legal({0,.323f,-5}),"V86 gate opens only after battle");
 positionAt(second);keyDown(8);expect(R::s.progress==3,"V86 second echo");positionAt(altar);keyDown(8);expect(page==R::choicePage,"V86 moral choice");screen("v86-karar.ppm",save);int rep=Polity23::s.rep[Polity23::Outnodes];decide(0);expect(R::s.progress==4&&R::s.choice==1&&Polity23::s.rep[Polity23::Outnodes]==rep+12,"V86 political effect");R::interact();expect(R::s.choice==1&&!page,"V86 no duplicate choice");positionAt(exitAt);keyDown(8);expect(zone==3&&dxz(hero,anchor)<.1f,"V86 exact return");
 // Synthetic old-format fixture uses the same CRC as the real save.
 char original[4096];snprintf(original,sizeof(original),"%s",saveFile);snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v86-test-%d.dat",getpid());unlink(saveFile);saveHealth=0;
 testing=false;expect(writeGame(),"V86 save");testing=true;R::s={};expect(readGame(saveFile,false)&&R::s.choice==1&&R::s.visits==3,"V86 read");
 FILE*f=fopen(saveFile,"rb");expect(f,"V86 fixture");fseek(f,0,SEEK_END);long size=ftell(f);rewind(f);std::vector<u8> bytes(size);expect(fread(bytes.data(),1,size,f)==size_t(size),"V86 read bytes");fclose(f);
 long tail=sizeof(Road::data)+sizeof(Road::pact)+4+sizeof(Road::s),at=size-tail-sizeof(R::State);bytes.erase(bytes.begin()+at,bytes.begin()+at+sizeof(R::State));long crcAt=bytes.size()-4-sizeof(Road::s);u32 crc=crc32(0,bytes.data(),crcAt);crc=crc32(crc,bytes.data()+crcAt+4,sizeof(Road::s));memcpy(bytes.data()+crcAt,&crc,4);
 char prior[4150];snprintf(prior,sizeof(prior),"%s-v85",saveFile);f=fopen(prior,"wb");expect(f&&fwrite(bytes.data(),1,bytes.size(),f)==bytes.size(),"V86 prior fixture");fclose(f);expect(readGame(prior,false)&&R::s.progress==0&&R::s.valid()&&S::s.active==0,"V85 migration");unlink(prior);unlink(saveFile);char lock[4150];snprintf(lock,sizeof(lock),"%s.lock",saveFile);unlink(lock);snprintf(saveFile,sizeof(saveFile),"%s",original);
 puts("PASS V86: physical portal, costs, collision, combat, retreat, story, faction choice, safe return, CRC and V85 migration.");
}
