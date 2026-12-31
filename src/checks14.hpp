// Tests use the real world layout, encounter logic, combat and renderer.
void frontierChecks(bool save){
 using namespace Grove;
 woodland=true;arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;
 reset();decide(0);
 expect(threatCount==16&&originalSites==4,"V14 16 encounter sites");
 int ghosts=0,priests=0;
 for(int i=0;i<threatCount;i++){
  if(shade(i))ghosts++;else priests++;
  if(i>=originalSites){
   expect(dormant(i)&&!active(i),"New sites wait for approach");
   expect(pass(lair[i]),"New encounter center traversable");
   for(auto c:camps)expect(dist(c,lair[i])>30,"Camp safety radius");
  }
  if(shade(i))expect(wallX-portal(i).x<3.1f,"Wall spawn near surface");
 }
 expect(ghosts==10&&priests==6,"V14 wall-biased density");
 // Old camps stay safe; a remote timer must not create any of the new groups.
 pulse(90);
 for(int i=originalSites;i<threatCount;i++)expect(dormant(i),"No remote activation");
 expect(!inFight(),"Camp safe");
 // Every fresh site is scheduled by proximity, materializes at its source,
 // has a valid patrol position, and rewards a normal combat victory only once.
 for(int i=originalSites;i<threatCount;i++){
  clean();frontier=Frontier{};w.seconds=100;printf("V14 | site %d %s\n",i,site[i]);
  // Disable only legacy sites in this isolated test.
  for(int j=0;j<originalSites;j++)w.next[j]=w.emergence[j]=10000;
  V entry=lair[i]-X*16;
  if(!pass(entry)){
   for(int j=0;j<24&&!pass(entry);j++)entry=lair[i]+flat(j*TAU/24)*16;
  }
  expect(pass(entry),"Site approach walkable");positionAt(entry);
  pulse(.02f);expect(!dormant(i)&&!active(i)&&left(i)>2,"Visible warning phase");
  if(i==11){
   // Do not materialize right on the player.
   positionAt(portal(i));pulse(6);
   expect(!active(i)&&left(i)>0,"Spawn exclusion radius");
   positionAt(entry);pulse(2);
  }else pulse(left(i)+.05f);
  expect(active(i)&&!inFight(),"Spawn before combat");
  for(int j=0;j<2;j++){
   V a=patrol(i,j);
   expect(pass(a)&&dist(a,portal(i))<2.3f,"Spawn location");
  }
  for(int t=1;t<23;t++){
   w.seconds+=.2f;
   for(int j=0;j<2;j++)expect(pass(patrol(i,j)),"Patrol stays navigable");
  }
  
  positionAt(lair[i]);pulse(.02);
  expect(inFight()&&encounter==i&&foes[0].hp>0&&foes[1].hp>0,"New patrol engages");
  
  int old=w.kills,cash=g.vk;
  for(auto&e:foes)impact(e,2000);
  combat(.028);
  expect(!inFight()&&w.kills==old+2&&g.vk>cash&&clearCount(i)==1&&!active(i),"New patrol victory");
  expect(fabsf(left(i)-timeouts[i])<.06,"Per-site cooldown");
  positionAt(portal(i));rpg.material[3]+=1;int before=rpg.material[3];activate();
  expect(quieted(i)&&rpg.material[3]==before-1&&left(i)>timeouts[i]+44.9f,"New site suppression");
  activate();expect(rpg.material[3]==before-1,"Suppress once per wave");
  positionAt(camps[2]+Z*3.4f);pulse(timeouts[i]+46);
  expect(!active(i)&&!inFight(),"Respawn waits outside proximity");
  positionAt(entry);pulse(.04);expect(active(i),"Return re-arms wave");
 }
 // The main story seam remains accessible between the two new flanking rifts.
 clean();frontier=Frontier{};w.seconds=600;
 positionAt({190,0,0});pulse(4);positionAt(fracture);pulse(.045);
 expect(!inFight()&&near(hero)==90,"Main fracture accessible");
 // Extra sites appear on the original J map without altering the 12 destinations.
 keyDown(13);expect(journal,"V14 map");
 V markAt=Grove::lair[11];int sx,sy;SDL_GetWindowSize(win,&sx,&sy);
 int clickX=int((306+markAt.x*1.27f+(UI::w-1000)*.5f)*sx/UI::w);
 int clickY=int((367+markAt.z*1.27f+(UI::h-720)*.5f)*sy/UI::h);
 int pick=UI::forestHit(clickX,clickY);
 expect(pick==19,"New dot selectable");
 chosen=pick;keyDown(40);expect(w.waypoint==19&&dist(Grove::goal(w.waypoint),markAt)<.01f,"New waypoint applied");
 // Verify F3 remains a visual toggle, not a spawn toggle.
 bool oldDistortion=distortion;keyDown(60);expect(distortion!=oldDistortion,"F3 toggle");keyDown(60);
 // Clean capture: no artificial timers, rewards or debug state in the actual screenshot.
 if(save){
  reset();decide(0);w.seconds=45;distortion=false;cameraMode=0;
  mark(19);noticeTime=0;keyDown(13);screen("harita14.ppm",true);keyDown(13);
  positionAt({188,0,-24});expect(pass(hero),"Showcase position");yaw=bodyAngle=PI*.5;pitch=.03;camera();
  pulse(.02f);pulse(left(11)+.01f);pulse(.75f);
  noticeTime=0;camera();screen("yarik14.ppm",true);
  positionAt({188,0,-24});pulse(2.0f);
  if(!inFight()){positionAt(lair[11]-X*3);pulse(.1f);}
  expect(encounter==11&&inFight(),"Showcase encounter");
  // Face the pair and use the higher camera so both silhouettes are readable.
  V middle=(foes[0].pos+foes[1].pos)*.5f;
  yaw=bodyAngle=turnTo(middle-hero);pitch=-.18;camera();
  screen("savas14.ppm",true);
  distortion=oldDistortion;
 }
 // Keep the existing quest and isolated combat semantics.
 woodland=false;reset();
 puts("PASS | V14 16 sites / 32 enemies, 10 wall rifts, proximity, warning, respawn, combat, suppression, safe camp and seam");
}
