// Socketed ornaments of the Wall: broken astrolabe, facet crown and orbiting blades.
void meridian(V center,V x,V y,float r,float width,V color,int n=64,float h=0,int gap=0){
 auto d=[&](int i){float a=TAU*i/n+h;return x*cosf(a)+y*sinf(a);};
 for(int i=0;i<n;i++)if(!gap||i%gap!=0){
  V a=d(i),b=d(i+1);
  quad(center+a*r,center+b*r,center+b*(r+width),center+a*(r+width),33,color);
 }
}
void shard(V base,V d,V w,V front,V tint){
 V a=base+d*.27-w,b=base+d*.27+w,c=base+d;
 V edge=base+d*.39+front*(len(w)*.76);
 tri(base,a,edge,39,{1.32,1.22,1.2},4);
 tri(base,b,edge,1,gold,3);
 tri(c,edge,a,39,{1.81,1.63,1.36},4);
 tri(c,edge,b,39,{.84,.73,.92},4);
 tri(c,a,b,1,rust,4);
 streak(edge,c,.009,tint);
}
void regalia(Rig::Pose& b,V x,V f){
 V h=b.pt(Rig::Head),core=b.pt(Rig::Chest),c=phaseColor[story.phase];
 V halo=h-f*.276;float t=elapsed*.42;
 meridian(halo,x,Y,.479,.012,c,72,t,6);
 meridian(halo,x,Y,.382,.006,c*.67,72,-t);
 for(int i=0;i<16;i++){
  float a=i*TAU/16.f+t;
  V d=x*cosf(a)+Y*sinf(a),s=x*sinf(a)-Y*cosf(a);
  oriented(halo+d*.431,s*.073,d*.021,f*.017,1,gold,.004);
  if(i%2==0)shard(halo+d*.475,d*(i%4==0?.162:.097),s*.047,f,c);
 }
 for(int i=-2;i<=2;i++){
  V base=h+Y*.063+x*(i*.056)+f*(.14-.022*i*i);
  shard(base,Y*(.25-.043*abs(i))+x*(i*.05),x*.035,f,c);
 }
 for(int k:{-1,1}){
  V shoulder=b.pt(k>0?Rig::RShoulder:Rig::LShoulder);
  for(int j=0;j<4;j++){
   V q=shoulder+x*(k*(.057+.111*j))-f*.205-Y*(.006+.109*j);
   float open=sin(elapsed*1.65+j*.47)*.046f;
   V dir=Y*(.538-.121*j+open)+x*(k*(.236+.119*j))+f*(.16-open);
   V u=norm(cross(dir,f));
   shard(q,dir,u*(.103-.009*j),f,c);
   streak(q,q+dir*.92,.012,c);
  }
  for(int j=0;j<8;j++){
   V a=core+x*(k*(.17+.059*j))-Y*(.17+.051*j)-f*.16;
   V dir=Y*(-.61+.034*j)+x*(k*(.29+.07*sinf(elapsed*2+j)))+f*(.09*cosf(j+elapsed));
   shard(a,dir,x*.046,f,c*.43);
  }
 }
 V palm=b.pt(Rig::LHand)+Y*.126f;
 oval(palm,{.055,.092,.055},33,c*1.4,X,12,6);
 meridian(palm,x,Y,.108,.008,c,32,-t*3,8);
 meridian(palm,x*cosf(3*t)+f*sinf(3*t),Y,.135,.006,c);
 rune(core+f*.273-Y*.044,x*.078,Y*.119,story.phase,33,c,.009);
}
V level(V p){p.y=mx(.031f,floorY(p)+.05f);return p;}
void zoneMark(V p,float r,V c,float clock){
 p=level(p);circle(p,r-.043,.048,c);
 circle(p+Y*.007f,r*lim(clock)-.022,.033,c*.87);
 for(int k=0;k<12;k++){
  V d=flat(k*TAU/12+elapsed*.49),a=p+d*r;
  streak(a,a-d*.16+Y*.041,.026,c);
 }
}
void omens(Foe &e){
 V c=phaseColor[story.phase],center=level(e.pos),red={4,.052,.019};
 circle(center,.82,.038,c);
 meridian(center+Y*.026,X,Z,1.04,.045,c*.86,48,elapsed*.56,4);
 if(fight.seal){
  for(int j=0;j<3;j++){
   V q=links[j]+Y*.06;
   bool live=j==fight.rune;
   V t=live?V{5.86,2.23,.11}:V{.063,.23,.48};
   float a=elapsed*.94;
   zoneMark(q,1.08,t,.82);
   q=q+Y*(1.24+.11f*sinf(elapsed*2+j));
   V side=flat(yaw);
   meridian(q,side,Y,.53,.024,t,48,a,8);
   rune(q,side*.36,Y*.42,j,33,t,.025);
   if(live)for(int i=0;i<9;i++){
    V f=flat(i*TAU/9+a);
    V base=links[j]+f*.68+Y*.049;
    streak(base,base+Y*(1.1+sin(elapsed*2+i)*.6),.011,t);
   }
  }
  for(int j=0;j<5;j++)meridian(center+Y*(.44f+.61*j),X,Z,1.18,.038,c*.67,48,elapsed+j*.23,6);
  for(int j=0;j<6;j++){
   V p=center+flat(j*TAU/6+elapsed*.34)*1.21;
   streak(p,p+Y*3.48,.015,c*.66);
  }
 }
 if(fight.pattern==1){
  if(fight.clock>.65)zoneMark(fight.now,1.54,red,(fight.clock-.65)/.73);
  zoneMark(fight.past,1.88,c,fight.clock/1.38);
  V p=level(fight.past);
  for(int k=0;k<3;k++)meridian(p+Y*(.13+k*.46),X,Z,.41,.024,c*.74,36,elapsed,6);
 }
 if(fight.pattern==2)zoneMark(fight.now,1.57,red,fight.clock/fight.limit);
 if(fight.pattern==3)zoneMark(center,1.72,c,fight.clock/fight.limit);
 if(fight.pattern==4){
  for(int i=0;i<16;i++){
   float k=fight.clock/fight.limit;
   V d=flat(i*TAU/16+elapsed*.67);
   V p=center+d*(1+4*k)+Y*(2.8+.5*cosf(i*1.1+elapsed*3));
   streak(p,center+Y*2.38,.024,c*1.4f);
  }
  meridian(center+Y*2.18,flat(yaw),Y,1.41,.045,c,56,-elapsed,7);
  zoneMark(hero,1.27,red,fight.clock/fight.limit);
 }
 if(fight.shock>0){
  float r=ringRadius();V p=fight.center;p.y=.099;
  for(int j=0;j<3;j++)circle(p+Y*(.164*j),r-.07*j,.114-j*.018,c,112);
  for(int j=0;j<46;j++){
   V a=p+flat(TAU*j/46)*r;
   streak(a,a+Y*(.41+.22f*sinf(j*5.31)),.025,c);
  }
 }
 if(fight.blast>0||fight.echo>0){
  float u=mx(fight.blast,fight.echo)/.46f;
  V p=level(fight.last);
  for(int k=0;k<16;k++){
   V d=flat(k*2.4)*1.37;
   streak(p+d*(1-u),p+d+Y*(u*(1.21+.74*sinf(k))),.05*u,c*1.6);
  }
  circle(p,1.98*(1-u),.112*u,c);
 }
}
void aura(){
 V c=pathGlow(),p=level(hero);
 if(plus.morph>0){
  for(int j=0;j<13;j++){
   float a=elapsed*2+j*TAU/13;V d=flat(a);
   V q=p+d*(.54+.18*sinf(4*a))+Y*(.3+.8*(1+cosf(a+elapsed*3)));
   streak(q,q+d*.11+Y*.52,.025,c);rune(q,flat(a+PI*.5f)*.064,Y*.115,j,33,c,.012);
  }
 }
 if(skill.armor>0||skill.shield>0){
  for(int i=0;i<3;i++){
   float k=i*2.08+elapsed*.79;
   V d=flat(k),v=flat(k+PI*.5f);
   meridian(hero+Y*.967+d*.524,v,Y,.314,.022,c,20,k,5);
   rune(hero+Y*.967+d*.529,v*.154,Y*.21,i,33,c,.013);
  }
 }
 if(marked())for(auto &e:foes)if(e.hp>0){
  V a=e.pos+Y*(boss()?2.46:1.32);
  meridian(a,flat(yaw),Y,.41,.019,c,32,-elapsed,8);
 }
 if(route()==2)for(int i=0;i<2;i++){
  bool on=i<g.terminals||(skill.relay>0&&(skill.device==i||plus.drones==2));
  V r=zone==3?hero+Y*2.41f+X*(i?1.36:-1.36):relays[i],tone=on?c:V{.35,.183,.62};
  meridian(r,flat(yaw),Y,.31,.027,tone,24,elapsed,6);
  rune(r,flat(yaw)*.21,Y*.21,1,33,tone,.013);
  if(skill.beam>0&&on)streak(r,skill.destination+Y*1.51,.071,c*2);
 }
 if(skill.burst>0){
  float t=skill.burst;int k=skill.fx;
  if(k==2)for(int i=0;i<19;i++){
   V d=flat(i*TAU/19+elapsed*.21);
   V a=p+d*(1+7*(1-t));streak(a,a+Y*(2.16*t)+d*.5,.079*t,c);
  }
  if(route()==1||k==4){
   V q=p+Y*(1.94f+.5f*t);rune(q,flat(yaw)*.376,Y*.41,skill.sequence,33,c,.025);
  }
  if(k==1&&route()!=0)for(int i=0;i<5;i++)
   circle(level(skill.destination)+Y*(.31f+i*.393f),.56+t,.044,c);
 }
}
