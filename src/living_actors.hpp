namespace Living {
V eventColor(int local){int type=eventType(local);return type==0?V{.16,2.8,2.9}:type==1?V{2.8,1.45,.23}:V{1.7,.42,3.2};}
void workshop(V p,int town){
 p=Grove::floor(p);V teal={.14,2.5,1.68},bronze={.68,.39,.14};
 box(p+Y*.49,{1.3,.94,.89},38,{.34,.29,.21},.05);
 box(p+Y*.99,{1.52,.15,1.04},39,bronze,.035);
 for(int k:{-1,1}){
  box(p+X*(k*.55f)+Y*.5,{.13,.86,.94},39,bronze,.03);
  streak(p+X*(k*.58f)-Z*.48f+Y*.27,p+X*(k*.58f)-Z*.48f+Y*.86,.028,teal);
 }
 box(p+Y*1.13,{.82,.13,.36},39,iron,.024);
 for(int k=-2;k<=2;k++){if(k+3>Society::s.town[town].arms[0]+Society::s.town[town].arms[1]+Society::s.town[town].arms[2])continue;V a=p+X*(k*.25f)+Z*.35f+Y*1.14f;
  tube(a,a+Y*.27,.073,.073,39,bronze,8);tube(a+Y*.09,a+Y*.19,.078,.078,33,teal,8);}
 // Four visible craft stations on one compound bench: anvil, fabric, copper and vials.
 V anvil=p+X*.48f-Z*.25f+Y*1.13f;box(anvil,{.31,.18,.27},39,iron,.025);box(anvil+Y*.11,{.48,.065,.21},39,iron,.018);
 V spool=p-X*.48f-Z*.21f+Y*1.17f;tube(spool,spool+Y*.23,.09,.09,38,{.61,.19,.09},12);
 for(float z:{-.08f,.04f,.16f}){V q=p-X*.21f+Z*z+Y*1.13f;oval(q,{.045,.09,.045},33,V{.29,1.25,.94},X,8,4);tube(q+Y*.07,q+Y*.11,.024,.025,39,gold,8);}
 auto&v=Relic::s.town[town];
 for(int k=0;k<Relic::lots;k++)if(v.used[k].code>=0){V a=p+X*((k%3-1)*.25f)+Z*(.34f+(k/3)*.12f)+Y*1.19f;tube(a,a+Y*.22f,.027,.01f,39,iron,8);rune(a+Y*.11f+Z*.019f,X*.033f,Y*.058f,k%3,33,amber,.007f);}
 if(v.cargo.item>=0){V a=p+X*.91f+Y*.21f;box(a,{.42,.42,.55},38,{.45,.25,.11},.02);rune(a-Z*.285f,X*.11f,Y*.13f,v.cargo.item%3,33,teal,.014f);}
 V sign=p-Z*.47+Y*1.66f;
 tube(p-Z*.47+Y*1.05f,sign-Y*.05,.035,.035,39,bronze);
 meridian(sign,X,Y,.46,.026,teal,36,elapsed*.6,4);
 rune(sign,X*.21,Y*.23,1,33,teal,.028);
}
void post(V p,int i){
 p=Grove::floor(p); V col=i%2?amber:Grove::glint[0];
 V a=p+X*1.7f;
 box(a+Y*.30,{.57,.60,.57},38,{.34,.2,.085},.03);
 box(a+Y*.72,{.45,.28,.42},39,iron,.022);
 tube(a+Y*.84,a+Y*1.72,.055,.055,39,gold,8);
 oval(a+Y*1.72,{.102,.19,.10},33,col,X,8,5);
 rune(a+Y*.72-Z*.23,X*.12,Y*.18,i%3,33,col,.023);
 int local=i-settlements();if(!eventActive(local))return;
 a=eventPos(local);col=eventColor(local);int type=eventType(local);
 if(type==1){box(a+Z*.65f+Y*.23,{.85,.46,.68},38,{.42,.29,.15},.03);box(a+Z*.65f+Y*.48,{.89,.06,.72},39,iron,.02);}
 meridian(a+Y*1.93f,X,Y,.36,.024,col,24,elapsed*.9f,4);
 meridian(a+Y*.05f,X,Z,.83,.018,col*.5f,30,-elapsed*.45f,4);
 for(int k=0;k<13;k++){
  float t=fmodf(elapsed*.94f+k*.077f,1.f);V dir=flat(k*2.399f+elapsed*(type==2?2.f:.3f));
  V p=a+Y*(.45f+1.8f*t)+dir*(.25f+.31f*t);V tint=col*(1-t)*.85f;
  streak(p,p+Y*.13f+dir*.09f,.016f,tint);
 }
}
void draw(){
 ensure();
 for(int h=0;h<hubs();h++)if(dxz(center(h),hero)<38){
  if(h<settlements())workshop(bench(h),Society::townID(Grove::field(),h));else post(center(h),h);
 }
 // Render only the closest people, preserving rig capacity for the player/enemies.
 struct Pick{float d;int id;Sample pose;};std::vector<Pick> close;close.reserve(people.size());
 float radius=quality==0?29:41;
 for(int i=0;i<int(people.size());i++){
  auto a=sample(i,Grove::w.seconds);++Tech33::perf.npcSamples;
  float d=Tech33::optimized?sq(hero.x-a.p.x)+sq(hero.z-a.p.z):dxz(hero,a.p);
  if(d<(Tech33::optimized?radius*radius:radius))close.push_back({d,i,a});
 }
 auto order=[](const Pick&a,const Pick&b){return a.d==b.d?a.id<b.id:a.d<b.d;};
 int limit=std::min(int(close.size()),quality==0?8:12);
 if(Tech33::optimized){std::partial_sort(close.begin(),close.begin()+limit,close.end(),order);close.resize(limit);}
 else std::sort(close.begin(),close.end(),order);
 int count=0;
 for(const auto &p:close){
  if(count>=limit||Rig::total>=17)break;
  count++;++Tech33::perf.npcs;
  auto a=p.pose;
  if(!Tech33::optimized){a=sample(p.id,Grove::w.seconds);++Tech33::perf.npcSamples;}
  auto &r=people[p.id];
  activeTask=a.task;activeJob=r.job;activeID=p.id;activeWeight=a.taskWeight;
  person(a.p,a.yaw,r.role,a.stride,a.motion,p.id%2);
  activeTask=-1;activeJob=-1;activeID=-1;activeWeight=1;
  auto &b=Rig::cast[Rig::total-1];V hand=b.pt(Rig::RHand),other=b.pt(Rig::LHand),front=b.j[Rig::Chest].world.z;
  if((r.job==CARRY&&(a.task==WALK||a.task==CARRY))||a.task==CARRY){
   V c=(hand+other)*.5f+front*.085f;
   oriented(c,X*.19f,Y*.17f,Z*.21f,38,{.55,.31,.12},.03);
   for(float t:{-.13f,.13f})box(c+X*t,{.045,.35,.445},39,iron,.015);
   auto &cargo=Society::s.cargo[r.hub<settlements()?Society::townID(Grove::field(),r.hub):nearestTown(center(r.hub))];
   rune(c+front*.22,X*.09,Y*.11,cargo.item<0?0:cargo.item,33,cargo.item>=0?amber:Grove::glint[0],.015);
  }else if(a.task==FORGE){
   V t=hand+Y*.28f;rod(hand-Y*.11,t,.026,38,leather);box(t,{.20,.105,.12},39,iron,.02);
   V work=Grove::floor(bench(r.hub))+Y*1.13f;
   for(int k=0;k<10;k++){float age=fmodf(elapsed*1.9f+k*.084f,1.f);V dir=flat(k*2.4f);
    V v=work+dir*(age*.72f)+Y*(age*(1-age)*1.5f);streak(v,v+dir*.14f+Y*.07f,.014f,amber*(1-age)*1.8f);}
  }else if(a.task==HERB){
   V v=hand-Y*.12;for(int k=0;k<5;k++)rod(v,v+Y*.16f+flat(k*2.4f)*.1f,.013,30,{.12,.56,.18});
  }else if(a.task==RITUAL||a.task==REPAIR||a.task==TRADE){
   V c=hand+Y*.12f;V col=a.task==RITUAL?amber:Grove::glint[0];
   oval(c,{.064,.064,.064},33,col,X,7,4);
   if(a.task==RITUAL||a.task==REPAIR)meridian(c,X,Y,.21,.014,col,16,elapsed*2,4);
  }else if(r.job==WATCH){
   rod(hand-Y*.25,hand+Y*.63,.025,39,iron);oval(hand+Y*.65,{.038,.08,.038},33,Grove::glint[0],X,6,4);
  }
 }
}
}
