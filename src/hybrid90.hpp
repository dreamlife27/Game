namespace Hybrid90 {
// Only direct player hits can spend a mark. Relic splash and companions cannot.
void spell(Foe &e,float amount,float push=0){
 int j=int(&e-foes);
 float before=e.hp;
 impact(e,amount,push);
 if(!Age84::enabled()||e.hp<=0||e.hp>=before||Age84::weak[j]<=0)return;
 Age84::weak[j]=0;
 Age84::linkTime[j]=route()==1?5.f:3.f;
 CombatFX::wave(e.pos,Realm86Geo::mint,1.35f,.35f,1);
 CombatFX::emit(e.pos+Y*1.2f,Realm86Geo::mint,10,2.2f,.42f,1);
 Audio::combat(8,6,.55f,Feel21::pan(e.pos),route());
 message("Yankı bağı / Aynı hedefe silahla vur",1.5f);
}
float finish(Foe &e,bool ranged){
 float &left=Age84::linkTime[&e-foes];
 if(left<=0||e.hp<=0||(boss()&&(fight.seal||fight.spawn>0)))return 0;
 if(stamina<12){message("Yankı bağı için 12 nefes gerekli",1);return 0;}
 left=0;stamina-=12;
 Spirit85::add(route()==1?1:3);
 if(route()==0)energy(10);
 if(route()==2)dashCD=0;
 float motionScale=Feel21::reduced?.35f:1.f;
 Feel21::freeze(ranged?Feel21::Ranged:Feel21::Melee,true,true);
 Feel21::cameraImpulse((ranged?.07f:.11f)*motionScale,(ranged?.012f:.02f)*motionScale);
 CombatFX::wave(e.pos,Realm86Geo::golden,ranged?1.75f:2.35f,.52f,1);
 CombatFX::emit(e.pos+Y*1.2f,Realm86Geo::golden,ranged?14:20,3.2f,.5f,1);
 Audio::combat(6,6,ranged?.62f:.75f,Feel21::pan(e.pos),route());
 message(ranged?"Yankı bağı / Uzak atış":"Yankı bağı / Yakın darbe",1.3f);
 return ranged?17.f:25.f;
}
}
