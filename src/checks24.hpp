void raidChecks(bool save){
 woodland=arena=directRPG=directMarket=Road::shortcut=false;Road::jump=0;Raid24::preview=false;
 menu=Hub::open=false;reset();Audio::Samples::load();
 for(int i=0;i<6;i++)expect(Audio::Samples::bank[i].frames>1000,"V24 real sound asset loaded");
 Raid24::begin();expect(Raid24::active&&Raid24::lie==1&&story.stage==0,"V24 new cinematic begins");
 u8 keys[512]={};keys[26]=1;
 float times[]={2,6.3f,10.5f,14.5f,18.1f,23.3f,27.2f};
 const char* names[]={"v24-01-oba.ppm","v24-02-baskin.ppm","v24-03-ates.ppm","v24-04-uyan.ppm","v24-05-kalkis.ppm","v24-06-gecis.ppm","v24-07-omuz.ppm"};
 for(int i=0;i<7;i++){while(Raid24::t<times[i])update(.05f,keys);screen(names[i],save);}
 expect(Raid24::active&&Raid24::lie==0,"V24 rise completed");
 while(Raid24::active)update(.05f,keys);
 expect(Raid24::s.seen&&story.stage==0&&!overlay()&&legal(hero),"V24 seamless ordinary gameplay");
 screen("v24-08-oynanis.ppm",save);
 reset();Raid24::begin();keyDown(44);expect(!Raid24::active&&Raid24::s.seen,"V24 skip reaches identical state");
 positionAt(Raid24::rescue);activate();expect(Raid24::s.rescued,"V24 survivor rescue");
 positionAt(Raid24::evidence);activate();expect(Raid24::s.evidence,"V24 clue");
 positionAt(eren+Z*1.4f);activate();expect(page==1,"V24 Eren");
 decide(0);expect(page==2,"V24 opening ritual dialogue");decide(0);expect(Drum24::open&&Drum24::storyRite,"V24 actual ritual");
 keyDown(30);expect(Drum24::count==1&&Audio::Samples::hit[(Audio::Samples::cursor-1)%12].id==0,"V24 playable drum sample");
 screen("v24-09-davul.ppm",save);
 keyDown(20);for(int i=0;i<Drum24::notes;i++){while(Drum24::clock<Drum24::timeOf(i)-.024f)update(.02f,keys);keyDown(30+Drum24::pattern[i]);if(i==3)screen("v24-10-ritim.ppm",save);}
 expect(Raid24::s.best==100,"V24 rhythm perfect score");
 keyDown(21);keyDown(31);update(Drum24::interval()+.005f,keys);keyDown(32);keyDown(21);
 expect(Raid24::s.loop[0]==2&&Raid24::s.loop[1]==4,"V24 loop stored");
 keyDown(44);update(.001f,keys);expect(Audio::Samples::hit[(Audio::Samples::cursor-1)%12].id==1,"V24 loop actually plays");
 screen("v24-11-dongu.ppm",save);keyDown(40);
 expect(!Drum24::open&&page==15&&Raid24::s.ritualPlayed,"V24 ritual returns to story");decide(0);expect(story.stage==1,"V24 normal plot continues");
 keyDown(39);expect(Drum24::open&&!Drum24::storyRite,"V24 free mode");keyDown(41);
 expect(!Drum24::open&&Raid24::s.valid(),"V24 exit and state");
 float energy=0;Audio::Samples::play(0);for(int i=0;i<12000;i++){float l=0,r=0;Audio::Samples::mix(l,r);energy+=fabsf(l)+fabsf(r);}expect(energy>1,"V24 non-silent sample mix");
 char original[4096];snprintf(original,sizeof(original),"%s",saveFile);
 snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v24-check-%ld.dat",long(getpid()));bool old=testing;testing=false;saveHealth=0;
 bool wrote=writeGame(false);testing=old;expect(wrote,"V24 isolated write");Raid24::s=Raid24::State{};
 expect(readGame(saveFile,false)&&Raid24::s.best==100&&Raid24::s.loop[0]==2&&Raid24::s.loop[1]==4&&Raid24::s.evidence&&Raid24::s.rescued&&Raid24::s.ritualPlayed,"V24 CRC state restore");
 unlink(saveFile);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 printf("V24 PASS / six clips / 28s intro / %d score / loop %d,%d / sound energy %.3f\n",Raid24::s.best,Raid24::s.loop[0],Raid24::s.loop[1],energy);
 checkGL();reset();
}
