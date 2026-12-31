#define main old_main
#include "main.cpp"
#undef main
int main(){
 testing=true;
 using namespace Road;
 u8 keys[512]={}; keys[225]=1;
 for(int d=0;d<3;d++)for(int r=0;r<3;r++){
  difficulty=d;jump=3;shortcut=true;reset();decide(r);
  enter(GRID,true);pact.voice=1;pact.votes[0]=pact.votes[1]=1;
  int frames=0;
  for(int n=0;n<3;n++){
   for(int k=0;k<1800&&dxz(hero,focus())>1.75;k++){
    V v=focus()-hero;
    keys[4]=v.x<-.15; keys[7]=v.x>.15;keys[26]=v.z<-.15;keys[22]=v.z>.15;
    if(hero.z-planeAt(n)>.4&&hero.z-planeAt(n)<1.3&&pact.cooldown==0)keyDown(21);
    update(1.f/50,keys);frames++;
   }
   keyDown(8);
   printf("d=%d r=%d n=%d picks=%d fails=%d frames=%d\n",d,r,n,pact.picks,pact.attempts,frames);
   expect(pact.picks==n+1,"relay accessible with live movement");
  }
  expect(s.step==FILEZERO,"file reached");
 }
}
