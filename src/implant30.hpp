// Equipped cybernetic devices use the existing recipe quality, condition and repair economy.
bool shotClear(V,V,V&);
namespace Implant30 {
float cooldown=0,duration=0;
int active=-1,marked=-1,area=-1;
int kind(){int n=Artisan::wornRecipe(11);return n>=69&&n<=73?n-69:-1;}
const char* names[]={"Bilek rölesi","Sinir ağı","Veri soketi","Çapa implantı","Refleks implantı"};
void clear(){duration=0;active=marked=area=-1;}
void reset(){cooldown=0;clear();}
bool on(int i){return active==i&&duration>0&&kind()==i&&area==zone;}
float tempo(){return on(1)?.85f:1.f;}
float regen(){return (on(1)?1.20f:1.f)*(1+.10f*graft());}
float speed(){return on(4)?1.15f:1.f;}
float multiplier(Foe&e){return on(2)&&inFight()&&marked>=0&& &e==&foes[marked]?1.15f:1.f;}
void tick(float dt){
 cooldown=mx(0,cooldown-dt);duration=mx(0,duration-dt);
 if(duration<=0||area!=zone||kind()!=active||(active==2&&(!inFight()||marked<0||foes[marked].hp<=0)))clear();
}
bool activate(){
 int i=kind();
 if(story.path<0||i<0){message("N / Çanta: çalışır bir implant tak.");return false;}
 if(cooldown>0){message("İmplant soğuyor.");return false;}
 if(hp<=0||tact||connecting||evade>0||Defense22::guard||Evac25::carrying()||hitPause>0){message("Önce hareketi tamamla.");return false;}
 int q=Artisan::s.worn[11]%3;
 float mult=Artisan::scaleGrade(q)*Age84::implantScale();
 int target=-1;
 if(i==0&&(stamina<20||charge>=energyCap()-1)){message("Röle için 20 nefes ve boş enerji kapasitesi gerek.");return false;}
 float cost=i==1||i==4?18:i==2?22:i==3?26:0;
 if(charge<cost){message("İmplant için enerji yetersiz.");return false;}
 if(i==2){
  float best=13;V end;
  if(inFight())for(int j=0;j<2;j++){float d=dxz(hero,foes[j].pos);if(foes[j].hp>0&&d<best&&shotClear(hero+Y*1.3f,foes[j].pos+Y*1.3f,end)){target=j;best=d;}}
  if(target<0){message("Görüş hattında hedef bulunamadı.");return false;}
 }
 if(i==3&&guardBuff>=69){message("Kalkan zaten dolu.");return false;}
 clear();area=zone;active=i;energy(-cost);
 if(i==0){stamina-=20;energy(28*mult);cooldown=10;}
 if(i==1){duration=5;cooldown=14;}
 if(i==2){duration=6;cooldown=16;marked=target;}
 if(i==3){guardBuff=mn(70,guardBuff+28*mult);cooldown=18;}
 if(i==4){duration=5;dashCD=mn(dashCD,.16f);cooldown=13;}
 cooldown*=Age84::implantCooldown();if(duration>0)duration*=Age84::implantScale();Spirit85::add(graft());Artisan::degrade(11,2+graft());
 CombatFX::emit(hero+Y*1.26f,pathGlow()*1.2f,22,1.5f,.46f,1);
 Feel21::light(hero+Y*1.35f,pathGlow()*1.6f,.24f);Audio::event(2);
 message(names[i],2.3f);return true;
}
}
