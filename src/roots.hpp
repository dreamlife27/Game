Growth &g=story.g;
bool has(int id){return id>=0&&id<TALENTS&&(id<20||story.path+1==id/20)&&(g.bits[id/20]&(1<<(id%20)));}
int counted(int t){return __builtin_popcount((unsigned)g.bits[t]);}
int costBP(int id){return (id%20>=15)?0:(1+id%5/2);}
int costG(int id){int idx=id%20;if(idx<15)return 0;int a[]={3,3,4,5,3,5,6,7,5,0};return a[id>=20?idx-10:idx-15];}
int costY(int id){int j=id%20;return id<20||j<15?0:j==19?15:j-12;}
bool access(int id){return id<20||story.path+1==id/20;}
int needs(int id){
 int n=id%5;
 if(n<2)return 0;
 if(id==HK3)return (has(HK1)||has(HK2))?0:3;
 if(n==4)return id==HK5?4:12;
 return 1<<(n-2);
}
const char*barrier(int id){
 if(has(id))return "Öğrenildi";
 if(!access(id))return story.path<0?"Önce Kara Duvar'da yolunu seç.":"Bu yol seçiminle mühürlendi.";
 int col=id/20,br=(id%20)/5;
 if(br==1&&__builtin_popcount((unsigned)g.bits[col]&31u)<2)return "İlk daldan iki beceri öğren.";
 int b=id-id%5;
 if(id==HK3&&needs(id))return "Demir Deri veya Hızlı Toparlanma gerekir.";
 for(int i=0;i<4;i++)if((needs(id)&(1<<i))&&!has(b+i))return sigils[b+i].name;
 if(g.bp<costBP(id))return "Beceri puanın yetersiz.";
 if(g.gxp<costG(id))return "Genel deneyimin yetersiz.";
 if(costY(id)>0&&g.yp[col-1]<costY(id))return "Yol puanın yetersiz.";
 return nullptr;
}
void checkpoint();void openPage(int);
void syncGrowth(){
 if(story.stage!=6){checkpoint();return;}
 // Save unlocks with the clean pre-combat checkpoint. Never persist mid-hit state.
 Growth &a=phaseStart.g;
 memcpy(a.bits,g.bits,sizeof(g.bits));a.bp=g.bp;a.gxp=g.gxp;memcpy(a.yp,g.yp,sizeof(g.yp));
 Memory active=story;story=phaseStart;checkpoint();story=active;
}
void earn(int milestone,int levels,int general,int path=0){
 if(g.awards&(1<<milestone))return;
 g.awards|=1<<milestone;levels=std::min(30-g.level,levels);g.level+=levels;g.bp+=2*levels;g.gxp+=general;
 if(story.path>=0)g.yp[route()]+=path;
 else for(auto&v:g.yp)v+=path;
}
void treeNote(const char*note){snprintf(tree.note,sizeof(tree.note),"%s",note);}
void learn(){
 int id=tree.tab*20+tree.focus;
 if(auto why=barrier(id)){treeNote(why);return;}
 g.bp-=costBP(id);g.gxp-=costG(id);
 if(costY(id))g.yp[tree.tab-1]-=costY(id);
 g.bits[tree.tab]|=1<<tree.focus;
 if(id==HK1)hp=mn(hpMax(),hp+10);
 if(id==EN5&&story.stage==6&&!story.phase)plus.invisible=3;
 if(id==EN4&&inFight())charge=mn(energyCap(),charge+12);
 if(id==BS3&&story.pressure>=60&&g.threshold<3){story.pressure-=10;g.threshold++;}
 syncGrowth();Audio::event(3);treeNote("Mühür açıldı");
}
void treeTab(int i){tree.tab=(i+4)%4;tree.focus=0;tree.note[0]=0;tree.over=-1;}
void toggleTree(){
 tree.open=!tree.open;
 if(tree.open){treeTab(story.path+1);tree.time=0;}
 cursorMode();
}
void treeKey(int key){
 if(key==41||key==19){toggleTree();return;}
 if(key>=30&&key<=33){treeTab(key-30);return;}
 if(key==43||key==8||key==20){treeTab(tree.tab+(key==20?-1:1));return;}
 if(key==40||key==44){learn();return;}
 if(key==79||key==7)tree.focus=(tree.focus+1)%20;
 if(key==80||key==4)tree.focus=(tree.focus+19)%20;
 if(key==82||key==26)tree.focus=(tree.focus+15)%20;
 if(key==81||key==22)tree.focus=(tree.focus+5)%20;
 tree.note[0]=0;
}
void pressure(int n){
 story.pressure=std::min(100,story.pressure+n+int(!route()&&Road::s.cost&&n>0));
 if(has(BS3)&&story.pressure>=60&&g.threshold<3){story.pressure-=10;g.threshold++;}
}
extern float counterCut;
void freshPlus(){
 counterCut=0;potions+=trained(BOTANY);
 guardBuff+=equipped(VOICEKEEPER)+Artisan::bonus(Artisan::KALKAN);charge=mn(energyCap(),charge+equipped(BROKER));
 plus=CombatPlus{};
 if(!story.phase)plus.invisible=3*has(EN5)+2*trained(QUIET)+2*(rpg.background==4);
 if(has(EN4))charge=mn(energyCap(),charge+12);
}
const V relayPoint={-2.06,.32,-3.34},bookseller={-2.61,.32,7.34};
const V loreSpots[]={{-2.28,.32,1.45},{2.77,.32,-.7},{-2.44,.32,7.03}};
bool findLore(){return !(g.lore&(1<<zone))&&(has(KS1)||rpg.background==0||has(WHISPER)||has(ARCHIVE)||has(EN3)||(has(KS3)&&plus.stand>=5)||(has(DN1)&&story.pressure>=25&&plus.stand>=3));}
int bookPrice(){return int(roundf(25*discount()*(has(SY3)?.85f:1)*(has(BLACK)?.85f:1)));}
int trustFor(int start,int choice){const int val[]={5,15,0,5,-5,10};int n=val[start*2+choice];return n+(has(SY2)&&n>0);}
int clues(){return rpg.secret+story.clue+(has(KS5)&&g.recipients==7)+(g.secret==3);}
int indexOfRelay(){return g.trace<3?(g.trace+1)%3:0;}
bool copying(){return zone==1&&story.stage==3&&!g.receipt;}
bool cityContact(){return zone==1&&story.stage==2;}
void newMarket();
