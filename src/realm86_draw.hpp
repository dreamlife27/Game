namespace Realm86Draw {
using namespace Realm86Geo;
void portal(V p,V c){
 circle(p+Y*.04f,1.25f,.045f,c*.5f,40);
 if(eye.z>p.z+.05f&&fabsf(eye.x-p.x)<2.3f&&eye.y<p.y+3.8f)return;
 for(int i=0;i<3;i++){float t=elapsed*.35f+i*.52f;meridian(p+Y*1.52f,X,Y,1.12f+i*.12f,.032f,c*(1.0f-i*.18f),48,t,5);}
 for(int i=0;i<10;i++){float a=elapsed*.8f+i*TAU/10;V q=p+X*(cosf(a)*1.05f)+Y*(1.52f+sinf(a)*1.13f);rod(q,q+Y*.12f,.023f,33,c);}
}
void draw(){
 portal(exitAt,mint);
 V t=Realm86::target();if(Realm86::s.progress<5&&!inFight()){V p=t+Y*(.8f+.12f*sinf(elapsed*2));meridian(p,X,Y,.48f,.032f,golden,32,elapsed*.6,3);meridian(p,Z,Y,.40f,.027f,mint,28,-elapsed,3);rock(p,{.21f,.36f,.21f},golden*.8f,6,2,33);}
 if(Realm86::s.progress<2){for(int i=-6;i<=6;i++){float x=i*1.12f;V a={x,.4f,-4.55f};streak(a,a+Y*(2.4f+.22f*sinf(elapsed*2+i)),.037f,violet*.65f);if(i<6)streak(a+Y*1.25f,a+X*1.12f+Y*1.25f,.022f,violet*.4f);}}
 if(!inFight())return;
 for(int j=0;j<2;j++){
  Foe&e=foes[j];if(e.hp<=0)continue;V p=e.pos+Y*(.12f+.07f*sinf(elapsed*3+j));V c=e.hit>0?V{2.8f,2.1f,1.7f}:j?violet:mint;
  V f=flat(e.yaw),r=cross(f,Y);
  V bodyTone=basalt*2.35f+V{.08f,.12f,.17f};
  V rimTone=bodyTone*.82f+c*.26f;
  circle(e.pos+Y*.045f,j?.66f:.61f,.045f,c*.9f,44);
  if(Age84::linkTime[j]>0){
   float pulse=.75f+.25f*sinf(elapsed*11.f+j);
   meridian(p+Y*1.25f,flat(elapsed*2.4f),Y,.88f,.038f,golden*(pulse*1.15f),36,elapsed*3.f,3);
   circle(e.pos+Y*.065f,.94f,.032f,mint*pulse,40);
  }
  if(Realm86::hunting()){
   c=Realm86::phase87==1?golden:Realm86::phase87==2?violet:mint;
   rimTone=bodyTone*.78f+c*.34f;
   for(int side:{-1,1}){
    V root=p+Y*2+r*(side*.18f),tip=root+Y*.74f+r*(side*.68f);
    rod(root,tip,.082f,33,c*1.15f);
    for(int i=1;i<=3;i++){
     V a=root+(tip-root)*(i/3.f);
     rod(a,a+Y*.40f+f*.18f,.038f,33,c*1.1f);
    }
   }
   if(e.wind>0){
    auto ring=[&](V center){
     center.y=.39f;
     float radius=Realm86::radius();
     float frac=1.f-lim(e.wind/Realm86::tell87());
     circle(center,radius,.082f,golden*1.25f,56);
     circle(center,radius+.11f,.028f,c*.75f,56);
     circle(center,radius*frac,.048f,c*1.35f,48);
     for(int k=0;k<4;k++){V d=flat(k*PI*.5f);streak(center+d*(radius-.14f),center+d*(radius+.24f),.042f,golden*1.35f);}
    };
    ring(e.aim);
    if(Realm86::phase87==3)ring(e.pos);
   }
  }
  if(!j){
   rock(p+Y*.98f,{.38f,.66f,.27f},bodyTone,7,4,9);
   rock(p+Y*1.04f+f*.19f,{.15f,.24f,.12f},c*.95f,6,2,33);
   rock(p+Y*1.85f,{.29f,.31f,.26f},rimTone,7,3,9);
   streak(p+Y*1.91f+f*.24f,p+Y*1.76f+f*.27f,.068f,c*1.25f);
   for(int k:{-1,1}){V q=p+r*(k*.46f)+Y*1.48f;rock(q,{.24f,.36f,.27f},rimTone,6,3,9);streak(q+Y*.24f,q+Y*.28f+r*(k*.16f),.042f,c*.85f);V hand=q-Y*.6f+f*(e.wind>0?.45f:.10f);rod(q,hand,.09f,9,bodyTone*.92f);streak(hand,hand+f*(e.wind>0?1.f:.58f),.075f,c*1.15f);}
  }else{
   rock(p+Y*1.22f,{.26f,.46f,.27f},rimTone,7,3,9);
   rock(p+Y*1.22f+f*.18f,{.12f,.18f,.12f},c*1.05f,6,2,33);
   for(int k=0;k<3;k++)meridian(p+Y*1.28f,flat(elapsed*.8f+k*1.05f),Y,.62f+k*.12f,.040f,c*1.08f,36,elapsed+k,4);
   for(int k=0;k<5;k++){V q=p+flat(elapsed+k*TAU/5)*.71f+Y*1.21f;rock(q,{.12f,.26f,.12f},c*.68f,5,2,33);}
  }
  if(!Realm86::hunting()&&e.wind>0){if(j){V q=e.aim;q.y=.37f;float frac=1.f-lim(e.wind/Defense22::tell(j));circle(q,2.53f,.072f,c*1.2f,52);circle(q,2.53f*frac,.044f,c*1.5f,42);}else{V q=e.aim;q.y=.37f;V a=e.pos+Y*.05f,d=norm(cross(q-a,Y))*.63f;for(int k:{-1,1})streak(a+d*k,q+d*k,.038f,c*1.2f);}}
 }
}
}
