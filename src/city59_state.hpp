// V59: Vapora street economy. Uses existing save clock and mutable ledgers.
namespace City59 {
constexpr int town=3, count=6, first=590, homePage=170, stockPage=171, itemPage=172, armsPage=173;
enum Job{Smith,Merchant,Carrier,Tech,Guard,Healer};
struct Resident {const char* name;const char* job;V work,other,rest;float shift;};
const Resident residents[count]={
 {"Demir","Silah ustası",{-3.52f,.329f,-6.8f},{-3.22f,.329f,-8.4f},{-3.55f,.329f,-9.5f},0},
 {"Aybike","Malzeme tüccarı",{3.53f,.329f,-.35f},{3.18f,.329f,1.05f},{3.56f,.329f,2.15f},16},
 {"Togan","Yük taşıyıcısı",{3.45f,.329f,7.2f},{3.19f,.329f,9.25f},{3.52f,.329f,11.55f},9},
 {"Umay","Devre teknisyeni",{-3.52f,.329f,.62f},{-3.18f,.329f,2.15f},{-3.51f,.329f,3.4f},23},
 {"Börü","Pazar nöbetçisi",{3.51f,.329f,-8.5f},{3.12f,.329f,-6.35f},{3.54f,.329f,-5.65f},31},
 {"Suna","Ruh şifacısı",{-3.53f,.329f,10.0f},{-3.15f,.329f,11.0f},{-3.53f,.329f,12.25f},37}
};
struct Sample{V p;float angle,walk,weight,stride;int phase;};
Sample sample(int i,float seconds){
 const auto&r=residents[i];float clock=mx(0,seconds)+r.shift,t=fmodf(clock,68.f);
 float workYaw=r.work.x>0?PI*.5f:-PI*.5f,otherYaw=-workYaw;
 float d0=dxz(r.work,r.other),d1=dxz(r.other,r.rest),d2=dxz(r.rest,r.work);
 float distance=floorf(clock/68.f)*(d0+d1+d2);
 V p=r.work,to=r.work;float begin=0,end=1,fromYaw=workYaw,toYaw=workYaw,lenLeg=0;int task=0;
 if(t<25){toYaw=workYaw;}
 else if(t<29){to=r.other;begin=25;end=29;task=1;lenLeg=d0;toYaw=otherYaw;}
 else if(t<41){p=r.other;task=2;fromYaw=toYaw=otherYaw;distance+=d0;}
 else if(t<45){p=r.other;to=r.rest;begin=41;end=45;task=1;lenLeg=d1;fromYaw=otherYaw;toYaw=workYaw;distance+=d0;}
 else if(t<61){p=r.rest;task=3;distance+=d0+d1;}
 else {p=r.rest;to=r.work;begin=61;end=68;task=1;lenLeg=d2;distance+=d0+d1;}
 float walk=0,a=toYaw;
 if(task==1){float f=lim((t-begin)/(end-begin)),u=f*f*(3-2*f);
  float dir=turnTo(to-p);p=mix(p,to,u);walk=lim(6*f*(1-f)*lenLeg/(end-begin)/1.12f);distance+=lenLeg*u;
  float turnIn=Grove::fade(f/.22f),turnOut=Grove::fade((f-.78f)/.22f);
  a=fromYaw+Motion26::angleDelta(dir,fromYaw)*turnIn;
  a+=Motion26::angleDelta(toYaw,a)*turnOut;
 }
 // Ease into occupational gestures rather than snapping from walk to work.
 float weight=0;
 if(task==0)weight=Grove::fade((t+.0f)/.65f)*Grove::fade((25-t)/.75f);
 if(task==2)weight=Grove::fade((t-29)/.75f)*Grove::fade((41-t)/.75f);
 if(task==3)weight=Grove::fade((t-45)/.75f)*Grove::fade((61-t)/.75f);
 if(i==Carrier&&task==1)weight=1; // cargo has to remain supported by the hands
 return {p,a,walk,weight,fmodf(distance*TAU/1.31f,TAU),task};
}
bool owns(int n){return n>=first&&n<=first+count;}
int near(){
 if(zone!=1||inFight())return -1;
 int k=-1;float d=1.43f;
 for(int i=0;i<count;i++){float n=dxz(hero,sample(i,Grove::w.seconds).p);if(n<d){d=n;k=first+i;}}
 if(k<0&&dxz(hero,residents[Smith].work)<1.6f)return first+count;
 return k;
}
int station(){return zone==1&&!inFight()&&dxz(hero,residents[Smith].work)<2.05f?town:-1;}
const char* prompt(int i){if(i==first+count)return "Demir / Zanaat tezgâhı";static char out[100];auto&r=residents[i-first];snprintf(out,sizeof(out),"%s / %s",r.name,r.job);return out;}
void interact(int k);
}
