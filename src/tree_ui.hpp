// Native 1280 x 720 design plane. Screen coordinates stay shared by art and hit testing.
float ox(){return (w-1280)/2;}
float oy(){return (h-720)/2;}
const V schoolsInk[]={{.42,.95,.87},{.36,.76,1},{1,.62,.23},{.78,.59,1}};
void fiber(float x,float y,float u,float v,float r,V color,float alpha=1){
 float d=sqrtf(sq(u-x)+sq(v-y));if(d<.001)return;
 float a=(v-y)*r/d,b=(x-u)*r/d;
 auto pt=[&](float p,float q){points[np++]={p,q,0,0,-1,color,alpha};};
 pt(x-a,y-b);pt(x+a,y+b);pt(u+a,v+b);pt(x-a,y-b);pt(u+a,v+b);pt(u-a,v-b);
}
void circ(float x,float y,float r,float weight,V c,float a,float start=0,float end=TAU){
 int n=int(mn(110,mx(10,(end-start)*r*.3f)));
 for(int i=0;i<n;i++){
  float u=lerp(start,end,float(i)/n),v=lerp(start,end,(i+1.f)/n);
  fiber(x+cosf(u)*r,y+sinf(u)*r,x+cosf(v)*r,y+sinf(v)*r,weight,c,a);
 }
}
void brand(float x,float y,float r,int id,V c){
 int i=id%20,school=id/20;
 auto bar=[&](float a,float b,float u,float v){fiber(x+r*a,y+r*b,x+r*u,y+r*v,r*.068,c);};
 auto mark=[&](float a,float b,float s){diamond(x+a*r,y+b*r,r*s,c);};
 auto arc=[&](float a,float b,float s,float u=0,float v=TAU){circ(x+a*r,y+b*r,s*r,r*.06,c,1,u,v);};
 for(int z:{-1,1}){
  float s=z;
  switch(i){
   case 0:bar(0,-.88,.74*s,-.59);bar(.74*s,-.59,.57*s,.36);bar(.57*s,.36,0,.94);bar(0,.56,s*.41,-.22);break;
   case 1:bar(0,.77,.67*s,-.13);bar(.67*s,-.13,.64*s,-.81);bar(.64*s,-.81,0,-.22);bar(s*.21,.83,s*.83,.12);break;
   case 2:bar(.59*s,-.67,.26*s,-.02);bar(.26*s,-.02,.63*s,.68);bar(.63*s,.68,0,.38);mark(.73*s,0,.16);break;
   case 3:arc(0,0,.87,s<0?.2f:PI+.2,s<0?PI-.2f:TAU-.2f);bar(0,-.68,.38*s,0);bar(.38*s,0,0,.67);break;
   case 4:bar(0,-.93,s*.38,.11);bar(s*.38,.11,0,.73);bar(.47*s,-.36,.84*s,.11);bar(.84*s,.11,.46*s,.66);break;
   case 5:bar(.94*s,0,0,-.56);bar(.94*s,0,0,.56);mark(.58*s,-.64,.105);break;
   case 6:bar(-.84,s*.71,.15,s*.36);bar(.15,s*.36,.85,0);bar(-.77,s*.29,-.24,s*.10);break;
   case 7:bar(s*.17,-.76,s*.76,-.34);bar(.76*s,-.34,.69*s,.42);bar(.69*s,.42,0,.88);bar(.42*s,-.23,.24*s,.32);break;
   case 8:bar(.83*s,.06,.54*s,-.59);bar(.83*s,.06,.57*s,.59);mark(.86*s,.04,.14);bar(.38*s,.18,.29*s,.75);break;
   case 9:bar(0,-.91,.51*s,-.04);bar(.51*s,-.04,.19*s,.11);bar(.19*s,.11,0,.93);mark(.74*s,.32,.18);break;
   case 10:bar(.7*s,-.57,.56*s,.42);bar(.56*s,.42,0,.87);bar(.61*s,-.22,.18*s,-.06);bar(.69*s,-.56,.12*s,-.77);break;
   case 11:arc(.25*s,.05,.56);mark(.82*s,.04,.16);break;
   case 12:bar(0,.78,.49*s,.78);bar(.68*s,-.44,.38*s,.24);bar(.68*s,-.44,.93*s,.24);bar(.93*s,.24,.38*s,.24);break;
   case 13:bar(.84*s,.63,0,.26);bar(.84*s,.63,.84*s,-.52);bar(.84*s,-.52,0,-.78);bar(.44*s,.04,0,-.21);break;
   case 14:bar(s*.13,-.85,.49*s,-.32);bar(.49*s,-.32,.16*s,.34);bar(.16*s,.34,.36*s,.9);arc(0,0,.81,s<0?2.56:-.58,s<0?3.72:.58);break;
   case 15:arc(0,0,.77,s<0?1.92:-1.18,s<0?4.32:1.18);bar(s*.56,.05,0,-.31);bar(s*.56,.05,0,.41);break;
   case 16:mark(.57*s,-.41,.28);bar(.57*s,-.41,0,.54);bar(.57*s,-.41,0,-.77);break;
   case 17:bar(-.72,-.66*s,.6,-.66*s);bar(-.46,-.64*s,.47,.64*s);mark(0,-.41*s,.15);break;
   case 18:bar(.75*s,.25,.32*s,-.65);bar(.75*s,.25,0,.88);bar(.46*s,.16,0,-.48);mark(.74*s,-.56,.13);break;
   case 19:bar(.79*s,-.63,0,0);bar(.79*s,.63,0,0);bar(.79*s,-.63,.67*s,.0);bar(.79*s,.63,.67*s,.0);mark(0,.7*s,.2);break;
  }
 }
 if(i==5)arc(0,0,.29);
 else if(i==12)bar(-.85,-.49,.85,-.49);
 if(i==12||i==2||i==8||i==10||i==16||i==0)bar(0,-.81,0,.65);
 if(i!=6&&i!=10&&i!=1&&i!=12)mark(0,0,.13);
 if(school==1)arc(.0,-.08,1.03,3.72,5.72);
 if(school==2){mark(.0,-1.07,.14);mark(0,1.07,.14);}
 if(school==3)for(int k:{-1,1}){mark(k*.93,k*.74,.13);bar(k*.65,k*.57,k*.93,k*.74);}
}
void stone(float x,float y,float r,int id,int state,bool focused){
 V tint=folio.mode==1?V{.40,.93,.81}:folio.mode==2?accent:schoolsInk[tree.tab],c=state==2?tint:state==1?V{.98,.795,.49}:V{.53,.63,.67};
 float u=r*1.43;
 rect(x-u,y-u,2*u,2*u,c,1,-20-state);
 if(focused){
  circ(x,y,r+6,1.12,ivory,.96);
  for(int j=0;j<4;j++){
   float t=j*PI*.5+.3*tree.time;
   circ(x,y,r+10,1,accent,1,t,t+.86);
   diamond(x+(r+10)*cosf(t),y+(r+10)*sinf(t),3.2,accent);
  }
 }
 brand(x,y,r*.61,id,focused?ivory:c);
 if(state==2){diamond(x+r*.70,y+r*.69,6.6,ink);diamond(x+r*.70,y+r*.69,4.5,tint);}
}
void locationOf(int i,float&x,float&y){
 const int a[]={112,67,217,177,315},b[]={43,132,51,144,102};
 x=ox()+422+(i/5%2?1:-1)*a[i%5];y=oy()+370+(i/10?1:-1)*b[i%5];
}
int indexTree(float x,float y){
 if(y>=oy()+69&&y<oy()+128)for(int i=0;i<4;i++)if(fabsf(x-ox()-(136+190*i))<90)return 20+i;
 if(x>=ox()+879&&x<ox()+1208&&y>=oy()+519&&y<oy()+573)return 24;
 if(x>ox()+1140&&y>oy()+634&&y<oy()+711)return 25;
 for(int i=0;i<20;i++){float a,b;locationOf(i,a,b);if(sqrtf(sq(x-a)+sq(y-b))<40)return i;}
 return -1;
}
void treePoint(int x,int y,bool click){
 int a,b;SDL_GetWindowSize(win,&a,&b);if(!a||!b)return;
 int i=indexTree(x*w/a,y*h/b);tree.over=i;if(i<0)return;
 if(i<20&&click){if(tree.focus!=i)tree.note[0]=0;tree.focus=i;}
 else if(click){if(i<24)treeTab(i-20);else if(i==24)learn();else toggleTree();}
}
void constellation(){
 int t=tree.tab,id=t*20+tree.focus;
 float x=ox(),y=oy(),cx=x+422,cy=y+370;V tint=schoolsInk[t],paper={.927,.879,.74};
 rect(0,0,w,h,tint,1,-15);
 char b[224];headings(x+49,y+44,"VERAXIS     /     KARA DUVAR");
 text(x+422,y+51,"BECERİLER",35,ivory,0,1,3);
 snprintf(b,sizeof(b),"SV %d     /     %d BP      %d GXP      %d YP",g.level,g.bp,g.gxp,t?g.yp[t-1]:story.path<0?0:g.yp[route()]);
 text(x+1220,y+46,b,17,ivory,2,2);
 rect(x+47,y+65,1175,1,paper,.47);
 for(int i=0;i<4;i++){
  float z=x+136+190*i;
  if(i==t||i+20==tree.over)rect(z-92,y+69,184,48,schoolsInk[i],.116);
  if(i==t)rect(z-92,y+115,184,2,schoolsInk[i]);
  text(z-73,y+99,bindKey[i==3?0:i],13,accent,2,0,0,i==3?0:1);
  if(i==3)text(z-73,y+99,"4",13,accent,2);
  text(z-49,y+100,schools[i],18,i==t?ivory:muted,2);
  snprintf(b,sizeof(b),"%d/20",counted(i));text(z+76,y+99,b,12,i==t?tint:muted,2,2);
 }
 for(int i=0;i<3;i++)circ(cx,cy,110+69*i,.54,tint,.175);
 for(int i=0;i<80;i++){float a=TAU*i/80;float r=i%5?112:118;fiber(cx+106*cosf(a),cy+106*sinf(a),cx+r*cosf(a),cy+r*sinf(a),.75,tint,.44);}
 for(int j=0;j<4;j++){
  float a=j%2?1:-1,k=j/2?1:-1;int group=j+4*t;
  float tx=cx+a*217,ty=cy+k*202;
  const char *s=limbs[group];float l=length(s,2,16,1.35)*.5f;
  rect(tx-l-17,ty-19,34+2*l,27,ink,.74);
  text(tx,ty,s,16,j==tree.focus/5?accent:paper,2,1,1.35);
  for(float sign:{-1.f,1.f})diamond(tx+(l+17)*sign,ty-6,3.5,accent);
 }
 for(int i=0;i<20;i++){
  int k=i%5;float a,b;locationOf(i,a,b);
  for(int n=0;n<(k==4&&i+t*20!=HK5?2:1);n++){
   float p=cx,q=cy;if(k>=2)locationOf(i-2+n,p,q);bool lit=has(t*20+i);
   V col=lit?tint:!barrier(t*20+i)?accent:muted;
   fiber(p,q,a,b,2.7,ink,.62);fiber(p,q,a,b,lit?1.65:1,col,.9);
   diamond((a+p)*.5,(b+q)*.5,3.6,col);
  }
 }
 rect(cx-87,cy-87,174,174,tint,1,-22);
 for(int k=0;k<4;k++)circ(cx,cy,66,1.05,paper,.86,k*PI*.5+.06,k*PI*.5+1.5);
 brand(cx,cy,41,t*20+(t==0?5:t==1?4:t==2?19:16),tint);
 for(int i=0;i<20;i++){
  float u,v;locationOf(i,u,v);int z=t*20+i;
  if(tree.over==i&&i!=tree.focus)circ(u,v,i%5==4?39:33,.9,ivory,1);
  stone(u,v,i%5==4?33:27,z,has(z)?2:barrier(z)?0:1,i==tree.focus);
 }
 rect(x+834,y+92,391,505,ink,.865);
 rect(x+834,y+92,391,2,tint,.72);rect(x+834,y+596,391,1,paper,.5);
 const Rune& s=sigils[id];
 snprintf(b,sizeof(b),"%s-%d     /     %s",codes[id/5],1+id%5,limbs[id/5]);
 text(x+1029,y+127,b,14,tint,2,1,1.4);
 stone(x+1029,y+201,46,id,has(id)?2:barrier(id)?0:1,true);
 float fs=mn(32,333*30/length(s.name,0,30,0));
 text(x+1029,y+295,s.name,fs,ivory,0,1);
 if(costBP(id))snprintf(b,sizeof(b),"%d BP",costBP(id));
 else if(!costG(id))snprintf(b,sizeof(b),"%d YP",costY(id));
 else if(!costY(id))snprintf(b,sizeof(b),"%d GXP",costG(id));
 else snprintf(b,sizeof(b),"%d GXP   +   %d YP",costG(id),costY(id));
 text(x+1029,y+325,b,17,accent,2,1);
 rect(x+865,y+343,329,1,muted,.35);wrap(x+867,y+374,s.desc,16,327,ivory);
 const char*why=barrier(id);const char *hint=why?why:"Öğrenilebilir";
 if(tree.note[0]&&!has(id))hint=tree.note;
 if(why&&needs(id)&&access(id)&&!has(id)&&!strchr(why,'.')){snprintf(b,sizeof(b),"Ön koşul    /    %s",why);hint=b;}
 wrap(x+867,y+485,hint,15,329,has(id)?tint:accent);
 rect(x+876,y+520,307,49,why?V{.105,.177,.195}:tree.over==24?ivory:accent,1);
 text(x+1029,y+551,has(id)?"ÖĞRENİLDİ":why?"KİLİTLİ":"ENTER    /    ÖĞREN",16,why?muted:ink,2,1,1.45);
 if(t>0){
  for(int i=0;i<4;i++){
   text(x+56+i*194,y+618,bindKey[i],15,accent,2);
   text(x+78+i*194,y+618,kit[t-1][i].name,14,ivory,2);
  }
 }else text(cx,y+617,"Evrensel beceriler tüm yollarda geçerlidir.",16,ivory,1,1);
 rect(x+47,y+640,1175,1,paper,.49);
 text(x+50,y+681,"1 - 4   Yol      Tıkla / Oklar   Seç      Enter   Öğren",15,paper,2);
 text(x+685,y+681,"U   Karakter        O   Meslekler       BP / GXP / YP",14,muted,1,1);
 text(x+1220,y+681,"P / Esc    Geri",16,ivory,2,2);
}
