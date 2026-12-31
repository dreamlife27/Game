// Only progress 5 persists. A loaded challenge always starts outside the gate.
namespace Realm86 {
void hunt(float dt){
 Foe &e=foes[0];
 if(e.hp<=0){finish();return;}
 e.hit=mx(0,e.hit-dt);
 e.slash=mx(0,e.slash-dt);
 if(e.stun>0){
  e.stun=mx(0,e.stun-dt);
  e.wind=0;
  e.delay=mx(e.delay,.65f);
  return;
 }
 if(e.wind>0){
  e.wind=mx(0,e.wind-dt);
  if(e.wind>0)return;
  e.slash=.35f;
  e.delay=1.65f;
  bool hit=dxz(hero,e.aim)<=radius();
  if(phase87==3)hit=hit||dxz(hero,e.pos)<=radius();
  if(hit&&!Age84::confused(0))hurt((phase87==1?24:30)*Age84::enemyScale(0),phase87==1);
  return;
 }
 if(e.delay>0){
  if(phase87==2&&e.delay<.7f)shift(e.pos,cross(norm(planar(hero-e.pos)),Y)*(dt*2.5f));
  e.delay-=dt;return;
 }
 V dir=norm(planar(hero-e.pos));
 e.yaw=turnTo(dir);
 float distance=dxz(hero,e.pos);
 float range=phase87==1?2.2f:phase87==2?10.f:7.f;
 if(distance>range){
  V before=e.pos;
  shift(e.pos,dir*(dt*(phase87==3?4.6f:3.2f)));
  if(dxz(before,e.pos)<dt)shift(e.pos,cross(dir,Y)*(dt*3));
  return;
 }
 e.aim=phase87==1?e.pos+dir*1.35f:hero;
 e.wind=tell87();
}
}
