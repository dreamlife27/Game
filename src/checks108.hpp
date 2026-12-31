void checks108(bool save){
 namespace D=Defense22;namespace R=Realm86;
 Slice58::active=false;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();
 zone=Realm86Geo::area;positionAt(Realm86Geo::battleAt);
 R::s.progress=1;R::engage();Kit::draw=1;stamina=100;hp=hpMax();
 foes[0].pos=hero-Z;foes[1].pos=hero-Z*1.3f;
 D::input(true,.01f);
 expect(D::incoming(foes[1],18,D::Light)==D::Parried&&D::canRiposte(1),"V106 parry second attacker");
 D::input(false,.01f);
 auto swingAtFirst=[](){
  stamina=90;attackCD=swing=evade=0;
  keyDown(12);expect(connecting,"V106 melee input");
  for(int i=0;i<30&&connecting;i++)combat(.02f);
 };
 foes[1].pos=hero-Z*5;float before=foes[0].hp;
 swingAtFirst();
 expect(foes[0].hp<before&&D::canRiposte(1),"V106 other enemy cannot steal counter");
 foes[0].pos=hero-Z;foes[1].pos=hero-Z*1.1f;before=foes[1].hp;
 swingAtFirst();
 expect(foes[1].hp<before&&!D::riposte&&D::riposteTarget==-1,"V106 sweep consumes counter once");
 R::s.progress=4;R::s.choice=1;R::challenge();
 auto &e=foes[0];auto &brain=D::brains[0];
 auto wind=[&](int phase){
  R::phase87=phase;e.pos=hero-Z*1.8f;e.delay=e.stun=e.wind=iFrames=guardBuff=0;
  stamina=100;Kit::draw=1;D::stop();R::hunt(.01f);
  expect(e.wind>0&&brain.windTotal==e.wind,"V107 telegraph");
 };
 wind(1);expect(brain.type==D::Heavy,"V107 heavy horn");
 D::input(true,.01f);float life=hp;R::hunt(e.wind+.01f);
 expect(D::canRiposte(0)&&hp==life&&e.stun>0,"V107 horn parried");
 screen("v108-counter.ppm",save);
 D::input(false,1.06f);expect(!D::canRiposte(0),"V106 counter expires");
 D::addPoise(e,100);expect(brain.exposed>0,"V107 first break");
 for(int i=0;i<100;i++)R::hunt(.02f);
 expect(!brain.exposed,"V107 posture recovery");
 D::addPoise(e,100);expect(brain.exposed>0,"V107 break again");
 wind(1);D::input(true,.01f);D::input(true,.21f);R::hunt(e.wind+.01f);
 expect(D::result==D::Blocked&&hp==life&&stamina<80,"V107 held guard costs stamina");
 wind(2);D::input(true,.01f);expect(brain.type==D::Ritual,"V108 ritual warning");
 R::hunt(e.wind+.01f);expect(hp<life&&!D::riposte,"V107 ritual bypasses guard");
 wind(3);life=hp;hero=hero+X*5;R::hunt(e.wind+.01f);
 expect(hp==life,"V107 escape both rings");
 puts("PASS V106-V108: targeted counter, sweep, expiry, horn guard, repeat posture break, ritual and dodge.");
}
