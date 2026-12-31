// Grip and tip are evaluated by the same pose used for hands, F2 and trails.
void forge(const Rig::Pose &b){
 int w=Kit::weapon(),seal=Kit::sign();
 V h=b.pt(Rig::Grip),end=b.pt(Rig::Blade),shaft=norm(end-h),rear=b.pt(Rig::Mount);
 bool docked=b.j[Rig::Grip].parent==Rig::Mount;
 V face=b.j[Rig::Chest].world.z,right=b.j[Rig::Chest].world.x;
 V edge=docked&&(w==0||w==2)?norm(cross(shaft,right)):norm(cross(shaft,face));if(len(edge)<.7)edge=right;
 V normal=norm(cross(shaft,edge));
 V c=(seal?Kit::signs[seal].glow:pathGlow())*(docked?.38f:Kit::burst>0?1.82f:.74f);
 V metal=w==1?V{1.54,.97,.72}:w==2?V{.42,.83,1.19}:V{1.15,1.51,1.64};
 int variant=Artisan::wornRecipe(0);bool crafted=variant>=0&&w==Kit::bag.wear[0];
 V craftedColor=crafted?Artisan::tint(variant):c;
 if(crafted){metal=mix(metal,craftedColor,.48f);c=mix(c,craftedColor*1.6f,.65f);}
 V down=b.j[Rig::Chest].world.world(Rig::sheathed(w));
 int relic=variant>=0&&crafted&&Relic::legendary(variant,Artisan::s.worn[0]%3)?Relic::relicFor(variant):-1;
 if(relic>=0&&relic<4){V glow=Relic::legacy[relic].color;metal=mix(metal,glow*.42f,.43f);c=glow;
  if(relic==0){V p=h+shaft*.15f;for(int j:{-1,1}){V a=p+edge*(j*.18f);tube(p,a,.044,.023,39,gold,10);tube(a,a+shaft*.13f+edge*(j*.052f),.022,.007,39,metal,8);streak(a,a+shaft*.13f,.014,glow);}
   if(!docked)for(int k=0;k<5;k++){V a=mix(p,end,k/5.f),b=mix(p,end,(k+1)/5.f);streak(a+normal*.039+edge*((k%2?1:-1)*.035f),b+normal*.039+edge*((k%2?-1:1)*.035f),.012,glow);}
  }else if(relic==1){V p=h+shaft*.095f;oval(p+normal*.045,{.038,.058,.045},33,glow,edge,10,6);for(int k:{-1,1})tube(p,p+edge*(k*.115f)-shaft*.075f,.025,.006,39,iron,9);if(!docked)for(int k=0;k<4;k++){V a=mix(p,end,.12f+k*.18f);streak(a+edge*.03,a+edge*.09+shaft*.044f,.012,glow);}}
  else if(relic==2){V p=h+shaft*.46f;for(int j=0;j<3;j++){V a=p+shaft*((j-1)*.18f);meridian(a,normal,edge,.136f,.025f,glow*.7f,30,elapsed*.9f+j,4);for(int k:{-1,1})tube(a+edge*(k*.14f)-shaft*.074f,a+edge*(k*.14f)+shaft*.074f,.022,.022,39,gold,8);}V core=h+shaft*.21f+normal*.13f;oval(core,{.07,.07,.07},33,glow,X,10,6);}
  else{V core=end-shaft*.21f;for(int k=0;k<3;k++){V radial=normal*cosf(k*TAU/3+elapsed*.4f)+edge*sinf(k*TAU/3+elapsed*.4f);V a=core+radial*.31f;tube(core-shaft*.25f,a,.03,.012,39,gold,9);oval(a,{.073,.073,.09},33,glow,edge,10,6);streak(a,a+shaft*.18f,.016,glow);}meridian(core,edge,normal,.33f,.015f,glow,24,elapsed*.8f,4);}
 }
 if(crafted)for(int k=0;k<2;k++){int m=Relic::activeWeapon(k);if(m<0)continue;V a=h+shaft*(.02f+k*.083f)+normal*.061f;oval(a,{.031,.034,.034},33,Relic::sigil[m].color,edge,10,6);rune(a+normal*.025,shaft*.035,edge*.033,m%3,33,Relic::sigil[m].color,.008);}
 float L=Kit::arms[w].size;
 if(Kit::ranged(w)){
  V glow=w==4?V{.09,2.9,1.8}:w==5?V{3.5,.95,.14}:pathGlow()*1.2f;
  if(crafted)glow=mix(glow,craftedColor*2.2f,.72f);
  if(relic>=0&&relic<4)glow=Relic::legacy[relic].color;
  if(w==6){
   tube(h-shaft*.39,h+shaft*.98,.041,.034,38,leather,10);
   for(int k=-2;k<7;k++){V q=h+shaft*(k*.16f);tube(q,q+shaft*.055,.053,.053,39,gold,10);}
   V core=end-shaft*.21;for(int k=0;k<3;k++){
    V r=normal*cosf(k*TAU/3)+edge*sinf(k*TAU/3);
    tube(core-shaft*.28+r*.055,core+r*.23,.027,.017,39,gold,8);
    tube(core+r*.23,core+shaft*.15+r*.07,.017,.011,39,gold,8);}
   oval(core,{.12,.12,.12},33,glow,X,12,7);
   meridian(core,edge,normal,.24,.023,glow,30,elapsed*1.1f,4);
   return;
  }
  float L=w==4?.54f:1.04f;
  oriented(h+shaft*(L*.36f),edge*.086f,normal*.088f,shaft*(L*.39f),39,metal*.58f,.024);
  tube(h-shaft*.05,end,.045,.041,39,iron,12);
  tube(end-shaft*.095,end,.072,.072,39,gold,12);
  tube(end-shaft*.027,end+shaft*.012,.044,.036,33,glow,12);
  for(int k:{-1,1}){
   V side=h+edge*(k*.092f)+shaft*.11;
   streak(side,side+shaft*(L*.68f),.021,glow);
   rune(side+shaft*(L*.30f),shaft*.10,normal*.062,k>0?1:2,33,glow,.014);}
  oriented(h-normal*.11f,shaft*.075f,normal*.13f,edge*.06f,38,leather,.02);
  if(w==5){tube(h-shaft*.38,h,.045,.055,39,metal,10);oriented(h-shaft*.36,shaft*.047,normal*.135,edge*.073,39,iron,.025);
   for(int k=0;k<4;k++){V q=h+shaft*(.30f+.14f*k);tube(q,q+shaft*.05,.102,.102,39,gold,10);}
   oriented(h+shaft*.40-normal*.14,edge*.073,normal*.13,shaft*.12,39,iron,.025);}
  return;
 }
 if(!Kit::open||Kit::tab!=0){
  if(w==0||w==2){
   V across=norm(cross(down,right));
   auto seam=[&](float u){return rear+down*(.137f+(L-.137f)*u)+across*(w?.014f:.076f)*u*u;};
   for(int j=0;j<12;j++){
    V a=seam(j/12.f),d=seam((j+1)/12.f);
    taper(a,d,.053-.0014*j,.027,.053-.0014*(j+1),.027,j==0||j==11?39:38,j==0||j==11?metal:leather*1.3,12,across);
    tube(a+right*.036,d+right*.036,.005,.005,1,gold,6);
    if(j%3==1)taper(a,mix(a,d,.32f),.057-.0014*j,.031,.057-.0014*j,.031,1,gold,12,across);
   }
   V emblem=seam(.24)+right*.041;
   rune(emblem,across*.035,down*.061,seal%3,33,c,.006);
  }else for(float t:{.23f,.72f}){
   V q=rear+down*t;tube(q,q+down*.095,.068,.068,38,leather,12);
   tube(q,q+down*.017,.071,.071,1,gold,12);
  }
 }
 V pommel=h-shaft*(w==3?.42f:.178f);
 tube(pommel,h+shaft*(w==1?.845:w==3?1.31:.15),w==1?.032:.022,.029,38,leather*1.19,12);
 tube(pommel-shaft*.055,pommel,.019,.046,39,metal,12);
 for(int i=0;i<10;i++){
  V a=h+shaft*(i*.029f-.145f);
  tube(a,a+shaft*.01,.031,.031,i%3?38:1,i%3?leather*2:gold,10);
 }
 if(w==1){
  tube(end-shaft*.26,end,.047,.062,39,metal,12);
  for(int s:{-1,1}){
   V a=end-shaft*.16f+edge*(s*.033f),z=a+edge*(s*.228f);
   for(int k=-6;k<6;k++){
    auto line=[&](float t){return z+shaft*(.241f*t)-edge*(s*t*t*.064f);};
    V l=line(k/6.f),r=line((k+1)/6.f);
    tri(a+normal*.047,l,r,39,metal,2);tri(a-normal*.047,r,l,39,metal,2);
    tube(l,r,.009,.009,33,c,6);
   }
   for(float t:{-.241f,.241f})tri(a-normal*.047,a+normal*.047,z+shaft*t-edge*(s*.064f),39,metal,2);
  }
  return;
 }
 V start=h+shaft*(w==3?1.29:.142);
 if(w!=3){
  for(int s:{-1,1}){
   V q=start+edge*(s*(w==2?.055:.081));
   tube(start,q,.032,.017,1,gold,10);
   tube(q,q+shaft*.044,.019,.006,39,metal,8);
  }
 }else{
  for(int i=0;i<5;i++)tube(start-shaft*(i*.048),start-shaft*(i*.048+.023),.039,.039,i==0?33:1,i==0?c:gold,10);
 }
 tube(start-shaft*.037,start,.044,.053,39,metal,12);
 if(docked&&w!=3)return;
 auto curve=[&](float u){return mix(start,end,u)+edge*(.071f*u*u*(w==0));};
 auto width=[&](float u){return (w==3?.078f:w==2?.044f:.052f)*mx(.015f,1-.24f*u-sq(mx(0,(u-.68f)*3.125f)));};
 for(int i=0;i<14;i++){
  float t=i/14.f,u=(i+1)/14.f;V a=curve(t),z=curve(u);
  for(int j:{-1,1})for(int k:{-1,1}){
   V p=a+edge*(j*width(t)),q=z+edge*(j*width(u));
   V m=a+normal*(k*width(t)*.33f),n=z+normal*(k*width(u)*.33f);
   quad(p,q,n,m,39,metal*(j>0?.75:1.48),3);
   if(j==1)tube(m,n,.005,.005,33,c,5);
   if(i==0||j==-1)tube(p,q,.004,.004,1,gold,5);
  }
 }
}
