void checks120(bool save){
 namespace D=Defense22;namespace R=Realm86;
 Slice58::active=false;woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);menu=false;Grove::clean();Living::ensure();
 zone=Realm86Geo::area;positionAt(Realm86Geo::battleAt);
 R::s.progress=1;R::engage();Kit::draw=1;stamina=100;hp=hpMax();
 foes[0].pos=hero-Z;foes[1].pos=hero-Z*1.3f;
 auto &e=foes[0];e.delay=0;foes[1].delay=20;
 D::enemyTick(0,.02f);
 expect(D::threat()==0&&e.wind>.19f,"V118 real attack");
 keyDown(61);expect(D::threat()<0,"V120 hidden");
 keyDown(61);expect(D::threat()==0,"V120 restored");
 while(e.wind>.14f)D::enemyTick(0,.01f);
 expect(!strcmp(D::advice(0),"Şimdi Ctrl"),"V119 parry cue");
 screen("v120-guard.ppm",save);
 D::input(true,.01f);D::enemyTick(0,.16f);
 expect(D::canRiposte(0)&&D::threat()<0,"V119 real parry");
 D::input(false,.01f);
 auto &r=foes[1];r.wind=.6f;r.aim=hero;D::brains[1].type=D::Ritual;
 expect(D::threat()==1&&!strcmp(D::advice(1),"Halkadan çık"),"V120 ritual");
 screen("v120-ritual.ppm",save);
 r.aim=hero+Z*3;expect(!strcmp(D::advice(1),"Alan dışındasın"),"V120 safe");
 D::brains[1].type=D::Shot;stamina=10;
 expect(strstr(D::advice(1),"Kaçın"),"V119 low stamina");
 stamina=100;r.pos=hero+Z;expect(!strcmp(D::advice(1),"Rakibe dön"),"V119 rear");
 e.wind=.2f;e.stun=0;expect(D::threat()==0,"V118 first deadline");
 e.hp=r.hp=0;expect(D::threat()<0,"V118 dead");
 puts("PASS V118-V120: priority, parry, stamina, direction, ritual and toggle.");
}
