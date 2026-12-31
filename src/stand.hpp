void drawTrees(Mat vp,bool shadow){
 using namespace Grove;
 struct Instance{float x,y,z,r;};
 Instance items[20][96];int n[20]={};
 Tech33::Frustum fr(vp);
 int where=loc("stands[0]");
 uni("standPass",1);
 auto flush=[&](int id){
  auto m=groveModels[id];glUniform4fv(where,n[id],&items[id][0].x);
  Tech33::perf.instances+=n[id];++Tech33::perf.instanceDraws;
  glDrawArraysInstanced(TRI,m.first,m.size,n[id]);n[id]=0;
 };
 for(int i=0;i<count;i++){
  auto& o=objects[i];if(o.type>1)continue;
  V delta=o.p-eye;float d=dot(delta,delta);
  if(d>sq(shadow?51.f:ex.fields?108.f:lookout?148.f:quality==0?65.f:88.f))continue;
  V centre=o.p+Y*(o.h*.5f);
  if(!fr.contains(centre,o.type==0?18.f:4.f))continue;
  int id=o.type?16+i%4:((o.p.z< -63?0:o.p.z>69?1:2+i%2)+(i%3==1?4:0)+(d>sq(quality?29:22)?8:0));
  items[id][n[id]++]={o.p.x,o.p.y,o.p.z,o.type?o.r:o.h/13.2f};
  if(n[id]==96)flush(id);
 }
 for(int i=0;i<20;i++)if(n[i])flush(i);
 uni("standPass",0);
}
