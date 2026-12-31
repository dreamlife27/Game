// V17 integration: all recipes and effects, actual world interaction, real render.
void artisanChecks(bool save){
 woodland=true;arena=directMarket=directRPG=Road::shortcut=false;Road::jump=0;reset();decide(0);
 using namespace Artisan;namespace A=Artisan;
 bool oldDist=distortion;distortion=false;cameraMode=0;
 int nodeTotals=0;
 auto checkNodes=[&](){
  ensureNodes();int n=0,reachable=0;
  for(int i=0;i<nodes;i++){V p=nodePos[i];if(p.x>=200)continue;
   expect(Grove::pass(p)&&!Grove::collide(p,.5f),"V17 resource collision clearance");n++;
   for(int k=0;k<16;k++){V q=Grove::floor(p+flat(k*TAU/16)*.8f);if(Grove::pass(q)){
    positionAt(q);if(nearObject()==500+i){reachable++;break;}
   }}
  }
  printf("V17 | %d resource nodes, %d interactable on %s\n",n,reachable,Grove::field()?"Vapora":"Vardun");
  expect(n==nodes&&reachable==nodes,"All resource points physically interactable");nodeTotals+=n;
 };
 checkNodes();Grove::ex.fields=1;Grove::layout();loadedZone=-1;checkNodes();
 Grove::ex.fields=0;Grove::layout();loadedZone=-1;ensureNodes();
 bool found=false;int local=0;
 for(int k=0;k<nodes&&!found;k++)for(int a=0;a<16&&!found;a++){V p=Grove::floor(nodePos[k]+flat(a*TAU/16)*.8f);if(Grove::pass(p)){positionAt(p);if(nearObject()==500+k){found=true;local=k;}}}
 expect(found,"Resource E prompt");int m=nodeType[local],prior=quantity(m);
 yaw=bodyAngle=turnTo(nodePos[local]-hero);pitch=-.13f;camera();noticeTime=0;
 if(save)screen("resource17.ppm",true);
 keyDown(8);expect(quantity(m)>prior&&!ready(local),"Actual harvest and respawn cooldown");prior=quantity(m);
 expect(!A::gather(local)&&quantity(m)==prior,"No immediate duplicate harvest");
 Grove::w.seconds=A::s.ready[0][local]+.1f;expect(ready(local),"Resource respawns with clock");
 // Workshop, N opens via real keyboard. Prove insufficient ingredient and station are atomic.
 positionAt(Grove::floor(Living::bench(2)+Z*1.2f));expect(station()==2,"Southern workshop");
 keyDown(17);expect(A::open&&tab==0,"Native N workshop ledger");
 UI::layout();int sw,sh;SDL_GetWindowSize(win,&sw,&sh);auto click=[&](float x,float y){UI::craftClick(int((x+(UI::w-1000)*.5f)*sw/UI::w),int((y+(UI::h-720)*.5f)*sh/UI::h));};
 click(36+3*155+74,134);expect(category==3,"Mouse selects jewelry catalogue");click(110,134);expect(category==0,"Mouse returns to refining");
 keyDown(43);expect(tab==1,"Tab opens crafted inventory");keyDown(43);keyDown(43);keyDown(43);expect(tab==4,"V18 fifth ledger section");keyDown(43);expect(tab==0,"Five ledger sections");
 for(int k=0;k<materialCount;k++)quantity(k)=60;
 g.vk=400;
 int old=quantity(0);expect(produce(0,0)&&quantity(0)==old-3&&quantity(12)==62&&A::s.xp[0]==1,"Refining recipe");
 expect(produce(0,0)&&produce(0,0)&&rank(0)==1,"Profession progression at three XP");
 category=0;row=0;scroll=0;noticeTime=0;if(save)screen("refining17.ppm",true);
 expect(!produce(3,1),"Refining quality restricted");
 category=1;row=0;scroll=0;if(save)screen("weapons17.ppm",true);
 int i=10;int cash=g.vk;old=quantity(1);expect(!produce(i,2)&&quantity(1)==old&&g.vk==cash,"Quality locked before rank");
 int recipe=11;expect(!research(recipe),"Rare blueprint gated");
 close();positionAt({182,0,-80});expect(!produce(i,0)&&g.vk==cash,"Outside workshop no production");positionAt(Grove::floor(Living::bench(2)+Z*1.2f));
 // All 74 catalog entries, every quality for gear and potion, exact materials/output, XP and fees.
 for(int k=0;k<materialCount;k++)quantity(k)=1000;
 g.vk=5000;
 for(int p=0;p<professions;p++)A::s.xp[p]=18;
 int refined=0,gear=0,potionsBuilt=0;
 for(int id=0;id<count;id++){
  auto&r=recipes[id];if(!A::s.known[id])expect(research(id),"Rare plan research");
  for(int q=0;q<(r.kind==0?1:3);q++){
   int before[materialCount];for(int k=0;k<materialCount;k++)before[k]=quantity(k);
   int inv=A::s.inventory[id][q],xp=A::s.xp[r.prof],money=g.vk;
   int actualBefore=hpMax();
   expect(produce(id,q),"Each catalogue entry builds");
   for(int k=0;k<materialCount;k++)expect(quantity(k)==before[k]-units(id,q,k)+(r.kind==0&&r.output==k?r.qty:0),"Exact material transaction for every recipe");
   expect(A::s.xp[r.prof]==xp+xpGain(id)&&g.vk==money-productionCost(id,q),"Exact XP and VK");
   if(r.kind==0)refined++;else {expect(A::s.inventory[id][q]==inv+1,"Craft output inventory");if(r.kind==1){expect(A::s.condition[id][q]==100,"Gear pristine");gear++;}else potionsBuilt++;}
   expect(hpMax()==actualBefore,"Unequipped gear provides no passive stats");
  }
 }
 printf("V17 | %d refining transactions, %d gear grades, %d consumable grades\n",refined,gear,potionsBuilt);
 expect(A::s.valid(),"Full catalog state valid");
 // Real set thresholds: count only equipped, functional pieces.
 int oldSetHP=hpMax();expect(equip(10,2)&&equip(26,2),"Bozkir two pieces");
 expect(setPieces(0)==2&&hpMax()>=oldSetHP+8,"Two-piece bonus");
 expect(equip(35,2)&&equip(37,2)&&setPieces(0)==4,"Four-piece bonus");
 float fullSet=bonus(HASAR);A::s.condition[35][2]=0;expect(setPieces(0)==3&&bonus(HASAR)<fullSet,"Broken piece removes four-piece threshold");A::s.condition[35][2]=100;
 // 12 slots; actual item-kind mapping, different rings, same-ring duplicate refused.
 int set[slots]={};
 // choose by slot robustly; explicit selection for a ranged rifle and highest-rank armor.
 auto choose=[&](int k,int rankMin){for(int id=0;id<count;id++)if(recipes[id].kind==1&&recipes[id].slot==k&&recipes[id].rank>=rankMin)return id;return -1;};
 for(int k=0;k<slots;k++){int id=choose(k==7?6:k,2);if(k==0){for(int j=0;j<count;j++)if(recipes[j].kind==1&&recipes[j].slot==0&&recipes[j].base==5&&recipes[j].rank==3)id=j;}
  if(k==7){for(int j=0;j<count;j++)if(recipes[j].kind==1&&recipes[j].slot==6&&j!=set[6]){id=j;break;}}
  expect(id>=0,"Every equipment slot represented");set[k]=id;ringSlot=k==7?7:6;expect(equip(id,2),"Equip grade two");
 }
 ringSlot=7;expect(!equip(set[6],1),"Duplicate same-model ring rejected");
 expect(A::s.valid()&&Kit::weapon()==5&&bonus(CAN)>0&&bonus(HASAR)>0&&bonus(GUC)>0,"Equipped items affect stats");
 show(2);noticeTime=0;if(save)screen("equipment17.ppm",true);
 tab=1;row=0;scroll=0;normalize();if(save)screen("inventory17.ppm",true);
 tab=0;category=3;row=0;scroll=0;qualityChoice=2;if(save)screen("rings17.ppm",true);
 tab=3;row=6;scroll=0;if(save)screen("market17.ppm",true);
 int j=stockIndex(6),stock=A::s.stock[2][j];old=quantity(6);cash=g.vk;int price=marketPrice(2,6,false);
 expect(trade(6,false)&&A::s.stock[2][j]==stock-1&&quantity(6)==old+1&&g.vk==cash-price,"New finite material market");
 expect(trade(6,true)&&A::s.stock[2][j]==stock,"Material sale updates stock");
 A::s.stock[2][j]=0;old=quantity(6);expect(!trade(6,false)&&quantity(6)==old,"Out of stock atomic");
 close();
 // Test damage, damage resistance and durability with actual shots and hurt().
 positionAt({182,0,-80});Grove::encounter=2;story.stage=6;story.path=1;Kit::bag.wear[0]=5;
 V target=Grove::floor(hero+X*10);int weapon=set[0],condition=A::s.condition[weapon][2];
 auto fire=[&](){foes[0]={target,{},500,500,10,0,0,0,0,0,0,0};foes[1]=Foe{};attackCD=swing=evade=comboTime=0;skill=Effects{};fight=Trial{};charge=40;stamina=100;connecting=false;act(0);combat(.45f);return 500-foes[0].hp;};
 float boosted=fire();expect(boosted>0&&A::s.condition[weapon][2]==condition-1,"Weapon wears on hit");
 auto snapshot=A::s;for(int &x:A::s.worn)x=-1;float base=fire();expect(boosted>base+8,"Crafted gear raises actual damage");
 A::s=snapshot;hp=hpMax();iFrames=0;guardBuff=0;skill=Effects{};int armor=set[1],beforeArmor=A::s.condition[armor][2];float beforeHP=hp;hurt(30,true);
 expect(beforeHP-hp<30&&A::s.condition[armor][2]==beforeArmor-1,"Armor reduces real damage and wears");
 A::s.condition[weapon][2]=0;float broken=bonus(HASAR);A::s.condition[weapon][2]=100;expect(bonus(HASAR)>broken,"Broken gear bonus disabled");
 Grove::clean();positionAt(Grove::floor(Living::bench(2)+Z*1.2f));A::s.condition[weapon][2]=55;cash=g.vk;old=quantity(repairMat(weapon));
 expect(repair(weapon,2)&&A::s.condition[weapon][2]==100&&g.vk==cash-4&&quantity(repairMat(weapon))==old-2,"Exact repair");
 expect(!recycle(weapon,2,true),"Cannot sell equipped item");int spare=choose(0,0);if(spare!=weapon){expect(recycle(spare,0,true),"Sell spare item");expect(recycle(spare,1,false),"Dismantle spare item");}
 int heal=-1,haste=-1;for(int j=0;j<count;j++)if(recipes[j].kind==2){if(recipes[j].base==0)heal=j;if(recipes[j].base==6)haste=j;}
 expect(heal>=0&&haste>=0,"Alchemy recipes");
 selectQuick(heal,2);hp=30;int stockHeal=A::s.inventory[heal][2];keyDown(27);expect(hp>70&&A::s.inventory[heal][2]==stockHeal-1,"Quick X consumable");
 selectQuick(haste,1);expect(drink()&&A::s.buff[0]>25&&tempo()<1,"Timed haste");expect(!drink(),"No stacking active haste");tick(60);expect(A::s.buff[0]==0,"Buff expires");
 // Rare drops and the first clear blueprint unlock using actual combat reward path.
 int oldRare=quantity(11);Grove::encounter=8;story.stage=6;Grove::leave(1);expect(quantity(11)>oldRare,"Wall victory gives rare crafting material");
 if(save){positionAt(Grove::camps[2]+Z*8.0f);yaw=bodyAngle=turnTo(Grove::camps[2]-hero);pitch=-.13f;camera();noticeTime=0;screen("crafted17.ppm",true);
  Kit::open=examine=true;Kit::tab=0;Kit::row=5;orbit=.55f;noticeTime=0;screen("crafted-gear17.ppm",true);Kit::open=examine=false;}
 printf("PASS | V17 %d recipes, %d resources, 12 equipment slots, local market, rare loot, quality, repair, actual battle and quick-use\n",count,nodeTotals);
 distortion=oldDist;woodland=false;reset();
}
