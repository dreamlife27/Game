// Visit a metre grid with the real capsule predicate. Refuse edges that
// clip an object between grid points as well as jumps across map edges.
void survey(){
 constexpr int width=401,n=width*width;
 static u8 seen[n];static int fifo[n];memset(seen,0,sizeof(seen));
 auto id=[](int x,int z){return (200+z)*width+200+x;};
 int head=0,tail=1;fifo[0]=id(int(hero.x),int(hero.z));seen[fifo[0]]=1;
 int edge=0;
 while(head<tail){
  int cur=fifo[head++],x=cur%width-200,z=cur/width-200;
  if(x==-200)edge|=1;
  if(x==200)edge|=2;
  if(z==-200)edge|=4;
  if(z==200)edge|=8;
  V p=X*x+Z*z;
  for(int d:{-1,1,-width,width}){
   V v=abs(d)==1?X*d:Z*(d/width);int k=cur+d;
   if(k<0||k>=n||seen[k]||!legal(p+v)||!legal(p+v*.5)||!legal(p+v*.25)||!legal(p+v*.75))continue;
   fifo[tail++]=k;seen[k]=1;
  }
 }
 expect(edge==15&&!legal(X*200.1)&&!legal(-Z*200.1),"400 metre sınır");
 auto check=[&](V p,float r){
  for(int x=-4;x<=4;x++)for(int z=-4;z<=4;z++){
   int i=int(roundf(p.x))+x,j=int(roundf(p.z))+z;
   if(abs(i)<=200&&abs(j)<=200&&seen[id(i,j)]&&dxz(p,X*i+Z*j)<r)return;
  }
  fprintf(stderr,"Unreachable %.2f, %.2f\n",p.x,p.z);fail("Harita erişimi");
 };
 if(Grove::field())for(auto p:Grove::port)check(p,2.49f);
 else{
  for(int i=0;i<6;i++)check(Grove::master(i),2.28);
  for(auto p:Grove::lair)check(p,5);
  for(auto p:Grove::caches)check(p,1.91);
  for(auto p:Grove::nest)check(p,2.39);
  for(auto p:Grove::obelisk)check(p,2.39);
  check(Grove::shrine,4.8);
 }
 printf("PASS | %s 400 x 400, four edges, %d reachable grid points\n",Grove::field()?"Vapora":"Vardün",tail);
}
void gearChecks(bool save){
 woodland=true;arena=directMarket=directRPG=Road::shortcut=false;
 reset();decide(0);u8 keys[512]={};
 auto run=[&](int n){while(n--)update(.02,keys);};
 auto parent=[&](){
  Rig::Pose p{};p.build(hero,bodyAngle,6,walk,0,0,.94);
  expect(fabsf(len(p.pt(Rig::Blade)-p.pt(Rig::Grip))-Kit::arms[Kit::weapon()].size)<.0003,"Boy");
  return p.j[Rig::Grip].parent;
 };
 expect(parent()==Rig::Mount&&Rig::BaseCount==61&&Rig::Count==100,"Silah askısı");
 survey();keyDown(12);expect(Kit::open&&examine,"Donanım");
 keyDown(81);int money=g.vk;screen("axe9.ppm",save);keyDown(40);keyDown(40);
 expect(g.vk==money-22&&Kit::bag.wear[0]==1,"Tek seferlik balta ödemesi");
 keyDown(31);keyDown(81);int base=hpMax();keyDown(40);
 expect(stat(ROOT)==10&&stat(REFLEXES)==4&&hpMax()==base+30,"Kemik bağları");
 screen("bone9.ppm",save);keyDown(81);keyDown(81);keyDown(40);
 expect(Kit::bag.wear[1]==1&&g.vk==money-48,"Yetersiz bakiye");
 keyDown(32);keyDown(81);keyDown(40);keyDown(12);
 expect(!examine&&!Kit::open&&Kit::sign()==1,"Su takıldı");
 hp=hpMax()-20;attackType=1;
 for(int i=1;i<7;i++){
  Kit::bag.wear[2]=i;Kit::lock=0;float before=hp=hpMax()-30;
  guardBuff=0;story.pressure=17;foes[1].hp=100;float a=30;
  Kit::fire(foes[0],a);
  if(i==1)expect(hp==before+12,"Su");
  if(i==2)expect(guardBuff==16,"Dağ");
  if(i==3)expect(story.pressure==8,"Kök");
  if(i==4)expect(story.pressure==21&&hp==before+26,"İkili işaret");
  if(i==5)expect(a==48,"Ok");
  if(i==6)expect(foes[1].hp==81,"Böri");
  float hold=hp;Kit::fire(foes[0],a);expect(Kit::lock==6&&hp==hold,"Tek deşarj");
 }
 Kit::bag.wear[2]=1;Grove::w.seconds=45;
 for(int i=0;i<4;i++){
  Kit::bag.wear[0]=i;
  positionAt(Grove::lair[i]+Z*6);run(20);expect(inFight()&&parent()==Rig::RHand,"Otomatik çekiş");
  keyDown(12);expect(!Kit::open&&swing>0,"Savaşta I");
  if(i==0)screen("hand9.ppm",save);
  if(i==2){positionAt(Grove::lair[i]+Z*7);run(21);showBones=true;screen("shadow9.ppm",save);showBones=false;}
  for(auto &e:foes)impact(e,1000);
  run(1);expect(!inFight(),"Devriye bitti");
  run(25);expect(Kit::draw==0&&parent()==Rig::Mount,"Zaferde otomatik kılıf");
  if(i==0){noticeTime=0;screen("rest9.ppm",save);}
 }
 Kit::bag.wear[0]=0;Grove::w.seconds+=94;
 positionAt(Grove::lair[0]+Z*4);run(20);hero=Grove::lair[0]+Z*18;run(28);
 expect(!inFight()&&parent()==Rig::Mount,"Kaçışta kılıf");
 positionAt(Grove::camps[2]+Z*5);
 keyDown(13);keyDown(23);expect(Grove::field()&&!journal,"Vapora'ya geç");
 survey();noticeTime=0;screen("caravan9.ppm",save);
 keyDown(13);screen("vapora9.ppm",save);keyDown(13);
 for(int i=0;i<6;i++){
  int from=3+i,to=3+(i+1)%6;
  for(int m=0;m<4;m++){Society::s.town[from].stock[m]=12;Society::s.town[to].stock[m]=12;}
  Society::s.town[from].stock[0]=24;Society::s.town[to].stock[0]=4;Relic::s.town[to].treasury=90;
  int fa=Polity23::townFaction(from),fb=Polity23::townFaction(to);if(fa!=fb)Polity23::s.diplomacy[fa][fb]=Polity23::s.diplomacy[fb][fa]=0;
  positionAt(Grove::port[i]+Z*1.8f);activate();expect(page==67,"Kervancı");
  int cash=g.vk;decide(0);expect(page==World76::board,"Birleşik kervan defteri");World76::selectedDest=to;decide(0);expect(page==World76::detail,"Kargo teklifi");decide(0);expect(World76::s.cargo.from==from,"Kargo");openPage(0);
  if(!i){
   keyDown(13);keyDown(23);expect(!Grove::field()&&Grove::campAt(hero)==2,"Vardün dönüşü");
   keyDown(13);keyDown(23);expect(World76::s.cargo.from==from&&dxz(hero,Grove::port[0])<2,"Kargo korunuyor");
  }
  positionAt(Grove::port[(i+1)%6]+Z*1.5);int pay=World76::payout();activate();decide(0);expect(page==World76::board,"Teslim defteri");decide(0);openPage(0);
  expect(World76::s.cargo.from<0&&g.vk==cash+pay,"Ücret");
 }
 expect(World76::s.delivered==6,"Tüm kervanlar");
 woodland=false;reset();
 puts("PASS | V9, 33 nodes, sword, axe, dagger, spear, stow on escape and victory, 6 glyphs and deliveries");
}
