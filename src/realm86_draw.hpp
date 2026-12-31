namespace Realm86Draw {
using namespace Realm86Geo;
void portal(V p,V c){
 for(int i=0;i<3;i++){float t=elapsed*.35f+i*.52f;meridian(p+Y*1.52f,X,Y,1.12f+i*.12f,.032f,c*(1.0f-i*.18f),48,t,5);}
 for(int i=0;i<10;i++){float a=elapsed*.8f+i*TAU/10;V q=p+X*(cosf(a)*1.05f)+Y*(1.52f+sinf(a)*1.13f);rod(q,q+Y*.12f,.023f,33,c);}
 circle(p+Y*.04f,1.25f,.045f,c*.5f,40);
}
void draw(){
 portal(exitAt,mint);
 V t=Realm86::target();if(Realm86::s.progress<5&&!inFight()){V p=t+Y*(.8f+.12f*sinf(elapsed*2));meridian(p,X,Y,.48f,.032f,golden,32,elapsed*.6,3);meridian(p,Z,Y,.40f,.027f,mint,28,-elapsed,3);rock(p,{.21f,.36f,.21f},golden*.8f,6,2,33);}
 if(Realm86::s.progress<2){for(int i=-6;i<=6;i++){float x=i*1.12f;V a={x,.4f,-4.55f};streak(a,a+Y*(2.4f+.22f*sinf(elapsed*2+i)),.037f,violet*.65f);if(i<6)streak(a+Y*1.25f,a+X*1.12f+Y*1.25f,.022f,violet*.4f);}}
 if(!inFight())return;
 for(int j=0;j<2;j++){
  Foe&e=foes[j];if(e.hp<=0)continue;V p=e.pos+Y*(.12f+.07f*sinf(elapsed*3+j));V c=e.hit>0?V{2.8f,2.1f,1.7f}:j?violet:mint;
  V f=flat(e.yaw),r=cross(f,Y);
  circle(e.pos+Y*.045f,j?.63f:.58f,.035f,c*.7f,40);
  if(Realm86::hunting()){
   c=Realm86::phase87==1?golden:Realm86::phase87==2?violet:mint;
   for(int side:{-1,1}){
    V root=p+Y*2+r*(side*.18f),tip=root+Y*.7f+r*(side*.65f);
    rod(root,tip,.075f,33,c);
    for(int i=1;i<=3;i++){
     V a=root+(tip-root)*(i/3.f);
     rod(a,a+Y*.38f+f*.16f,.034f,33,c);
    }
   }
   if(e.wind>0){
    auto ring=[&](V center){
     center.y=.39f;
     float radius=Realm86::radius();
     circle(center,radius,.065f,golden,56);
     circle(center,radius*(1-lim(e.wind/Realm86::tell87())),.04f,c,48);
    };
    ring(e.aim);
    if(Realm86::phase87==3)ring(e.pos);
   }
  }
  if(!j){
   rock(p+Y*.98f,{.38f,.66f,.27f},basalt*1.5f,7,4,9);
   rock(p+Y*1.85f,{.29f,.31f,.26f},basalt*1.4f,7,3,9);
   streak(p+Y*1.91f+f*.23f,p+Y*1.76f+f*.26f,.055f,c);
   for(int k:{-1,1}){V q=p+r*(k*.46f)+Y*1.48f;rock(q,{.24f,.36f,.27f},basalt*1.8f,6,3,9);V hand=q-Y*.6f+f*(e.wind>0?.45f:.10f);rod(q,hand,.09f,9,basalt);streak(hand,hand+f*(e.wind>0?1.f:.58f),.065f,c);}
  }else{
   rock(p+Y*1.22f,{.26f,.46f,.27f},basalt*1.2f,7,3,9);
   for(int k=0;k<3;k++)meridian(p+Y*1.28f,flat(elapsed*.8f+k*1.05f),Y,.6f+k*.12f,.035f,c,36,elapsed+k,4);
   for(int k=0;k<5;k++){V q=p+flat(elapsed+k*TAU/5)*.69f+Y*1.21f;rock(q,{.12f,.26f,.12f},c*.35f,5,2,33);}
  }
  if(!Realm86::hunting()&&e.wind>0){if(j){V q=e.aim;q.y=.37f;circle(q,2.53f,.055f,c,52);circle(q,2.53f*(1-lim(e.wind/Defense22::tell(j))),.035f,c*1.4f,42);}else{V q=e.aim;q.y=.37f;V a=e.pos+Y*.05f,d=norm(cross(q-a,Y))*.63f;for(int k:{-1,1})streak(a+d*k,q+d*k,.028f,c);}}
 }
}
}
