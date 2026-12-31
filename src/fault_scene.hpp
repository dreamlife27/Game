// District 13-18. Each layer has its own skyline, lighting and physical landmarks.
void machinery(bool low){
 V light=low?V{2.99,.69,.081}:V{.37,1.73,3.21};
 sun=norm({-.4,.61,-.72});
 paving(-10,10,-14,16,16,23);
 for(int s:{-1,1}){
  box({s*10.f,5,1},{1,12,33},39,onyx);
  for(int k=0;k<7;k++){
   V q={s*9.34f,.31f,14.f-4.65f*k};
   box(q+Y*5,{1.21,10,1.49},1,slate,.16);
   for(float h:{.38f,2.7f,4.64f,7.5f,8.4f})box(q+Y*h,{1.43,.22,1.6},1,brass);
   for(int i=0;i<6;i++){
    V p=q-Z*2.32+Y*(.74+i*.36);
    tube(p-Z*2.48,p+Z*2.48,.14,.14,1,i%2?rust:brass,10);
   }
   rod(q+Y*5.7,q+Y*8.21-X*(s*3.16),.25,1,brass);
   box(q-X*(s*4.57)+Y*8.16,{9.3,.55,1.05},39,porphyry,.13);
   rod(q-Y*.12-X*(s*.62),q+Y*5.11-X*(s*.62),.045,33,light);
   for(float dx:{.8f,1.06f,3.27f,4.65f,5.95f})
    tube(q-X*(s*dx)+Y*8.69-Z*4.72,q-X*(s*dx)+Y*8.69,.15,.15,1,slate,10);
   if(k<6){
    V core=q-Z*2.325+Y*4.74-X*(s*.27);
    for(float r:{1.61f,1.49f,.43f})loop(core,Z,Y,r,.053,r==1.49f?33:1,r==1.49f?light:brass,36);
    for(int j=0;j<18;j++){
     V a=Z*cosf(j*TAU/18)+Y*sinf(j*TAU/18);
     rod(core+a*.41,core+a*1.57,.055,1,brass);
    }
    lampion(q-X*(s*4)+Y*7.72,1.7,light);
   }
   finish();
  }
  for(float k:{1.1f,1.37f,6.71f})box({k*s,.355,1},{.048,.03,28},1,brass,.002);
 }
 box({0,5,-13.71},{21,12,1.4},39,onyx);
 V core={0,4.38,-12.82};
 for(int j=0;j<7;j++)loop(core+Z*(j*.02),X,Y,2.36+.306*j,.076,j%3?1:33,j%3?brass:light,72,j==0?0:6);
 rune(core+Z*.2,X*1.84,Y*2,low?3:1,33,light,.07);
 if(low){
  // Pinboard, cable diagrams, archive reels and a copper writing desk.
  station({-4.6,.32,2.7},2,light);station({4.85,.32,-4.9},3,light);station({4.35,.32,4.8},1,mint);
  for(int i=0;i<42;i++){
   V p={R(-8.1,-3.4),R(1.3,5.8),-12.8f+.009f*i};
   box(p,{R(.39,.88),R(.65,.94),.012},36,ivory*R(.55,1.22),0);
   rune(p+Z*.012,X*.17,Y*.21,i,1,brass,.011);
   rod(p+Z*.51,core+Z*.7,.007,33,light*.37);
  }
  for(int i=0;i<7;i++){
   V p={-7.54f+i*.54f,1.22f,-11.96f};
   box(p-Y*.54,{.56,1.15,1.1},2,slate);
   for(int j=0;j<9;j++)box(p+Y*(j*.036),{.42,.033,.78},36,ivory,.003,R(-.17,.17));
  }
 }else{
  V p={-6.8,1.3,-9.34};
  box(p,{2.4,2,.57},39,onyx);
  for(int i=-5;i<=5;i++)box(p+Z*.32+Y*(i*.141),{2.2,.064,.13},1,brass);
  for(float x:{-1.14f,1.14f})box(p+X*x+Z*.33,{.047,1.96,.08},33,light);
  V hatch={7.37,.38,-3.2};
  for(float r:{.53f,.71f})loop(hatch,X,Z,r,.056,1,brass,28);
  rune(hatch+Y*.044,X*.31,Z*.38,1,33,amber*.36,.025);
 }
 finish();
}
void nightMarket(){
 sun=norm({.75,.31,-.96});
 paving(-12,12,-15,16,16,21);
 for(int s:{-1,1}){
  for(int j=0;j<4;j++){
   V p={s*10.85f,.21f,11.87f-j*6.9f};
   bazaar(p,s,j);
   pier(p+Z*2.9,5.2,.48,amber);finish();
  }
  for(int j=0;j<21;j++)spire({s*R(14,41),-.65,R(-28,24)},R(6,24),R(.76,2.4),j);
  tower({s*7.21f,0,-18},3.4,s==1?16:10.4,false);
 }
 for(int i=-3;i<=3;i++){
  V p={0,6.3,i*4.f};cord(p-X*11,p+X*11,1.76,24,true);
 }
 for(int j=0;j<21;j++)spire({R(-29,29),-1,R(-47,-25)},R(7,27),R(1,2),j);
 finish();
}
void passage(){
 sun=norm({-.57,.52,-.56});
 for(int j=0;j<10;j++){
  float z=14-j*11.f;
  paving(-9,9,z-11,z,10,6);
  for(int s:{-1,1}){
   V q={s*9.46f,0,z};
   box(q-Z*5.5+Y*8,{1,24,11.02},39,onyx);
   for(int i=0;i<6;i++){
    V p=q-Z*(i*1.82)-X*(s*.4);
    float h=R(6,22);
    box(p+Y*(h*.5),{.96,h,1.77},39,onyx);
    box(p+Y*(h*.5)-X*(s*.49),{.045,h*R(.3,.95),.03},33,mint*.65);
   }
   for(float dx:{1.16f,5.86f})box({dx*s,.36,z-5.5f},{.03,.029,11},33,mint*.27,.003);
   for(int k=0;k<32;k++){
    V p={s*R(2.36,8.6),R(.65,12),R(z-11,z)};float d=R(.023,.48);
    box(p,{d,d*1.265f,d},k%7?39:33,k%7?onyx:mint*.43,.009,R(0,2));
   }
  }
  finish();
 }
 for(float z:{-18.f,-53.f,-89.f}){
  for(int i=0;i<5;i++)loop({0,4.29f,z-i*.38f},X,Y,4.64+i*.19,.072,i==1?33:1,i==1?mint:brass,64,i%2?0:4);
 }
 box({0,5,-95.3},{32,18,1},34,white);finish();
}
void ruins(){
 sun=norm({-.69,.56,-.73});
 paving(-10,10,-15,16,15,23);
 for(int s:{-1,1}){
  for(int i=0;i<6;i++){
   V q={s*11.76f,.06f,13-i*5.39f};
   int stories=2+(i*3+(s==1))%4;
   for(int j=0;j<stories;j++){
    V p=q+Y*(j*3.48)+X*(s*j*j*.18);
    box(p,{5.38,.37,5.23},0,dark,.12);
    for(float z:{-2.38f,2.38f,0.f}){
     V v=p+Z*z-X*(s*2.34);
     rod(v,v+Y*3.6+X*(s*j*.29),.215,0,slate);
    }
    for(int k:{-1,1}){
     V v=p-X*(s*1.92)+Z*(k*1.21);
     box(v+Y*.82,{.6,1.41,2.26},0,slate);
     box(v+Y*3.12,{.64,.67,2.28},0,dark);
     if((i+k+j)%4)box(v+Y*2.16+X*(s*.16),{.12,1.53,1.98},33,amber*R(.16,.68));
     for(float dz:{-.73f,-.35f,.05f,.46f,.78f})rod(v+Z*dz+Y*1.4,v+Z*dz+Y*3,.05,1,slate);
    }
   }
   for(int j=0;j<23;j++){
    float d=R(.075,.84);
    V p=q-X*(s*R(2,8.46))+Y*R(3.92,17.6)+Z*R(-3,3);
    rock(p,{d,d*1.31f,d},dark,6,3,0);
   }
   finish();
  }
  for(int i=0;i<22;i++)spire({R(-33,33),-.76,s*R(18,46)},R(7,32),R(.94,2.35),i);
  V p={s*7.54f,1.23,3.9};
  box(p,{1.55,.12,2.1},2,rust);
  for(int j:{-1,1})for(int k:{-1,1}){
   V v=p+X*(j*.59)+Z*(k*.76);
   rod(v-Y,v,.074,2,rust);tube(v+Y*.07,v+Y*.34,.075,.129,1,brass,16);
  }
  lampion(p+Y*1.65,1.03,amber);finish();
 }
 for(int i=0;i<97;i++){
  V p={R(-8,8),.36,R(-12,12)};
  box(p,{R(.09,.42),.009,R(.18,.36)},36,ivory*R(.28,1),0,R(-3,3));
 }
 finish();
}
void normPillar(V p,float r,float h,V lean,V glow){
 V v=p+Y*h+lean;
 tube(p,v,r,r*.63,39,porphyry,7);tube(v,v+Y*r*2.35+lean*.12,r*.63,.013,33,glow*.46,7);
 for(int j=0;j<6;j++){
  V a=flat(j*TAU/6);
  rod(p+a*r,v+a*r*.63,.016+(.01*r),33,glow*R(.25,.94));
 }
}
void normWood(){
 sun=norm({.4,.41,-.75});
 quad({-85,.301,-85},{-85,.301,85},{85,.301,85},{85,.301,-85},35,slate,1,Y);
 V eyeAt={0,.34,-6.25};
 for(int i=0;i<260;i++){
  float q=TAU*i*.618f;
  V dir=flat(q);float r=R(9.92,36);
  V p=eyeAt+dir*r;
  if(fabsf(p.x)<10&&p.z> -12.9)continue;
  normPillar(p,R(.25,1.48),R(3.7,17.4),-dir*R(.85,4.47),i%3?lilac:amber);
  if(i%18==0)finish();
 }
 for(int i=0;i<31;i++){
  V dir=flat(i*TAU/31);
  if(dir.z>.65)continue;
  normPillar(eyeAt+dir*4.68,.46,R(3.3,9.36),-dir*2.27,amber);
 }
 for(int i=0;i<11;i++)loop(eyeAt,X,Z,1.68f+.32*i,.024,i%3?1:33,i%3?brass:lilac,64,6);
 finish();
}
void faultScene(){
 switch(zone){
 case 13:case 14:machinery(zone==14);break;
 case 15:nightMarket();break;
 case 16:passage();break;
 case 17:ruins();break;
 case 18:normWood();break;
 }
}
