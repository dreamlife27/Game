namespace Evac25Draw {
const V timber={.23f,.118f,.061f},burned={.065f,.045f,.032f},canvas={.52f,.37f,.21f},copper={.74f,.40f,.19f},teal={.04f,.43f,.39f},mint={.13f,1.8f,1.1f};
void crate(V p,float h,V c=timber){
 oriented(p+Y*(h*.5f),X*(h*.67f),Y*(h*.5f),Z*(h*.67f),37,c,.014f);
 for(int j:{-1,1}){oriented(p+Y*h*.5f+X*(j*h*.52f),X*h*.065f,Y*h*.51f,Z*h*.69f,54,copper,.004f);oriented(p+Y*(h+.012f)+Z*(j*h*.5f),X*h*.67f,Y*.015f,Z*h*.04f,1,copper,.004f);}
}
void lantern(V p,V c){tube(p,p+Y*.3f,.062f,.075f,54,copper,10);oval(p+Y*.35f,{.092f,.12f,.092f},33,c,X,12,7);tube(p+Y*.45f,p+Y*.50f,.10f,.065f,54,copper,10);}
void post(V p,V c,int runeN){
 rod(p,p+Y*.98f,.042f,37,timber);oriented(p+Y*.91f,X*.16f,Y*.18f,Z*.055f,54,copper,.016f);rune(p+Y*.91f+Z*.065f,X*.105f,Y*.126f,runeN,33,c,.012f);
}
void canopy(V p,float width,float depth,V col,bool complete){
 V a=p-X*width-Z*depth,b=p+X*width-Z*depth,c=p+X*width+Z*depth,d=p-X*width+Z*depth;
 for(V q:{a,b,c,d}){rod(q,q+Y*1.60f,.045f,37,timber);tube(q+Y*.16,q+Y*.25,.058,.058,54,copper,8);}
 V l=p-Z*depth+Y*2.08f,r=p+Z*depth+Y*2.08f;
 rod(l,r,.063f,37,timber);rod(a+Y*1.60f,l,.058f,37,timber);rod(b+Y*1.60f,l,.058f,37,timber);rod(c+Y*1.60f,r,.058f,37,timber);rod(d+Y*1.60f,r,.058f,37,timber);
 if(complete){quad(a+Y*1.61f,l,r,d+Y*1.61f,52,col,1.7f);quad(l,b+Y*1.61f,c+Y*1.61f,r,52,col,1.7f);}
 else{quad(a+Y*1.61f,l,mix(l,r,.57f),mix(a,d,.57f)+Y*1.61f,52,col,1.3f);}
 lantern(a+Y*1.05f,complete?mint:V{1.2f,.50f,.08f});
 for(int j:{-1,1}){V q=p+X*(j*.49f);oriented(q+Y*.28f,X*.35f,Y*.12f,Z*.73f,37,timber,.023f);oriented(q+Y*.42f,X*.33f,Y*.07f,Z*.68f,52,canvas,.040f);}
}
void relief(){
 if(!Evac25::s.enabled||Raid24::active)return;
 if(zone!=0&&!(Evac25::s.departed&&(zone==1||(zone==3&&!Grove::field()&&dxz(hero,Grove::camps[0])<21))))return;
 V p=Evac25::reliefAt();
 if(dxz(hero,p)>30)return;
 // Relief ledger, supply crates, three visibly changing construction sites.
 oriented(p+Y*.56f,X*.50f,Y*.045f,Z*.32f,37,timber,.026f);
 for(int i:{-1,1})for(int j:{-1,1})rod(p+X*(i*.40f)+Z*(j*.24f),p+X*(i*.40f)+Z*(j*.24f)+Y*.54f,.038f,37,timber);
 oriented(p+Y*.63f,X*.25f,Y*.027f,Z*.15f,39,{.12f,.20f,.23f},.018f);
 for(int i=0;i<5;i++)streak(p+Y*.667f+Z*((i-2)*.044f)-X*.18f,p+Y*.667f+Z*((i-2)*.044f)+X*(.11f+.023f*(i%2)),.004f,mint);
 post(p+X*.79f,mint,4);
 for(int i=0;i<3;i++){
  V q=Evac25::projectAt(i);
  int state=Evac25::s.project[i];float u=state==2?1.f:state==1?Evac25::s.build[i]/Evac25::duration[i]:0;
  if(zone==1){crate(q,state==2?.36f:.24f,state==2?teal:timber);if(state)lantern(q+Y*.36f,state==2?mint:V{1.4f,.55f,.09f});continue;}
  if(!state){crate(q,.32f);crate(q+Z*.68f,.24f,burned);post(q+X*.52f,V{1.6f,.52f,.08f},i);continue;}
  if(i==0){
   oriented(q+Y*.13f,X*.55f,Y*.13f,Z*.44f,37,timber,.025f);tube(q+Y*.27f,q+Y*(.49f+u*.74f),.39f,.39f,54,{.46f,.67f,.63f},20);
   for(int j=0;j<3;j++){float y=.32f+u*(.25f+j*.23f);tube(q+Y*y,q+Y*(y+.044f),.41f,.41f,54,copper,20);}
   tube(q+Y*(.47f+u*.74f),q+Y*(.56f+u*.74f),.39f,.24f,54,copper,20);
   rod(q+X*.39f+Y*.37f,q+X*.68f+Y*.37f,.038f,54,copper);
   if(state==2){V o=q+X*.69f+Y*.36f;for(int j=0;j<9;j++){float t=fmodf(elapsed*1.4f+j*.11f,1.f);V v=o+X*(.10f+t*.13f)-Y*(t*t*.35f);oval(v,{.014f,.028f,.014f},33,{.36f,.97f,1.31f},X,5,4);}}
   lantern(q+Y*(.61f+u*.74f),state==2?mint:V{1.6f,.6f,.1f});
  }else canopy(q,i==1?.79f:.91f,i==1?.91f:.99f,i==1?V{.34f,.065f,.065f}:V{.065f,.23f,.21f},state==2||u>.82f);
  if(state==1){crate(q+X*.40f+Z*.8f,.28f);float t=fmodf(elapsed*1.79f,1.f);for(int j=0;j<4;j++){V a=q+Y*(.28f+t*.6f)+flat(j*2.4f)*(.22f+t*.23f);oval(a,{.015f,.024f,.015f},33,V{2.4f,.9f,.1f}*(1-t),X,5,3);}}
 }
 // The relief camp operator remains even after the player leaves the original map.
 if(zone==1&&Evac25::travelAvailable())post(Evac25::returnMarket,mint,4);
 if(zone!=0&&!inFight()&&dxz(hero,p)<10&&Rig::total<20)person(p-X*.20f-Z*.82f,turnTo(hero-p),2);
}
void stretcher(V p,V d,float lift,float half=1.04f){
 V x=norm(cross(d,Y));V c=p+Y*lift;
 for(int i:{-1,1})rod(c+x*(i*.32f)-d*(half+.18f),c+x*(i*.32f)+d*(half+.18f),.025f,37,timber);
 oriented(c,X*.02f,Y*.02f,Z*.02f,1,copper);
 quad(c-x*.30f-d*half,c+x*.30f-d*half,c+x*.30f+d*half,c-x*.30f+d*half,52,{.51f,.23f,.18f},1.6f);
 oriented(c+Y*.115f-d*.27f,x*.23f,Y*.10f,d*.59f,44,{.18f,.20f,.24f},.045f);
 oval(c+Y*.119f+d*.47f,{.12f,.12f,.13f},40,{.41f,.25f,.14f},X,11,6);
}
void wagon(V p){
 // Autonomous tracked relief wagon; original bronze/keçe visual identity.
 oriented(p+Y*.48f,X*.68f,Y*.10f,Z*1.05f,37,timber,.036f);
 oriented(p+Y*.81f,X*.68f,Y*.26f,Z*1.05f,39,{.08f,.16f,.19f},.037f);
 for(int i:{-1,1})for(int j:{-1,1}){
  V a=p+X*(i*.74f)+Y*.37f+Z*(j*.72f);tube(a-X*.07f,a+X*.07f,.34f,.34f,38,{.12f,.10f,.08f},18);
  Kam::disc(a+X*i*.085f,Z,Y,X*i,.285f,{.66f,.58f,.42f},54,18);
  for(int k=0;k<8;k++){V d=Y*cosf(k*TAU/8+Evac25::drive*4)+Z*sinf(k*TAU/8+Evac25::drive*4);rod(a+X*i*.10f,a+X*i*.10f+d*.245f,.017f,54,copper);}
 }
 for(int i:{-1,1}){V q=p+X*(i*.61f);rod(q+Y*.91f-Z*.88f,q+Y*1.64f-Z*.88f,.038f,54,copper);rod(q+Y*.91f+Z*.88f,q+Y*1.64f+Z*.88f,.038f,54,copper);}
 quad(p-X*.65f-Z*.91f+Y*1.66f,p+X*.65f-Z*.91f+Y*1.66f,p+X*.65f+Z*.91f+Y*1.66f,p-X*.65f+Z*.91f+Y*1.66f,52,{.21f,.10f,.075f},1.3f);
 oriented(p+Z*1.22f+Y*.35f,X*.39f,Y*.034f,Z*.23f,54,copper,.018f);
 lantern(p+Z*1.07f+X*.52f+Y*.9f,{.08f,2.2f,3.2f});lantern(p+Z*1.07f-X*.52f+Y*.9f,{.08f,2.2f,3.2f});
 if(!Evac25::s.convoy||Evac25::drive>0){
  float age=4-Evac25::drive,u=Evac25::s.convoy?Raid24::ease(age/1.4f):0.f;
  V ep=p+Z*lerp(1.62f,.30f,u)+Y*(.34f*Raid24::ease((u-.4f)/.6f));
  person(ep,Evac25::s.convoy?0:PI,0,age*6,Evac25::s.convoy&&age<1.4f?.55f:0);
 }
}
void oba(){
 using namespace Evac25;
 if(story.stage==0){
  V ep=Drum24::open&&dxz(hero,eren)<3.6f?hero-flat(bodyAngle)*1.40f+cross(Y,flat(bodyAngle))*.26f:eren;
  person(ep,turnTo(hero-ep),0);
 }else if(!s.choice&&!s.convoy)person(eren,turnTo(hero-eren),0);
 for(int i=0;i<3;i++){
  if(s.departed&&s.route[i]!=3)continue;
  V p=routeAt(i),d=routeDir(i);float motion=s.route[i]==2&&dxz(hero,p)<=3.25f?.65f:0;
  if(s.route[i]==3)p=path[i][4];
  if(s.route[i]<2&&s.route[i]!=3)p=path[i][0];
  person(p,s.route[i]==2?turnTo(d):turnTo(hero-p),i==0?4:i==1?3:2,s.progress[i]*TAU*1.6f,motion);
  V side=norm(cross(d,Y));if(i!=2){V q=p+side*.56f-d*.34f;person(q,s.route[i]==2?turnTo(d):turnTo(hero-q),i==0?2:4,s.progress[i]*TAU*1.6f+1.2f,motion);}
  else{
   bool lift=carrying()&&dxz(hero,p)<3.25f;V at=lift?mix(hero,p,.53f):p+Z*.99f;
   V dir=lift?norm(planar(p-hero)):Z;if(len(dir)<.5f)dir=Z;
   stretcher(at,dir,lift?.78f:.18f,lift?lim(dxz(hero,p)*.5f,.58f,1.15f):.86f);
  }
  if(s.departed)continue;
  // Three distinct physical obstacles and control pieces.
  V q=debris[i];bool clear=s.route[i]>=2;
  if(!clear){
   for(int j=0;j<4;j++){V d0=flat(i+1.77f*j);rod(q+Y*(.08f+j*.08f)-d0*.65f,q+Y*(.23f+j*.10f)+d0*.78f,.065f,37,burned);}
   oriented(q+Y*.30f,X*.45f,Y*.18f,Z*.17f,52,{.21f,.12f,.075f},.032f);
  }else for(int j:{-1,1})rod(q+X*(j*.80f)-Z*.36f+Y*.07f,q+X*(j*.82f)+Z*.36f+Y*.09f,.062f,37,burned);
  V c=control[i]+X*(i==1?.42f:-.35f);post(c,clear?mint:V{1.8f,.68f,.10f},i+1);
  if(i==0){tube(c,c+Y*.47f,.15f,.15f,54,copper,14);Kam::disc(c+Y*.57f+Z*.07f,X,Y,Z,.21f,teal,54,18);for(int j=0;j<6;j++)rod(c+Y*.57f+Z*.11f,c+Y*.57f+Z*.11f+Y*(.17f*cosf(j*TAU/6))+X*(.17f*sinf(j*TAU/6)),.016f,54,copper);}
  if(s.route[i]==1&&gesture>0)for(int j=0;j<9;j++){float u=fmodf(elapsed*1.3f+j*.12f,1.f);V a=c+Y*(.27f+u*.9f)+flat(j*2.4f)*(.06f+u*.24f);float rr=.026f*(1-u)+.005f;oval(a,{rr,rr*1.45f,rr},33,(i==0?V{.35f,1.3f,1.45f}:V{2.2f,.8f,.13f})*(1-u),X,5,3);}
  if(i==1){rod(c,c+Y*1.98f,.062f,37,timber);rod(c+Y*1.96f,c-X*.67f+Y*1.96f,.058f,37,timber);tube(c-X*.64f+Y*1.91f,c-X*.64f+Y*1.68f,.13f,.13f,54,copper,14);rod(c-X*.64f+Y*1.7f,c-X*.64f+Y*(clear?.34f:.87f),.012f,52,canvas);crate(c-X*.64f+Y*(clear?0.f:.60f),.34f);}
 }
 if(watchable())person(guardAt(),guardYaw(),5,watchTime*3.8f,.37f,1);
 if(s.choice&&(!s.convoy||drive>0)){float dz=s.convoy?-mx(0.f,2.6f-drive)*1.57f:0;wagon({-.24f,.32f,-8.78f+dz});}
 if(s.convoy&&!s.trail&&!s.departed){
  for(int i=0;i<6;i++){V p=clue+Z*(.17f*i-.5f);oriented(p+Y*.02f,X*.09f,Y*.012f,Z*.075f,0,{.79f,.70f,.56f},.01f);oriented(p+X*.25f+Y*.02f,X*.08f,Y*.012f,Z*.07f,0,{.68f,.56f,.41f},.01f);}
  if(s.convoy==3)oriented(clue+Y*.06f,X*.12f,Y*.024f,Z*.09f,52,{.83f,.80f,.61f},.014f);
 }
 for(int i=0;i<3;i++)if(!(s.cache&(1<<i)))crate(salvageAt[i],.26f,i==1?V{.10f,.23f,.24f}:timber);
 if(!s.choice&&rescued()>0){V p=Raid24::evidence+Y*.15f;oriented(p,X*.32f,Y*.13f,Z*.18f,37,burned,.021f);oriented(p+Y*.15f,X*.19f,Y*.013f,Z*.14f,52,{.83f,.76f,.53f},.008f);for(int j=0;j<3;j++)rod(p+Y*.17f-X*.12f+Z*((j-1)*.048f),p+Y*.17f+X*.11f+Z*((j-1)*.048f),.005f,1,{.07f,.08f,.08f});}
 // Darkened structural fragments persist even after the fires are extinguished.
 for(V p:{Raid24::fireA,Raid24::fireB}){for(int i=0;i<4;i++){V a=p+Y*(.10f+i*.04f)+flat(i*2.34f)*.25f;rod(a,a+flat(i*2.34f)*.72f+Y*(.08f+i*.09f),.055f,37,burned);}
  V a=p+X*(p.x>0?.65f:-.65f);quad(a-Z*.46f+Y*.15f,a+Z*.49f+Y*.23f,a+Z*.38f+Y*1.36f,a-Z*.42f+Y*1.76f,52,{.069f,.035f,.027f},1.2f);
 }
}
}
