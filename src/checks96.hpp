void checks96(){
 namespace H=Hub;
 char tmp[]="/tmp/veraxis96-XXXXXX";expect(mkdtemp(tmp)!=nullptr,"V94 temp folder");
 snprintf(H::dir,sizeof(H::dir),"%s/",tmp);
 Slice58::active=false;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();
 Slots94::path(saveFile,sizeof(saveFile),H::dir,slotName[3],Slots94::current);
 char older[256],backup[264];
 Slots94::path(older,sizeof(older),H::dir,slotName[3],93);
 snprintf(backup,sizeof(backup),"%s.bak",older);
 testing=false;expect(writeGame(),"V94 real save");testing=true;
 expect(rename(saveFile,older)==0,"V94 old slot");
 H::latest=0;H::playing=false;H::scan();
 expect(H::latest==3&&H::info[3].status==93&&!H::info[3].backup,"V94 continue V93");
 expect(rename(older,backup)==0,"V94 backup only");H::scan();
 expect(H::info[3].backup&&canContinue()&&restoredBackup,"V94 backup migration");
 testing=false;expect(writeGame(),"V94 migrate");testing=true;
 H::scan();expect(H::info[3].status==96&&!H::info[3].backup&&!access(backup,F_OK),"V94 new save takes priority");
 H::open=menu=true;H::set(H::SLOTS,3);screen("v94.ppm",false);
 H::set(H::PREFERENCES,11);Feel21::reduced=softFlash=false;
 H::select();expect(Feel21::reduced&&flashScale()==1,"V95 independent motion");
 H::pick=12;H::select();expect(flashScale()==.2f,"V96 flash reduction");
 screen("v96.ppm",false);
 bool shadows=showShadow;
 testing=false;H::savePrefs();testing=true;
 H::pref={};Feel21::reduced=softFlash=false;showShadow=!shadows;
 H::readProfile();expect(Feel21::reduced&&softFlash&&showShadow==shadows,"V96 preferences round trip");
 H::open=menu=false;cameraMode=2;bob=.08f;camera();float stationary=eye.y;
 bob=-.08f;camera();expect(eye.y==stationary,"V95 stable first person");
 Feel21::reduced=false;camera();expect(eye.y<stationary,"V95 normal motion retained");
 unlink(backup);unlink(saveFile);
 for(auto suffix:{"vardun-v96life.dat.lock","profil47lore.cfg","profil47lore.cfg.lock"}){
  char path[4160];snprintf(path,sizeof(path),"%s%s",H::dir,suffix);unlink(path);
 }
 expect(!rmdir(tmp),"V96 isolated cleanup");*H::dir=*saveFile=0;
 puts("PASS V94-V96: continue, backup discovery, safe migration, motion, flash and preferences.");
}
