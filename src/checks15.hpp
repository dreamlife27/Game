// V15 integration checks use real geometry, UI actions, combat and rendering.
void livingChecks(bool save){
 bool oldDistortion=distortion;int oldCamera=cameraMode;
 woodland=true;arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;
 reset();decide(0);
 using namespace Living;
 auto schedules=[](){
  ensure();int moving=0,workers=0,longRoutes=0;
  expect(people.size()<=sizeof(Living::names)/sizeof(Living::names[0]),"All residents have names");
  for(int i=0;i<int(people.size());i++){
   auto&r=people[i];bool moves=false,work=false;
   expect(period(r)>20,"NPC schedule has duration");
   for(int k=0;k<4;k++)expect(!r.legs[k].p.empty(),"Route exists");
   for(float t=0;t<period(r);t+=.39f){
    auto a=sample(i,t);expect(Grove::pass(a.p),"NPC route walkable");
    if(a.task==WALK)moves=true;else if(a.task!=REST)work=true;
   }
   if(moves)moving++;
   if(work)workers++;
   if(r.legs[0].length>15)longRoutes++;
  }
  printf("V15 | %zu residents, %d moving routines, %d working routines, %d extended routes\n",people.size(),moving,workers,longRoutes);
  expect(moving==int(people.size())&&workers==int(people.size())&&longRoutes>=3,"Every resident moves and works, road couriers active");
 };
 schedules();int forestCount=people.size();
 // Physical bench and transaction through the real E + dialogue selection.
 V at=Grove::floor(bench(2)+Z*1.2f);positionAt(at);expect(Grove::pass(hero)&&nearObject()==302,"Workbench interactable");
 activate();expect(page==69&&mode==1&&options()==4,"Crafting dialogue");int old[4];for(int j=0;j<4;j++)old[j]=rpg.material[j];
 if(save){cameraMode=0;yaw=bodyAngle=turnTo(bench(2)-hero);camera();screen("craft15.ppm",true);}
 decide(0);expect(Kit::bag.wear[0]==4&&(Kit::bag.own[0]&16),"Craft and equip pistol");
 for(int j=0;j<4;j++)expect(rpg.material[j]==old[j]-recipe[0][j],"Exact recipe consumption");
 int spent=rpg.material[1];activate();decide(0);expect(rpg.material[1]==spent,"Owned weapon not produced twice");
 ensure();int seller=-1;for(int i=0;i<int(people.size());i++)if(people[i].hub==2&&people[i].job==FORGE){seller=i;break;}
 expect(seller>=0,"Named weapon vendor");
 // Find a shift where the seller is away from the bench / story NPCs, then interact via E.
 bool found=false;for(int t=0;t<180&&!found;t++){Grove::w.seconds=t;auto a=sample(seller,t);positionAt(a.p);found=nearObject()==200+seller;}
 expect(found,"Moving vendor physically reachable");
 g.vk=90;activate();expect(page==69&&mode==0,"Vendor sale menu");
 if(save){screen("merchant15.ppm",true);}
 decide(1);expect(Kit::bag.wear[0]==5&&g.vk==44,"Rifle costs 46 VK");
 expect(!acquire(6,true)||Kit::bag.wear[0]==6,"Staff craft transaction");
 // Make sure a deliberately unaffordable recipe is atomic.
 Kit::bag.own[0]&=~64;Kit::bag.wear[0]=5;int material=rpg.material[0];rpg.material[0]=0;
 expect(!acquire(6,true)&&!(Kit::bag.own[0]&64)&&rpg.material[0]==0,"Insufficient materials do not change inventory");
 rpg.material[0]=material;g.vk=90;expect(acquire(6,false)&&Kit::bag.valid(),"Third weapon can buy and save");
 // Test the real map switching and clock.
 Grove::ex.fields=1;loadedZone=-1;Grove::layout();positionAt(Grove::port[0]+Z*2.5f);
 float clock=Grove::w.seconds;Grove::pulse(5);expect(Grove::w.seconds>clock+4.9f,"Clock runs in Vapora");
 schedules();expect(people.size()>size_t(forestCount),"Market has larger workforce");
 if(save){
  Grove::w.seconds=22;positionAt(Grove::port[0]+Z*8.3f);yaw=bodyAngle=turnTo(Grove::port[0]-hero);pitch=-.12;noticeTime=0;camera();screen("market15.ppm",true);
  Grove::ex.fields=0;loadedZone=-1;Grove::layout();Grove::w.seconds=18;
  positionAt(Grove::camps[2]+Z*8.0f);yaw=bodyAngle=turnTo(Grove::camps[2]-hero);pitch=-.13;noticeTime=0;camera();screen("camp15.ppm",true);
 }
 Grove::ex.fields=0;loadedZone=-1;Grove::layout();
 // Clear test lane on the frontier: actual shots connect at range and expend resources.
 V base={182,0,-80};positionAt(base);Grove::encounter=2;Grove::w.seconds=50;distortion=false;story.stage=6;story.path=0;skill=Effects{};fight=Trial{};
 V target=Grove::floor(hero+X*10),second=Grove::floor(target+Z*1.8f);
 auto prepare=[&](){foes[0]={target,{},500,500,10,0,4,0,0,0,0,0};foes[1]={second,{},500,500,10,0,4,0,0,0,0,0};
  swing=attackCD=evade=faceLock=comboTime=0;connecting=false;skill=Effects{};charge=100;stamina=100;CombatFX::clear();};
 auto fire=[&](int arm,bool heavy){prepare();Kit::bag.wear[0]=arm;act(heavy?1:0);combat(.45f);};
 fire(0,false);expect(foes[0].hp==500,"Sword cannot hit at ten metres");
 fire(4,false);expect(foes[0].hp<500&&foes[1].hp==500,"Pistol ranged hit");
 fire(5,true);expect(foes[0].hp<500&&foes[0].stun>0,"Heavy rifle hit");
 fire(6,true);expect(foes[0].hp<500&&foes[1].hp<500&&charge<100,"Staff uses energy and area damage");
 auto visible=[](){int n=0;for(auto &p:CombatFX::p)n+=p.life>0;for(auto &b:CombatFX::b)n+=b.life>0;return n;};
 expect(visible()>8,"Real particles and projectile trails");
 if(save){
  cameraMode=0;Kit::draw=1;bodyAngle=yaw=PI*.5;pitch=-.12;camera();screen("staff15.ppm",true);
  fire(4,false);Kit::draw=1;bodyAngle=yaw=PI*.5;camera();screen("pistol15.ppm",true);
  fire(5,true);Kit::draw=1;bodyAngle=yaw=PI*.5;camera();screen("rifle15.ppm",true);
 }
 // Test each native power path with an actual effect and real charge consumption.
 target=Grove::floor(hero+X*5);second=Grove::floor(target+Z*1.8f);
 for(int path=0;path<3;path++){prepare();story.path=path;Kit::bag.wear[0]=0;act(3);expect(charge<100&&visible()>8,"Each path casts and generates effects");
  if(save){bodyAngle=yaw=PI*.5;pitch=-.12;camera();screen(path==0?"norm15.ppm":path==1?"kunbit15.ppm":"omnis15.ppm",true);}
 }
 CombatFX::tick(2);expect(visible()==0,"Effects expire");
 Grove::clean();positionAt(Grove::camps[2]+Z*8);Kit::bag.wear[0]=4;charge=100;attackCD=0;act(0);u8 practiceKeys[512]={};for(int j=0;j<15;j++)update(.016f,practiceKeys);expect(practiceTime>0&&visible()>0,"Safe out-of-combat practice");
 if(save){CombatFX::clear();practiceTime=0;swing=0;Kit::open=true;examine=true;Kit::tab=0;Kit::row=4;orbit=.6f;noticeTime=0;screen("gear15.ppm",true);Kit::row=5;screen("gear-rifle15.ppm",true);Kit::row=6;screen("gear-staff15.ppm",true);Kit::open=examine=false;}
 distortion=oldDistortion;cameraMode=oldCamera;woodland=false;reset();puts("PASS | V15 resident routes, both world clocks, trade, crafting, actual ranged and all path effects");
}
