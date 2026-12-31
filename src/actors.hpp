#include "sculpt.hpp"
#include "rig.hpp"
#include "skin19.hpp"
#include "skin20.hpp"
V renderOffset35(){return Anim35::viewOffset();}
void contactUniforms(){
 V none={100,100,100};uni("walker",hero);
 uni("contact1",zone==0?eren:zone==1?kai:inFight()?(foes[0].hp>0?foes[0].pos:none):story.stage<6&&story.cogs<3?cog:teacher);
 uni("contact2",zone==0?ash:inFight()&&foes[1].hp>0?foes[1].pos:none);
}
u32 castVAO,castBuffer;
int castCount=0;
Vertex*castData;
V leather={.071,.036,.023},iron={.103,.133,.161},black={.013,.017,.026},pale={.718,.527,.328};
void band(V a,V b,float r,V col,int mat=1){taper(a,b,r,r,r,r,mat,col,10);}
void streak(V a,V b,float r,V c){tube(a,b,r,r*.43,33,c,6);}
void circle(V p,float r,float thickness,V color,int n=52){
 for(int i=0;i<n;i++){
  V x=flat(i*TAU/n),y=flat((i+1)*TAU/n);
  quad(p+x*r,p+y*r,p+y*(r+thickness),p+x*(r+thickness),33,color);
 }
}
#include "apparition.hpp"
namespace Artisan {V tint(int);}
#include "blades.hpp"
V combatMuzzle(int weapon,V dir){Rig::Pose pose;pose.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.96f);V tip=pose.pt(Rig::Blade);return weapon==6?tip-dir*.21f:tip+dir*.014f;}
#include "sign_fx.hpp"
#include "kam.hpp"
#include "wardrobe29.hpp"
#include "style31.hpp"
#include "artisan_actors.hpp"
void heldDrum(Rig::Pose& b){
 auto tr=b.j[Rig::Chest].world;V x=tr.x,y=tr.y,f=tr.z,ctr=b.pt(Rig::Chest)-x*.115f-y*.18f+f*.37f;float r=.296f;
 V hide={.68f,.418f,.192f},wood={.24f,.11f,.055f};
 taper(ctr-f*.082f,ctr+f*.025f,r,r,r,r,37,wood,40,x);
 Kam::disc(ctr+f*.028f,x,y,f,r*.988f,hide,55,40);Kam::disc(ctr-f*.084f,x,y,-f,r*.97f,wood,37,40);
 for(int i=0;i<40;i++){float a=i*TAU/40,b=(i+1)*TAU/40;V u=x*cosf(a)+y*sinf(a),v=x*cosf(b)+y*sinf(b);
  tube(ctr+f*.022f+u*r,ctr+f*.022f+v*r,.012f,.012f,54,Kam::copper,5);
  if(i%2==0)tube(ctr-f*.084f+u*r,ctr+f*.021f+v*r,.005f,.005f,52,{.72f,.49f,.24f},4);
  if(i%4==0){V p=ctr+f*.039f+u*r*.72f;rod(p,p-u*.048f,.0045f,1,{.071f,.24f,.23f});rod(p,p+v*.027f,.0045f,1,{.071f,.24f,.23f});}
 }
 rune(ctr+f*.045f,x*.13f,y*.13f,4,1,{.07f,.24f,.21f},.006f);
 V hand=b.pt(Rig::RHand),tip=ctr+f*.081f+x*(Drum24::lane==1?.19f:Drum24::lane==3?-.19f:0)+y*(Drum24::lane==2?-.15f:.025f);
 V dir=norm(tip-hand);tip=hand+dir*.24f;rod(hand-dir*.09f,tip,.016f,37,wood);oval(tip,{.051f,.048f,.043f},52,{.83f,.65f,.37f},x,12,7);
 if(Drum24::swing>0){float a=Drum24::swing;V c=V{.27f,1.85f,1.22f}*a;
  for(int i=0;i<16;i++){float t=i*TAU/16;V v=x*cosf(t)+y*sinf(t);oval(ctr+f*.052f+v*(r+.13f*(1-a)),{.009f*a,.009f*a,.009f*a},33,c,X,4,3);}
 }
}
#include "occupations67.hpp"
void person(V pos,float angle,int role,float stride=0,float motion=0,int index=0){
 bool esma=(zone==1||zone==3)&&role==4;
 bool batur=zone==3&&!Grove::field()&&role==1&&pos.z>30;
 bool main=role==6,king=role==7,guard=role==5||king,elder=role==0,merchant=role==1,worker=role==2;
 float view58=len(pos+Y*1.24f-eye);
 bool detail=main||(guard&&view58<10.f)||view58<(quality==0?3.8f:6.2f)||dxz(pos,hero)<2.f;
 float heft=king?1.212f:elder?.99f:worker||role==3?.86f:role==4?.93f:.96f;
 if(Living::activeID>=0)heft*=.95f+.025f*(Living::activeID%5);
 if(zone==1&&Living::activeID>=102&&Living::activeID<108){static const float build[]={1.06f,.97f,1.10f,.95f,1.09f,.98f};heft*=build[Living::activeID-102];}
 int style=Style31::actor(role,main?Kit::coat():0,zone,Living::activeJob);
 const auto &look=Style31::get(style);
 int baseVertex=nv;
 ++Tech33::perf.actors;Rig::Pose& bones=Rig::next();bones.build(pos,angle,role,stride,motion,index,heft);
 Skin20::Deformer deform(bones);int lod=Skin20::lod(detail,main);
 Skin20::GPU34::begin(deform.q,lod);
 V p=bones.pt(Rig::Pelvis)-bones.j[Rig::Pelvis].world.y*.881f;
 V side=bones.j[Rig::Chest].world.x,front=bones.j[Rig::Chest].world.z,chest=bones.pt(Rig::Chest);
 V up=bones.j[Rig::Chest].world.y,hipUp=bones.j[Rig::Pelvis].world.y,hipSide=bones.j[Rig::Pelvis].world.x,hipFront=bones.j[Rig::Pelvis].world.z;
 V skin=elder?V{.38,.203,.103}:worker?V{.61,.358,.258}:V{.412,.221,.142};
 V cloth=esma?V{.014,.22,.198}:main?V{.036,.079,.092}:guard?V{.038,.033,.051}:elder?V{.24,.096,.039}:merchant?V{.47,.212,.033}:worker?V{.16,.22,.24}:role==3?V{.026,.276,.243}:V{.31,.036,.027};
 cloth=look.cloth;
 if(!guard)cloth=mix(cloth,(role==3||role==1)?V{.086,.057,.11}:V{.035,.054,.071},main?.55f:.82f);
 V mark=king?phaseColor[story.phase]:main?pathGlow():guard?V{3.27,.017,.009}:merchant?amber:V{.045,1.43,1.91};
 if(guard&&zone==0&&Raid24::s.started){mark={.15f,2.1f,2.8f};cloth={.072f,.093f,.11f};}
 V armor=guard?iron*.74f:main?V{.081,.133,.146}:leather;
 V trim=guard?V{.665,.703,.752}:gold;
 if(guard&&index>=0&&index<2&&foes[index].hit>0){float a=lim(foes[index].hit/.15f);armor=mix(armor,Feel21::color(zone==3&&Grove::encounter>=0&&Grove::shade(Grove::encounter)?Feel21::Spirit:Feel21::Armor)*.32f,a*.74f);cloth=mix(cloth,armor,a*.5f);}
 auto at=[&](float x,float y,float z){return p+hipSide*x+hipUp*y+hipFront*z;};
 auto ball=[&](V a,float x,float y,float z,int m,V c){oval(a,{x,y,z},m,c,side,detail?14:8,detail?8:5);};
 auto clothBand=[&](float y,float h,float w,float d,int m,V c){
  taper(at(0,y,0),at(0,y+h,0),w,d,w,d,m,c,detail?18:10,side);
 };
 for(int j:{-1,1}){
  int h=j<0?Rig::LHip:Rig::RHip;
  V knee=bones.pt(h+1),heel=bones.pt(h+2);
  // Connected trousers skinned across the knee rather than two capped tubes.
  deform.draw(j<0?0:1,lod,59,cloth*.59f,59,cloth*.49f,.64f);
  V shin=norm(heel-knee),sfront=norm(front-shin*dot(front,shin));

  V toe=bones.pt(h+3),back=bones.pt(j<0?Rig::LHeel:Rig::RHeel);
  V foot=norm(toe-back),fx=norm(cross(foot,Y));if(dot(fx,side)<0)fx=-fx;
  V fy=norm(cross(fx,foot));if(dot(fy,Y)<0)fy=-fy;
  V sole=(back+toe)*.5f-fy*.028f;
  deform.draw(j<0?7:8,lod,60,look.leather*1.25f);
  oval(sole,{.076f,.017f,.126f},60,black*1.45f,fx,detail?14:10,6);
  if(detail){
   for(int n=0;n<3;n++){V q=mix(back,toe,.40f+.13f*n)+fy*.052f;tube(q-fx*.040f,q+fx*.040f,.0043f,.0043f,43,trim*.36f,5);}
   
  }

 }
 // Shaped tunic, weighted folds, raised collar and belt. u=0 is the back seam.
 bool noble=elder||merchant||main;
 V braid=esma?V{.46,.88,.69}:elder?V{.63,.46,.32}:merchant?V{1.21,.91,.43}:role==4?V{.79,.25,.174}:role==3?V{.13,.71,.66}:V{.78,.71,.58};
 V steel=guard?V{.88,.98,1.19}:main?V{1.04,1.43,1.46}:V{1.32,.82,.61};
 V dye=guard?V{.032,.041,.06}:main?V{.029,.109,.133}:role==2?V{.073,.104,.118}:role==1?V{.177,.067,.012}:role==0?V{.101,.038,.018}:cloth*.68f;
 int suit=main?Kit::coat():0;
 const auto &dress=Kit::coats[suit];
 if(main){dye=dress.body;steel=dress.plate;trim=braid=dress.braid;int variant=Artisan::wornRecipe(1);if(variant>=0&&suit==Kit::bag.wear[1]){V c=Artisan::tint(variant);dye=mix(dye,c*.24f,.50f);trim=braid=mix(braid,c*.71f,.40f);steel=mix(steel,c,.25f);}if(suit==0){dye=mix(dye,V{.055,.092,.135},.82f);braid=mix(braid,V{.105,.16,.19},.72f);trim=braid;}cloth=dye;armor=leather;if(Kit::sign())mark=Kit::signs[Kit::sign()].glow;}
 if(Grove::field()&&!main){
  for(int k=0;k<6;k++)if(dxz(pos,Grove::port[k])<12){
   dye=Grove::dye[k%3]*(role==2?.37f:.61f);braid=k%2?V{1.77,1.28,.61}:V{1.31,.93,.57};
   if(role==1)steel={1.6,1.144,.67};
  }
 }
 if(Living::activeID>=0){
  static const V hues[]={{.32,.16,.065},{.09,.31,.29},{.12,.23,.38},{.20,.34,.10},{.34,.18,.085},{.30,.12,.25}};
  dye=hues[Living::activeJob%6]*(.81f+.10f*(Living::activeID%4));cloth=dye*.8f;braid=Living::activeJob==Living::WATCH?V{.76,.81,.87}:V{1.1,.73,.32};
 }
 if(batur&&Living::activeID<0){cloth={.11,.251,.098};dye={.071,.162,.059};braid={.51,.926,.56};trim={.71,.95,.74};}
 if(zone>=4&&role==3){
  if(zone==8||zone==11){dye={.157,.018,.217};braid={1.1,.797,.36};cloth={.241,.039,.378};}
  if(zone==10){dye={.12,.04,.036};braid={.89,.33,.18};}
 }
 if(king){steel={1.57,1.14,.77};dye={.077,.029,.138};trim=gold;}
 if(!guard&&!main){
  V civilian[6]={{.32,.092,.047},{.38,.19,.041},{.041,.15,.225},{.17,.061,.117},{.081,.102,.137},{.235,.216,.171}};
  int job=Living::activeID>=0?Living::activeJob:role;
  dye=mix(mix(civilian[(job+6)%6],dye,.29f),look.cloth,.18f);
 }else dye=guard?look.cloth:mix(look.cloth,V{.043,.09,.125},.41f);
 braid=look.trim;steel=look.metal;trim=look.trim;
 if(main&&Artisan::wornRecipe(1)>=0)dye=mix(dye,Artisan::tint(Artisan::wornRecipe(1))*.22f,.19f);
 if(!main&&!guard&&Living::activeID>=0)dye=dye*(.90f+.065f*(Living::activeID%4));
 bool felt=style==Style31::Broken;
 auto panel=[&](int cols,int rows,int mat,V c,auto point,float tu=1,float tv=1){
  Vertex prev[60],line[60];
  for(int j=0;j<=rows;j++){
   for(int i=0;i<=cols;i++){
    float u=float(i)/cols,v=float(j)/rows;
    V pos=point(u,v),du=point(u+.002,v)-point(u-.002,v),dv=point(u,v+.003)-point(u,v-.003);
    V n=norm(cross(du*100,dv*100));
    line[i]={pos,n,c,u*tu,v*tv,float(mat)};
    if(i&&j)for(auto a:{prev[i-1],line[i-1],line[i],prev[i-1],line[i],prev[i]})verts[nv++]=a;
   }
   memcpy(prev,line,(cols+1)*sizeof(Vertex));
  }
 };
 // Retopologized chest-to-pelvis tunic, with baked seams and weighted spine.
 deform.draw(4,lod,look.fabric,dye,-1,{},2,heft/.96f);
 // Tailored jacket closure and narrow lapels resting on the shaped torso.
 auto collar=[&](float u,float v){
  float a=TAU*(u-.5f),sn=sinf(a),co=cosf(a);
  float r=.066f+.063f*v;
  return chest+side*(sn*r)+up*(.180f-.073f*v-.031f*mx(co,0.f))+front*(co*(r*.83f)+.018f);
 };
 panel(detail?24:14,5,60,look.leather,collar,1,1);
 for(int sg:{-1,1}){
  auto seam=[&](float u,float v){
   float x=sg*(.055f+.030f*v+.019f*sinf(PI*v))+(u-.5f)*.009f;
   float h=.133f-.34f*v,z=.118f+.043f*sinf(PI*v)-.013f*v;
   return chest+side*x+up*h+front*z;
  };
  panel(2,detail?12:6,60,look.leather,seam,1,1);
 }
 // Selective cultural regalia: preserve the protagonist's drum and elder
 // identity, avoid oversized headwraps and fur on modern civilians.
 if(main||elder)Kam::costume(bones,role,dye,braid,mark,detail,motion,stride,panel);
 Style31::garment(bones,role,suit,style,mark,detail);
 if(guard){
  V edge=zone==0?V{1.19f,.81f,.33f}:look.trim;
  V mantle=zone==0?V{.166f,.027f,.026f}:V{.047f,.071f,.085f};
  auto cape=[&](float u,float v){
   float a=(u-.5f)*3.42f, wave=.017f*sinf(stride+u*9)*v*v;
   return chest+side*(sinf(a)*(.209f+.098f*v))+front*(.031f-cosf(a)*(.197f+.117f*v)+wave)+up*(.148f-.84f*v+.049f*cosf(15*u)*v);
  };
  panel(detail?18:10,7,59,mantle,cape,2,2);
  for(int s:{-1,1}){
   V m=chest+side*(s*.152f)+front*.135f+up*.087f;
   for(int z=0;z<3;z++){
    V j=m-up*(z*.051f)+side*(.023f*s*z);
    Style31::shell(j,side,up,front,.192f-.02f*z,.092f,.032f,6025,edge*(.86f-z*.15f),4,16,0,1);
    Tech28::strip(j+front*.034f-side*.045f,j+front*.034f+side*.045f,.0027f,mark*.51f);
   }
   auto stole=[&](float u,float v){
    return chest+side*(s*(.12f-.061f*v+(u-.5f)*.078f))+up*(.13f-.81f*v)+front*(.185f+.035f*sinf(v*PI*1.5f)+.045f*v*v+.014f*cosf(8*u));
   };
   panel(6,13,52,mantle*2.4f,stole,1,2);
   for(float a:{.07f,.88f})panel(1,10,54,edge,[&](float u,float v){return stole(a+.05f*u,v)+front*.002f;});
  }
  District58::emblem(chest+front*.236f-up*.055f,side,up,.049f,mark*.86f);
 }
 if(detail&&!guard){
  auto sash=[&](float u,float v){
   float x=(-.149f+.282f*v+.066f*(u-.5f))*heft;
   float h=.118f-.52f*v,z=.146f+.032f*sinf(v*PI)-.028f*v;
   return chest+side*x+up*h+front*(z-.52f*x*x);
  };
  panel(5,16,60,look.leather*1.14f,sash,1,3);
  for(float t:{.07f,.89f})panel(1,16,54,Kam::copper,[&](float u,float v){return sash(t+.045f*u,v)+front*.002f;});
  if(!main)for(int l=0;l<3;l++){
   V a=sash(.18f,.17f+l*.067f)+front*.003f;
   rod(a,a+side*.036f,.004f,l==1?33:54,l==1?mark*.57f:Kam::copper);
  }
 }
 if(main&&Implant30::kind()>=0){V at=bones.pt(Rig::LWrist);oval(at,{.020f,.021f,.020f},33,pathGlow()*(Implant30::duration>0?1.15f:.38f),side,8,5);}
 if(main&&Implant30::graft()){
  V wrist=bones.pt(Rig::LWrist),elbow=bones.pt(Rig::LElbow);
  V light=pathGlow()*(Implant30::duration>0?1.6f:.75f);
  for(int i=0;i<Implant30::graft()+1;i++){
   V a=mix(wrist,elbow,.09f+i*.29f),b=mix(wrist,elbow,.32f+i*.29f);
   tube(a,b,.083f,.092f,39,{.15f,.21f,.28f},10);
   tube(b,mix(b,elbow,.045f),.094f,.094f,33,light,10);
  }
 }
 if(main&&(Drum24::open||Age84::rhythm))heldDrum(bones);
 if(main&&Age84::showProp>0&&Age84::activeProp>0){
  int i=Age84::activeProp;V at=bones.pt(Rig::RHand),v=bones.j[Rig::RHand].world.y,f=front,x=side,c=Age84::tools[i].color;
  if(i==1){at=bones.pt(Rig::Head)+front*.13f-Y*.055f;tube(at-x*.085f,at+x*.085f,.016,.016,54,Kam::copper,12);tube(at-x*.06f,at+x*.06f+f*.07f,.006,.006,39,iron,8);}
  else if(i==2||i==8){Kam::disc(at+f*.025f,x,Y,f,i==2?.14f:.18f,Kam::copper,54,24);meridian(at+f*.04f,x,Y,i==2?.12f:.16f,.018f,c,24);if(i==8){oval(at+x*.07f+Y*.04f+f*.035f,{.036f,.024f,.018f},33,c,x,8,5);oval(at-x*.07f+Y*.04f+f*.035f,{.036f,.024f,.018f},33,c,x,8,5);}}
  else if(i==3){rod(at-v*.11f,at+v*.19f,.019f,37,leather);for(int k=0;k<5;k++){V q=at+v*.18f+flat(k*TAU/5)*.069f;oval(q,{.04f,.05f,.04f},54,Kam::copper,x,8,5);}}
  else if(i==4){rod(at-v*.52f,at+v*.67f,.027f,37,leather);oval(at+v*.68f,{.075f,.12f,.075f},33,c,x,12,7);}
  else if(i==5){V p=at;for(int k=1;k<14;k++){V q=at+f*(k*.047f)-Y*(k*k*.004f)+x*(.1f*sinf(k*.5f+elapsed*10));rod(p,q,.014f-k*.00065f,52,leather);p=q;}}
  else if(i==6){rod(at,at-Y*.20f,.012f,54,Kam::copper);oval(at-Y*.23f,{.10f,.075f,.10f},54,Kam::copper,x,12,7);oval(at-Y*.17f,{.045f,.035f,.045f},33,c,x,8,5);}
  else {oval(at+f*.04f,{i==9?.09f:.045f,i==9?.11f:.09f,.055f},i==9?39:52,i==9?iron:pale,x,12,7);meridian(at+f*.09f,x,Y,.05f,.007f,c,16);}
 }

 clothBand(.893,.043,.186*heft,.144,60,look.leather);
 
 // Flush belt clasp, no front-mounted rectangular backpack.
 V belt=at(0,.918f,.151f);
 Style31::shell(belt,hipSide,hipUp,hipFront,.055f,.035f,.009f,look.hard,look.trim,4,16);
 if(!worker&&!guard&&(main||elder||style==Style31::Pure)){
  deform.draw(5,lod,look.fabric,dye*.82f,60,look.leather,.89f,heft/.96f*.84f);
  deform.draw(6,lod,look.fabric,dye*.82f,60,look.leather,.89f,heft/.96f*.84f);
 }
 for(int k:{-1,1}){
  int arm=k<0?Rig::LShoulder:Rig::RShoulder;
  V shoulder=bones.pt(arm),elbow=bones.pt(arm+1),hand=bones.pt(arm+2);
  deform.draw(k<0?2:3,lod,look.fabric,dye*1.03f,look.fabric,dye*.88f,.62f);
  V fa=norm(hand-elbow),ff=norm(front-fa*dot(fa,front));
  V knuckle=bones.pt(arm+3);
  int handMat=guard?60:40;V glove=guard?look.leather*1.2f:skin*.91f;
  int handPart=k<0?9:15;
  deform.draw(handPart,lod,handMat,glove);
  for(int finger=1;finger<=5;finger++)deform.draw(handPart+finger,lod,handMat,glove);
  if(k==1&&guard)hand=knuckle;
  // Weighted continuous sleeve forms the shoulder surface, no spherical shoulder joint.
  
  if(k==1&&guard){
   V dir=norm(bones.pt(Rig::Blade)-hand);
   if(guard&&index==1){
    V muzzle=hand+front*1.05;
    oriented(hand+front*.346,side*.078,Y*.095,front*.432,31,iron,.022);
    tube(hand+front*.64,muzzle,.077,.049,31,black,12);
    streak(hand+front*.19+Y*.101,hand+front*.756+Y*.101,.017,mark);
    band(muzzle-front*.058,muzzle,.057,mark,33);
    continue;
   }
   V tip=hand+dir*(guard?1.17:1.03);
   V crossbar=norm(cross(dir,front));
   rod(hand-dir*.164,hand+dir*.146,.025,1,rust);
   rod(hand+dir*.13-crossbar*.16,hand+dir*.13+crossbar*.16,.024,1,trim);
   V a=hand+dir*.15,b=tip-dir*.137;
   quad(a-crossbar*.051,b-crossbar*.033,tip,a,31,iron*3.2);
   quad(a+crossbar*.048,b+crossbar*.026,tip,a,1,gold);
   streak(a+crossbar*.048,b+crossbar*.032,.019,mark);
   streak(b+crossbar*.032,tip,.013,mark);
  }
 }
 V head=bones.pt(Rig::Head);
 deform.draw(21,lod,guard?38:32,guard?black:skin*.72);
 if(guard){auto fr=bones.j[Rig::Head].world;oval(head,{.100f,.123f,.110f},6016,look.metal*.63f,fr.x,detail?32:18,detail?20:12);Style31::mask(bones,mark);}
 if(!guard){
  auto &skull=bones.j[Rig::Head].world;
  V faceDrive={lim(-dot(bones.j[Rig::Jaw].world.z,skull.y)*7.5f),lim(-dot(bones.j[Rig::LLid].world.z,skull.y)*2.1f),lim(fabsf(dot(bones.j[Rig::LBrow].world.x,skull.y))*12.5f)};
  Sculpt::place(head,skull.x,skull.z,esma?7:batur?4:role,dxz(pos,eye)<(quality?2.64f:1.74f),faceDrive);

 }
 if(main){
   forge(bones);
   if(suit==1)for(int j=-3;j<=3;j++){
    V a=at(.254*sinf(j*.32f),.986,.221*cosf(j*.32f));
    tube(a,a+side*(j*.013)-Y*(.126-.009*abs(j))+front*.062,.019,.005,44,Kam::bone,8);
   }
   if(suit==3)for(int j=0;j<3;j++)rune(chest+front*.246+side*.113-Y*(j*.082+.045),side*.027,Y*.031,j,1,trim,.006);
   if(suit==4||suit==2)for(float j:{-1.f,1.f}){
    V a=chest+side*j*.164+Y*.164+front*.061;
    tube(a,a+side*j*.109-Y*.268+front*.029,.074,.013,44,dye,10);
   }
   V wrist=bones.pt(Rig::LWrist),fist=bones.pt(Rig::LHand);
   V dev=mix(wrist,bones.pt(Rig::LElbow),.33)-side*.081;
   
   if(Kit::burst>0)meridian(fist,front,Y,.09+.41*(1-Kit::burst/.78),.012,mark*Kit::burst,26,elapsed*4,5);
   Artisan::attachments(bones);
   if(Relic::work.mode){
    auto&job=Relic::work;V hand=bones.pt(Rig::RHand),other=bones.pt(Rig::LHand);
    if(job.kind<=2){V a=hand+Y*.23f;rod(hand-Y*.09f,a,.024,38,leather);oriented(a,side*.13f,Y*.052f,front*.06f,39,iron,.022);box(other+front*.035f,{.14,.05,.12},39,gold,.012);}
    else if(job.kind==4){oval(hand+Y*.055f,{.053,.09,.052},33,{.25,2.3,.87},X,10,5);tube(other,other+Y*.18f,.029,.029,39,gold,8);}
    else{V c=job.mode==2?Relic::legacy[job.id].color:V{.22,2.5,1.6},p=(hand+other)*.5f+front*.09f;oval(p,{.075,.075,.075},33,c,X,10,6);meridian(p,side,Y,.23,.018,c,24,elapsed*2.2f,4);}
   }
 }
 if(king){
  regalia(bones,side,front);
  float scale=1.72f;
  V lift=Y*(.17f+.068f*sinf(elapsed*2.34f)-fight.spawn*1.63f);
  for(int i=baseVertex;i<nv;i++)verts[i].p=pos+(verts[i].p-pos)*scale+lift;
  for(auto&j:bones.j)j.p=pos+(j.p-pos)*scale+lift;
  Skin20::GPU34::finish(scale,pos*(1-scale)+lift);
 }else Skin20::GPU34::finish();
 if(zone==1&&Living::activeID>=102&&Living::activeID<108)Occupations67::dress(bones,Living::activeJob,Living::activeTask,detail);
}
#include "combat_fx_draw.hpp"
#include "living_actors.hpp"
#include "wild_actors.hpp"
#include "road_actors.hpp"
void drawCheckpoint(){
 if(zone!=8)return;
 using namespace Polity23;
 V warning={2.7,.24,.07},ok={.08,1.35,.78},steel={.14,.19,.23};
 bool open=permit()||(hero.z<3.4f&&hero.z>2.5f&&fabsf(hero.x)<1.48f);
 Tech28::sign({0,3.20f,3.82f},X,Z,open?"IZIN-OK":"KILITLI",1.78f,.25f,open?ok:warning);
 for(int side:{-1,1}){
  if(!open){
   float x=side*.74f;
   box({x,1.61,3.3},{1.43,2.55,.13},39,steel,.018);
   for(int k=0;k<5;k++)box({x-side*(.57f-.27f*k),1.6,3.39},{.035,2.44,.045},1,District::brass*.65);
   for(float y:{.45f,1.5f,2.79f})box({x,y,3.39},{1.43,.065,.06},1,District::brass);
   rune({x,1.62,3.43},X*.42,Y*.86,side<0?3:2,33,warning*.51f,.021);
  }
  box({side*1.59f,2.83,3.74},{.21,.15,.043},33,open?ok:warning);
  int l=side<0?1:2;bool allowed=l==1?s.west==1:s.east&&s.heat<70;
  if(!allowed)for(int j=0;j<6;j++)box({side*6.63f+(j-2.5f)*.22f,1.19,3.32},{.065,1.56,.12},1,steel);
  else if(l==1)box({-6.63f,1.63f,3.32},{1.49,.69,.16},39,steel,.016);
  box({side*6.63f,2.24,3.75},{.32,.076,.031},33,allowed?ok:warning);
 }
 for(int i=0;i<2;i++){
  V at=guardAt(i);float yaw=guardYaw(i);if(alertTime>0)yaw=turnTo(hero-at);
  person(at,yaw,5,scan*2.5f,alertTime>0?.28f:.54f,i);
  V d={sinf(yaw),0,-cosf(yaw)},right=cross(d,Y);
  // Directional visor indicator and subtle ground scanner, matching the actual detector heading.
  V light=alertTime>0?warning:suspicion[i]>.12f?amber:District::mint*.4f;
  for(int j=0;j<7;j++){
   V q=at+Y*.028f+d*(.6f+j*.43f);
   rod(q-right*(.14f+j*.10f),q+right*(.14f+j*.10f),.012,33,light*(.12f+.10f*(j%3)));
  }
 }
}
#include "evac25_draw.hpp"
#include "raid24_draw.hpp"
#include "scenes48_draw.hpp"
#include "chronicle49_draw.hpp"
#include "border74_draw.hpp"
#include "realm86_draw.hpp"
void prepCast(){
 Skin20::load();
 if(!castVAO){
  glGenVertexArrays(1,&castVAO);glBindVertexArray(castVAO);glGenBuffers(1,&castBuffer);glBindBuffer(ARRAY,castBuffer);
  for(int i=0;i<4;i++){glEnableVertexAttribArray(i);glVertexAttribPointer(i,3,FLOAT,0,sizeof(Vertex),(void*)(long)(12*i));}
  castData=(Vertex*)malloc(sizeof(Vertex)*cap);if(!castData)fail("RAM");
 }
 Skin20::GPU34::startFrame();
 verts=castData;nv=0;Sculpt::count=0;Rig::total=0;
 if(Realm86::active()){Realm86Draw::draw();}else if(zone==20){}else if(zone>=4){if(!Border74::active())Road::citizens();drawCheckpoint();}else if(zone==3){Grove::drawActors();Living::draw();Artisan::drawNodes();if(Realm86::enabled()&&!Grove::field()&&story.path>=0&&dxz(hero,Realm86::gate())<28)Realm86Draw::portal(Realm86::gate(),Realm86Geo::mint);}else if(zone==0){
  if(Raid24::s.started)Raid24Draw::actors();else{
  person(eren,turnTo(hero-eren),0);
  person({3.37,.3,-4},-1.2,4);
  person({-3.42,.3,-.64},1.63,2);
  if(story.ritual){
   person({2.33,.3,3.91},-1.56,3);person({.95,.3,1.99},-2.51,4);
  }
  }
  if(!story.herb){
   for(int i=0;i<16;i++){
    V v=flat(i*2.4),a=herbSpot+v*.064;
    taper(a,a+v*.25+Y*(.184+.014*i),.047,.027,.005,.002,30,{.047,.49,.215},6);
    if(i%4==0)oval(a+v*.25+Y*(.184+.014*i),{.041,.052,.041},33,{.24,2.1,1.31},X,8,4);
   }
  }
  for(int k=0;k<47;k++){
   float t=fmodf(elapsed*.24f+k*.317f,1.f);
   V p=ash+Y*(t*1.84+.05)+flat(k*2.4)*(.13+.41*fabsf(sinf(k)))+X*(t*t*.49);
   float r=(1-t)*.016;
   oval(p,{r,r*1.63f,r},33,amber*(1-t),X,4,3);
  }
 }else if(zone==1){
  person(kai,turnTo(hero-kai),1);
  person(arbitrator,turnTo(hero-arbitrator),4);
  V caseP=arbitrator+X*.82f;
  oriented(caseP+Y*.24,X*.33,Y*.23,Z*.26,31,leather,.024);
  for(int j=0;j<3;j++){
   V at=caseP+Y*.48+X*((j-1)*.16);
   tube(at,at+Y*.19,.053,.054,33,rpg.quest>=2?V{.1,2.1,1.6}:V{2,.47,.13},11);
   tube(at+Y*.19,at+Y*.23,.036,.027,1,gold,9);
  }
  V cup=kai+Z*(1.07f+.36f*lim((g.cup||page==31)?plus.prime:0))+Y*.88;
  taper(cup,cup+Y*.152,.073,.073,.094,.094,1,gold);
  oval(cup+Y*.149,{.089,.01,.089},story.kaiReply>=0?1:30,story.kaiReply>=0?rust:V{.022,.013,.01});
  for(int k=0;k<2;k++){
   V p=k?relayPoint:bookseller;
   tube(p,p+Y*.91,.24,.15,1,rust,16);
   oval(p+Y*.9,{.33,.095,.33},1,gold,X,24);
   V f=flat(yaw),c=k?V{.03,1.88,2.34}:amber;
   V core=p+Y*(1.29+.036*sinf(elapsed*2));
   meridian(core,f,Y,.31,.019,c,36,elapsed,5);
   rune(core,f*.18,Y*.213,k?2:1,33,c,.016);
   if(k&&story.stage==3)for(int a=0;a<3;a++)oval(core+Y*.415+f*((a-1)*.151),{.046,.046,.046},33,a<g.trace?amber:c);
   if(!k)person(bookseller-X*.64,turnTo(hero-bookseller),3);
  }
  for(int j=0;j<City59::count;j++){
   auto a=City59::sample(j,Grove::w.seconds);
   const int jobs[]={Living::FORGE,Living::TRADE,Living::CARRY,Living::REPAIR,Living::WATCH,Living::HERB};
   Living::activeID=102+j;Living::activeJob=jobs[j];
   Living::activeTask=a.phase==1?Living::WALK:a.phase==3?Living::REST:a.phase==2?(j==2?Living::CARRY:Living::MEET):jobs[j];
   Living::activeWeight=a.weight;
   person(a.p,a.angle,2+j%2,a.stride,a.walk,j);
   Living::activeID=Living::activeJob=Living::activeTask=-1;Living::activeWeight=1;

   auto w=City59::residents[j].work;float side=w.x>0?1:-1;V p=w+X*(side*.93f);
   if(len(p-eye)>(quality==0?16.f:24.f))continue;
   V f=X*(-side),u=Z*side;
   Tech28::block(p+Y*.38f,X,Y,Z,.55f,.72f,1.28f,6220,white);
   Tech28::block(p+Y*.78f,X,Y,Z,.70f,.12f,1.46f,6221,white);
   Tech28::block(p+Y*.37f+f*.286f,u,Y,f,1.14f,.57f,.045f,6222,white);
   for(float z:{-.56f,.56f})rod(p+Y*.11f+Z*z+f*.31f,p+Y*.69f+Z*z+f*.31f,.021f,6220,iron);
   V color=j==0?V{2.8f,.74f,.15f}:j==1?V{.13f,1.9f,1.7f}:V{.67f,.6f,1.75f};
   Tech28::block(p+Y*1.90f,X,Y,Z,.13f,.32f,1.32f,Tech28::Steel,Tech28::gun);
   Tech28::strip(p+Y*2.08f-Z*.64f,p+Y*2.08f+Z*.64f,.025f,color);
   const char* signs[]={"SILAH","PAZAR","YUK","DEVRE","NOBET","SIFA"};
   Tech28::lettering(p-X*(side*.081f)+Y*1.90f,Z*side,Y,X*(-side),signs[j],.038f,color);
   Tech28::terminal(p+Y*.97f+Z*.46f,u,Y,f,.34f,color,j);
   if(j<=1){int n=j==0?Society::s.town[3].arms[0]+Society::s.town[3].arms[1]+Society::s.town[3].arms[2]:Society::s.town[3].stock[1]/3;
    for(int k=0;k<std::min(n,6);k++){V q=p+Y*(.84f+(k/3)*.19f)+Z*((k%3-1)*.35f);Tech28::block(q,X,Y,Z,.40f,.17f,.29f,Tech28::Steel,Tech28::gun*.6f);Tech28::strip(q-X*.21f-Z*.10f,q-X*.21f+Z*.10f,.018f,color);}}
  }
 }else{
  if(story.stage<6&&story.cogs<3)person(cog,turnTo(hero-cog),2);
  if(story.path>=0&&story.stage!=6&&story.path!=2)
   person(teacher,turnTo(hero-teacher),story.path==0?3:4);
  if(story.path==2&&story.stage>=7){
   V t=teacher+Y*1.3;
   oriented(t,Z*.47,Y*.62,X*.064,31,black,.035);
   oriented(t+X*.068,Z*.41,Y*.57,X*.016,31,iron,.01);
   rune(t+X*.11,Z*.43,Y*.35,1,33,colors[2],.016);
   band(teacher,t,.119,slate,1);
  }
  if(boss()){
   auto &e=foes[0];person(e.pos,e.yaw,7,e.stride,fight.pattern||e.stun>0?0:.33f,0);
   omens(e);
  }else if(story.stage==6)for(int j=0;j<2;j++){
   Foe&e=foes[j];
   if(e.hp<=0&&e.death<=0)continue;
   V p=e.pos;
   if(e.hp<=0&&(!Anim35::enabled||!Mocap36::enabled||!Mocap36::falls[j].active))p=p-Y*(2*(1-e.death));
   person(p,e.yaw,5,e.stride,e.wind>0||e.stun>0?0:Defense22::brains[j].motion,j);
   V ground=e.pos;ground.y=mx(.028f,floorY(e.pos)+.046f);
   if(e.hp>0){
    V c=e.stun>0?pathGlow():Defense22::cue(j);
    circle(ground,.53,.035,c,36);
    if(e.wind>0||e.slash>0){
     V a=ground,b=e.aim;b.y=ground.y;
     float width=Defense22::brains[j].type==Defense22::Heavy?1.24f:j?.67f:.86f;
     V d=norm(cross(b-a,Y))*width;
     for(int k:{-1,1})streak(a+d*k,b+d*k,.029,c);
     float t=1-lim(e.wind/Defense22::tell(j));
     V hit=mix(a,b,t);streak(hit-d,hit+d,.052,c*2.6);
     // Enemy tracer is emitted by the collision-resolved shot, not an unoccluded decorative ray.
    }
    if(e.stun>0)for(int k=0;k<3;k++)circle(ground+Y*(.4+k*.48+.12*sinf(elapsed*6)),.52,.024,pathGlow(),20);
   }
  }
 }
 if(zone<3&&!inFight()&&!page)for(int i=0;i<4;i++)if(!(rpg.harvest&(1<<(zone*4+i)))){
  V at=caches[zone][i];at.y=floorY(at)+.021;
  V shades[]={{.23,1.96,.55},{2.2,.82,.23},{.08,1.68,3.15},{1.85,.32,2.82}};V c=shades[i];
  if(i==0)for(int k=0;k<11;k++){V a=at+flat(k*2.39)*.21+Y*(.25+.09*cosf(k));tube(at,a,.044,.012,30,{.05,.53,.12},6);oval(a,{.049,.068,.049},33,c*.57,X,7,4);}
  if(i==1)for(int k=0;k<3;k++){V q=at+flat(1.9*k)*.09+Y*(.074+.077*k);oriented(q,flat(k)*.184,Y*.058,flat(k+1.57)*.087,1,gold,.012);}
  if(i==2){tube(at,at+Y*.4,.103,.103,33,c*.64,16);for(int t=0;t<4;t++)tube(at+Y*(t*.122),at+Y*(t*.122+.05),.126,.124,1,iron,16);}
  if(i==3)for(int j=0;j<4;j++)shard(at,Y*(.5+.16*sinf(j))+flat(j*1.65)*.14,flat(j)*.093,flat(j+1.57),c);
  V q=at+Y*(.565+.042*sinf(elapsed*2.3+i));
  meridian(q,flat(yaw),Y,.107,.014,c,12,elapsed*.6,4);
  oval(q,{.033,.033,.033},33,c,X,6,4);
 }
 if(zone<3&&!page&&!inFight()&&findLore()){
  V pos=loreSpots[zone]+Y*(.76+.08*cosf(elapsed));meridian(pos,flat(yaw),Y,.26,.023,amber,36,elapsed,6);
  rune(pos,flat(yaw)*.17,Y*.17,2,33,amber,.018);
 }
 Border74Draw::draw();
 Scenes48Draw::draw();
 Chronicle49Draw::draw();
 if(Frontier66::available())Chronicle49Draw::trace(Frontier66::target(),Frontier66::s.stage%3,true);
 Evac25Draw::relief();
 {Anim35::PoseScope scope;
 if(Raid24::active||Drum24::open||(examine&&!menu)||(!closeUp&&cameraMode!=2&&dxz(eye,hero)>.76))person(hero,bodyAngle,Chronicle49::projection()?0:6,gaitPhase,speedMix);
 else if(!closeUp&&cameraMode==2&&(inFight()||practiceTime>0)&&Kit::draw>.3){
  Rig::Pose fp;fp.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.942);
  forge(fp);
  V h=fp.pt(Rig::RHand);oval(h,{.057,.08,.078},38,leather,flat(bodyAngle),10,7);
  V forearm=fp.pt(Rig::RElbow);tube(h,forearm,.067,.092,38,leather*1.38,12);
  band(mix(h,forearm,.68),mix(h,forearm,.93),.099,Kit::coats[Kit::coat()].braid,43);
 }}
 if(inFight())aura();
 carvingFX();
 if(castTimer>0){
  V p=pulseCenter;p.y=mx(p.y+.23,.08);
  float u=1-castTimer/.68;
  circle(p,.35+u*6.76,.121,pathGlow()*(1-u)*2);
  circle(p+Y*.37,.27+u*6.65,.049,pathGlow()*(1-u));
  if(route())for(auto&e:foes)if(e.hp>0)streak(p+Y,e.pos+Y,.052,pathGlow());
 }
 {Anim35::PoseScope scope;
 if((inFight()||practiceTime>0)&&!Kit::ranged(Kit::weapon())&&swing>0&&swing<swingTime*.73&&swing>swingTime*.12&&!closeUp){
  float u=1-swing/swingTime;
  V q{},r{},c=Kit::sign()?Kit::signs[Kit::sign()].glow:pathGlow();
  int segments=quality==0?4:quality==1?6:8;
  for(int k=0;k<=segments;k++){
   Rig::Pose arc;
   arc.build(hero,bodyAngle,6,gaitPhase,speedMix,0,.942f,u-.12f*k/segments);
   V h=arc.pt(Rig::Grip),a=arc.pt(Rig::Blade),b=mix(h,a,.55f);
   if(k){float fade=1-.84f*k/segments;quad(q,r,b,a,33,c*fade*.47f);streak(q,a,.017f*fade,c*fade*1.8f);streak(r,b,.009f*fade,c*fade*.74f);}
   q=a;r=b;
  }
 }}
 if(Feel21::pending>=0){float u=1-Feel21::wind/Feel21::windTotal;V c=pathGlow()*(.45f+u*1.65f),p=hero+Y*.10f;circle(p,.5f+u*.9f,.036f,c,36);circle(p+Y*.055f,.35f+u*.75f,.019f,c*.8f,32);for(int j=0;j<6;j++){V q=hero+Y*(.55f+u*.88f)+flat(j*TAU/6+Feel21::clock*5)*(.8f-u*.49f);oval(q,{.037f+.035f*u,.037f,.037f},33,c,X,6,4);}}
 if(inFight()&&!page&&!closeUp){
  if(Defense22::guard){V p=hero+Y*.08f,Vc=Defense22::window>0?V{.21f,2.2f,1.6f}:V{.8f,.48f,.13f};
   V dir=Defense22::guardDir;for(int i=0;i<18;i++){float a=turnTo(dir)-PI*.5f-1.0f+i*2.f/18;V x=flat(a)*.75f,y=flat(a+2.f/18)*.75f;streak(p+x,p+y,.026f,Vc);}
  }
  if(tracking&&Defense22::valid(Defense22::selected)){V p=foes[Defense22::selected].pos+Y*.08f;circle(p,.76f,.036f,{.24f,1.82f,1.53f},48);}
 }
 if(cameraMode!=1&&Transit30::present(zone)){
  int t=Transit30::town(zone);const auto &c=Society::s.cargo[t];bool blocked=c.item>=0&&!Polity23::routeAllowed(t,c.dest);
  for(int lane=0;lane<2;lane++)Transit30::vehicle(zone,weatherClock(),lane,c.amount,c.item,blocked);
 }
 if(Implant30::on(2)&&Implant30::marked>=0){V p=foes[Implant30::marked].pos+Y*.07f;for(int j=0;j<12;j++){V a=flat(j*PI/6),b=flat((j+1)*PI/6);rod(p+a*.62f,p+b*.62f,.017f,33,{1.4f,.18f,2.3f});}}
 if(Spirit85::enabled()&&story.path>=0&&!closeUp){
  if(Spirit85::forest())for(int i=0;i<Spirit85::count;i++){
   V p=Spirit85::altar(i);if(dxz(hero,p)>20)continue;p.y=floorY(p);
   V c=Spirit85::patrons[i].tint;float u=elapsed*.8f;
   circle(p+Y*.12f,1.1f,.025f,c*.48f,32);
   for(int k=0;k<4;k++){V q=p+flat(u+k*PI*.5f)*.85f+Y*(.56f+.18f*sinf(elapsed*2+k));meridian(q,X,Y,.17f,.019f,c*.7f,12,u+k,2);}
  }
  if(Spirit85::tier()>=2){
   V c={1.6f,.18f,2.2f};for(int k=0;k<4;k++){V q=hero+Y*(.55f+.3f*k)+flat(elapsed*2+k*1.6f)*.60f;oval(q,{.033f,.08f,.033f},33,c,X,6,4);}
  }
 }
 if(Age84::allyTime>0&&inFight()){
  V p=Age84::allyPos,c=Age84::tools[0].color;float f=.9f+.1f*sinf(elapsed*9);V a=p+Y*(.82f+.12f*sinf(elapsed*4)),dir=norm(planar(hero-p));if(len(dir)<.1f)dir=Z;V side=norm(cross(Y,dir));
  oval(a,{.23f,.38f,.23f},33,c*.42f*f,side,12,8);oval(a+Y*.44f,{.17f,.19f,.16f},33,c*.72f,side,12,8);
  for(int j=0;j<2;j++){V x=side*(j?-.18f:.18f);streak(a+x+Y*.14f,a+x*1.65f-Y*.18f,.032f,c);streak(a+x*.5f-Y*.24f,p+x*.6f+Y*.10f,.025f,c*.7f);}
  meridian(a+Y*.46f,side,Y,.27f,.018f,c,24,elapsed*3,4);circle(p+Y*.08f,.6f,.027f,c,32);
 }
 for(int j=0;j<2;j++)if(inFight()&&foes[j].hp>0&&(Age84::weak[j]>0||Age84::confuse[j]>0)){V p=foes[j].pos+Y*2.12f, c=Age84::confuse[j]>0?Age84::tools[1].color:Age84::tools[0].color;meridian(p,X,Z,.25f,.025f,c,18,elapsed*4,3);}
 CombatFX::draw();
 castCount=nv;glBindBuffer(ARRAY,castBuffer);
 Tech33::perf.uploadBytes=uint64_t(nv)*sizeof(Vertex);
 glBufferData(ARRAY,nv*sizeof(Vertex),castData,0x88e0);verts=nullptr;
 Skin20::GPU34::endFrame();
}
void drawCast(){
 glBindVertexArray(castVAO);
 if(showWire20&&prog==world)glPolygonMode(0x0408,0x1b01);
 glDrawArrays(TRI,0,castCount);Skin20::GPU34::draw();Sculpt::draw();
 if(showWire20&&prog==world)glPolygonMode(0x0408,0x1b02);
}
