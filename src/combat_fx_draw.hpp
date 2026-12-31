namespace CombatFX {
void draw(){
 for(auto &v:p)if(v.life>0){float a=lim(v.life/v.total);float r=v.scale*(.35f+a*.65f);V col=v.col*(.22f+1.24f*a);
  if(v.kind==3){float s=v.scale*(2.8f+(1-a)*4.5f);oval(v.pos,{s,s*.72f,s},2,v.col*(.3f+.45f*a),X,6,4);}
  else if(v.kind==4)box(v.pos,{r*2.2f,r*1.3f,r*1.6f},2,v.col*.9f,.002,elapsed*7);
  else if(v.kind==5)oriented(v.pos,flat(elapsed*16)*.042f,Y*.017f,flat(elapsed*16+PI*.5f)*.017f,39,gold,.004f);
  else if(v.kind==2)box(v.pos,{r*2,r*2,r*2},33,col,.002,elapsed*6);
  else if(v.kind==1){V side=flat(elapsed*2+v.pos.x);rune(v.pos,side*r*2,Y*r*2,1,33,col,r*.4f);}
  else streak(v.pos,v.pos-norm(v.vel)*(.06f+r*3),r,col);
 }
 for(auto &v:b)if(v.life>0){float a=lim(v.life/v.total);V d=v.to-v.from;
  // Two fading trails, with moving light at the head, are visibly different from melee.
  if(v.kind==0){streak(v.from,v.to,v.width*a,v.col*(.6f+1.1f*a));streak(v.from,v.to,v.width*.43f*a,V{3.5,3.1,2.4}*a);}
  else{V prev=v.from;for(int j=1;j<=12;j++){float t=j/12.f;V q=mix(v.from,v.to,t)+Y*(sinf(t*PI)*.2f+sinf(t*24+elapsed*16)*.09f)*sinf(t*PI);streak(prev,q,v.width*a,v.col*a*1.6f);prev=q;}}
  V pulse=v.from+d*lim((1-a)*2.3f);oval(pulse,{v.width*1.7f,v.width*1.7f,v.width*1.7f},33,v.col*1.5f,X,8,4);
 }
 for(auto &v:w)if(v.life>0){float a=lim(v.life/v.total),r=mx(.15f,v.radius*(1-a));V col=v.col*(.18f+a);
  if(v.kind==2){for(int i=0;i<12;i++){V q=v.p+flat(i*TAU/12)*r;box(q+Y*.09,{.12,.18,.12},33,col,.006,elapsed);}}
  else {circle(v.p+Y*.02,r,.032f+.08f*a,col,quality==0?26:48);circle(v.p+Y*.06,mx(.08f,r-.21f),.023f,col*.7f,quality==0?24:40);}
  if(v.kind==1)for(int i=0;i<6;i++){V f=flat(i*TAU/6+elapsed*.4);V q=v.p+f*r;rune(q+Y*.36,cross(Y,f)*.18,Y*.26,i%3,33,col,.022);}
 }
}
}
