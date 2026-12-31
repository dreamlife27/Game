// All modules sit outside the established navigation envelope or against existing facades.
// V50 materials use explicit new IDs rather than borrowing a game's texture sets.
namespace Art50 {
void architecture(int z){
 if(!enabled)return;
 if(z==0||z==1||z==8||z==11){
  const bool oba=z==0,market=z==1,primus=z==8;
  const float edge=oba?5.25f:market?4.75f:9.25f;
  V accent=oba?V{.05,2.3,1.55}:market?V{2.35,.12,.72}:primus?V{1.9,.08,.06}:V{.16,1.15,2.0};
  V secondary=oba?V{1.6,.82,.16}:market?V{.08,1.9,2.2}:primus?V{.3,.67,.92}:V{1.55,.88,.27};
  int hard=oba?6025:market?6025:primus?6000:6026;
  V tint=oba?V{.92,.87,.63}:market?V{.74,.93,.86}:primus?V{.60,.67,.80}:V{1.05,.95,.76};
  for(int s:{-1,1})for(int k=0;k<3;k++){
   V f=X*(-s),side=Z*s,p={s*edge,0,10.4f-k*6.f};
   const float h=oba?2.75f:market?3.6f:4.6f;
   // Distinct power spine, modular vent bays, side conduits and etched wayfinding.
   Tech28::block(p+Y*(h*.5f),side,Y,f,oba?.59f:1.0f,h,.28f,hard,tint,.045f);
   Tech28::block(p+Y*(h*.78f)+f*.16f,side,Y,f,oba?.44f:.80f,.63f,.09f,Tech28::Vent,{.55,.66,.76},.02f);
   Tech28::block(p+Y*(h*.40f)+f*.168f,side,Y,f,oba?.42f:.76f,.59f,.08f,Tech28::Display,accent*.40f,.014f);
   for(int j=0;j<4;j++){
    V q=p+Y*(h*.40f-.18f+j*.102f)+f*.218f;
    Tech28::strip(q-side*.15f,q+side*(.02f+.043f*j),.009f,secondary*.68f);
   }
   for(int j:{-1,1}){
    V q=p+side*(j*(oba?.25f:.43f))+f*.18f;
    Tech28::conduit(q+Y*.18f,q+Y*(h-.14f),accent*.67f);
   }
   // Shamanic ring / market fascia / authoritarian split-bar crown.
   V q=p+Y*(h+.22f)+f*.19f;
   if(oba){
    District::loop(q,side,Y,.31f,.024f,6025,{1.03,.87,.54},32);
    Tech28::strip(q-Y*.22f,q+Y*.22f,.012f,accent);
    Tech28::strip(q-side*.16f-Y*.08f,q+side*.16f+Y*.08f,.013f,secondary);
   } else if(market){
    Tech28::sign(q,side,f,k==0?"ATOLYE":k==1?"TAKAS":"KUN-ENERJI",1.65f,.38f,k==1?secondary:accent);
   } else {
    Tech28::sign(q,side,f,primus?(k==0?"KONTROL":k==1?"PRIMUS":"IZIN"):(k==0?"VERI":k==1?"ARINMA":"ARSIV"),1.95f,.44f,accent);
    Tech28::strip(q+Y*.32f-side*.71f,q+Y*.32f+side*.71f,.014f,secondary);
   }
   finish();
  }
 }
 if(z==9||z==13||z==14){
  for(int s:{-1,1})for(int k=0;k<3;k++){
   V p={s*8.78f,1.85f,9.4f-k*6.f},f=X*(-s),side=Z*s;
   Tech28::block(p,side,Y,f,1.6,2.6,.30,6000,{.70,.76,.82},.045f);
   Tech28::block(p+f*.19f+Y*.35f,side,Y,f,1.28,1.15,.09,Tech28::Vent,{.85,.69,.42});
   for(int j=0;j<5;j++){V q=p+f*.235f+Y*(-.85f+j*.105f);Tech28::strip(q-side*.56f,q+side*.56f,.013f,Tech28::warn*.5f);}
   Tech28::sign(p+Y*1.51f,side,f,"VARDIYA",1.6,.32,Tech28::warn);
   finish();
  }
 }
}
}
