void checks98(bool save){
 namespace H=Hub;
 char tmp[]="/tmp/veraxis98-XXXXXX";expect(mkdtemp(tmp)!=nullptr,"V98 temp folder");
 snprintf(H::dir,sizeof(H::dir),"%s/",tmp);
 char cfg[4120];snprintf(cfg,sizeof(cfg),"%sprofil47lore.cfg",H::dir);

 // 1. Legacy 44-byte profil47lore.cfg (no AudioPref trailer) loads safely with 1.0/1.0/1.0 defaults.
 H::Pref legacy{};legacy.vol=4;legacy.mask=64|128|31;
 FILE*f=fopen(cfg,"wb");expect(f&&fwrite(&legacy,sizeof(legacy),1,f)==1,"V98 write legacy cfg");fclose(f);
 Audio::setBuses(.2f,.2f,.2f);
 H::readProfile();
 expect(fabsf(volume-.8f)<1e-5f&&Feel21::reduced&&softFlash,"V98 legacy Pref retained");
 expect(Audio::sfxGain==1.f&&Audio::musicGain==1.f&&Audio::ambientGain==1.f,"V98 legacy defaults audio buses to 100%");

 // 2. Corrupt AudioPref trailer rejected safely without losing Pref settings.
 H::AudioPref bad{};bad.code=99999;bad.sfx=99;
 f=fopen(cfg,"wb");expect(f&&fwrite(&legacy,sizeof(legacy),1,f)==1&&fwrite(&bad,sizeof(bad),1,f)==1,"V98 write corrupt trailer");fclose(f);
 Audio::setBuses(.4f,.4f,.4f);
 H::readProfile();
 expect(fabsf(volume-.8f)<1e-5f&&Audio::sfxGain==1.f&&Audio::musicGain==1.f&&Audio::ambientGain==1.f,"V98 corrupt trailer falls back cleanly");

 // 3. Menu controls adjust SFX/Music/Ambient rows (indices 13, 14, 15) cleanly and persist round-trip.
 H::open=menu=true;H::set(H::PREFERENCES,13);
 expect(H::rows()==17,"V98 17 preference rows");
 H::select(-1);expect(fabsf(Audio::sfxGain-.8f)<1e-5f,"V98 SFX wrap to 80%");
 H::pick=14;H::select(-1);H::select(-1);expect(fabsf(Audio::musicGain-.6f)<1e-5f,"V98 Music 60%");
 H::pick=15;H::select(1);expect(Audio::ambientGain==0.f,"V98 Ambient wraps 100% -> 0%");
 H::select(1);H::select(1);expect(fabsf(Audio::ambientGain-.4f)<1e-5f,"V98 Ambient 40%");
 screen("v98-settings.ppm",save);

 testing=false;H::savePrefs();testing=true;
 Audio::setBuses(1.f,1.f,1.f);H::pref={};
 H::readProfile();
 expect(fabsf(Audio::sfxGain-.8f)<1e-5f&&fabsf(Audio::musicGain-.6f)<1e-5f&&fabsf(Audio::ambientGain-.4f)<1e-5f,"V98 audio bus round-trip");
 expect(Feel21::reduced&&softFlash,"V98 existing accessibility toggles preserved");

 // 4. Pause ducking state transitions cleanly (WHO ITU-T H.872 safe listening).
 Audio::setPaused(true);expect(Audio::pauseScale<.6f,"V98 pause ducking active");
 Audio::setPaused(false);expect(Audio::pauseScale==1.f,"V98 pause ducking restores");

 // 5. Visual capture of Ayboynuz phase 3 colorblind-safe cardinal danger ticks.
 H::open=menu=false;Audio::setBuses(1.f,1.f,1.f);
 Realm86::testMode=Spirit85::testMode=Age84::testMode=true;woodland=true;
 reset();decide(1);menu=false;Grove::clean();Living::ensure();
 Spirit85::s.active=0;Spirit85::s.stage[0]=2;Spirit85::s.proof[0]=3;Spirit85::s.favor[0]=80;rpg.material[3]=20;
 positionAt(Realm86::gate());keyDown(8);decide(0);
 Realm86::s.progress=4;positionAt(Realm86Geo::battleAt);keyDown(8);
 impact(foes[0],999);impact(foes[0],999);
 foes[0].wind=Realm86::tell87();foes[0].aim=hero;
 screen("v98-ayboynuz.ppm",save);
 Realm86::returnWorld(false);

 for(auto suffix:{"profil47lore.cfg","profil47lore.cfg.lock"}){
  char p[4160];snprintf(p,sizeof(p),"%s%s",H::dir,suffix);unlink(p);
 }
 expect(!rmdir(tmp),"V98 temp cleanup");*H::dir=0;
 puts("PASS V98: legacy profile, corrupt trailer fallback, SFX/Music/Ambient persistence, pause ducking, settings UI and cardinal telegraph ticks.");
}
