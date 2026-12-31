// One mask per resolved swing. A sweep may hit both foes but pays only once.
namespace Chain105 {
 int hits[2]={},best=0;
 float left=0;
 void clear(){hits[0]=hits[1]=best=0;left=0;}
 void tick(float dt){
  if(left>0&&(left-=dt)<=0)clear();
 }
 void resolve(unsigned mask){
  if(!mask){clear();return;}
  best=0;
  for(int i=0;i<2;i++){
   hits[i]=(mask&(1u<<i))?hits[i]%3+1:0;
   best=std::max(best,hits[i]);
  }
  left=1.25f;
  if(best==3)stamina=mn(100,stamina+8);
 }
}
void clearSequence105(){
 InputBuf102::clear();
 Chain105::clear();
}
