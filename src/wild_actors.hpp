namespace Grove {
// The four hooves land in sequence, while the wolf uses a diagonal gait.
void companion(int id){
 V p=beastPos(id);
 if(dist(hero,p)>28)return;
 float time=w.seconds,turn=time*(id==0?.37f:id==1?.246f:.51f);
 V side=flat(turn),f=flat(turn+PI*.5);
 V aura=id==0?glint[0]:id==1?glint[2]:V{.53,1.94,3.31};
 V hide=id==1?V{.839,.776,.669}:V{.295,.426,.444},mane=id==1?V{.226,.115,.039}:V{.105,.187,.221};
 if(id==2){
  float h=1.72f+2.48f*fade((dist(hero,nest[id])-3.3f)/7);
  V base=p+Y*(h+.24*sinf(time*2.28));
  oval(base,{.215,.232,.454},42,{.333,.142,.059},side,14,10);
  V head=base+f*.38+Y*.156;
  oval(head,{.148,.164,.22},42,{.871,.771,.568},side);
  tube(head+f*.13,head+f*.33-Y*.025,.091,.032,1,gold);tube(head+f*.33-Y*.025,head+f*.31-Y*.105,.034,.005,1,gold);
  for(int s:{-1,1}){
   oval(head+side*(s*.116)+f*.103,{.026,.019,.023},33,amber,side,8,4);
   float beat=sinf(time*4.24),twist=sinf(time*4.24-.83);
   V joint=base+side*(.82*s)+f*.12+Y*(beat*.39+.086),tip=joint+side*(s*.83f)+Y*(twist*.51)-f*.21;
   for(int j=0;j<15;j++){
    float u=j/14.f;V a=u<.5?mix(base,joint,u*2):mix(joint,tip,u*2-1);
    V b=a-f*(.63-.25*u)+side*(s*u*u*.62)+Y*(.04+.12*twist);
    taper(a,b,.088,.146,.012,.036,42,j>11?hide:V{.28,.126,.057}*(.81+.18*(j%3)),8,side);
    if(j>6)tube(b,b+side*(s*.12),.014,.002,33,aura,4);
   }
   tube(base-f*.116,base-Y*.236-f*.16+side*(s*.082),.048,.02,1,gold);
   oval(head+side*(s*.118),{.03,.02,.03},33,aura,side,6,4);
  }
  for(int k=-4;k<=4;k++)taper(base-f*.25,base-f*.825+side*(k*.076)+Y*.097,.073,.102,.022,.054,42,hide,8);
  meridian(base+Y*.376,side,f,.364,.014,aura,30,time,6);return;
 }
 bool horse=id==1;
 float h=horse?1.34:.84,pace=time*(horse?3.6:5.32);
 V trunk=p+Y*(h+.032*sinf(pace*2)),hip=trunk-f*(horse?.662:.441),chest=trunk+f*(horse?.59:.412);
 float wide=horse?.399:.247;
 oval(trunk,{wide,wide*1.11f,horse?1.086f:.77f},42,hide,side,22,13);
 oval(hip,{wide,wide*1.14f,wide*1.07f},42,hide*.93f,side,15,10);
 oval(chest,{wide,wide*1.18f,wide*1.12f},42,hide,side,15,10);
 V neck=chest+Y*(horse?.731:.337)+f*(horse?.405:.335);
 V head=neck+f*(horse?.285:.193)+Y*(.039+.042*cosf(pace));
 taper(chest-Y*.144,neck,wide*.987,wide*1.26,wide*.55,wide*.76,42,hide,16,side);
 for(int k=0;k<12;k++){
  float u=k/11.f;V stem=mix(chest,neck,u)-f*(wide*.61)+Y*(wide*.81);
  taper(stem,stem-f*.27+side*.096-Y*(.226+.053*sinf(time*3+k*.43)),.108,.161,.025,.012,42,mane,7);
 }
 V snout=head+f*(horse?.408:.32)-Y*(horse?.375:.09);
 oval(head,{wide*.686f,wide*.746f,wide*.82f},42,hide,side,16,11);
 taper(head,snout,wide*.56,wide*.71,wide*.366,wide*.39,42,hide,14,side);
 oval(snout,{wide*.399f,wide*.33f,wide*.36f},42,horse?mane:black,side);
 for(int s:{-1,1}){
  V ear=head+side*(s*wide*.44)+Y*(wide*.48);
  taper(ear,ear+side*(s*.068f)+Y*.24-f*.063,.082,.1,.012,.012,42,mane,9,side);
  V q=head+f*(wide*.428f)+side*(s*wide*.543f)+Y*.048;
  oval(q,{.039,.043,.052},30,black,side);
  oval(q+side*(s*.033f),{.021,.024,.032},33,aura*2,side,8,6);
  V a=head+side*(wide*.38*s),b=chest+side*(wide*.94*s);
  for(int u=0;u<4;u++)tube(b+f*(.22-.057*u),b+f*(.064-.057*u)-Y*.172,.021,.004,33,aura,6);
  if(horse)tube(a,snout+side*(s*.106),.028,.017,1,gold,7);
  for(int limb:{0,1}){
   float t=pace+PI*((s==1)+limb)+(horse?limb*.73f:0.f),step=sinf(t);
   V root=(limb?chest:hip)+side*(s*wide*.571f)-Y*.083;
   V paw=root+f*(step*(horse?.36:.25));paw.y=Grove::level(paw)+.079f+mx(0,cosf(t))*.17;
   V knee=mix(root,paw,.489f)+f*(limb?.096f:.166f);
   V joint=mix(knee,paw,.48f)-f*(limb?.09f:.224f);
   float r=horse?.123:.079;
   taper(root,knee,wide*.477,wide*.655,r,r,42,hide*.96,12,side);
   taper(knee,joint,r,r,r*.68,r*.72,42,hide*.77,10,side);
   taper(joint,paw,r*.65,r*.72,r*.54,r*.54,42,mane,9,side);
   oval(paw+f*.037,{r*.81f,.077,r*1.23f},30,horse?black:mane,side,10,6);
   tube(mix(joint,paw,.54),mix(joint,paw,.69),r*.72,r*.74,1,gold,9);
  }
 }
 V tail=hip-f*wide*.54f+Y*wide*.55;
 for(int k=0;k<7;k++){
  float t=k/6.f,r=horse?.095f:.106f;
  V b=tail-f*(horse?.059:.134)-Y*(horse?.16:.058)+side*(.057*sinf(time*2.31+t));
  taper(tail,b,r,r*1.14f,k==6?.009f:r,k==6?.016f:r*1.09f,42,k>4?hide:mane,9,side);tail=b;
 }
 meridian(neck+Y*.65,side,f,horse?.447:.296,.013,aura,36,time*.42,6);
}
void enemy(int i,int j,V p,float angle,Foe*e){
 bool shade=Grove::shade(i);
 V tint=shade?V{1.873,.216,3.58}:V{3.67,1.52,.051};
 V f=flat(angle-PI*.5f),side=flat(angle);float t=w.seconds+j*2;
 bool casting=e&&e->wind>0;
 if(shade){
  auto& phantom=Rig::next();
  phantom.build(p+Y*(.351+.116*sinf(t*2.41)),angle,8,t,.28,j,1.58);
  V core=phantom.pt(Rig::Pelvis),skull=phantom.pt(Rig::Head);
  V darkBody=e&&e->hit>0?V{.843,.087,.26}:V{.042,.013,.093};
  for(int k=0;k<11;k++){
   float s=TAU*k/11;V b=core+flat(s+t*.87)*.338;
   taper(b,b-Y*(1.03+.192*cosf(s*3+t*2))+flat(s+t)*.19,.114,.125,.01,.046,39,darkBody,7);
  }
  taper(core-Y*.11,core+Y*.455,.28,.193,.416,.222,39,darkBody,16,side);
  oval(skull,{.207,.284,.192},39,darkBody,side,15,10);
  for(int s:{-1,1}){
   V a=skull+side*(s*.112f)+Y*.148,b=a+side*(s*.25)-f*.18+Y*.37;
   tube(a,b,.108,.011,39,darkBody*2.5,10);streak(b,b+Y*.17,.026,tint);
   streak(skull+f*.198,skull+side*(s*.145f)+f*.142+Y*.051,.022,tint*2);
   int arm=s<0?Rig::LShoulder:Rig::RShoulder;
   a=phantom.pt(arm);b=phantom.pt(arm+1);
   V hand=phantom.pt(arm+3);
   taper(a,b,.139,.148,.07,.08,39,darkBody);taper(b,hand,.113,.093,.055,.072,39,darkBody*1.75);
   for(int k=-1;k<=1;k++)streak(hand+side*(k*.069),hand+side*(k*.096)+f*.17-Y*.166,.017,tint);
   for(int u=0;u<3;u++)tube(a+Y*(u*.056),a+side*(s*(.2+.07*u))+Y*(.15+.057*u)-f*.127,.11,.002,39,darkBody*1.93,7);
  }
  rune(core+Y*.24+f*.242,side*.144,Y*.22,j+1,33,tint,.024);
 }else{
  int first=nv;
  person(p,angle,5,e?e->stride:t*4.3,casting?0:e?Defense22::brains[j].motion:.55f,j);
  for(int k=first;k<nv;k++){
   Vertex &v=verts[k];if(v.mat==33)v.c=tint;
   if(v.mat==39)v.c={1.6,.978,.343};
   if(v.mat==44&&v.p.y<p.y+1.41)v.c={.112,.015,.026};
  }
  V head=Rig::cast[Rig::total-1].pt(Rig::Head);
  taper(p+Y*.15,p+Y*1.22,.49,.458,.207,.196,44,{.229,.024,.019},24,side);
  for(float h:{.172f,.26f,.948f})taper(p+Y*h,p+Y*(h+.045),.525-h*.25,.49-h*.24,.515-h*.25,.482-h*.24,1,gold,20,side);
  // Suspended seals on the ritual wheel instead of a pointed metal casque.
  for(int i=-3;i<=3;i++){
   float a=i*.36;
   V u=side*sinf(a)+Y*cosf(a);
   V q=head-f*.167+u*.51;
   tube(q,q-u*.107,.008,.008,38,leather,5);
   Kam::pendant(q-u*.132,side,Y,f,.038f,i==0);
  }
  meridian(head-f*.167,side,Y,.516,.027,tint,40,t*.82,5);
  for(int s:{-1,1})for(int i=0;i<3;i++){
   V p=head-f*.168+side*(s*(.423+.035*i))+Y*(.28-.127*i);
   V q=p-Y*(.68+.18*cosf(t+i))+side*(.057*sinf(t*2+i));
   quad(p,p+side*.046,q+side*.022,q,52,white,1,f);
  }
  rune(head-f*.11+Y*.32,side*.054,Y*.08,j+1,33,tint,.009);
 }
 V ground=floor(p)+Y*.065;
 circle(ground,.565,.024,e&&e->stun>0?glint[0]:tint*.56f,28);
 if(!e)return;
 if(e->stun>0)meridian(p+Y*2.36,X,Z,.39,.029,glint[0],22,t,4);
 if(casting||e->slash>0){
  if(shade&&j){
   V at=floor(e->aim)+Y*.08;
   circle(at,2.53,.064,tint);circle(at,2.53*mx(.01,e->wind/1.58),.052,tint);
   if(!casting)for(int k=0;k<17;k++){V a=at+flat(k*2.4)*1.69f;streak(a,a+Y*(e->slash*9),.071,tint);}
  }else{
   V dir=norm(e->aim-p);V wing=norm(cross(dir,Y))*(Defense22::brains[j].type==Defense22::Heavy?1.24f:j?.67f:.86f);
   V attackTint=Defense22::cue(j);
   for(int s:{-1,1})for(int k=0;k<12;k++){
    V a=mix(p,e->aim,k/12.f)+wing*s,b=mix(p,e->aim,(k+1)/12.f)+wing*s;
    streak(floor(a)+Y*.081,floor(b)+Y*.081,.046,attackTint);
   }
   if(!casting&&!j)streak(p+Y*1.56,e->aim+Y,.055,tint*.92);
  }
 }
}
void drawActors(){
 if(!field()&&dist(hero,fracture)<89){
  const V c={.026,1.067,2.48};
  for(int i=0;i<164;i++){
   float h=fmodf(i*1.93+elapsed*(.43f+.24f*(i%5)),23);
   float r=.56+fmodf(i*.741,5.62);
   V p={200.48f-r*(.31f+.29f*sinf(i+h*.42)),.6f+h,(i%2?-r:r)+.45f*sinf(i+h*.95)};
   float l=.008+.0036f*(i%6);
   if(i%5==0)box(p,{.096f,.065f+.14f*(i%4),.14f},39,District::onyx,.008,i+elapsed*.14);
   else streak(p,p+Y*(.058+l*4),l*.53,c*(.65f+.31f*cosf(i+elapsed*1.44)));
  }
  V seam={200.53,.64,0};
  for(int i=0;i<3;i++)meridian(seam+Y*2.41,Z,Y,1.36+i*.26,.013,c*.52f,84,elapsed*.063*(i%2?1:-1),4);
 }
 if(field()){
  for(int i=0;i<6;i++)if(dist(port[i],hero)<32){
   V p=floor(port[i]);int people[]={3,1,4,1,0,2};
   person(p,turnTo(hero-p),people[i]);
   circle(p+Y*.035,.91,.028,ex.selected==i?amber:glint[0],44);
  }
  return;
 }
 for(int i=0;i<6;i++)if(dist(obelisk[i],hero)<24){
  V a=floor(obelisk[i])+Y*(1.43+.138*cosf(elapsed*2.3));
  V c=(ex.seen>>(i+6)&1)?glint[0]*.26f:amber;
  meridian(a,flat(yaw),Y,.47,.016,c,32,elapsed,4);
  rune(a,flat(yaw)*.19,Y*.23,i%3,33,c,.018);
 }
 float t=w.seconds;
 for(int i=0;i<3;i++){
  V o=fire(i);if(dist(o,hero)>32)continue;
  for(int k=0;k<26;k++){
   float a=sin(t*7+k*3.13f),u=fmodf(t*.82f+k*.24f,1.f);
   V p=o+flat(k*2.42f)*(.37f*(1-u))+Y*(.24+u*.71);
   tube(p,p+Y*(.63+.26*a)*(1-u)+X*.107,.162*(1-u),.013,33,amber*(1.6-u),6);
   oval(p+Y*(1.9*u)+X*(a*.48),{.013,.031,.014},33,amber,X,5,3);
  }
  if(dist(o,hero)<24)for(int j=0;j<2;j++){
   int k=i*2+j;V p=master(k);
   int role=k==5?1:faces[k];person(p,turnTo(hero-p),role);
  }
 }
 for(int i=0;i<3;i++)companion(i);
 for(int i=0;i<threatCount;i++){
  bool scripted=Road::s.step==Road::SORTIE&&Road::pact.battle==1;
  if(scripted&&i!=2)continue;
  if(dist(hero,lair[i])>36)continue;
  bool isShade=shade(i);
  V col=isShade?glint[1]:amber;V mid=portal(i)+Y*(i>=originalSites?1.64f:2.02f),side=isShade?Z:X;
  bool lit=active(i),warning=nextTime(i)>=0&&left(i)<4&&!lit;
  float intensity=lit?.83f:warning?.64f:.116f;
  // A wall rift reaches all the way to the black face; bright particles move out into the forest.
  if(i>=8){
   V seam={wallX-.29f,mid.y,lair[i].z};
   for(int k=0;k<7;k++){
    V a=seam+Y*((k-3)*.56f)+Z*(.22f*sinf(k*2.4f+i));
    V b=seam+Y*((k-2)*.56f)+Z*(.22f*sinf((k+1)*2.4f+i));
    streak(a,b,.035f+(warning?.035f:0),col*intensity);
   }
   if(warning||(lit&&w.seconds-emerged(i)<4.8f))
    for(int k=0;k<12;k++){
     float age=fmodf(t*.77f+k*.093f,1.f);
     V q=seam-X*(.12f+age*3.3f)+Z*(sinf(k*5.2f)*.65f)+Y*(cosf(k*2.3f)*1.1f);
     streak(q,q-X*.38f,.018f,col*(1-age));
    }
  }
  for(int k=0;k<3;k++)meridian(mid,side,Y,1.46f+.19f*k,.021,col*intensity,48,(k%2?1:-1)*t*.77,5+k);
  if(lit||warning)for(int j=0;j<22;j++){
   float a=j*2.41+t;V v=mid+side*(1.49*cosf(a))+Y*(1.52*sinf(a));
   streak(v,v+(!isShade?Z:-X)*(.62+.4*sinf(j*9+t)),.027,col);
  }
  if(!lit)continue;
  for(int j=0;j<2;j++){
   Foe*e=i==encounter?foes+j:nullptr;if(e&&e->hp<=0)continue;
   if(!e&&Stealth77::fraction(i,j)<=0)continue;
   V p=e?e->pos:Stealth77::point(i,j);
   float a=e?e->yaw:Stealth77::heading(i,j);
   float age=mx(0,w.seconds-emerged(i));
   if(age<1.2&&!(i>=8))p=p-Y*(2.6f*(1-fade(age/1.2)));
   if(dist(p,hero)<25)enemy(i,j,p,a,e);
  }
 }
 for(int k=0;k<16;k++){
  V p=floor(caches[k]);if(dist(p,hero)>21||w.seconds<w.regrow[k])continue;
  V color=k%4==0?glint[0]:k%4==1?amber:k%4==2?V{.037,1.34,3.385}:glint[1];
  for(int j=0;j<7;j++){
   V q=flat(j*2.4f);V mid=p+q*.19+Y*.13;
   taper(mid,mid+q*.127+Y*(.26+.164*sinf(j*2.49f)),.092,.087,.014,.006,k%4==1?1:33,color*.55,7);
  }
  meridian(p+Y*(.79+.05*cosf(t*2)),flat(yaw),Y,.142,.023,color,18,t,5);
 }
}
}
