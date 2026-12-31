// Hierarchical local-space rig. Limb endpoints are solved in world space, then
// stored in the parent frame. Positions below drive the body mesh and attachments.
namespace Rig {
enum Id {Root,Pelvis,Spine,Chest,Neck,Head,LClavicle,RClavicle,
 LShoulder,LElbow,LWrist,LHand,RShoulder,RElbow,RWrist,RHand,
 LHip,LKnee,LAnkle,LToe,RHip,RKnee,RAnkle,RToe,
 LHeel,RHeel,LFinger,RFinger,LThumb,RThumb,Mount,Grip,Blade,LDigits, RDigits=LDigits+14,BaseCount=RDigits+14, LUpperTwist=BaseCount,LForeTwist,LElbowCorrect,RUpperTwist,RForeTwist,RElbowCorrect,LThighTwist,LShinTwist,LKneeCorrect,RThighTwist,RShinTwist,RKneeCorrect,LFoot,RFoot,LToeFlex,RToeFlex,LCoatA,LCoatB,LCoatC,RCoatA,RCoatB,RCoatC, LTips, RTips=LTips+5, Jaw=RTips+5, LBrow,RBrow, LLid,RLid, LEye,REye,Count};
struct Frame{
 V x,y,z;
 V world(V p)const{return x*p.x+y*p.y+z*p.z;}
 V local(V p)const{return {dot(x,p),dot(y,p),dot(z,p)};}
 Frame compose(Frame b)const{return {world(b.x),world(b.y),world(b.z)};}
 Frame unrotate(Frame b)const{return {local(b.x),local(b.y),local(b.z)};}
};
Frame angles(float yaw=0,float pitch=0,float roll=0){
 float a=cosf(yaw),b=sinf(yaw),c=cosf(pitch),d=sinf(pitch),e=cosf(roll),f=sinf(roll);
 Frame twist={{a,0,-b},Y,{b,0,a}},bend={X,{0,c,d},{0,-d,c}},lean={{e,f,0},{-f,e,0},Z};
 return twist.compose(bend).compose(lean);
}
// Same local pose for sheathed blade and scabbard. Keep the back clear for the drum.
V sheathed(int w){
 if(w==6)return norm({.31f,.88f,-.21f});
 if(w==0||w==2)return norm({.103f,-.68f,-.84f});
 return norm({.074f,-1.f,-.41f});
}
struct Joint{int parent;V delta,p;Frame local,world;};
struct Pose {
 Joint j[Count];int role;
 V pt(int i)const{return j[i].p;}
 void add(int id,int parent,V offset,Frame spin=angles()){
  auto& f=j[parent];j[id]={parent,offset,f.p+f.world.world(offset),spin,f.world.compose(spin)};
 }
 // Preserve the solved point while choosing an anatomically aligned frame.
 void frameAt(int id,Frame f){j[id].world=f;}
 void worldAdd(int id,int parent,V p,Frame f){
  j[id]={parent,j[parent].world.local(p-j[parent].p),p,j[parent].world.unrotate(f),f};
 }
 Frame blendFrame(Frame a,Frame b,float t){
  V y=norm(mix(a.y,b.y,t)),x=mix(a.x,b.x,t);
  x=norm(x-y*dot(x,y));if(len(x)<.1f)x=norm(cross(y,a.z));
  return {x,y,norm(cross(x,y))};
 }
 void layers(float phase,float motion,float run,float cut,float cast,float speak){
  for(int k:{-1,1}){
   int arm=k<0?LShoulder:RShoulder,hip=k<0?LHip:RHip;
   for(int type=0;type<2;type++){
    int a=type?hip:arm,tw=type?(k<0?LThighTwist:RThighTwist):(k<0?LUpperTwist:RUpperTwist);
    Frame u=j[a].world,l=j[a+1].world;
    float twist=type?.08f*motion*sinf(phase+k):(.11f*motion*sinf(phase+k)+.24f*cut+.17f*cast)*k;
    worldAdd(tw,a,mix(pt(a),pt(a+1),.5f),u.compose(angles(twist*.42f)));
    worldAdd(tw+1,a+1,mix(pt(a+1),pt(a+2),.5f),l.compose(angles(twist)));
    worldAdd(tw+2,a,pt(a+1),blendFrame(u,l,.5f));
   }
   int foot=k<0?LFoot:RFoot,flex=k<0?LToeFlex:RToeFlex,heel=k<0?LHeel:RHeel;
   V z=norm(pt(hip+3)-pt(heel)),x=norm(cross(z,Y));
   if(dot(x,j[Root].world.x)<0)x=-x;
   V y=norm(cross(z,x));if(dot(y,Y)<0)y=-y;
   // Right-handed foot frame; use x cross y = z.
   x=norm(cross(y,z));
   Frame f={x,y,z};
   V c=(pt(hip+3)+pt(heel))*.5f;
   worldAdd(foot,hip+2,c,f);
   float toeCurl=.12f*motion*mx(0,-Gait19::sample(phase+(k<0?PI:0),run).roll);
   worldAdd(flex,foot,c+z*.057f,f.compose(angles(0,-toeCurl)));
   int coat=k<0?LCoatA:RCoatA;
   float wave=sinf(phase+(k<0?PI:0));
   Frame p=j[Pelvis].world;
   V start=pt(Pelvis)+p.world({k*.13f,-.017f,0});
   float bend=wave*.30f*motion+.055f*sinf(elapsed*2.7f+k)+.11f*run;
   float spread=k*(.07f+.13f*motion+.16f*run);
   if(Anim35::enabled&&Mocap36::enabled&&Mocap36::secondary&&role==6&&Anim35::ordinary()){
    bend+=Mocap36::visual.pitch*.70f+Mocap36::visual.strap*.28f;
    spread+=Mocap36::visual.roll*(.56f+.18f*k);
   }
   worldAdd(coat,Pelvis,start,p.compose(angles(0,bend*.55f,spread*.45f)));
   add(coat+1,coat,{0,-.155f,0},angles(0,bend*.35f,spread*.4f));
   add(coat+2,coat+1,{0,-.155f,0},angles(0,bend*.32f,spread*.35f));
   // Independent hand and phalanx frames, including distal tips.
   int palm=arm+3,digits=k<0?LDigits:RDigits,tips=k<0?LTips:RTips;
   V axis=norm(pt(palm)-pt(arm+2));
   // Reach-to-mount can put palm and wrist at the same point. Retain an
   // anatomical forearm direction instead of emitting a zero rotation frame.
   if(len(axis)<.999f)axis=norm(pt(arm+2)-pt(arm+1));
   if(len(axis)<.999f)axis=-Y;
   V across=norm(j[Root].world.z-axis*dot(j[Root].world.z,axis));
   if(len(across)<.1f)across=norm(j[Root].world.x-axis*dot(j[Root].world.x,axis));
   Frame hand={across,axis,norm(cross(across,axis))};frameAt(palm,hand);
   auto along=[&](V a,V b){V y=norm(b-a);if(len(y)<.5f)y=hand.y;V x=across-y*dot(across,y);if(len(x)<.1f)x=cross(y,hand.z);if(len(x)<.1f)x=cross(y,hand.y);x=norm(x);return Frame{x,y,norm(cross(x,y))};};
   for(int d=0;d<5;d++){
    int n=digits+(d<4?d*3:12),segments=d<4?3:2;
    for(int j=0;j<segments-1;j++)frameAt(n+j,along(pt(n+j),pt(n+j+1)));
    int last=n+segments-1;V dir=j[last-1].world.y;
    frameAt(last,j[last-1].world);
    worldAdd(tips+d,last,pt(last)+dir*(d==4?.019f:.015f),j[last].world);
   }
  }
  Frame f=j[Head].world;V p=pt(Head);
  auto face=[&](int id,V at,Frame spin=angles()){worldAdd(id,Head,p+f.world(at),f.compose(spin));};
  float beat=elapsed*(1.42f+.035f*role)+role*1.37f+.32f*sinf(elapsed*.87f+role);
  float blink=powf(mx(0,cosf(beat)),106.f);
  float inflection=speak*(.56f+.44f*sinf(elapsed*3.1f+role));
  float syllable=mx(0.f,.55f*sinf(elapsed*12.3f+role)+.31f*sinf(elapsed*19.7f+role*.3f)+.14f)*(.75f+.25f*cosf(elapsed*3.4f+role));
  face(Jaw,{0,-.080f,.046f},angles(0,(.028f+.155f*syllable)*speak+.052f*cast+.012f*motion));
  face(LBrow,{-.044f,.025f,.093f},angles(0,0,.08f*cut+.069f*inflection));face(RBrow,{.044f,.025f,.093f},angles(0,0,-.08f*cut-.053f*inflection));
  face(LLid,{-.044f,-.003f,.102f},angles(0,blink*.5f));face(RLid,{.044f,-.003f,.102f},angles(0,blink*.5f));
  face(LEye,{-.044f,-.003f,.081f});face(REye,{.044f,-.003f,.081f});
  // Preserve hierarchical local transforms after reorienting solved hand bones.
  for(int i=1;i<Count;i++){auto &b=j[i];auto &p=j[b.parent];b.delta=p.world.local(b.p-p.p);b.local=p.world.unrotate(b.world);}
 }
 // Solve a two-link chain on the plane defined by the pole vector.
 void reach(int base,V target,V pole,float a,float b){
  V p=pt(base),dir=norm(target-p);if(len(dir)<.5f)dir=-Y;
  float l=lim(len(target-p),fabsf(a-b)+.002f,a+b-.0004f);
  V perp=pole-dir*dot(pole,dir);
  if(len(perp)<.001f)perp=cross(dir,j[Root].world.x);
  if(len(perp)<.001f)perp=cross(dir,j[Root].world.z);
  perp=norm(perp);float along=(l*l+a*a-b*b)/(2*l);
  V mid=p+dir*along+perp*sqrtf(mx(0,a*a-along*along));
  V normal=norm(cross(dir,perp));
  auto point=[&](int i,V axis){
   auto& bone=j[i];auto& par=j[bone.parent];
   Frame f={normal,-axis,norm(cross(normal,-axis))};
   bone.local=par.world.unrotate(f);bone.world=par.world.compose(bone.local);
  };
  point(base,norm(mid-p));add(base+1,base,{0,-a,0});
  point(base+1,norm(p+dir*l-mid));add(base+2,base+1,{0,-b,0});
 }
 void build(V pos,float angle,int who,float phase,float motion,int index,float heft,float sample=-1){
  role=who;bool player=who==6,sentry=who==5,king=who==7,enemy=sentry||king;
  V right=flat(angle),front=cross(Y,right);
  Frame axes={right,Y,front};
  j[Root]={-1,pos,pos,axes,axes};
  // Animation layers sample distance, attack time, local floor and the
  // sheathing clock separately. All positions below are in scene metres.
  float run=player?Kit::run:enemy?lim((motion-.72f)*1.7f):0,dtalk=!enemy&&!player&&dxz(pos,hero)<3.1f&&page?1.f:0.f;
  bool shade=who==8;
  float pivot=player&&!Raid24::active&&!Kit::open&&Motion26::valid?Motion26::turnBlend:0.f;
  float natural=lim(motion);motion=lim(mx(motion,pivot*.32f));float step=cosf(phase)*motion,drop=player&&evade>0?sinf(evade*PI/.25):0;
  float u=player&&swing>0&&swingTime>0&&(inFight()||practiceTime>0)?lim(1-swing/swingTime):0;
  if(sample>=0)u=sample;
  float cut=player?sinf(PI*u):enemy&&foes[index].slash>0?sinf(PI*foes[index].slash/.295f):0;
  float wind=king?(fight.pattern?1-lim(fight.clock/fight.limit):0):(sentry||shade)&&foes[index].wind>0?lim((1.64f-foes[index].wind)*2.1f):0;
  float guard22=player?Defense22::pose:0.f;
  float hurt=player?lim(skill.injury/.32f):enemy?lim(foes[index].hit/.30f):0;
  float cast=player?(Feel21::pending>=0?.36f+.64f*(1-Feel21::wind/Feel21::windTotal):castTimer>0?sinf(PI*lim(castTimer/.69f)):0):0;
  float take=player?mx(0,sinf(PI*Kit::gesture/.66f)):0;
  float draw=player?(Kit::open?1:Kit::draw):0;
  
  auto ease=[](float t){return Grove::fade(t);};
  float reachBack=ease(draw/.29f),armed=ease((draw-.30f)/.7f);
  float swap=sinf(armed*PI);
  int w=player?Kit::weapon():0;
  bool ranged=Kit::ranged(w),thrust=w==3||w==5||w==6,heavy=attackType==1;
  float swingSide=(combo==2&&!heavy)?-1.f:1.f;
  float windup=ease(u/.29f),strike=ease((u-.29f)/.33f),recover=1-ease((u-.64f)/.36f);
  float sweep=(windup-1.91f*strike)*recover*swingSide;
  float lift=windup*(1-strike);
  float hit=sin(PI*strike);
  float sway=.009f*sinf(elapsed*1.77f+who)+.003f*sinf(elapsed*2.91f+who*1.4f);
  float turning=player&&!Raid24::active&&Motion26::valid?Motion26::turnLean:0.f;
  float inertial=player&&!Raid24::active&&Motion26::valid?Motion26::accelLean:0.f;
  float turn=player?(thrust?.45f:.89f)*sweep+.36f*swap:enemy?.32f*(wind-cut):.08f*sinf(elapsed*1.08+who);
  if(player&&ranged){sweep*=.13f;lift*=.13f;turn*=.19f;}
  float smith=player&&Relic::work.mode?1.f:0.f,hammer=.5f+.5f*cosf(Relic::work.time*TAU*2.25f);
  float reaction=enemy?Feel21::reactions[index].life/.30f*Feel21::reactions[index].strength:0;
  float fall=enemy?dot(Feel21::reactions[index].dir,front)*reaction:0;
  float tilt=enemy?dot(Feel21::reactions[index].dir,right)*reaction:0;
  float sneak=player?Polity23::crouchMix:0.f;
  float squat=(player?Raid24::rise*.27f:0)+.32f*sneak+guard22*.085f+drop*.244f+hurt*.057f+.047f*hit+.053f*take+smith*.06f;
  float crouch=.19f*sneak+(king&&foes[0].stun>0?.22f:sentry&&Defense22::brains[index].exposed>0?.26f:0);
  float speak=dtalk*(page?.88f:.4f),nod=speak*sinf(elapsed*4.8+who);
  bool capture36=Anim35::enabled&&Mocap36::enabled&&(player?Anim35::ordinary():!enemy&&!shade&&!Raid24::active);
  int identity36=Living::activeID>=0?Living::activeID:who*13+index;
  Mocap36::Features36 capture{};
  if(capture36)capture=Mocap36::locomotion(phase,natural,run,sneak,pivot,elapsed,identity36,player);
  bool useM2M=player&&Anim35::enabled&&M2MActions::enabled&&!Raid24::active&&!Drum24::open&&!Kit::open&&!smith;
  bool enemyM2M=enemy&&Anim35::enabled&&M2MActions::enabled&&!Raid24::active;
  float slashW=useM2M&&!ranged&&!thrust&&cut>.01f?Grove::fade(cut/.22f):0.f;
  float blockW=useM2M&&!ranged?lim(guard22*(1.f-slashW)):0.f;
  float rollW=useM2M&&evade>.001f?lim(drop):0.f;
  int slashClip=heavy?M2MActions::HeavySlam:combo==2?M2MActions::SlashB:combo==3?M2MActions::SlashC:M2MActions::Slash;
  float slashMirror=(slashClip==M2MActions::Slash&&swingSide<0)?-1.f:1.f;
  M2MActions::Pose m2mSlash=slashW>0?M2MActions::sample(slashClip,u):M2MActions::Pose{};
  M2MActions::Pose m2mBlock=blockW>0?M2MActions::sample(M2MActions::Block,.50f):M2MActions::Pose{};
  M2MActions::Pose m2mRoll=rollW>0?M2MActions::sample(M2MActions::Roll,1.f-lim(evade/.25f)):M2MActions::Pose{};
  float eHitW=enemyM2M&&hurt>.02f?lim(hurt):0.f;
  float eSlamW=enemyM2M&&(wind>.02f||cut>.02f)?lim(mx(wind,cut)*(1.f-eHitW*.7f)):0.f;
  M2MActions::Pose m2mEHit=eHitW>0?M2MActions::sample(M2MActions::HitChest,1.f-hurt):M2MActions::Pose{};
  M2MActions::Pose m2mESlam=eSlamW>0?M2MActions::sample(M2MActions::HeavySlam,cut>.02f?.48f+cut*.48f:wind*.48f):M2MActions::Pose{};
  float m2mPelvis=m2mSlash.pelvisY()*slashW*.50f+m2mBlock.pelvisY()*blockW*.40f+m2mRoll.pelvisY()*rollW*.28f+m2mEHit.pelvisY()*eHitW*.35f+m2mESlam.pelvisY()*eSlamW*.35f;
  float m2mSpineP=m2mSlash.spinePitch()*slashW*.34f+m2mBlock.spinePitch()*blockW*.38f+m2mRoll.spinePitch()*rollW*.48f+m2mEHit.spinePitch()*eHitW*.65f+m2mESlam.spinePitch()*eSlamW*.45f;
  float m2mSpineR=m2mSlash.spineRoll()*slashMirror*slashW*.35f+m2mBlock.spineRoll()*blockW*.35f+m2mRoll.spineRoll()*rollW*.35f+m2mEHit.spineRoll()*eHitW*.4f+m2mESlam.spineRoll()*eSlamW*.3f;
  float m2mTwist=m2mSlash.shoulderTwist()*slashMirror*slashW*.42f+m2mBlock.shoulderTwist()*blockW*.28f+m2mRoll.shoulderTwist()*rollW*.25f+m2mEHit.shoulderTwist()*eHitW*.4f+m2mESlam.shoulderTwist()*eSlamW*.45f;
  float m2mHeadP=m2mSlash.headPitch()*slashW*.32f+m2mBlock.headPitch()*blockW*.25f+m2mRoll.headPitch()*rollW*.42f+m2mEHit.headPitch()*eHitW*.55f+m2mESlam.headPitch()*eSlamW*.32f;
  float weight36=capture36?(player?(1-Grove::fade(cut/.32f))*(1-Grove::fade(drop/.3f)):1.f):0.f;
  float pelvis36=Gait19::pelvis(phase,run);
  if(capture36)pelvis36=lerp(pelvis36,.018f+lim(capture.v[0],-.055f,.065f),weight36*.78f);
  float weightShift=sinf(phase)*motion;
  float crossBody=sinf(phase+.28f+.095f*run)*motion;
  float easeIdle=(1-motion)*(1-drop)*(1-cut)*(1-sneak);
  float breath58=(.65f*sinf(elapsed*1.81f+who)+.35f*sinf(elapsed*2.14f+.27f*who))*easeIdle;
  float rest58=.008f*sinf(elapsed*.77f+who)*easeIdle;
  add(Pelvis,Root,{.038f*weightShift+rest58,lerp(.950f,lerp(.837f,.813f,run)+pelvis36,motion)-squat+m2mPelvis+sway*.24f,-.014f*run},angles(-step*.095f-.038f*crossBody,.022f*motion+.065f*run,lerp(.047f*weightShift,lim(-capture.v[4],-.12f,.12f),weight36*.75f)));
  // Solve both ankle targets before building upper-body hierarchy, allowing
  // the pelvis to lower just enough to keep a planted leg inside its reach.
  bool terrainIK=Anim35::enabled&&player&&Anim35::ordinary()&&Motion26::valid&&drop<.1f&&cut<.2f;
  Anim35::Guide targets[2]{};
  if(terrainIK){
   float correction=0;
   for(int i=0;i<2;i++){
    auto &g=targets[i];g=Anim35::guide(i,pos,angle,phase,motion,run,sneak,drop,cut,guard22,Motion26::travel);
    g.ankle=Anim35::attach(i,pos,g.ankle,lim(natural+pivot*.45f)*(1-.6f*sneak));
    Anim35::ground(g,pos);
    V hip=pt(Pelvis)+j[Pelvis].world.world({i==0?-.109f:.109f,0,0});
    float h=dxz(hip,g.ankle),allowed=sqrtf(mx(.002f,sq(.851f)-h*h));
    correction=mx(correction,hip.y-g.ankle.y-allowed);
   }
   correction=lim(correction,0,.13f);
   j[Pelvis].p.y-=correction;j[Pelvis].delta.y-=correction;
  }
  add(Spine,Pelvis,{0,.218f,0},angles(.11f*step+.060f*crossBody+.31f*turn+turning*.52f-weight36*lim(capture.v[3],-.16f,.16f)*.48f-m2mTwist*.46f,.029f*motion+.168f*run+weight36*lim(capture.v[1],-.16f,.17f)*.66f+.09f*cut+.52f*drop-.21f*hurt-.26f*fall+crouch+.26f*take+.12f*guard22+inertial*.65f+m2mSpineP*.52f));
  add(Chest,Spine,{0,.227f+.38f*sway+.0038f*breath58,0},angles(.13f*step+.45f*turn-.11f*cast+turning*.86f-weight36*lim(capture.v[3],-.16f,.16f)*.52f-m2mTwist*.54f,.156f*hit+.31f*drop+.12f*wind+sway+crouch+.25f*take-.086f*lift+smith*.24f+inertial*.35f+m2mSpineP*.48f,lerp(-.055f*weightShift,lim(capture.v[2],-.13f,.13f),weight36*.72f)-.091f*cut+.12f*hurt+.23f*tilt-turning*.70f+m2mSpineR));
  add(Neck,Chest,{0,.171f,.009f},angles(-.28f*turn+turning*.75f,-drop*.31f-.06f*motion));
  add(Head,Neck,{0,.142f,.018f},angles(.062f*sinf(elapsed*.72+who*.71f)-.22f*turn,-sway-.09f*run+.018f*sinf(elapsed*1.02f)+weight36*lim(capture.v[5],-.16f,.16f)*.58f-.07f*cut+.086f*nod+.11f*take+m2mHeadP,.04f*speak));
  add(Mount,Chest,(w==0||w==2)?V{.289f,-.274f,.133f}:V{.275f,.251f,-.247f});
  V mount=pt(Mount);
  V rest=j[Chest].world.world(sheathed(w));
  V blade=norm(Y*(.72+wind-.94*cut)+right*(.64-1.78*cut)+front*(.38+.34*cut));
  if(player){
   V base=w==2?V{.51,.1,.85}:thrust?V{-.62,.31,.88}:V{.58,.8,.34};
   if(!thrust&&!ranged&&!Kit::open){
    V carry=w==2?V{.48f,-.65f,.45f}:V{.46f,-.48f,.66f};
    base=mix(carry,base,inFight()?.48f:.12f);base=mix(base,V{.39f,-.59f,-.22f},run*.75f);
    base.x+=.045f*weightShift;base.y+=.035f*sinf(phase)*(Anim35::enabled?motion:1.f);
   }
   V cock=heavy||w==1?V{.28,1.12,-.78}:V{1.1f*swingSide,.19,-.43};
   V finish=heavy||w==1?V{-.49,-.79,.44}:V{-1.2f*swingSide,-.21,.36};
   if(thrust){cock={-.52,.33,1};finish={-.24,-.22,1};}
   V arc=mix(mix(cock,V{thrust?-.28f:0,.02,1},ease(strike*2)),finish,ease(strike*2-1));
   V attack=norm(mix(base,arc,windup*recover));
   if(ranged)attack=norm(V{(w==4?.11f:-.10f)+.075f*Feel21::kickSide,.035f+.12f*hit+.36f*Feel21::kick,1});
   else if(Feel21::guardRecoil>.01f)attack=norm(mix(attack,V{.38f,.68f,-.30f},Feel21::guardRecoil*.7f));
   if(guard22>0)attack=norm(mix(attack,ranged?V{-.20f,.61f,.78f}:V{.77f,.64f,.13f},guard22));
   if(Kit::open)attack=thrust?V{-.61f,.61f,.51f}:V{.74f,.56f,.07f};
   V carried=norm(axes.world(attack));
   blade=norm(mix(rest,carried,armed)+right*(1.04f*swap)+front*(swap*.18f));
  }
  if(sentry&&index==1)blade=front;
  for(int k:{1,-1}){
   int hip=k<0?LHip:RHip,arm=k<0?LShoulder:RShoulder,clav=k<0?LClavicle:RClavicle;
   float s=k;
   auto gait=capture36&&weight36>.75f?Mocap36::gait(k<0?0:1,phase,run,sneak,player,identity36):Gait19::sample(phase+(k<0?PI:0),run);
   float leg=gait.travel*motion*(1-.42f*sneak),up=gait.lift*motion*(1-.45f*sneak),roll=gait.roll*motion;
   add(hip,Pelvis,{.109f*s,0,0});
   float stance=.108f+.045f*sneak+.029f*(1-motion)+.109f*drop+.035f*cut;
   V stepForward=front;
   if(player&&Motion26::valid&&len(Motion26::travel)>.004f&&!Drum24::open)
     stepForward=norm(mix(front,norm(Motion26::travel),.68f*(1-guard22*.65f)));
   if(capture36&&weight36>.75f&&!terrainIK&&!gait.planted){auto foot36=Mocap36::foot(k<0?0:1,phase,run,sneak,player,identity36);stance+=s*foot36.lateral*.38f*motion;}
   V foot=pos+right*(s*stance)+stepForward*leg+front*(.16f*drop*s-.072f*s*cut);
   V tip,back;
   if(terrainIK){
    const auto &g=targets[k<0?0:1];foot=g.ankle;tip=g.tip;back=g.heel;
   }else{
    if(player&&!Anim35::enabled&&!Kit::open&&!Raid24::active&&!Drum24::open&&drop<.1f&&cut<.2f)
     foot=Motion26::plant(k<0?0:1,pos,foot,lim(natural+pivot*.45f)*(1-.6f*sneak));
    float surface=zone==3?lim(Grove::level(foot)-pos.y,-.13f,.21f):0;
    foot.y+=.111f+up+surface+mx(0,-roll)*.105f;
    V out=stepForward*cosf(roll)+Y*sinf(roll),down=Y*cosf(roll)-stepForward*sinf(roll);
    tip=out*.163f-down*.057f;back=-out*.073f-down*.057f;
    if(zone==3){tip.y+=lim(Grove::level(foot+tip)-Grove::level(foot),-.042f,.051f);back.y+=lim(Grove::level(foot+back)-Grove::level(foot),-.042f,.051f);}
   }
   reach(hip,foot,front+right*(s*.125f),.427,.433);
   add(hip+3,hip+2,j[hip+2].world.local(tip));
   add(s<0?LHeel:RHeel,hip+2,j[hip+2].world.local(back));
   float rise=s>0?(.051f*lift+.068f*swap):.028f*cast;
   float follow58=motion*s*sinf(phase-.41f-.16f*run);
   add(clav,Chest,{.104f*s,.056f+.013f*s*step+.0026f*breath58,.009f*follow58},angles(.036f*follow58,0,s*(rise*5.f+.018f*breath58)));
   add(arm,clav,{(.220f*heft-.104f)*s,-.023f,.016f*step*s});
   V origin=pt(arm),goal={.040f*s+.010f*s*motion,-.576f+.038f*motion+.057f*fabsf(step)+.23f*run,.025f+.028f*motion-leg*(.77f+.34f*run)+.102f*run};
   if(Anim35::enabled&&player&&k>0&&!thrust&&!ranged){
    // Drawn sword adds damped carry rather than full empty-hand swing.
    goal.z=lerp(goal.z,.07f,armed*.58f);goal.x+=armed*.034f;
   }
   goal.y+=.021f*sinf(phase+1.1f)*motion+.042f*mx(0.f,-leg)*motion;
   goal.z+=.015f*sinf(phase+.6f+s*PI*.5f)*motion+.023f*follow58;
   goal.y+=.011f*motion*sinf(2*phase-.83f)+s*rest58*.51f;
   goal.x+=s*.014f*sinf(elapsed*2.4f+who);
   float arm36=0;
   if(capture36){
    arm36=.78f*weight36;
    if(player)arm36*= (1-cast)*(1-take)*(1-guard22)*(1-drop)*(k>0?1-reachBack:thrust?1-armed:1);
    V observed=capture.wrist(k<0?0:1);
    observed.x=lim(observed.x,k<0?-.24f:-.15f,k<0?.15f:.24f);
    observed.y=lim(observed.y,-.60f,.22f);observed.z=lim(observed.z,-.29f,.55f);
    goal=mix(goal,j[Chest].world.local(axes.world(observed)),lim(arm36));
   }
   if(!enemy&&!player){
    if(Living::activeTask>=0){
     V neutral=goal;int task=Living::activeTask;float hit=.5f+.5f*sinf(elapsed*5.6f+Living::activeID);
     hit=hit*hit*(3-2*hit);
     if(task==Living::MEET)goal=s>0?V{.06f,-.32f+.20f*sinf(elapsed*2+who),.35f}:V{-.06f,-.49f,.13f};
     else if((Living::activeJob==Living::CARRY&&task==Living::WALK)||task==Living::CARRY)goal={-.055f*s,-.22f,.38f};
     else if(task==Living::FORGE)goal=s>0?V{-.06f,-.10f+hit*.30f,.37f}:V{.03f,-.32f,.36f};
     else if(task==Living::HERB)goal={.02f*s,-.52f+.12f*hit,.23f};
     else if(task==Living::REPAIR)goal={-.035f*s,-.26f+.035f*sinf(elapsed*3.8f+s),.36f+.035f*sinf(elapsed*4.1f+s)};
     else if(task==Living::TRADE)goal=s>0?V{-.055f,-.30f+.06f*sinf(elapsed*2.4f),.37f+.045f*hit}:V{.035f,-.26f,.30f};
     else if(task==Living::RITUAL)goal={-.04f*s,-.21f,.40f};
     else if(Living::activeJob==Living::WATCH)goal={.07f*s,-.30f,.37f};
     if(Anim35::enabled)goal=mix(neutral,goal,Living::activeWeight);
    }
    float gesture=mx(0,sinf(1.98f*elapsed+who+1.77f*s))*speak*(1-motion);
    goal=mix(goal,V{-.153f*s,-.167f+.148f*nod,.392f},gesture);
    if(shade)goal={s*.158f,wind*.56f-.27f,.28f+.27f*wind};
   }
   if(k>0&&enemy){
    goal={.048f-.48f*cut,-.185f+.46f*wind+cut*.31f,.409f+.205f*cut-.08f*wind};
    if(eSlamW>0)goal=mix(goal,m2mESlam.wrist(1),eSlamW*.45f);
    if(eHitW>0)goal=mix(goal,m2mEHit.wrist(1),eHitW*.40f);
   }
   if(k<0&&player){
    goal=mix(goal,V{-.056f,.058f,.653f},cast);
    goal=mix(goal,V{.186f,-.391f,.58f},take);
    if((!Anim35::enabled||Kit::open)&&thrust&&armed>0){
     V target=pt(RHand)+blade*.415f;
     goal=mix(goal,j[Chest].world.local(target-origin),armed*(1-cast));
    }
   }
   if(player&&k<0&&guard22>0)goal=mix(goal,V{.11f,-.02f,.43f},guard22);
   if(player&&k<0&&(blockW>0||rollW>0)){
    V mw=blockW>0?m2mBlock.wrist(0):m2mRoll.wrist(0);
    goal=mix(goal,mw,(blockW>0?blockW*.42f:rollW*.45f));
   }
   if(smith){int job=Relic::work.kind;
    if(job<=2)goal=k>0?V{-.07f,-.36f+hammer*.51f,.38f+hammer*.04f}:V{.03f,-.34f,.41f};
    else if(job==4)goal=k>0?V{-.10f,-.26f+.07f*sinf(elapsed*6),.41f}:V{.10f,-.34f,.40f};
    else goal=V{-.065f*s,-.15f+.08f*sinf(elapsed*4+s),.40f};
   }
   if(k<0&&king)goal={-.39f,.11f+wind*.43f,.28f};
   if(k<0&&sentry&&index==1)goal={.378f,-.108f,.452f};
   goal.y+=.17*drop;
   V target=origin+j[Chest].world.world(goal);
   V support{};float supportWeight=0;
   if(k>0&&player){
    V stance={.047f+.25f*sweep-.29f*hit,-.188f+.15f*lift+.096f*hit,.391f+.223f*hit};
    if(heavy||w==1)stance={.052f+.12f*sweep-.26f*hit,-.188f+.586f*lift+.072f*hit,.383f+.25f*hit-.206f*lift};
    if(thrust)stance={-.093f,-.236f+.104f*hit,.165f+.369f*hit-.24f*lift};
    if(ranged)stance={-.139f,-.064f,.416f-.045f*hit};
    if(!thrust&&!ranged&&!Kit::open){
     // Relax the elbow while carrying; only wind-up/contact restores attack pose.
     V carry={.11f+.028f*weightShift,-.40f+.12f*run,.13f-leg*.28f+.08f*run};
     stance=mix(carry,stance,mx(windup*recover,inFight()?.38f:0.f));
    }
    if(slashW>0){V sw=m2mSlash.wrist(1);sw.x*=slashMirror;stance=mix(stance,sw,slashW*.52f);}
    if(guard22>0){stance=mix(stance,V{-.14f,.015f,.43f},guard22);if(blockW>0)stance=mix(stance,m2mBlock.wrist(1),blockW*.46f);}
    if(rollW>0)stance=mix(stance,m2mRoll.wrist(1),rollW*.45f);
    if(Kit::open&&!thrust)stance={.066f,-.279f,.263f};
    V posed=origin+j[Chest].world.world(stance);
    V reachPoint=mount+right*(swap*.37f)+Y*(swap*.27f);
    target=mix(target,mix(reachPoint,posed,armed),reachBack);
   }
   if(Anim35::enabled&&player&&k<0&&thrust&&!smith&&!Kit::open&&!Drum24::open&&!Evac25::carrying()&&!Raid24::active){
    supportWeight=Grove::fade((draw-.42f)/.46f)*(1-cast)*(1-guard22*.8f)*(1-take);
    V rightHand=pt(RHand);
    // Sliding support grip within the authored forward grip region. This
    // avoids driving the wrist beyond its 0.614 m two-link reach.
    float along=lim(dot(origin-rightHand,blade),w==5?.24f:.12f,w==5?.43f:.44f);
    support=rightHand+blade*along;
    V axis=norm(support-origin);
    V wrist=support-axis*.061f;
    target=mix(target,wrist,supportWeight);
   }
   if(player&&(Drum24::open||Age84::rhythm)){
    auto tr=j[Chest].world;V ctr=pt(Chest)-tr.x*.115f-tr.y*.18f+tr.z*.37f;
    float sw=Drum24::swing;V spot=ctr+tr.x*(Drum24::lane==1?.19f:Drum24::lane==3?-.19f:0)+tr.y*(Drum24::lane==2?-.15f:.025f);
    target=k<0?ctr-tr.x*.22f-tr.y*.04f-tr.z*.09f:spot+tr.x*.22f+tr.z*(.21f-.13f*sw)+tr.y*(.15f-.065f*sw);
   }
   if(player&&Evac25::carrying()&&!Drum24::open){
    auto tr=j[Chest].world;target=pt(Chest)+tr.x*(k*.25f)-tr.y*.47f+tr.z*.30f;
   }
   V oldPole=right*(s*.57f)-front*.65f-Y*.43f+Y*(player&&s>0?swap*1.6f:0);
   float pole36=arm36*(Living::activeTask>=0&&Living::activeTask!=Living::WALK?1-Living::activeWeight:1)*.55f;
   V observedPole=axes.world(capture.elbow(k<0?0:1));
   V armPole=mix(oldPole,observedPole,pole36);
   reach(arm,target,armPole,.312,.302);
   V grip=norm(pt(arm+2)-pt(arm+1));
   V delta=norm(grip-Y*.74)*.059f;
   if(player&&k>0)delta=mix(delta,mount-pt(arm+2),reachBack*(1-ease(armed*4)));
   if((!Anim35::enabled||Kit::open)&&thrust&&k<0&&armed>.95f&&cast<.07f){
    V dest=pt(RHand)+blade*.415f-pt(arm+2);
    delta=norm(dest)*mn(.079,len(dest));
   }
   if(supportWeight>0){
    V dest=support-pt(arm+2);V handOffset=norm(dest)*lim(len(dest),.043f,.077f);
    delta=mix(delta,handOffset,supportWeight);
   }
   add(arm+3,arm+2,j[arm+2].world.local(delta));
   float close=enemy?1.f:player?(k>0?reachBack:thrust?armed:cast):.19f;
   add(k<0?LFinger:RFinger,arm+3,j[arm+3].world.local(-Y*(.084f-.044f*close)-right*(s*.046f*close)+front*.022f));
   add(k<0?LThumb:RThumb,arm+3,j[arm+3].world.local(front*.049f-Y*.024f-right*(s*.039f*close)));
   // Fingers: four three-segment chains and a two-segment thumb.
   int first=k<0?LDigits:RDigits,palm=arm+3;
   V axis=norm(pt(palm)-pt(arm+2));
   if(len(axis)<.999f)axis=-Y;
   V across=norm(front-axis*dot(front,axis));
   if(len(across)<.999f)across=norm(right-axis*dot(right,axis));
   V curl=norm(cross(axis,across))*s;
   for(int digit=0;digit<4;digit++){
    int bone=first+digit*3;float width=(digit-1.5f)*.018f;
    float length=(digit==0?.81f:digit==3?.74f:1.f);
    V base=pt(palm)+axis*.035f+across*width;
    add(bone,palm,j[palm].world.local(base-pt(palm)));
    V a=norm(axis+curl*(.12f+.94f*close)),b=norm(axis*(1-.93f*close)+curl*(.12f+1.38f*close));
    add(bone+1,bone,j[bone].world.local(a*.030f*length));
    add(bone+2,bone+1,j[bone+1].world.local(b*.022f*length));
   }
   V thumb=axis*.014f+across*.042f+curl*.011f;
   add(first+12,palm,j[palm].world.local(thumb));
   add(first+13,first+12,j[first+12].world.local(norm(axis*.55f+across*.63f+curl*(.15f+close))*.034f));

  }
  int parent=player&&draw<.3f?Mount:RHand;
  add(Grip,parent,{0,0,0});
  add(Blade,Grip,j[Grip].world.local(blade*(player?Kit::arms[w].size:1.17f)));
  layers(phase,motion,run,cut,cast,speak);
  // Constrained rigid-body death fall. Maintain original skeleton lengths.
  if(Anim35::enabled&&Mocap36::enabled&&who==5&&index>=0&&index<2&&foes[index].hp<=0&&foes[index].death>0&&Mocap36::falls[index].active){
   auto &f=Mocap36::falls[index];float a=f.angle;
   V axis=norm(cross(Y,f.dir));V pivot=pt(Pelvis);
   float ground=floorY(pos),sink=(pivot.y-ground-.21f)*(1-cosf(a));
   auto spin=[&](V p){return p*cosf(a)+cross(axis,p)*sinf(a)+axis*dot(axis,p)*(1-cosf(a));};
   for(auto &b:j){b.p=pivot+spin(b.p-pivot)-Y*sink;b.world={spin(b.world.x),spin(b.world.y),spin(b.world.z)};}
   float correction=0;
   for(int id:{Head,Chest,Pelvis,LAnkle,RAnkle,LToe,RToe,LHand,RHand,LKnee,RKnee})correction=mx(correction,floorY(pt(id))+(id==Head?.10f:.045f)-pt(id).y);
   for(auto &b:j)b.p=b.p+Y*correction;
   for(int i=1;i<Count;i++){auto &b=j[i];auto &p=j[b.parent];b.delta=p.world.local(b.p-p.p);b.local=p.world.unrotate(b.world);}
  }
  if(player&&Raid24::active&&Raid24::lie>.001f){
   float a=Raid24::lie*PI*.5f;V axis=right,pivot=pos+Y*.9f;auto spin=[&](V p){return p*cosf(a)+cross(axis,p)*sinf(a)+axis*dot(axis,p)*(1-cosf(a));};
   for(auto &b:j){b.p=pivot+spin(b.p-pivot)-Y*(.63f*Raid24::lie);b.world={spin(b.world.x),spin(b.world.y),spin(b.world.z)};}
  }
 }
};
Pose cast[24];int total=0;
Pose &next(){if(total==24)fail("Rig limit");return cast[total++];}
}
