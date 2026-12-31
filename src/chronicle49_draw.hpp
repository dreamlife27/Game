namespace Chronicle49Draw {
const V green49={.12f,2.1f,1.66f},orange49={2.1f,.67f,.24f},base49={.09f,.17f,.20f};
void trace(V p,int n,bool active,bool memory=false){
 // Ground-mounted datacase, with three distinct engraved identifiers.
 V c=memory?orange49:green49;
 box(p+Y*.17f,{.25f,.17f,.23f},31,base49,.025f);
 box(p+Y*.36f,{.21f,.04f,.19f},1,iron,.01f);
 box(p+Y*.408f,{.16f,.007f,.13f},33,c*(active?.8f:.15f),.003f);
 for(int k=0;k<n+1;k++)box(p+V{-.10f+k*.095f,.421f,0},{.022f,.006f,.082f},1,black,.002f);
 if(active){
  V q=p+Y*(.89f+.04f*sinf(elapsed*2.2f));
  meridian(q,flat(elapsed*.4f),Y,.185f,.015f,c,36,elapsed,5);
  circle(p+Y*.024f,.48f,.022f,c*.43f,36);
 }
}
void draw(){
 using namespace Chronicle49;
 if(!enabled())return;
 int q=localArea();
 if(q>=0){
  int step=s.steps[q];
  if(q==0){trace(sites[0][0],0,step==0||step==3);if(step==4&&s.choices[0]==1)trace(sites[0][0]+X*.58f+Z*.30f,2,false);if(step==1)trace(sites[0][1],1,true);if(step==2)trace(sites[0][2],2,true);}
  if(q==1){
   // Kai's actual dispatch broker, not a second copy of Kai.
   person(sites[1][0]+X*.37f,turnTo(hero-sites[1][0]),2);
   trace(sites[1][0]-X*.45f,0,step==0||step==3);
   if(step==4){for(int i=0;i<(s.choices[1]==1?3:1);i++)box(sites[1][0]+V{-.5f,.33f,-.74f-i*.55f},{.29f,.33f,.26f},31,s.choices[1]==1?base49:iron,.025f);}
   if(step==1)trace(sites[1][1],1,true);if(step==2)trace(sites[1][2],2,true);
  }
  if(q==2){
   if(step==1)trace(sites[2][1],1,true);if(step==2)trace(sites[2][2],2,true);
  }
 }
 // Later Vapora encounter retains a visible shipment footprint from the earlier choice.
 if(zone==15&&s.choices[1]){for(int i=0;i<(s.choices[1]==1?3:1);i++){V p={-6.8f,.323f,5.5f+i*.76f};box(p+Y*.32f,{.36f,.32f,.31f},31,base49,.02f);box(p+Y*.66f,{.26f,.018f,.21f},33,s.choices[1]==1?green49*.42f:orange49*.42f,.003f);}}
 if(memoryAvailable()&&!projection())trace(terminal,2,true,true);
 if(projection()){
  // Abstract reconstruction, not a recording of a documented event.
  for(int i=0;i<3;i++){
   V p=memAt[i];trace(p,i,i+1==s.memory,true);
   if(i+1<=s.memory){
    for(int n=0;n<3;n++)meridian(p+Y*(.87f+n*.4f),flat(elapsed*.24f+n),Y,.52f+n*.10f,.014f,orange49*.76f,36,elapsed*.4f,5);
   }
  }
  for(int i=0;i<12;i++){
   float t=fmodf(elapsed*.16f+i*.083f,1.f);
   V p=mix(V{0,.38f,5.2f},memAt[s.memory-1]+Y*.24f,t);
   oval(p+Y*.04f,{.028f,.028f,.028f},33,orange49,X,6,4);
  }
 }
}
}
