namespace Life {
V pane={.023,.059,.076},soft={.085,.153,.174},cream={.986,.903,.718},foam={.40,.93,.81};
struct Target{int id;float x,y,w,h;};
Target targets[100];int count=0;
float X0,Y0;V tone;
void hit(int id,float x,float y,float a,float b){targets[count++]={id,x,y,a,b};}
void panel(float x,float y,float a,float b,V c,float alpha=1){rect(X0+x,Y0+y,a,b,c,alpha);}
void label(float x,float y,const char*s,float z,V c,int f=1,int r=0,float sp=0){text(X0+x,Y0+y,s,z,c,f,r,sp);}
void art(int i,float x,float y,float d){rect(X0+x,Y0+y,d,d,ivory,1,-40-i);}
void control(int id,float x,float y,float a,float b,const char*title,bool selected=false,bool main=false,int size=15){
 hit(id,x,y,a,b);
 bool hover=id==folio.hover;
 V bg=main?(hover?ivory:tone):selected?V{.137,.245,.25}:hover?V{.126,.211,.229}:soft;
 panel(x,y,a,b,bg,.98);
 if(selected&&!main)panel(x,y+b-2,a,2,tone);
 label(x+a*.5,y+b*.5+size*.34,title,size,main?ink:selected||hover?ivory:muted,2,1);
}
void header(){
 X0=ox();Y0=oy();count=0;tone=folio.mode==2?accent:foam;
 rect(0,0,w,h,tone,1,-15);
 panel(0,0,1280,720,ink,.22);
 panel(0,0,1280,83,ink,.69);
 label(46,34,"V E R A X I S",14,accent,2,0,1.5);label(45,62,"KARA DUVAR",23,ivory,0,0,1.6);
 control(100,293,21,159,46,"P    Güçler",false);
 control(101,459,21,186,46,"U    Karakter",folio.mode==1);
 control(102,652,21,197,46,"O    Meslekler",folio.mode==2);
 char s[144];snprintf(s,sizeof(s),"SV %d    /    %d VK    /    %d %s",g.level,g.vk,folio.mode==1?skillPoints():workPoints(),folio.mode==1?"KP":"MP");
 label(1235,51,s,18,cream,2,2);panel(45,83,1190,1,tone,.68);
}
void footer(const char*tip){
 panel(45,648,1190,1,cream,.34);
 label(45,685,folio.note[0]?folio.note:tip,15,folio.note[0]?(folio.good?foam:accent):ivory,2);
 control(103,1090,663,145,37,"Esc    Geri",false,false,14);
}
void crest(float x,float y,int icon,bool active,bool ready,bool sel,int id){
 x+=X0;y+=Y0;
 float r=sel?33:27;
 hit(id,x-X0-65,y-Y0-32,130,88);
 stone(x,y,r,icon,active?2:ready?1:0,sel||folio.hover==id);
}
void path(float x,float y,float a,float b,bool filled){
 fiber(x+X0,y+Y0,a+X0,b+Y0,3,ink,.78);
 fiber(x+X0,y+Y0,a+X0,b+Y0,filled?1.6f:1.f,filled?tone:muted,.86);
 diamond(X0+(x+a)*.5,Y0+(y+b)*.5,3.8,filled?tone:cream);
}
void listEntry(int id,int pic,int y,const char*name,const char*detail,bool on){
 hit(id,45,y,296,85);
 panel(45,y,296,85,on?V{.096,.19,.201}:folio.hover==id?soft:pane,.96);
 if(on)panel(45,y,3,85,tone);
 art(pic,57,y+11,63);
 label(133,y+36,name,17,on?ivory:cream,2);
 label(133,y+61,detail,13,on?tone:muted,1);
}
void attributes(){
 char line[170];auto &f=folio;
 panel(45,108,502,517,pane,.94);panel(567,108,668,517,pane,.94);
 label(68,154,"Geçmişin",32,ivory,0);label(520,150,rpg.background<0?"TEK SEÇİM":"HATIRLANDI",13,accent,2,2,1);
 for(int i=0;i<6;i++){
  float x=68+i%2*227,y=178+i/2*59;
  control(140+i,x,y,218,50,backstories[i].name,f.choice==i,false,15);
 }
 auto &o=backstories[f.choice];
 const int icons[]={1,9,7,13,11,5};art(icons[f.choice],71,370,109);
 label(198,403,o.name,23,ivory,0);
 snprintf(line,sizeof(line),"+2 %s     +2 %s",statNames[o.a],statNames[o.b]);label(198,438,line,16,foam,2);
 wrap(X0+198,Y0+464,o.gift,15,305,ivory);
 control(151,68,524,450,45,rpg.background<0?"F    Geçmişi seç":o.name,true,rpg.background<0);
 label(70,600,"Önce geçmişi seçmek puan dağıtımını kolaylaştırır.",14,muted);
 label(596,154,"Nitelikler",32,ivory,0);snprintf(line,sizeof(line),"%d serbest puan",spare());label(1206,151,line,17,accent,2,2);
 for(int i=0;i<8;i++){
  float y=177+i*42;hit(155+i,589,y,619,38);
  if(i==f.sel||folio.hover==155+i)panel(589,y,619,38,soft,1);
  label(609,y+25,statNames[i],16,ivory,2);
  for(int a=0;a<10;a++)panel(755+27*a,y+15,22,8,a<stat(i)?(a<foundations[i]?cream:foam):V{.16,.21,.24});
  snprintf(line,sizeof(line),"%d / 10",stat(i));label(1090,y+25,line,16,cream,2,2);
  control(165+i,1113,y+3,84,32,"+1",false,i==f.sel,15);
 }
 label(601,546,statEffects[f.sel],16,ivory,1);
 label(601,592,"Her niteliğe en çok 3 puan ekle. Üst sınır 10.",15,muted,1);
 footer("Oklar   Nitelik ve geçmiş     F   Geçmişi seç     Enter   Puan ver     1 - 4   Dallara dön");
}
void skills(){
 auto &f=folio;if(f.group==4){attributes();return;}
 char title[168];
 label(46,128,"KARAKTER",28,ivory,0,0,1.4);
 label(339,127,"24 beceri",14,muted,2,2);
 for(int i=0;i<4;i++){
  int n=__builtin_popcount((unsigned(rpg.learned)>>(6*i))&63);
  snprintf(title,sizeof(title),"%d   /   6 öğrenildi",n);listEntry(10+i,12+i,151+93*i,specialties[i],title,f.group==i);
 }
 snprintf(title,sizeof(title),"5    Nitelikler     /     %d puan",spare());
 control(14,45,532,296,53,title,true,false,16);
 label(46,614,rpg.background<0?"Geçmiş henüz seçilmedi":backstories[rpg.background].name,16,cream,1);
 int base=f.group*6,id=base+f.sel;
 panel(365,111,508,511,pane,.42);
 label(619,145,specialties[f.group],22,cream,0,1,2);
 float a[]={619,497,741,497,741,619},b[]={210,308,308,435,435,534};
 circ(X0+619,Y0+372,193,.6,foam,.25);circ(X0+619,Y0+372,151,.53,foam,.23);
 for(int i=1;i<6;i++)for(int j=0;j<i;j++)if(lifePre[i]&(1<<j))path(a[i],b[i],a[j],b[j],trained(base+i));
 for(int i=0;i<6;i++){
  int uid=base+i;auto name=lifeNodes[uid].name;float wid=length(name,2,15,0)+22;
  crest(a[i],b[i],(uid*7+5)%20+20*f.group,trained(uid),!blockSkill(uid),i==f.sel,20+i);
  panel(a[i]-wid*.5,b[i]+43,wid,24,ink,.91);label(a[i],b[i]+60,name,15,f.sel==i?accent:ivory,2,1);
 }
 panel(893,111,342,511,pane,.96);panel(893,111,342,2,tone);
 art(12+f.group,990,135,148);
 label(1064,320,lifeNodes[id].name,29,ivory,0,1);
 snprintf(title,sizeof(title),"%d KP    /    %s",lifeCost(id),specialties[f.group]);label(1064,352,title,16,tone,2,1);
 panel(917,375,294,1,cream,.38);
 wrap(X0+918,Y0+407,lifeNodes[id].desc,16,288,ivory);
 auto why=blockSkill(id);snprintf(title,sizeof(title),"%s%s",why&&!trained(id)&&!strchr(why,'.')?"Önce    /    ":"",why?why:"Öğrenilebilir");
 label(1064,523,title,14,why?accent:foam,2,1);
 control(29,916,547,296,51,trained(id)?"Öğrenildi":why?"Kilitli":"Enter   /   Öğren",false,!why,16);
 footer("1 - 4   Dal      5   Geçmiş ve nitelikler      Oklar   Beceri      Enter   Öğren      KP   Karakter puanı");
}
void jobs(){
 auto &f=folio;int n=f.profession,tab=n/4,step=f.step;char b[196];auto &c=crafts[n];
 for(int j=0;j<3;j++)control(30+j,45+99*j,111,96,39,gilds[j],j==tab,false,14);
 for(int i=0;i<4;i++){
  int j=i+4*tab;snprintf(b,sizeof(b),"%s   /   %d üretim",crafts[j].guild,rpg.made[j]);
  listEntry(34+i,j,164+94*i,crafts[j].job,b,n==j);
 }
 snprintf(b,sizeof(b),"Siparişler    %d / 12",ordersDone());label(45,569,b,18,cream,2);
 control(54,45,582,296,40,"4     Çanta ve ekipman",false);
 panel(357,111,493,405,pane,.69);
 label(603,149,c.job,29,ivory,0,1,1);label(603,174,c.guild,14,tone,2,1,1.1);
 float ax[]={435,603,603,771},ay[]={295,231,360,295};
 for(int j=1;j<3;j++){path(ax[0],ay[0],ax[j],ay[j],rpg.courses[n]&(1<<j));path(ax[j],ay[j],ax[3],ay[3],rpg.courses[n]&8);}
 for(int j=0;j<4;j++){
  crest(ax[j],ay[j],(n+j*3)%20+40,rpg.courses[n]&(1<<j),!blockWork(n,j),step==j,40+j);
  label(ax[j],ay[j]+58,ranks[j],14,j==step?accent:ivory,2,1);
 }
 const char*desc[]={"Üretimi açar ve çırak olursun.","Ana malzemeden bir adet tasarruf et.","Ürünün kuşanma bonusu bir kademe artar.","En iyi kalite. Teslimde +6 VK kazan."};
 label(604,447,desc[step],15,ivory,1,1);
 auto reason=blockWork(n,step);
 control(45,381,462,445,40,reason?reason:"Enter    Öğren    /    1 MP",false,!reason);
 panel(868,111,367,405,pane,.958);panel(868,111,367,2,tone);
 art(n,884,127,105);label(1004,157,c.product,22,ivory,0);label(1004,183,gearTypes[c.slot],14,cream,2);
 snprintf(b,sizeof(b),"Çantada %d   /   %d üretildi",rpg.bag[n],rpg.made[n]);label(1004,210,b,14,muted);
 snprintf(b,sizeof(b),"%s   +%s%d",c.effect,(n==SEER||n==RANGER||n==MERCHANT||n==ENGINEER||n==MECHANIC||n==SCRIBE)?"%":"",workQuality(n)*craftScale[n]);
 label(891,264,b,16,foam,2);panel(890,282,321,1,cream,.32);
 snprintf(b,sizeof(b),"Tarif    %d %s   +   %d %s",needPart(n,0),parts[c.a],needPart(n,1),parts[c.b]);label(892,312,b,15,ivory,2);
 control(46,890,329,163,43,"Space    Üret",false,bool(rpg.courses[n]&1));
 control(47,1060,329,151,43,equipped(n)?"G    Çıkar":"G    Kuşan",equipped(n));
 snprintf(b,sizeof(b),"%s    /    %d VK",c.client,orderPay(n));label(892,405,b,15,cream,2);
 control(48,890,424,321,38,(rpg.orders>>n&1)?"Sipariş tamamlandı":"T    1 adet teslim et",false,false);
 int slot=rpg.slots[c.slot];snprintf(b,sizeof(b),"Takılı    /    %s",slot<0?"Boş":crafts[slot].product);label(892,492,b,14,muted);
 snprintf(b,sizeof(b),"Malzeme    /    +2 adet %d VK     /     %s",pricePart(),zone==3?"Obada satın al":zone==1||arena?"Satın almak için seç":"Alışveriş Vapora'da");label(361,551,b,15,cream,2);
 for(int i=0;i<4;i++){snprintf(b,sizeof(b),"F%d     %s     %d",1+i,parts[i],rpg.material[i]);control(50+i,359+i*221,567,212,45,b,i==c.a||i==c.b,false);}
 footer("1 - 3   Bölge     Yukarı / aşağı   Meslek     Sol / sağ   Dal     Enter   Öğren     MP   Meslek puanı");
}
void inventory(){
 auto &f=folio;char b[168];
 label(46,138,"KUŞANILANLAR",23,cream,0,0,1.3);
 control(54,975,109,260,38,"4    Mesleklere dön",false);
 for(int j=0;j<3;j++){
  int id=rpg.slots[j];int x=45+400*j;
  panel(x,163,390,94,soft,.97);panel(x,163,390,2,id>=0?foam:muted);
  if(id>=0)art(id,x+12,173,72);
  label(x+99,198,gearTypes[j],15,foam,2);
  label(x+99,232,id>=0?crafts[id].product:"Boş",22,ivory,0);
 }
 for(int i=0;i<12;i++){
  auto &c=crafts[i];bool on=i==f.profession,own=rpg.bag[i]>0,hot=f.hover==60+i;
  int x=45+i%3*400,y=276+i/3*79;
  hit(60+i,x,y,390,72);panel(x,y,390,72,on?V{.18,.21,.215}:hot?soft:pane,.96);
  if(on)panel(x,y,3,72,tone);
  art(i,x+12,y+8,56);
  snprintf(b,sizeof(b),"%s    x %d",c.product,rpg.bag[i]);label(x+82,y+29,b,16,on?tone:own?ivory:muted,2);
  bool pct=i==SEER||i==RANGER||i==MERCHANT||i==ENGINEER||i==MECHANIC||i==SCRIBE;
  snprintf(b,sizeof(b),"%s  +%s%d",c.effect,pct?"%":"",craftScale[i]*workQuality(i));
  label(x+82,y+53,b,14,equipped(i)?foam:muted);
  if(equipped(i))diamond(X0+x+364,Y0+y+35,7,foam);
 }
 snprintf(b,sizeof(b),"%s    /    %s",crafts[f.profession].job,gearTypes[crafts[f.profession].slot]);
 label(45,624,b,16,cream,2);
 control(73,635,597,286,40,"Enter    Tarife git",false);
 control(74,931,597,304,40,equipped(f.profession)?"G    Çıkar":"G    Kuşan",false,rpg.bag[f.profession]>0);
 footer("Oklar    Ürün seç      G    Kuşan veya çıkar      Enter    Tarife git      4    Mesleklere dön");
}
int lastPanel=-1;
int activePanel(){return folio.mode==1?folio.group:folio.mode==2?(folio.inventory?16:8+folio.profession/4):-1;}
void draw(){lastPanel=activePanel();header();if(folio.mode==1)skills();else if(folio.inventory)inventory();else jobs();}
void pointer(int x,int y,bool click){
 if(lastPanel!=activePanel())return;
 int a,b;SDL_GetWindowSize(win,&a,&b);if(!a||!b)return;
 float px=x*w/a-X0,py=y*h/b-Y0;int id=-1;
 for(int i=0;i<count;i++){auto v=targets[i];if(px>=v.x&&px<v.x+v.w&&py>=v.y&&py<v.y+v.h)id=v.id;}
 auto &f=folio;f.hover=id;if(!click||id<0)return;
 f.note[0]=0;
 if(id>=100&&id<=103){if(id==103)folioKey(41);else if(id!=f.mode+100)folioMode(id-100);return;}
 if(id>=10&&id<=14){f.group=id-10;f.sel=0;}
 if(id>=20&&id<=25)f.sel=id-20;
 if(id==29)folioKey(40);
 if(id>=30&&id<=32)folioKey(id);
 if(id>=34&&id<=37){f.profession=f.profession/4*4+id-34;f.step=0;}
 if(id>=40&&id<=43)f.step=id-40;
 if(id==45)folioKey(40);
 if(id==46)folioKey(44);
 if(id==47)folioKey(10);
 if(id==48)folioKey(23);
 if(id>=50&&id<=53)purchase(id-50);
 if(id==54)folioKey(33);
 if(id>=60&&id<=71)f.profession=id-60;
 if(id==73)folioKey(40);
 if(id==74)folioKey(10);
 if(id>=140&&id<=145&&rpg.background<0)f.choice=id-140;
 if(id==151)remember();
 if(id>=155&&id<=162)f.sel=id-155;
 if(id>=165&&id<=172){f.sel=id-165;addStat(f.sel);}
}
}
