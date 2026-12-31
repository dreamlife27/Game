namespace Wardrobe29 {
using Tech29::shell;using Tech28::block;using Tech28::strip;
void jointModule(V p,Rig::Frame f,float w,float h,V c,V accent){
 shell(p,f.x,f.y,f.z,w,h,.022f,c);
 strip(p+f.z*.027f-f.x*(w*.26f),p+f.z*.027f+f.x*(w*.26f),.0034f,accent*.52f);
}
void outfit(Rig::Pose& b,int role,int suit,V mark,bool detail){
 bool main=role==6,guard=role==5||role==7;
 auto chest=b.j[Rig::Chest].world;V p=b.pt(Rig::Chest),x=chest.x,y=chest.y,f=chest.z;
 V c=main?Tech29::graphite:guard?V{.65,.65,.72}:Tech29::offwhite*.73f;
 V a=guard?Tech29::red:main?mark:Tech29::teal;
 if(main||guard){
  // Chest protection anchored to chest, with pelvic clearance for bending.
  for(int s:{-1,1}){
   V q=p+x*(s*.109f)+y*.052f+f*.218f;
   V n=norm(f+x*(s*.19f)),r=norm(cross(y,n));
   shell(q,r,y,n,.208f,.205f,.037f,c);
   shell(q-y*.13f,r,y,n,.168f,.080f,.020f,c*.85f);
   block(q+n*.045f+y*.047f,r,y,n,.112f,.034f,.012f,Tech28::Vent,Tech29::graphite,.005f);
   if(s==1)Tech29::inset(q+n*.051f-y*.033f,r,y,n,.082f,.036f,a);
  }
  // Asymmetric shoulder shell articulated on shoulder and upper arm.
  for(int s:{-1,1}){
   int id=s<0?Rig::LShoulder:Rig::RShoulder;
   V q=b.pt(id),e=b.pt(id+1);
   V longAxis=norm(q-e),front=norm(b.j[id].world.z-longAxis*dot(b.j[id].world.z,longAxis));
   if(dot(front,f)<0)front=-front;
   V right=norm(cross(longAxis,front));
   if(dot(right,x)<0)right=-right;
   V v=q-longAxis*.058f+front*.084f;
   shell(v,right,longAxis,front,s<0?.225f:.175f,.23f,.034f,c*(s<0?1.02f:.85f));
   if(s<0)Tech29::inset(v+front*.042f,right,longAxis,front,.101f,.041f,a);
   // Shin guard follows a different joint, rather than stretching through the knee.
   int knee=s<0?Rig::LKnee:Rig::RKnee;
   V k=b.pt(knee),ankle=b.pt(knee+1),d=norm(k-ankle);
   V sf=norm(f-d*dot(f,d)),sx=norm(cross(d,sf));
   shell(mix(k,ankle,.48f)+sf*.093f,sx,d,sf,.122f,.246f,.025f,c*.84f);
   strip(mix(k,ankle,.28f)+sf*.124f,mix(k,ankle,.63f)+sf*.124f,.004f,a*.38f);
  }
  if(main){
   // External left forearm prosthetic brace: two actuator rails, pivot cuffs,
   // exposed flexible cabling. A cosmetic augmentation, does not replace hitbox/hand.
   V wrist=b.pt(Rig::LWrist),el=b.pt(Rig::LElbow),d=norm(el-wrist);
   V fr=norm(f-d*dot(f,d)),r=norm(cross(d,fr));
   V base=mix(wrist,el,.45f);
   for(int s:{-1,1}){
    V n=r*float(s);
    tube(mix(wrist,el,.10f)+n*.067f,mix(wrist,el,.85f)+n*.086f,.018f,.013f,Tech28::Steel,Tech29::offwhite,9);
    shell(base+n*.068f+fr*.047f,fr,d,n,.11f,.15f,.018f,Tech29::graphite);
   }
   Tech29::inset(base+fr*.098f,r,d,fr,.094f,.083f,mark);
   for(float t:{.12f,.84f})tube(mix(wrist,el,t)-d*.018f,mix(wrist,el,t)+d*.018f,.077f,.077f,Tech29::Armor,Tech29::graphite,12);
  }
 }else if(detail){
  // Professional apparel changes with persistent Living job, not momentary action.
  int job=Living::activeJob>=0?Living::activeJob:role==1?Living::TRADE:role==2?Living::CARRY:role==4?Living::HERB:role==0?Living::RITUAL:Living::WATCH;
  V accent=job==Living::HERB?V{.20f,1.43f,.58f}:job==Living::FORGE||job==Living::REPAIR?Tech28::warn:job==Living::WATCH?Tech29::violet:Tech29::teal;
  if(job==Living::RITUAL)return;
  if(job==Living::WATCH){
   shell(p+f*.224f,x,y,f,.29f,.25f,.024f,Tech29::graphite);
   Tech29::inset(p+f*.257f+y*.036f,x,y,f,.108f,.055f,accent);
  }else{
   for(int j=0;j<3;j++){
    V q=p+x*((j-1)*.095f)-y*.15f+f*.19f;
    block(q,x,y,f,.076f,.12f,.054f,job==Living::HERB?Tech29::SmartGlass:Tech29::Armor,c,.008f);
    if(j==1)strip(q+f*.032f-y*.032f,q+f*.032f+y*.032f,.006f,accent*.48f);
   }
   V q=p+x*.15f+y*.075f+f*.19f;
   Tech29::inset(q,x,y,f,.105f,.052f,accent);
   if(job==Living::FORGE||job==Living::REPAIR||job==Living::CARRY)
    shell(b.pt(Rig::LShoulder)+f*.067f,x,y,f,.171f,.15f,.023f,c);
  }
 }
}
void visor(Rig::Pose& b,V mark){
 auto frame=b.j[Rig::Head].world;V p=b.pt(Rig::Head),x=frame.x,y=frame.y,f=frame.z;
 // Hard-faced surveillance respirator, fitted around existing hood. Eyes remain a narrow optical strip.
 shell(p+f*.187f+y*.022f,x,y,f,.254f,.222f,.046f,Tech29::graphite);
 shell(p+f*.234f+y*.05f,x,y,f,.208f,.074f,.018f,Tech29::offwhite*.72f);
 block(p+f*.258f+y*.053f,x,y,f,.176f,.027f,.012f,Tech28::Display,mark*.79f,.005f);
 shell(p+f*.224f-y*.070f,x,y,f,.157f,.092f,.024f,Tech29::graphite*.83f);
 block(p+f*.25f-y*.072f,x,y,f,.086f,.039f,.012f,Tech28::Vent,Tech29::offwhite,.004f);
 for(int s:{-1,1}){
  V q=p+x*(s*.143f)+f*.042f+y*.021f;
  block(q,f,y,x*float(s),.107f,.118f,.049f,Tech29::Armor,Tech29::graphite,.016f);
  strip(q+x*(s*.03f)-y*.031f,q+x*(s*.03f)+y*.023f,.006f,mark*.48f);
 }
}
}
