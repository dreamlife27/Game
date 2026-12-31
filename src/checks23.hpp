void politicsChecks(bool save){
 using namespace Polity23;
 bool oldShortcut=Road::shortcut;int oldJump=Road::jump;
 Road::shortcut=false;Road::jump=0;woodland=arena=directRPG=directMarket=false;
 ::reset();openPage(0);menu=Hub::open=false;story.origin=0;story.path=0;story.stage=9;g.vk=75;
 rpg.material[1]=6;rpg.material[2]=6;Road::enter(Road::GATE,true);
 liveTest=true;u8 keys[512]={};flash=sceneTitle=0;
 cameraMode=0;positionAt({0,.323,8.8});pitch=.02f;camera();
 screen("v23-checkpoint.ppm",save);
 positionAt({0,.323,4.22});move({0,0,-2.2f},.3f);
 expect(hero.z>=3.59f&&!permit(),"V23 no unlicensed central passage");
 positionAt({0,.323,6.65});keyDown(8);expect(page==71,"V23 original registration");decide(1);
 expect(Road::s.step==Road::INVITE&&s.heat==10&&!permit(),"V23 refusal does not grant passage");
 keyDown(69);expect(page==78&&selection==Primus,"V23 political interaction");screen("v23-politics.ppm",save);decide(3);expect(page==79,"V23 negotiation page");keyDown(41);expect(!page,"V23 diplomacy exit");
 positionAt({2.45f,.323,5.5f});keyDown(8);expect(page==77,"V23 terminal interaction");screen("v23-identity.ppm",save);
 int vk=g.vk;decide(1);expect(permit()&&g.vk==vk-12,"V23 terminal fee debited");
 positionAt({0,.323,4.22});move({0,0,-2.0f},.3f);expect(hero.z<3.0f,"V23 licensed central traversal");
 // Also test egress for rejected legacy saves.
 s.permit=0;positionAt({0,.323,2.5f});move({0,0,2.1f},.3f);expect(hero.z>3.61f,"V23 emergency egress");
 positionAt({-6.65f,.323,5.1f});keyDown(8);expect(page==77&&routeDesk==1,"V23 maintenance desk");
 int scrap=rpg.material[1];decide(0);expect(s.west&&rpg.material[1]==scrap-1,"V23 maintenance consumes one scrap");
 positionAt({-6.65f,.323,4.2f});move({0,0,-2.0f},.3f);expect(hero.z>=3.59f,"V23 maintenance blocks standing");
 keys[226]=1;for(int j=0;j<12;j++)update(1.f/60,keys);expect(crouch&&crouchMix>.7f,"V23 Alt crouch and animation");
 move({0,0,-2.0f},.3f);expect(hero.z<3.0f,"V23 crouched service passage");
 camera();screen("v23-stealth.ppm",save);
 keys[226]=0;positionAt(guardAt(0)+V{.1f,0,.1f});
 bool alarmShot=false;for(int i=0;i<50&&s.arrests==0;i++){if(i<40)hero=guardAt(0)+V{.1f,0,.1f};update(.1f,keys);if(save&&!alarmShot&&alertTime>0){screen("v23-search.ppm",true);alarmShot=true;}}
 printf("V23 alarm result: arrests=%d z=%.2f heat=%d rep=%d detect=%.2f alert=%.2f\n",s.arrests,hero.z,s.heat,reputation(Primus),detection(),alertTime);expect(s.arrests==1&&hero.z>8.5f&&s.heat>=45&&reputation(Primus)<0,"V23 detection and actual removal");
 screen("v23-alert.ppm",save);
 // Cargo costs and political decisions change real inventory and eligibility.
 s.heat=0;s.east=0;positionAt(desks[2]);keyDown(8);expect(page==77&&routeDesk==2,"V23 cargo desk");
 scrap=rpg.material[1];int cell=rpg.material[2];decide(0);
 expect(s.east&&rpg.material[1]==scrap-2&&rpg.material[2]==cell-1,"V23 cargo manifest debit");
 positionAt({6.65f,.323,4.2f});move({0,0,-2.0f},.3f);expect(hero.z<3.0f,"V23 cargo traversal");
 positionAt({0,.323,8.5f});int before=reputation(Primus),ob=reputation(Obscura),supply=s.supply[Primus];
 expect(aid(Primus)&&reputation(Primus)==before+12&&reputation(Obscura)==ob-3&&s.supply[Primus]==supply+12,"V23 real aid and rival reaction");
 expect(!aid(Primus),"V23 repeat aid cooldown");
 change(Primus,25);expect(compact(Primus)&&s.pledge[Primus]&&s.permit==2,"V23 treaty and permit");
 s.ready[Primus]=s.cycle;int rel=s.diplomacy[Primus][Obscura],funds=g.vk;expect(negotiate(Primus,Obscura,false)&&s.diplomacy[Primus][Obscura]==rel+16&&g.vk==funds-10,"V23 player negotiation modifies bilateral relations");expect(!negotiate(Primus,Obscura,true),"V23 negotiation cooldown");
 int town=6,price=Society::price(town,0,false);change(Primus,-100);s.supply[Primus]=10;
 expect(Society::price(town,0,false)>price&&!tradeAllowed(town),"V23 political scarcity tariff and embargo");
 int inv=rpg.material[0],money=g.vk,stock=Society::s.town[town].stock[0];
 expect(!Living::trade(town,0,1,false)&&inv==rpg.material[0]&&money==g.vk&&stock==Society::s.town[town].stock[0],"V23 embargo atomic");
 s.diplomacy[Vapora][Techmenders]=s.diplomacy[Techmenders][Vapora]=-60;
 Society::s.cargo[3]={0,3,4,1};Society::simulate(1);
 expect(Society::s.cargo[3].item==0&&Society::s.cargo[3].eta==2,"V23 disputed route stops shipment");
 bond(Vapora,Techmenders,100);Society::simulate(2);expect(Society::s.cargo[3].item==-1,"V23 reopened political route delivers");
 int sums=0;for(int n:s.cash)sums+=n;
 for(int i=0;i<20;i++)economy();
 int next=0;for(int n:s.cash)next+=n;expect(s.valid()&&s.cycle==20&&next==sums&&s.exports>0,"V23 bounded political economy and treasury conservation");
 // CRC protected record round trip on isolated temporary file (never user save).
 char original[4096];snprintf(original,sizeof(original),"%s",saveFile);
 snprintf(saveFile,sizeof(saveFile),"/tmp/veraxis-v23-check-%ld.dat",long(getpid()));
 State snapshot=s;bool old=testing;testing=false;saveHealth=0;
 bool wrote=writeGame(false);testing=old;expect(wrote,"V23 write save");
 s=State{};expect(readGame(saveFile,false)&&s.cycle==snapshot.cycle&&s.heat==snapshot.heat&&s.pledge[Primus]&&s.west&&s.east,"V23 save restores political state");
 unlink(saveFile);snprintf(saveFile,sizeof(saveFile),"%s",original);saveHealth=0;
 liveTest=false;Road::shortcut=oldShortcut;Road::jump=oldJump;::reset();
 puts("PASS | V23 physical entry, stateful registration, fee, crouch, rig transition, patrol arrest, manifest, aid, alliance, tariff, embargo, player negotiation, cargo diplomacy, conserved treasury, CRC save");
}
