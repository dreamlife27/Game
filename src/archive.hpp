// Static shell. Rings, shutters and the core are drawn in the actor pass.
void vault(){
 sun=norm({.42,.73,-.62});paving(-10,10,-14,17,15,24);
 V cold={.086,.72,1.42};
 for(int d:{-1,1}){
  for(int i=0;i<8;i++){
   V p={d*9.45f,.28f,i*4.45f-14.f};
   pier(p,12.7,.47,cold);
   for(int n=0;n<7;n++){
    V q=p+X*(d*R(2.6,18))+Z*R(-2,2);float ht=R(5,29);
    box(q+Y*(ht*.5-4),{1.32,ht+11,1.57},39,onyx,.12f);
    for(int j=0;j<13;j++){
     V pos=q-X*(d*.697f)+Y*(ht*.5f+.77*j);
     box(pos,{.028,.026,R(.09,1.2)},33,(j==4?amber:cold)*R(.12,1.25));
    }
   }
   for(int j=0;j<3;j++){
    V v=p-X*(d*(j*.37f+.51f));
    rod(v+Y*.054,v+Y*.054+Z*4.46,.023,j?1:33,j?brass:cold);
   }
   finish();
  }
 }
 for(int i=0;i<3;i++){
  V p={i==2?0:i?4.74f:-4.74f,.361f,i==2?-9.1f:i?-1.58f:5.17f};
  for(float r:{.57f,.74f,.89f,1.37f})loop(p,X,Z,r,.024,1,brass);
  for(int side:{-1,1}){
   V q={side*9.07f,.35f,8-i*6.91f};rod(q,q+Y*5,.171,1,brass);
   for(int j=0;j<7;j++)box(q+Y*(.19+j*.36)+X*(side*-.14),{.26,.112,.29},33,cold);
  }
 }
 V disk={0,5.82,-15.5};
 for(int i=0;i<7;i++)loop(disk+Z*(i*.22),X,Y,4.3+i*.362,i%2?.06:.12,i%2?33:1,i%2?cold*.7:brass,96);
 for(int i=0;i<68;i++){
  V v=X*cosf(TAU*i/68)+Y*sinf(TAU*i/68);
  rod(disk+v*6.47,disk+v*(i%4==0?9.91:7.13),i%4?.047:.135,1,brass);
  if(i%4==0)rod(disk+v*7.63+Z*.141,disk+v*9.8+Z*.141,.072,33,amber);
 }
 finish();
}
