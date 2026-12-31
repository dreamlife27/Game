namespace Relic{
void sparks(V p,V c){CombatFX::emit(p+Y,c,22,2.8f,.72f,1);CombatFX::wave(p+Y*.045f,c,.95f,.52f,1);}
void onHurt(){if(hp<=0)return;if(equippedRelic(4)&&relicCD[4]<=0){relicCD[4]=10;guardBuff=mn(70,guardBuff+12);sparks(hero,legacy[4].color);}if(equippedRelic(7)&&relicCD[7]<=0){relicCD[7]=8;energy(10);sparks(hero,legacy[7].color);}}
void onHit(Foe&e,bool heavy){
 auto extra=[&](float n,V c){if(e.hp>0)impact(e,n,0,true);sparks(e.pos,c);};
 for(int slot=0;slot<2;slot++){int k=activeWeapon(slot);if(k<0||cd[k]>0)continue;auto&r=sigil[k];
  if(k==0){extra(7,r.color);continue;}
  if(k==1){hp=mn(hpMax(),hp+5);cd[k]=4;}
  if(k==2){guardBuff=mn(70,guardBuff+7);cd[k]=5;}
  if(k==3){energy(6);cd[k]=3;}
  if(k==4){stamina=mn(100,stamina+9);cd[k]=3;}
  if(k==5){if(boss()||e.hp<=0)continue;e.stun=mx(e.stun,.65f);e.wind=0;cd[k]=6;}
  sparks(k==5?e.pos:hero,r.color);
 }
 if(equippedRelic(0)){if(++thunder>=3){thunder=0;extra(18,legacy[0].color);CombatFX::beam(hero+Y*1.3f,e.pos+Y*1.2f,legacy[0].color,.42f,.055f,1);}}else thunder=0;
 if(equippedRelic(1)&&relicCD[1]<=0){relicCD[1]=3;hp=mn(hpMax(),hp+6);sparks(hero,legacy[1].color);}
 if(equippedRelic(2)&&heavy&&relicCD[2]<=0){relicCD[2]=4;extra(16,legacy[2].color);energy(8);}
 if(equippedRelic(3)&&relicCD[3]<=0)for(auto&other:foes)if(&other!=&e&&other.hp>0&&dxz(other.pos,e.pos)<3.9f){V stop;if(!shotClear(e.pos+Y,other.pos+Y,stop))continue;impact(other,14,0,true);CombatFX::beam(e.pos+Y,other.pos+Y,legacy[3].color,.5f,.055f,1);sparks(other.pos,legacy[3].color);relicCD[3]=4;break;}
 if(equippedRelic(6)&&relicCD[6]<=0){relicCD[6]=5;guardBuff=mn(70,guardBuff+5);sparks(hero,legacy[6].color);}
}
}
