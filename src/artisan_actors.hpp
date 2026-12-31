namespace Artisan {
V tint(int i){
 static const V colors[]={{.84,.53,.27},{.12,1.17,.97},{.80,.20,.095},{.25,.74,1.32},{1.4,.93,.24},{.70,.27,1.26}};
 return colors[(i+recipes[i].rank*2)%6];
}
void attachments(const Rig::Pose& b){
 V side=b.j[Rig::Chest].world.x,front=b.j[Rig::Chest].world.z,chest=b.pt(Rig::Chest),head=b.pt(Rig::Head);
 auto gleam=[&](int slot){int i=wornRecipe(slot);return i<0?V{0,0,0}:tint(i)*(1.05f+.3f*(s.worn[slot]%3));};
 auto gem=[&](V p,V c,float r){oval(p,{r,r*1.4f,r*.55f},33,c,side,9,6);};
 if(wornRecipe(2)>=0){V c=gleam(2),p=head+Y*.085f;
  meridian(p,side,front,.155,.015,c*.5f,30,0,3);
  for(int j=-2;j<=2;j++){V q=p+side*(j*.058f)+front*(.13f-.009f*j*j);box(q,{.045,.052,.03},39,c*.6f,.008);if(j==0)gem(q+front*.026,c,.033);}
  if(recipes[wornRecipe(2)].rank>=3){V a=head+front*.143-Y*.03f;oriented(a,side*.144,Y*.038,front*.025,39,iron,.015);streak(a-side*.12+front*.027,a+side*.12+front*.027,.014,c*1.5f);}
 }
 for(int k:{-1,1}){
  int arm=k<0?Rig::LShoulder:Rig::RShoulder,leg=k<0?Rig::LHip:Rig::RHip;
  V wrist=b.pt(arm+2),hand=b.pt(arm+3),elbow=b.pt(arm+1),knee=b.pt(leg+1),ankle=b.pt(leg+2),toe=b.pt(leg+3);
  if(wornRecipe(3)>=0){V c=gleam(3);tube(mix(wrist,elbow,.16f),mix(wrist,elbow,.43f),.088,.112,39,c*.64f,12);gem(mix(wrist,elbow,.29f)+front*.102,c,.03);}
  if(wornRecipe(4)>=0){V c=gleam(4);oriented(knee+front*.074,side*.104,Y*.117,front*.052,39,c*.55f,.028);rune(knee+front*.131,side*.043,Y*.062,k>0?1:2,33,c,.007);}
  if(wornRecipe(5)>=0){V c=gleam(5);tube(ankle-Y*.038,ankle+Y*.19,.095,.088,38,c*.43f,11);tube(ankle+Y*.09,ankle+Y*.132,.103,.102,39,c*.8f,11);oval(toe+Y*.015,{.087,.041,.08},39,c*.43f,side,9,4);}
  int r=k<0?6:7;
  if(wornRecipe(r)>=0){V c=gleam(r),f=b.pt(k<0?Rig::LFinger:Rig::RFinger);V pos=mix(hand,f,.65f)+front*.022;V dir=norm(f-hand);tube(pos,pos+dir*.024,.023,.023,39,c*.85f,10);gem(pos+side*(k*.023),c*1.5f,.019);}
 }
 if(wornRecipe(8)>=0){V c=gleam(8);V a=chest+Y*.14+front*.166,p=chest-Y*.16+front*.258;for(int k:{-1,1})tube(a+side*(k*.13),p,.013,.012,39,c*.68f,8);gem(p,c,.062);rune(p+front*.038,side*.039,Y*.05,1,33,c*1.6f,.008);}
 if(wornRecipe(9)>=0){V c=gleam(9),p=b.pt(Rig::Pelvis)+front*.235;oriented(p,side*.14,Y*.064,front*.044,39,c*.53f,.015);gem(p+front*.05,c,.055);}
 if(wornRecipe(10)>=0){V c=gleam(10),p=b.pt(Rig::Pelvis)+side*.224+front*.13;rod(p+Y*.12,p,.012,39,gold);gem(p,c,.052);}
 if(wornRecipe(11)>=0){V c=gleam(11),p=b.pt(Rig::LElbow)*.3f+b.pt(Rig::LWrist)*.7f-side*.09f;
  box(p,{.068,.145,.10},39,iron,.015);for(int k=0;k<3;k++)streak(p+Y*((k-1)*.04f)-side*.04,p+Y*((k-1)*.04f)-side*.04+front*.084,.009,c*1.4f);}
 if(Relic::equippedRelic(4)){V c=Relic::legacy[4].color;for(int k:{-1,1}){V a=chest+side*(k*.24f)+Y*.035f;for(int j=0;j<3;j++){V q=a+side*(k*(.10f+.035f*j))+Y*(.15f+.05f*j);tube(a+Y*(j*.03f),q,.045,.009,39,gold,8);streak(q,q+Y*.04,.014,c);}rune(chest+side*(k*.16f)+front*.27f+Y*.04f,side*.07,Y*.10f,1,33,c,.012);}}
 if(Relic::equippedRelic(5)){V c=Relic::legacy[5].color;for(int k:{-1,1}){V a=head+side*(k*.14f)+front*.115f;V q=a+Y*.14f+side*(k*.06f);tube(a,q,.035,.009,39,iron,8);oval(q,{.027,.04,.026},33,c,X,8,5);streak(a,head+front*.17f-Y*.025f,.011,c);}}
 if(Relic::equippedRelic(6)){int slot=s.worn[6]==code(Relic::legacy[6].recipe,2)?6:7;V p=b.pt(slot==6?Rig::LFinger:Rig::RFinger)+front*.026f;meridian(p,side,Y,.056f,.008f,Relic::legacy[6].color,24,elapsed*2,4);}
 if(Relic::equippedRelic(7)){V p=b.pt(Rig::LElbow)*.3f+b.pt(Rig::LWrist)*.7f-side*.115f,c=Relic::legacy[7].color;oval(p,{.079,.07,.07},33,c,side,10,6);for(int j:{-1,1})tube(p+Y*(j*.04f),p+Y*(j*.18f)-side*.035f,.034,.014,39,iron,8);meridian(p,Y,front,.11f,.015,c,28,elapsed*1.6f,4);}
 if(wornRecipe(1)>=0&&Kit::coat()==Kit::bag.wear[1]){V c=gleam(1);for(int j:{-1,1})rune(chest+front*.253+side*(j*.16)-Y*.035,side*.047,Y*.075,wornRecipe(1)%3,33,c,.009);}
}
void drawNodes(){
 ensureNodes();
 static const V cols[]={{.7,.53,.13},{.65,.35,.17},{1.1,.45,.1},{.27,.46,.65},{.85,.85,.51},{.13,1.9,2.6},{.36,1.56,.53}};
 for(int i=0;i<nodes;i++)if(ready(i)&&dxz(hero,nodePos[i])<24){
  V p=nodePos[i],c=cols[nodeType[i]-4];int m=nodeType[i];
  if(m==4||m==10){for(int j=0;j<5;j++){V q=p+flat(j*TAU/5)*.18f;rod(q,q+Y*(.36+.06*j),.024,30,c*.55f);oval(q+Y*(.37+.06*j),{.062,.09,.05},m==10?33:30,c,X,8,5);}}
  else if(m==5){oriented(p+Y*.14,X*.33,Y*.12,Z*.25,38,c*.7f,.032);for(float v:{-.16f,.16f})tube(p+X*v-Z*.26+Y*.17,p+X*v+Z*.25+Y*.17,.019,.019,39,gold,8);}
  else {for(int j=0;j<4;j++){V q=p+flat(j*2.4f)*.18f;float height=.22f+.13f*(j%3);oval(q+Y*height*.45f,{.12f+.025f*j,height*.65f,.13f},m==9?33:39,c*(.68f+j*.13f),X,7,4);tube(q+Y*.08f,q+Y*height,.085,.016,39,c,6);}}
  meridian(p+Y*.055,X,Z,.49,.012,c*.50f,24,elapsed*.18f,4);
  for(int k=0;k<4;k++){float t=fmodf(elapsed*.55f+k*.25f,1.f);V a=p+flat(k*2.4f)*.27f+Y*(.18+.65*t);streak(a,a+Y*.06,.012,c*(1-t));}
 }
}
}
