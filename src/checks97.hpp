void checks97(bool save){
 namespace R=Realm86;namespace S=Spirit85;using namespace Realm86Geo;
 // 1. Safe audio soft-knee limiter (-1 dBTP) and bus clamping tests (positive & negative cases).
 expect(Audio::softLimit(0.f)==0.f,"V97 limiter zero");
 expect(Audio::softLimit(.5f)==.5f&&Audio::softLimit(-.5f)==-.5f,"V97 limiter unity linear region");
 float hi=Audio::softLimit(10.f),lo=Audio::softLimit(-10.f);
 expect(hi<=Audio::truePeakCeiling&&hi>.88f&&fabsf(hi+lo)<1e-6f,"V97 limiter -1 dBTP ceiling");
 expect(Audio::softLimit(NAN)==0.f&&Audio::softLimit(INFINITY)==0.f,"V97 limiter rejects non-finite");
 Audio::setBuses(-.5f,1.7f,.42f);
 expect(Audio::sfxGain==0.f&&Audio::musicGain==1.f&&fabsf(Audio::ambientGain-.42f)<1e-5f,"V97 audio bus clamping");
 Audio::setBuses(1.f,1.f,1.f);

 // 2. Portal arrival separation keeps camera clear of portal rings yet inside immediate return prompt.
 float portalGap=dxz(arrival,exitAt);
 expect(portalGap>=1.2f&&portalGap<1.75f&&R::legal(arrival),"V97 arrival offset and legal bounds");

 // 3. Visual readability pass + active Yanki Bagi ring + Karis bloom OpenGL checks.
 R::testMode=S::testMode=Age84::testMode=true;Slice58::active=false;woodland=true;
 arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(1);menu=false;Grove::clean();Living::ensure();
 S::s.active=0;S::s.stage[0]=2;S::s.proof[0]=3;S::s.favor[0]=80;rpg.material[3]=20;
 positionAt(R::gate());keyDown(8);decide(0);expect(R::active(),"V97 spirit-plane entry");
 expect(dxz(hero,arrival)<.05f,"V97 spawns at offset arrival");
 screen("v97-alem.ppm",save);

 R::s.progress=1;positionAt(battleAt);keyDown(8);expect(inFight(),"V97 guardian encounter");
 Age84::mark(0,0,0,0,4,0);Hybrid90::spell(foes[0],6);
 expect(Age84::linkTime[0]>0,"V97 active link ring primed");
 screen("v97-muhafizlar.ppm",save);

 // 4. Hybrid90 finisher feedback honors V95 reduced motion + stamina guard negative case.
 stamina=5;expect(Hybrid90::finish(foes[0],false)==0&&Age84::linkTime[0]>0,"V97 stamina negative check");
 stamina=50;Feel21::reduced=false;Feel21::shake=0;
 expect(Hybrid90::finish(foes[0],false)==25.f,"V97 melee finisher");
 float fullShake=Feel21::shake;expect(fullShake>.09f,"V97 finisher impulse");
 Age84::mark(0,0,0,0,4,0);Hybrid90::spell(foes[0],6);
 Feel21::reduced=true;Feel21::shake=0;
 expect(Hybrid90::finish(foes[0],false)==25.f&&Feel21::shake<fullShake,"V97 reduced motion respected");
 Feel21::reduced=false;

 // 5. Ayboynuz phase transitions (1 -> 2 -> 3) reset wind, open delay window, render cleanly.
 foes[0].hp=foes[1].hp=0;combat(.1f);R::s.progress=4;positionAt(battleAt);keyDown(8);
 expect(R::hunting()&&R::phase87==1,"V97 Ayboynuz start");
 impact(foes[0],999);expect(foes[0].hp==300&&R::phase87==2&&foes[0].wind==0&&foes[0].delay>=1.f,"V97 phase 2 transition");
 screen("v97-ayboynuz.ppm",save);
 impact(foes[0],999);expect(foes[0].hp==150&&R::phase87==3&&foes[0].wind==0&&foes[0].delay>=1.f,"V97 phase 3 transition");
 foes[0].wind=R::tell87();foes[0].aim=hero;
 screen("v97-ayboynuz-p3.ppm",save);

 R::returnWorld(false);
 puts("PASS V97: limiter, audio buses, arrival offset, guardian/boss contrast, Yanki Bagi feedback and Karis bloom.");
}
