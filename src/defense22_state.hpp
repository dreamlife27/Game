// Runtime-only skill based defense and enemy combat state. No save layout change.
namespace Defense22 {
enum Strike { Light, Heavy, Shot, Ritual };
enum Intent { Idle, Advance, Flank, Retreat, Aiming, Attack, Recover, Staggered };
enum Result { Unblocked, Blocked, Parried, Broken };
struct Brain {
 int intent=Idle,type=Light,attacks=0,side=1;
 float poise=0,poiseDelay=0,exposed=0,recover=0,windTotal=0,motion=0;
};
Brain brains[2];
bool held=false,requested=false,guard=false,requiresRelease=false;
float pose=0,window=0,breakTime=0,riposte=0,feedback=0;
int riposteTarget=-1;
void cancelRiposte(){riposte=0;riposteTarget=-1;}
bool canRiposte(int i){return i>=0&&i<2&&i==riposteTarget&&riposte>0&&foes[i].hp>0;}
int result=Unblocked,selected=-1,parries=0,blocks=0,breaks=0,poiseBreaks=0,intercepts=0,enemyShots=0,flanks=0;
V guardDir={0,0,-1};
void stop(){held=requested=guard=requiresRelease=false;window=0;}
void clear(){
 stop();cancelRiposte();pose=breakTime=feedback=0;result=Unblocked;selected=-1;guardDir=-Z;
 for(int i=0;i<2;i++){brains[i]={};brains[i].side=i?-1:1;}
}
bool valid(int i){return i>=0&&i<2&&foes[i].hp>0;}
int target(int nearest){if(!tracking)return nearest;if(!valid(selected))selected=nearest;return selected;}
void selectNext(int nearest){
 if(!valid(nearest))return;
 if(!tracking||!valid(selected)){tracking=true;selected=nearest;}
 else if(valid(1-selected))selected=1-selected;
}
float tell(int i){return brains[i].windTotal>0?brains[i].windTotal:(i?1.34f:.94f);}
V cue(int i){return brains[i].type==Heavy?V{3.5f,.24f,.035f}:brains[i].type==Shot?V{2.8f,1.23f,.09f}:brains[i].type==Ritual?V{1.7f,.22f,3.3f}:V{2.8f,.46f,.10f};}
const char* label(int i){
 auto &b=brains[i];if(b.exposed>0)return "DENGE KIRILDI";
 if(foes[i].stun>0)return "Kilitlendi";
 if(foes[i].wind>0)return b.type==Heavy?"AĞIR DARBE":b.type==Shot?"Nişan alıyor":b.type==Ritual?"RİTÜEL ALANI":"Kesik geliyor";
 switch(b.intent){case Flank:return "Yan açılıyor";case Retreat:return "Mesafe açıyor";case Recover:return "Toparlanıyor";case Advance:return i?"Konum alıyor":"Yaklaşıyor";default:return nullptr;}
}
}
