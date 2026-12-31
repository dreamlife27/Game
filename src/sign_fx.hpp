// Effects use the point of the first heavy impact, not a later aim direction.
void carvingFX(){
 using namespace Kit;
 if(burst<=0||!sign()||Kit::open||closeUp)return;
 V p=hero+Y*.093f;float t=lim(1-burst/.78f);
 float e=sinf(t*PI);V glow=signs[sign()].glow*(.36+.81*e);
 if(sign()==1||sign()==4){
  for(int j=0;j<3;j++){
   float h=fmodf(t+j/3.f,1.f);
   meridian(p+Y*(h*1.54),X,Z,(.59-.22*h)*e,.019,glow*(1-h),36,t*4+j,6);
  }
  for(int j=0;j<17;j++){
   V f=flat(j*2.4f+t*4);float h=fmodf(t+j*.224f,1.f);V a=p+f*(e*.51)+Y*(1.84*h);
   if(sign()==1)streak(a,a-Y*(.078*e),.014*e,glow);
   else Grove::spray(a,cross(f,Y)*(.068*e),Y*(.24*e)+f*.081,{.17,.92,.31});
  }
 }else if(sign()==2||sign()==3){
  for(int j=0;j<10;j++){
   V f=flat(j*TAU/10),s=cross(Y,f),a=p+f*(.69+.17*t);
   if(sign()==2)shard(a-Y*.22,Y*(1.26*e)+f*.23,s*(e*.187),f,glow);
   else{
    V q=a+f*(.61*.5);
    for(int i=1;i<6;i++){
     V next=a+f*(.31-.19*i)+s*(.11*sinf(j+.95*i))+Y*(e*.047*i);
     streak(q,next,.028*e,glow);q=next;
    }
   }
  }
 }else if(sign()==5){
  for(int j=-2;j<=2;j++){
   V a=p+Y*.98+flat(yaw)*(.105*j);
   V target=point+Y*1.1f;
   streak(mix(a,target,lim(t*2)),target,.017*e,glow);
  }
 }else{
  for(int i=0;i<3;i++)meridian(point+Y*(.19+i*.13),X,Z,.4+4.91*lim(t*1.4f-.18f*i),.046*e,glow,62,t*4,9);
 }
}
