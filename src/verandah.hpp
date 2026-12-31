// A carpenter's screen fixed to the outer wall, oriented by the door sill.
// No calls to the world generator's random stream. The navigation layout is unchanged.
void screenHouse(V a,V f,V x,V tone){
 V brass={1.58,1.27,.82},paint={.77,1.43,1.52},oak={1.66,1.33,.84};
 auto board=[&](V p,float w,float h,float d,int m,V c){
  oriented(p,x*(w*.5),Y*(h*.5),f*(d*.5),m,c,.012);
 };
 V sill=a+Y*.101;
 // Three worn treads, single bronze toe cap.
 for(int i=0;i<3;i++){
  V q=sill+f*(.128+.177*i)+Y*(.074-.032*i);
  board(q,1.51f-.083*i,.067,.18,Tech28::Steel,Tech28::gun);
  board(q+f*.089,1.49f-.083*i,.024,.013,54,brass*.67);
 }
 V e=a+Y*2.092;
 board(e+Y*.098+f*.564,2.117,.13,.25,Tech28::Steel,Tech28::shell);
 for(int j:{-1,1}){
  V foot=a+x*(j*.59)+f*.145;
  board(foot+Y*1.08,.144,2.15,.19,Tech28::Ceramic,Tech28::shell);
  for(float h:{.172f,.37f,1.65f,1.82f,2.05f}){
   board(foot+Y*h,.172,.063,.214,54,brass);
   oval(foot+Y*h+f*.104,{.026,.026,.024},54,brass*1.34,x,8,4);
  }
  // Forward bracket, curved down at the tip to hold the lamp.
  V q=e+x*(j*.854);
  tube(q-f*.12,q+f*.537,.037,.029,54,brass,9);
  V prev=q-f*.065-Y*.304;
  for(int i=1;i<=7;i++){
   float t=float(i)/7;
   V z=q+f*(.53*t-.056)-Y*(.31*sq(1-t));
   tube(prev,z,.017,.016,54,brass,6);prev=z;
  }
  V l=q+f*.519;
  tube(l,l-Y*.18,.014,.014,54,brass);
  lampion(l-Y*.381,.92,{4.48,1.51,.242});
  // Half-shutter with hand-cut teeth and one small amber pane.
  V v=a+x*(j*1.278)-f*.189+Y*1.255;
  V u=norm(x+f*(-.508*j)),z=norm(f+x*(.508*j));
  oriented(v,u*.266,Y*.395,z*.052,Tech28::Steel,Tech28::gun,.02);
  oriented(v+z*.061,u*.212,Y*.321,z*.012,Tech28::Display,Tech28::cyan*.48f,.004);
  for(int i=-2;i<=2;i++)oriented(v+z*.09+u*(.107*i),u*.016,Y*.343,z*.027,Tech28::Steel,Tech28::gun);
  for(int i=-1;i<=1;i++)oriented(v+z*.114+Y*(.235*i),u*.257,Y*.018,z*.021,54,brass);
  oriented(v+Y*.396+z*.051,u*.319,Y*.043,z*.145,2,paint,.014);
  oriented(v-Y*.381+z*.091,u*.304,Y*.041,z*.18,2,oak,.017);
  V trough=v-Y*1.056+z*.116;
  for(int i=0;i<4;i++)oriented(trough+Y*(.082*i),u*.36,Y*.038,z*.163,2,i==3?paint:oak,.009);
  for(float i:{-.24f,.24f})oriented(trough+Y*.127+u*i+z*.173,u*.031,Y*.19,z*.023,54,brass);
  for(int i=0;i<6;i++){
   V stalk=trough+u*(i*.095f-.251f)+Y*.257;
   V tip=stalk+Y*(.17+.21*sq(sinf(i*2.37+a.z)))+u*(.176*cosf(i*4.9+a.x));
   tube(stalk,tip,.009,.003,2,oak,4);
   for(int k:{-1,1}){
    V q=mix(stalk,tip,.47f);
    tri(q,tip+z*.024,tip+u*(k*.083f)+z*.081-Y*.089,30,k==j?V{.254,.192,.058}:V{.09,.155,.094});
   }
  }
 }
 // Deep eaves. Individual planks, dowel heads and dull gilt edging.
 for(int i=-6;i<=6;i++){
  float w=.164f;
  V middle=e+f*.198+x*(w*i)+Y*(.145-.014*abs(i));
  oriented(middle,x*(w*.497),Y*.038+f*.0125,f*.465-Y*.118,Tech28::Steel,Tech28::shell,.012);
  board(middle+f*.656-Y*.161,w*.95,.162,.08,Tech28::Ceramic,Tech28::shell);
  V nail=middle+f*.714-Y*.161;
  oval(nail,{.021,.022,.016},54,brass,x,7,4);
  if(i%2==0)oriented(nail+f*.018,(x+Y)*.033,(x-Y)*.033,f*.006,54,brass,.002);
 }
 for(int s:{-1,1}){
  V outer=e+x*(1.12*s)+f*.86-Y*.108;
  tube(e+f*.86+Y*.006,outer,.021,.027,54,brass,7);
  V q=outer+x*(s*.12)+Y*.125;
  tube(outer,q,.032,.012,54,brass,7);
  for(int k=0;k<4;k++){
    V b=q-Y*.085-x*(.049*k*s),d=b-Y*(.38+.29*sinf(.81*k))+x*(.08*s);
    quad(b,b+x*.045,d+x*.028,d,k==1?43:52,k==1?brass:white,2.1,f);
  }
 }
}
