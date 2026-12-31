void lateActors(){
 using District::mint;
 if(zone!=19){
  if(npc()){
   int role=s.step==WING?2:s.step==VOTE?1:s.step==COGS?3:4;
   person(focus(),turnTo(hero-focus()),role);
   if(s.step==LETTERS)for(int k=0;k<3;k++){
    V a=desk+X*((k-1)*.43)+Y*(1.07+.06*cosf(elapsed*2+k))+Z*.62;
    box(a,{.36,.032,.24},33,pact.votes[k]?mint*.25:amber,.12);
   }
  }else for(int j=0;j<3;j++)meridian(focus()+Y*1.69,flat(elapsed*.64+j),Y,.49+.14*j,.022,pathGlow(),44,elapsed,6);
  circle(focus()+Y*.057,1.29,.025,amber*.61,64);
  return;
 }
 V pc=pathGlow();V heart={0,5.82,-14.37};
 for(int i=0;i<5;i++){
  float a=elapsed*(i%2?.27:-.34)+i*.76;
  meridian(heart,flat(a),Y,2.71+i*.273,.047,i%2?amber:pc,84,a,7);
 }
 oval(heart,{2.28,2.28,2.28},39,{.012,.012,.03},X,44,24);
 rune(heart+Z*2.32,X*.94,Y*1.47,route(),33,pc,.062);
 for(int i=0;i<3;i++){
  V q=relays[i]+Y*.073;
  V light=i<pact.picks?mint:i==pact.picks?amber:V{.13,.44,.67};
  circle(q,1.08,.036,light,48);
  q=q+Y*(1.03+.12*sinf(elapsed*2+i));
  for(int n=0;n<3;n++)meridian(q,flat(elapsed+n),Y,.36+.112*n,.022,light,32,elapsed,6);
  if(i<pact.picks){streak(q,heart,.037,mint);continue;}
  if(route()==2&&pact.power>0)continue;
  float mid=slit(i),z=planeAt(i);V red={3.8,.071,.041};
  for(int d:{-1,1}){
   float gap=lim(mid+d*width(),-9.f,9.f);
   V a={gap,.379,z},b={9.f*d,.379f,z};
   rod(a,a+Y*2.24,.053,33,mint);
   for(int n=0;n<5;n++)rod(a+Y*(n*.37),b+Y*(n*.37),.018,33,red);
   for(int n=0;n<24;n++){V t=mix(a,b,n/24.f);
    rod(t-Z*.12,t+Z*.16,.022,33,red*.62);}
  }
 }
 if(pact.power>0)for(int j=0;j<3;j++)meridian(hero+Y*1.13,flat(elapsed*3+j*1.05),Y,1.21,.024,pc,36,elapsed,6);
}
