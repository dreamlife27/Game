void faultChecks(bool save){
 using namespace Road;
 auto go=[](V p,int option){
  expect(!page,"fault unexpected dialogue");
  approach(p);keyDown(8);
  if(!page||options()<=option){fprintf(stderr,"Beyond step %d page %d option %d\n",s.step,page,option);fail("fault prompt");}
  keyDown(30+option);
 };
 jump=1;shortcut=true;woodland=false;reset();expect(page==75,"Ferrum launch");decide(0);
 flash=noticeTime=0;screen("ferrum10.ppm",save);
 go(operatorPos,0);go(focus(),2);expect(s.step==VENT,"menfez başarısız");go(focus(),1);
 expect(s.step==SARKA&&data.upper==5&&data.lower==-5&&s.days==1,"upper entry");
 reset();decide(2);go(secret,0);expect(s.step==SARKA&&data.access==3&&rpg.material[2]==3,"secret route");
 reset();decide(1);go(operatorPos,1);go(workerPos,0);expect(data.lower==15&&data.upper==-5,"worker");
 go(desk,2);expect(page==71&&s.sub==1,"Sarka hears");screen("sarka10.ppm",save);decide(0);
 go(desk,0);go(desk,0);decide(0);expect(data.heard&&story.pressure==10,"sixth visit");
 go(console,0);expect(!data.log,"record error");go(console,2);
 go(cabinet,0);decide(0);expect(evidence()==4,"smoke");
 keyDown(13);screen("log10.ppm",save);keyDown(13);
 go(shuttle,0);expect(zone==15,"Vapora");screen("market10.ppm",save);
 go(jack,0);decide(0);expect(data.kai&&story.trust==-5&&evidence()==6,"Kai receipt");
 go(shade,0);decide(1);decide(0);expect(data.pact==3&&evidence()==6,"failed treaty");
 go(shade,1);decide(0);expect(data.pact==1&&evidence()==9,"tracker");
 go(door,0);go(door,0);expect(zone==3&&s.step==WAIT&&s.forest&&Grove::w.waypoint==11,"real forest");
 keyDown(61);expect(lookout&&!wallView(),"panorama view");float oldTimer=Grove::w.seconds;u8 walkKeys[512]={};walkKeys[26]=1;
 update(.067,walkKeys);expect(hero.x==118&&Grove::w.seconds==oldTimer,"panorama pause");screen("lookout10.ppm",save);keyDown(61);expect(!lookout,"panorama return");
 expect(wallLevel()>.01&&wallLevel()<.1,"wall start");
 march(155,0);float v=wallLevel();expect(v>.5f&&v<.68,"wall medium");
 pitch=.06;camera();noticeTime=flash=0;screen("rift10.ppm",save);
 march(185,0);expect(wallLevel()>.9f,"strong wall");
 keyDown(60);expect(!wallView()&&wallLevel()>.9,"accessibility");keyDown(60);
 keyDown(13);screen("forest10.ppm",save);expect(!wallView(),"clean map");keyDown(23);expect(!wallLevel(),"Vapora quiet");keyDown(13);keyDown(23);
 expect(wallLevel()>.9,"Vardün again");march(198,0);keyDown(8);expect(page==76,"E at fracture");decide(0);
 expect(zone==16&&s.step==SOUND,"inside");
 keyDown(13);u8 keys[512]={};update(.032,keys);expect(data.hours[0]==0,"paused inside");keyDown(13);
 for(int n=0;n<3;n++){
  march(0,focus().z+1.2);keyDown(8);expect(page==71,"passage");decide(n==1?2:0);
 }
 expect(zone==17&&s.step==IMAGE,"frozen city");
 {V saved=hero;hero=breach[0];depthTick(2.63);depthTick(.3);expect(s.loss==3&&data.burns==1,"erasure latch");
  data.burns=0;data.hours[1]=data.loss=data.pressure=0;s.loss=0;hero=saved;}flash=noticeTime=0;screen("city10.ppm",save);
 go(echoPos,1);go(amberPos,0);expect(data.crystal==1&&s.loss==20,"memory exchange");
 go(door,1);expect(zone==18&&story.pressure==20,"shortcut");flash=noticeTime=0;screen("norm10.ppm",save);
 go(ringPos,0);expect(s.step==BACK&&data.eye&&s.loss==25,"return");
 go(desk,0);expect(s.step==DONE&&journal&&data.logsSent>1,"record");
 screen("result10.ppm",save);keyDown(13);
 jump=2;reset();decide(0);expect(zone==3&&evidence()==5&&s.step==WAIT,"direct wall");
 s.forest=0;enter(IMAGE,true);go(echoPos,0);go(amberPos,1);go(door,1);expect(story.pressure==10&&!data.eye&&s.loss==10,"alternate reflection");
 depthTick(120);expect(s.step==BACK&&s.loss==30&&story.pressure==50&&!data.eye,"forest time limit");
 reset();decide(1);s.forest=0;enter(IMAGE,true);go(echoPos,2);expect(s.step==BACK&&!s.loss,"safe exit");
 shortcut=false;jump=0;reset();puts("PASS | V10 AHG-07/08/09, YG-08/12, 3 entries, timed layers, equipment and signal");
}
