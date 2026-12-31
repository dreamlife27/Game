// Small silhouette cues and tools follow the evaluated bones, not world axes.
namespace Occupations67 {
void dress(const Rig::Pose& b,int job,int task,bool detail){
 V h=b.pt(Rig::Pelvis),c=b.pt(Rig::Chest);
 auto t=b.j[Rig::Chest].world;V x=t.x,y=t.y,f=t.z;
 V accent=job==Living::FORGE?V{1.8,.66,.12}:job==Living::HERB?V{.16,1.4,.67}:V{.15,1.2,1.65};
 V metal={.68,.79,.87},dark={.32,.43,.49};
 auto box=[&](V p,float w,float a,float d,int m,V col){Tech28::block(p,x,y,f,w,a,d,m,col,.013f);};
 if(job==Living::CARRY||job==Living::REPAIR){
  box(c-f*.176f-y*.08f,.30,.32,.14,Tech28::Textile,dark);
  box(c-f*.255f-y*.08f,.25,.19,.045,6220,metal);
  for(int s:{-1,1})rod(c+x*(s*.12f)+y*.13f-f*.12f,c+x*(s*.14f)-y*.25f+f*.10f,.018,Tech28::Textile,dark);
 }else if(job==Living::FORGE||job==Living::WATCH){
  box(c+f*.135f-y*.14f,.245,.23,.047,Tech28::Ceramic,dark);
  Tech28::strip(c+f*.162f-y*.21f-x*.097f,c+f*.162f-y*.21f+x*.097f,.008,accent);
 }else{
  oval(c+f*.152f-y*.10f,{.039f,.06f,.018f},6220,metal,x,10,6);
  oval(c+f*.171f-y*.10f,{.019f,.027f,.008f},33,accent,x,8,5);
 }
 if(!detail)return;
 box(h+x*.167f+f*.045f,.11,.16,.09,Tech28::Textile,dark);
 if(job==Living::CARRY&&(task==Living::WALK||task==Living::CARRY)){
  V a=b.pt(Rig::RHand),z=b.pt(Rig::LHand),ctr=(a+z)*.5f+f*.028f-y*.066f;
  box(ctr,.26,.20,.25,6220,dark);
  box(ctr+y*.109f,.27,.028,.27,Tech28::Steel,metal);
  Tech28::strip(ctr+f*.133f-x*.09f,ctr+f*.133f+x*.09f,.012,accent);
 }
 if(task==Living::FORGE||task==Living::REPAIR||task==Living::HERB){
  V hand=b.pt(Rig::RHand);auto w=b.j[Rig::RHand].world;
  V tip=hand+w.y*.13f;rod(hand-w.y*.066f,tip,.017,Tech28::Steel,dark);
  if(task==Living::FORGE)Tech28::block(tip,w.x,w.y,w.z,.15,.067,.064,6220,metal,.009);
  else {tube(tip,tip+w.y*.055f,.025,.017,Tech28::Ceramic,metal,8);oval(tip+w.y*.055f,{.018,.019,.018},33,accent,x,8,5);}
 }
}
}
