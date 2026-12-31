void faultActors(){
 using District::mint;
 auto actor=[](V p,int id){person(p,turnTo(hero-p),id);};
 if(zone==13){
  actor(operatorPos,1);actor(workerPos,2);
  for(float k:{-1.f,1.f}){
   V p={k*6,.323,-2.4f+k*3.64f};
   person(p,k*.66f,4);
  }
  for(int j=0;j<3;j++){
   V p={0,1.17,-1.f+5.1f*j};
   V b=p+Y*(1.46+.4*sinf(elapsed*1.62+j));
   streak(b-X*8.8,b+X*8.8,.009,mint*.4);
  }
 }else if(zone==14){
  actor(desk,4);
  if(s.step==HUNT)for(int i=0;i<=LAUNCH;i++){
   if(!activeNode(i)||(i==LAUNCH&&evidence()<5))continue;
   circle(stationAt(i)+Y*.055,.96,.017,i==ASK?mint:amber*.47,48);
  }
 }else if(zone==15){
  actor(jack,1);
  int before=nv;actor(shade,2);
  for(int i=before;i<nv;i++){auto&v=verts[i];v.c=v.c*.054;v.mat=39;}
  for(int i=0;i<2;i++)streak(shade+Y*(1.53f+.21f*i)-X*.28,shade+Y*(1.53f+.21f*i)+X*.28,.007,mint*.37);
 }else if(zone==16){
  for(int i=0;i<21;i++){
   float z=hero.z-6-i*3.86;
   if(z< -93)continue;
   for(int k:{-1,1}){
    V p={k*(3.2f+1.12f*sinf(.84*i+elapsed)),.4f,z};
    streak(p,p+Y*(.47+.28*cosf(i+elapsed)),.016,mint);
   }
  }
  for(int i=0;i<6;i++)meridian(focus()+Y*4.02,X,Y,3.6+i*.132,.021,i%2?mint:amber,64,elapsed*.26*(i%2?1:-1),7);
 }else if(zone==17){
  for(int i=0;i<3;i++){
   if(data.burns>>i&1)continue;
   float t=storm(i);V p=breach[i];
   bool hot=t>2.52&&t<4.54;
   V c=hot?V{3.8,.11,.039}:V{.132,.479,.556};
   circle(p,1.43,.029,c,64);
   circle(p,.1f+1.31f*lim(t/2.52f),.017,c,64);
   if(hot)for(int j=0;j<25;j++){
    V b=p+flat(j*2.4f)*1.38;
    streak(b,b+Y*(.13+.117*sinf(j+t*2.41)),.018,c);
   }
  }
  if(s.step==IMAGE){
   int before=nv;actor(echoPos,6);
   for(int i=before;i<nv;i++){
    auto &v=verts[i];float y=v.p.y;
    v.p.x+=.031*sinf(28*y+elapsed*2);
    v.mat=33;v.c=mint*(.13f+.094f*cosf(y*33.f-elapsed*1.41));
   }
  }
  if(data.crystal!=1){
   V p=amberPos+Y*(1.69+.13*sinf(elapsed*1.46));
   for(int i:{-1,1})tube(p,p+Y*(.72*i),.294,.002,33,amber,6);
   for(int i=0;i<3;i++)meridian(p,flat(elapsed*.68+i),Y,.77+i*.083,.016,amber,52,i+elapsed*.68,8);
  }
  if(data.reflection==2)for(int i=0;i<12;i++){
   V p=mix(echoPos,door,i/12.f)+Y*.063;
   circle(p,.119,.016,mint,16);
  }
 }else if(zone==18){
  V p=ringPos+Y*3.04;
  for(int i=0;i<8;i++)meridian(p,flat(elapsed*.09+i*.126),Y,1.72+i*.18,.054,i%2?amber:District::lilac,74,elapsed*(i%2?1:-1)*.23,9);
  oval(p,{1.65,1.65,1.65},33,{.0001,.0002,.001},X,30,14);
  for(int j=0;j<7;j++)circle(ringPos+Y*.076,.2+fmodf(elapsed+j*.59f,4.f),.011,amber*.6,52);
 }
}
