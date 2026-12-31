namespace UI {
 struct Point{float x,y,u,v,z;V rgb;float a;};
 Point points[200000];int np;
 float metrics[336];u32 tex,vao,buf,programUI;
 float w,h,scale;
 V ink={.041,.062,.074},ivory={.98,.958,.88},muted={.733,.789,.788},accent={1,.749,.372},green={.307,.926,.79};
 void init(){
  uploadSkin(14,"data/life.rgb",1254,1254);
  uploadSkin(15,"data/skyline.rgb",1672,941);
  programUI=program("shaders/ui.vert","shaders/ui.frag");
  glGenVertexArrays(1,&vao);glBindVertexArray(vao);glGenBuffers(1,&buf);glBindBuffer(ARRAY,buf);
  glEnableVertexAttribArray(0);glVertexAttribPointer(0,2,FLOAT,0,sizeof(Point),nullptr);
  glEnableVertexAttribArray(1);glVertexAttribPointer(1,3,FLOAT,0,sizeof(Point),(void*)8);
  glEnableVertexAttribArray(2);glVertexAttribPointer(2,4,FLOAT,0,sizeof(Point),(void*)20);
  u8*data=(u8*)readfile("data/type.kd");memcpy(metrics,data,sizeof(metrics));
  glGenTextures(1,&tex);bind(7,tex,TA);filter(TA,0x2703);
  glTexImage3D(TA,0,0x8229,32,40,336,0,RED,UB,data+sizeof(metrics));glGenerateMipmap(TA);free(data);
 }
 void layout(){
  scale=mn(W/(tree.open?1280.f:1000.f),H/720.f);w=W/scale;h=H/scale;
 }
 void rect(float x,float y,float a,float b,V col,float alpha=1,int i=-1){
  auto pt=[&](float u,float v){points[np++]={x+u*a,y+v*b,u,v,float(i),col,alpha};};
  pt(0,0);pt(1,0);pt(1,1);pt(0,0);pt(1,1);pt(0,1);
 }
 void diamond(float x,float y,float r,V col,float alpha=1){
  auto pt=[&](float u,float v){points[np++]={x+u*r,y+v*r,0,0,-1,col,alpha};};
  pt(-1,0);pt(0,-1);pt(1,0);pt(-1,0);pt(1,0);pt(0,1);
 }
 int glyph(const char*&s){
  int ch=(u8)*s++;
  if(ch<128)return ch<32||ch>126?0:ch-32;
  if(!*s)return 0;
  const char*t="İıÇçĞğÖöŞşÜü";char b=*s++;
  for(int i=0;i<12;i++)if(ch==(u8)t[i*2]&&b==t[i*2+1])return 95+i;
  if(ch==195){
   switch((u8)b){case 162:return 'a'-32;case 174:return 'i'-32;case 187:return 'u'-32;case 130:return 'A'-32;}
  }
  if(ch==226&&(u8)b==128&&*s){
   int c=(u8)*s++;
   if(c==156||c==157)return '"'-32;
   if(c==152||c==153)return 39-32;
   if(c==147||c==148)return '-'-32;
   return 0;
  }
  while(((u8)*s&192)==128)s++;
  return 0;
 }
 float length(const char*s,int f,float size,float spacing){
  float a=0;while(*s){a+=metrics[glyph(s)+f*112]*(size/25)+spacing;}return a;
 }
 void text(float x,float y,const char*s,float size,V col,int f=1,int align=0,float spacing=0,float opacity=1){
  float k=size/25;
  if(align)x-=length(s,f,size,spacing)*(align==2?1:.5f);
  for(;*s;){
   int i=glyph(s)+f*112;
   rect(x-2*k,y-30*k,32*k,40*k,col,opacity,i);
   x+=metrics[i]*k+spacing;
  }
 }
 int hit(int x,int y){
  int a=0,b=0;SDL_GetWindowSize(win,&a,&b);if(!a||!b)return -1;
  float u=x*w/a-w*.5f,v=y*h/b-h*.5f;
  if(fabsf(u)>220||v< -205)return -1;
  int i=int((v+205)/36);return i<menuItems?i:-1;
 }
 void settings(){
  float a=w*.5f,b=h*.5f;
  rect(a-252,b-317,504,634,ink,.964);
  rect(a-252,b-317,504,2,accent);
  text(a-218,b-275,"VERAXIS   /   KARA DUVAR",13,accent,2,0,1.65);
  text(a-218,b-229,"OYUN AYARLARI",33,ivory,0);
  char s[64];snprintf(s,64,"%d x %d",mainView.w,mainView.h);text(a+213,b-231,s,14,muted,1,2);
  for(int i=0;i<menuItems;i++){
   float y=b-205+i*36;
   if(i==choice){
    rect(a-221,y,442,35,{.185,.215,.215},.81);
    rect(a-222,y,3,35,accent);
   }
   text(a-206,y+23,label[i],16,i==choice?accent:ivory,i>8?2:1);
   if(i==0)text(a+207,y+23,qualityName[quality],16,accent,2,2);
   else if(i<9){
    bool on=*flags[i];
    text(a+182,y+23,i==7&&!audioDev?"Ses aygıtı yok":on?"Açık":"Kapalı",14,on?green:muted,1,2);
    diamond(a+202,y+17,6,on?green:muted);
    if(!on)diamond(a+202,y+17,4,ink);
   }else if(i==choice)text(a+204,y+23,"ENTER",12,muted,2,2,1);
   if(i==8)rect(a-221,y+35,442,1,muted,.26);
  }
  rect(a-218,b+267,436,1,muted,.23);
  text(a,b+290,"F5   Sabitle    F9   Yükle    F10   Menü    Esc   Dön",14,muted,1,1);
 }
 const char*chapter(){
  int s=story.stage;
  if(Scenes48::morning())return "00     SON SAKİN AKŞAM";
  if(training())return story.path==0?"NYG-01    SARKA":story.path==1?"KYG-01    SEMBOL":"OYG-01    SİSTEM";
  return s<2?"01     UYANMA":s<4?"02     İLK TEMAS":s==4?"03     SINIR":s<=5?"04     YOL AYRIMI":s==6?"04     PRIMUS DEVRİYESİ":"04     KIZIL EŞİK";
 }
 const char*location(){
  return zone>=4?Road::location():zone==3?(Grove::field()?"VAPORA FIELDS    /    KERVAN":"OUTNODES   /   VARDÜN"):zone==0?"OUTNODES   /   KUZEY OBASI":zone==1?"VAPORA FIELDS   /   BATI PAZARI":"NODE SECTOR   /   KIZIL EŞİK";
 }
 V blood={1,.236,.16};
 void line(float x,float y,float width,float value,V col){
  rect(x,y,width,6,{.184,.21,.23});if(value>0)rect(x,y,width*lim(value),6,col);
 }
 void wrap(float x,float y,const char*str,float size,float width,V col){
  char buf[360]={};int n=0;
  while(*str){
   const char*word=str;while(*str&&*str!=' ')str++;
   int l=str-word;
   if(n&&n+l<358){buf[n]=' ';memcpy(buf+n+1,word,l);buf[n+l+1]=0;
    if(length(buf,1,size,0)>width){buf[n]=0;text(x,y,buf,size,col);y+=size+6;n=0;}
    else{n+=l+1;while(*str==' ')str++;continue;}}
   if(l<358){memcpy(buf,word,l);buf[l]=0;n=l;}
   while(*str==' ')str++;
  }
  if(n)text(x,y,buf,size,col);
 }
 void headings(float x,float y,const char*txt){
  diamond(x+3,y-5,4.7,accent);text(x+17,y,txt,13,accent,2,0,1.32);
 }
#include "tree_ui.hpp"
#include "life_ui.hpp"
 void hints(){
  float a=w*.5,b=h*.5;
  rect(a-286,b-302,572,604,ink,.978);rect(a-286,b-302,572,2,accent);
  headings(a-254,b-263,"KARA DUVAR    /    KONTROLLER");
  const char*keys[]={"W A S D   /   Shift","Fare   /   Z","V   /   C","E   /   1-4","Sol tık   /   I","Sağ tık   /   K","Space / Ctrl","1  2  3  R    /    B","Tab","G","J","1 - 5","Q   /   F","M   /   H   /   F11","Esc"};
  const char*lines[]={"Yürü veya koş","Bak veya yakınlaştır","Kamera değiştir veya karakterini incele","Etkileş veya konuşmada seç","Hafif darbe / enerji atışı","Ağır darbe / güçlü atış","Kaçın / Gard ve zamanlamalı savuşturma","Güçler; R ile güvenli prova. B rehber","Taktik Mod, üç hamle planla ve uygula","Şifa otu kullan",zone==3?"Harita, zaman ve hedef seçimi":"Yolculuk günlüğü ve envanter","Dövüş dışında grafik ayarları","Kalite profili ve FPS","Ses, arayüz ve tam ekran","Ayarlar ve çıkış"};
  for(int i=0;i<15;i++){
   text(a-252,b-219+i*31,keys[i],15,accent,2);text(a-66,b-219+i*31,lines[i],15,ivory);
  }
  text(a,b+270,"I  Donanım   U  Karakter   O  Meslekler   Alt  Gizlilik   F12  Siyaset",14,muted,2,1);
  text(a,b+294,"6  Aktif implant    7  İklim (otomatik / açık / yağmur / fırtına)",14,green,2,1);
 }
 void evacLog(){
  float x=w*.5f-418,y=h*.5f-295;rect(x,y,836,590,ink,.98f);rect(x,y,836,3,accent);
  headings(x+28,y+35,"AHG-01  /  KÜLLERDEN DOĞAN");
  text(x+28,y+72,Evac25::s.departed?"Kuzey obasının yeniden inşası":goalText(),27,ivory,0);
  char b[200];snprintf(b,sizeof(b),"TAHLİYE  %d / 3     İNŞA  %d / 3     ALARM  %d",Evac25::rescued(),Evac25::restored(),Evac25::s.alarm);
  text(x+28,y+104,b,15,accent,2);
  rect(x+28,y+122,780,1,muted,.35f);
  text(x+28,y+148,"TAHLİYE HATLARI",14,muted,2);text(x+446,y+148,"YENİDEN İNŞA",14,muted,2);
  for(int i=0;i<3;i++){int r=Evac25::s.route[i],p=Evac25::s.project[i];float yy=y+171+i*78;
   rect(x+28,yy,378,69,slate,.19f);rect(x+28,yy,3,69,r==3?green:accent);
   text(x+42,yy+22,Evac25::routes[i],18,ivory,2);
   const char*state=r==3?"Güvenli alanda":r==2?"Eşlik et":r==1?"Hazırlanıyor":Evac25::s.departed?"Yardım edilemedi":"Geçit kapalı";
   snprintf(b,sizeof(b),"%s  /  %s",Evac25::survivors[i],state);text(x+42,yy+44,b,14,r==3?green:muted);
   float t=r==3?1:r==2?Evac25::s.progress[i]/4.f:0;rect(x+42,yy+56,345,4,slate,.6);rect(x+42,yy+56,345*t,4,green);
   rect(x+446,yy,362,69,slate,.19f);rect(x+446,yy,3,69,p==2?green:accent);
   text(x+460,yy+22,Evac25::projects[i],18,ivory,2);
   snprintf(b,sizeof(b),"%s   /   %d%%",p==2?"Tamamlandı":p==1?"İnşa sürüyor":"Malzeme bekliyor",p==2?100:int(100*Evac25::s.build[i]/Evac25::duration[i]));
   text(x+460,yy+44,b,14,p==2?green:muted);
   rect(x+460,yy+56,328,4,slate,.6);rect(x+460,yy+56,328*(p==2?1:Evac25::s.build[i]/Evac25::duration[i]),4,green);
  }
  rect(x+28,y+416,780,1,muted,.35);
  const char*e[]={"Okunmadı","Tanıklara açıklandı","Tülin'e verildi","İsim silindi"};
  const char*c[]={"Sevk bekleniyor","Eren'e seslendin","Sessizce izledin","Araba işaretlendi"};
  snprintf(b,sizeof(b),"Yalın'ın fişi: %s    /    Eren: %s",e[Evac25::s.choice],c[Evac25::s.convoy]);text(x+28,y+446,b,15,ivory);
  snprintf(b,sizeof(b),"Outnodes itibar %+d     Primus itibar %+d     Vapora itibar %+d",Polity23::reputation(Polity23::Outnodes),Polity23::reputation(Polity23::Primus),Polity23::reputation(Polity23::Vapora));text(x+28,y+475,b,15,accent,2);
  snprintf(b,sizeof(b),"Lif %d   Hurda %d   Hücre %d   Yankı %d   VK %d",rpg.material[0],rpg.material[1],rpg.material[2],rpg.material[3],g.vk);text(x+28,y+507,b,16,ivory);
  wrap(x+28,y+534,"Tahliye için en az bir grubu güvene ulaştır, fişi oku, Eren'in aracını izle ve teker izini incele. Yardım masası üç yapıyı kalıcı olarak onarır.",15,770,muted);
  text(x+808,y+575,"J / Esc  Kapat",14,accent,2,2);
 }
 void evacHUD(){
  if(!Evac25::task())return;
  float x=26,y=112;char b[120];
  rect(x,y,312,98,ink,.89f);snprintf(b,sizeof(b),"Tahliye %d/3   /   Alarm %d",Evac25::rescued(),Evac25::s.alarm);text(x+18,y+25,b,15,accent,2);
  if(Evac25::s.active>=0){int i=Evac25::s.active;float progress=Evac25::s.route[i]==1?1-Evac25::s.prep/(Evac25::s.method[i]==2?1.f:float(5-i)):Evac25::s.progress[i]/4.f;
   snprintf(b,sizeof(b),"%s  /  %d%%",Evac25::routes[i],int(100*lim(progress)));text(x+18,y+49,b,14,ivory);
   if(i==0&&Evac25::s.route[i]==1&&Evac25::s.method[i]==1&&!Polity23::crouch)text(x+18,y+70,"Sol Alt  /  Çömel",14,accent,2);
   else if(Evac25::s.route[i]==2&&dxz(hero,Evac25::routeAt(i))>3.25f)text(x+18,y+70,"Grup seni bekliyor",14,accent,2);
   else{rect(x+18,y+62,274,4,muted,.22f);rect(x+18,y+62,274*lim(progress),4,green);}
  }else{text(x+18,y+49,Evac25::ready()?(Evac25::rescued()==3?"Çıkış hazır / tüm gruplar güvenli":"Çıkış hazır / diğer gruplar isteğe bağlı"):"J  /  Tahliye günlüğü",14,ivory);}
  rect(x+18,y+81,274,5,muted,.25f);rect(x+18,y+81,274*Evac25::watch,5,V{.95f,.23f,.13f});
  if(Evac25::watch>.08f)text(x+292,y+75,"Gözcü",12,blood,2,2);
 }
 void log(){
  if(Evac25::s.enabled&&(zone==0||zone==1)){evacLog();return;}
  float x=w/2-382,y=h/2-266;
  rect(x,y,764,532,ink,.975);rect(x,y,764,2,accent);
  headings(x+32,y+41,"VERAXIS   /   YOLCULUK GÜNLÜĞÜ");
  text(x+32,y+92,chapter(),34,ivory,0);
  text(x+32,y+126,goalText(),19,green,2);
  rect(x+32,y+144,700,1,muted,.31);
  char b[220];
  auto data=[&](int i,int side,const char*label,const char*val){
   float a=x+32+side*364,k=y+179+i*32;
   text(a,k,label,15,muted);text(a+322,k,val,15,ivory,2,2);
  };
  data(0,0,"Köken",story.origin<0?"Belirsiz":origins[story.origin]);
  data(1,0,"Yol",story.path<0?"Seçilmedi":paths[story.path]);
  snprintf(b,sizeof(b),"%d / %d",int(hp),hpMax());data(2,0,"Can",b);
  snprintf(b,sizeof(b),"%d",story.pressure);data(3,0,"Norm Basıncı",b);
  snprintf(b,sizeof(b),"%d",stat(ANCHOR)-7+(story.ritual?1:0)+(story.path==1?2:0)+(has(DN2)&&fight.loss<40));data(4,0,"Ek Çapa",b);
  data(5,0,"Savaş izi",story.perk==1?"Keskinlik":story.perk==2?"Derin okuma":story.perk==3?"İkinci nefes":"Kazanılmadı");
  data(0,1,"Outnodes",story.ritual?"+10":"0");
  snprintf(b,sizeof(b),"%+d",story.trust);data(1,1,"Kai ile güven",story.stage<3?"-":b);
  data(2,1,"Çarkhalk",story.cogs==1?"+10":"0");
  snprintf(b,sizeof(b),"%d / 3",__builtin_popcount((unsigned)story.stones));data(3,1,"Uyanmış mühür",b);
  snprintf(b,sizeof(b),"%d",story.stage>=6?potions:1+story.herb+trained(BOTANY));data(4,1,"Şifa otu",b);
  snprintf(b,sizeof(b),"%d / 3",__builtin_popcount((unsigned)story.trade));data(5,1,"Kai ile takas",b);
  rect(x+32,y+366,700,1,muted,.27);
  const char*tip=copying()?"İlk Temas   /   Soldaki bakır aktarıcıdan üç alıcının izini sür. İstersen doğu kapısından devam edebilirsin.":story.stage==0?"Baban ateşin yanında. Sağ taraftaki parlayan bitkiyi alırsan savaşa fazladan bir şifa otuyla başlarsın.":story.stage==1?"Eren Kün'ün son sözü: Dön. Fenerlerin altından kuzey kapısına ilerle.":story.stage==2?"Kai tezgâhların arasında. Masasındaki iki bardaktan biri senin için.":story.stage==3?"Doğu kapısının ardında Norm sızıyor. Ne duyduğuna dikkat et.":story.stage<6?"Solda bir Uyanan bekliyor. Onunla konuşabilir, taş mühürleri uyandırabilir veya doğrudan suyun ortasındaki ize gidebilirsin.":story.stage==6?"Kırmızı işaret bir sonraki saldırıyı gösterir. Tab ile yavaşlat, üç hamle seç, Tab ile uygula. B ile aktif yeteneklerini incele.":"Kızıl Eşik babanın bir hatırasını saklıyor. Avlunun ortasından halkaya yaklaş.";
  if(boss())tip=advice[story.phase];
  if(zone==1&&rpg.quest==1)tip="Denge Borcu    /    Esma'ya kanıt veya Röle Çekirdeği getir. Dilersen ikna, blöf ya da gözdağı kullan. Doğu kapısından önce bitir.";
  if(zone==1&&rpg.quest==0&&!copying())tip="İsteğe bağlı    /    Esma ilaçları için ödeme bekliyor. Pazarın sağ tarafında, doğu kapısı yakınında.";
  if(training())tip="Sol kıyıda yoluna özgü bir sınav seni bekliyor. Onu tamamladıktan sonra büyük halkaya dön.";
  wrap(x+32,y+400,tip,15,690,ivory);
  const char*memory=story.debt==1?"Kai'nin borcu   /   Sağ kıyıdaki mührü dinle.":story.debt==2?"Kai'nin borcu   /   Tamamlandı":story.clue?"İpucu   /   Doğu koridorunda Norm sızıntısı":"";
  if(story.link&&route()==2)memory=story.style==1?"Omnis   /   Sistem Erozyonu +10":"Omnis   /   Sistem Erozyonu +2";
  if(story.link&&route()==1)memory=story.style==1?"Taş, Kün, Bitig":story.style==2?"Böri, At, Ok":"Kanat, Kün, At";
  if(story.link&&route()==0)memory=story.style==2?"Sarka'nın güvenini kazandın.":"Sarka seni izliyor.";
  if(zone==1&&has(KS4))memory=g.recipients?"Omnis    /    Batı pazarı, 3 mesaj gönderildi. Aktarıcı sol tarafta.":"Omnis    /    Batı pazarı, 3 hat açık. Aktarıcı sol tarafta.";
  if(rpg.quest>=2&&zone==1){
   const char*result[]={"","","İkna   +27 VK","Blöf   +27 VK","Gözdağı   +18 VK","Üretim   +34 VK","Kanıt   +12 VK"};
   snprintf(b,sizeof(b),"Denge Borcu   /   %s     +2 KP    +2 MP     Sipariş %d/12",result[rpg.quest],ordersDone());memory=b;
  }
  text(x+32,y+449,memory,14,green,2);
  if(has(DATA)||g.receipt||rpg.quest>=2)snprintf(b,sizeof(b),"Primus %+d    Obscura %+d    VK %d    AHG-08 ipucu %d    Erozyon %d",g.primus,g.obscura,g.vk,clues(),g.erosion);
  else snprintf(b,sizeof(b),"Seviye %d    P   Beceri ağacı    BP %d    GXP %d    VK %d    AHG-08 ipucu %d",g.level,g.bp,g.gxp,g.vk,clues());
  text(x+32,y+475,b,14,accent,2);
  text(x+32,y+502,"J   /   Kapat",14,accent,2);
  text(x+732,y+502,arena?"Antrenman    /    Kayıt kapalı":"Otomatik kayıt   /   Görev adımları",13,muted,1,2);
 }
 int answerHit(int x,int y){
  int a,b;SDL_GetWindowSize(win,&a,&b);if(a<1||b<1)return -1;
  float u=x*w/a-w/2,v=y*h/b-(h-179);
  if(testimony()&&Lore47::beat<0){
   float width=mn(580,w*.45);u=x*w/a-(w-width-48);v=y*h/b-(h*.5-49);
   if(u<0||u>width||v<0||v>=216||fmodf(v,54)>46)return -1;
   return int(v/54);
  }
  if(liveDialogue()&&w>=1160){
   u=x*w/a-(w-649)-195;v=y*h/b-(h*.5f-14);
  }
  if(!liveDialogue()&&options()==4)v+=50;
  if(u< -195||u>408||v<0||v>=47*options())return -1;
  return int(v/47);
 }
 void dialogue(){
  Speech s=speech();
  bool live=liveDialogue()&&w>=1160;
  const float left=live?w-893:w*.5f-438,top=live?h*.5f-189:h-(options()==4?404:354);
  float x=left+244;
  if(live){
   for(int i=0;i<100;i++){
    float q=i*.01;
    rect(x-132+8*i,0,8,h,ink,.81f*lim(q*4));
   }
   rect(x,top-23,53,2,accent);
   text(x,top-36,zone>=4?Road::location():zone==3?(Grove::field()?"VAPORA FIELDS    /    KERVAN":"OUTNODES   /   VARDÜN"):zone==0?"OUTNODES   /   KUZEY OBASI":zone==1?"VAPORA FIELDS   /   BATI PAZARI":"NODE SECTOR   /   KIZIL EŞİK",14,accent,2,0,1.32);
   rect(x,top+154,602,1,muted,.4f);
  }else{
   rect(0,0,w,h,{.013,.018,.031},.26);
   rect(left,top,876,options()==4?375:325,ink,.973);rect(left,top,876,2,accent);
  }
  if(live){}else if(s.face>=0){
   rect(left+19,top+22,205,205,white,1,-2-s.face);
   rect(left+19,top+227,205,2,accent);
   text(left+122,top+267,zone>=4?"VERAXIS":zone==3?(Grove::field()?"VAPORA":"VARDÜN"):zone==0?"OUTNODES":zone==1?"VAPORA":"NODE SECTOR",14,muted,2,1,1.9);
  }else if(Spirit85::owns(page)){
   using namespace Spirit85;char k[100];int i=selection;V c=patrons[i].tint;
   text(left+122,top+44,"RUH ANTLAŞMASI",15,accent,2,1);
   for(int j=0;j<3;j++)diamond(left+122,top+104,34-j*8,j%2?ink:c*.4f);
   snprintf(k,sizeof(k),"Yankı %.0f / 100",Spirit85::s.resonance);text(left+122,top+167,k,15,ivory,2,1);line(left+35,top+182,174,Spirit85::s.resonance/100.f,tier()>=2?blood:accent);
   text(left+122,top+207,curse(),14,tier()>=2?blood:green,2,1);
   snprintf(k,sizeof(k),"Sadakat %d / 100",Spirit85::s.favor[i]);text(left+122,top+241,k,14,ivory,2,1);line(left+35,top+255,174,Spirit85::s.favor[i]/100.f,green);
   text(left+122,top+288,Spirit85::s.active==i?"BAĞ ETKİN":"F8 / Ruh defteri",14,muted,2,1);
  }else if(Age84::owned(page)){
   const char* label=page==Age84::ritualPage?"RİTÜEL DONANIMI":page==Age84::developPage?"UZMANLAŞMA":page==Age84::missionPage?"YEREL GÖREV":"DÜNYA DENGESİ";
   text(left+122,top+52,label,14,accent,2,1);
   if(page==Age84::ritualPage){int i=Age84::selection;char k[80];snprintf(k,sizeof(k),"%d / %d  ·  Kalite %d/3",i+1,Age84::instruments,Age84::s.grade[i]);text(left+122,top+100,k,15,ivory,2,1);line(left+35,top+125,174,Age84::s.grade[i]/3.f,green);text(left+122,top+181,Age84::s.selected==i?"Kuşanılı":"8 / Ritüel çantası",14,muted,2,1);}
   else {int t=Age84::region;char k[80];snprintf(k,sizeof(k),"Gerginlik %d/100",Age84::s.tension[t]);text(left+122,top+104,k,15,ivory,2,1);line(left+35,top+124,174,Age84::s.tension[t]/100.f,accent);text(left+122,top+180,"9 / Dünya defteri",14,muted,2,1);}
  }else if(page==Stealth77::lawPage){
   text(left+122,top+52,"GÜVENLİK",15,accent,2,1);int f=Stealth77::local();if(f>=0){char k[60];snprintf(k,sizeof(k),"Aranma  %d / 100",Stealth77::s.wanted[f]);text(left+122,top+105,k,15,ivory,2,1);line(left+35,top+120,174,Stealth77::s.wanted[f]/100.f,accent);}text(left+122,top+181,"F2 / Yerel kayıt",14,muted,2,1);
  }else if(page==World76::relief){
   int t=World76::viewed;
   text(left+122,top+46,"YEREL DEPO",15,accent,2,1);
   for(int i=0;i<4;i++){
    int n=Society::s.town[t].stock[i];
    float y=top+86+43*i;
    char label[96];snprintf(label,sizeof(label),"%s   %d / 30%s",Artisan::materialNames[i],n,n<7?"   !":"");
    text(left+35,y,label,14,ivory,2);
    line(left+35,y+9,174,n/30.f,n<7?accent:green);
   }
   text(left+122,top+270,"!  Yedi birimin altında",13,muted,2,1);
  }else if(World76::owned(page)){
   text(left+122,top+52,"KERVAN / ŞİFA",15,accent,2,1);char k[80];snprintf(k,sizeof(k),"Yara yükü  %.0f / 100",World76::s.strain);text(left+122,top+104,k,15,ivory,2,1);line(left+35,top+118,174,World76::s.strain/100.f,accent);text(left+122,top+174,World76::s.cargo.from>=0?"Mühürlü yük var":"Yük yok",15,green,2,1);text(left+122,top+218,"F7 / Kervan defteri",13,muted,2,1);
  }else if(Life75::owned(page)){
   text(left+122,top+52,"KİŞİSEL KAYIT",15,accent,2,1);int id=page==Life75::journalPage?Life75::bookID:Life75::selected;if(id>=0&&id<Life75::count){char k[80];snprintf(k,sizeof(k),"Güven  %d / 10",Life75::trust(id));text(left+122,top+99,k,15,ivory,2,1);line(left+35,top+115,174,Life75::trust(id)/10.f,green);for(int j=0;j<3;j++){float y=top+153+j*37;int st=Life75::s.stage[id];diamond(left+45,y-5,7,st>=j+2?green:muted);text(left+61,y,j==0?"Kabul":j==1?"Kanıt / yardım":"Son karar",14,ivory,2);}if(Age84::enabled()){snprintf(k,sizeof(k),"Tutum: %s",Age84::memoryLabel(id));text(left+122,top+270,k,14,accent,2,1);}}
  }else if(Evac25::pageOwned(page)){
   text(left+122,top+44,page==Evac25::pRelief?"YENİDEN İNŞA":page==Evac25::pAid?"YARDIM PAKTI":"KUZEY OBASI",14,accent,2,1);
   for(int i=0;i<3;i++){float y=top+75+i*56;int st=page==Evac25::pRelief?Evac25::s.project[i]:Evac25::s.route[i];text(left+29,y,page==Evac25::pRelief?Evac25::projects[i]:Evac25::routes[i],14,ivory,2);float pr=page==Evac25::pRelief?Evac25::s.build[i]/Evac25::duration[i]:Evac25::s.progress[i]/4;rect(left+29,y+12,187,5,muted,.2);rect(left+29,y+12,187*lim(pr),5,green);text(left+29,y+34,st==(page==Evac25::pRelief?2:3)?"Tamam":st?"Sürüyor":"Bekliyor",12,muted);}
  }else if(page==78||page==79){
   for(int i=0;i<Polity23::Count;i++){
    float y=top+25+i*27;
    bool on=i==Polity23::selection||(page==79&&i==Polity23::partner);
    if(on){rect(left+17,y-17,205,25,V{.12,.19,.18},.96);rect(left+17,y-17,3,25,accent);}
    char k[24];snprintf(k,sizeof(k),"%+d",Polity23::reputation(i));
    text(left+26,y,Polity23::names[i],14,on?accent:ivory,2);
    text(left+213,y,k,14,Polity23::reputation(i)<0?V{.91,.37,.21}:green,2,2);
   }
   char k[48];snprintf(k,sizeof(k),"PAKT    %d / 3",Polity23::pledged());
   text(left+122,top+273,k,14,accent,2,1);
  }else{
   for(int i=0;i<4;i++)diamond(left+122,top+138,88-i*6,i%2?ink:accent,.96);
   diamond(left+122,top+138,42,green);diamond(left+122,top+138,33,ink);diamond(left+122,top+138,14,accent);
   text(left+122,top+267,Lore47::beat>=0?"ANLATI KAYDI":page==78?"SİYASİ EKONOMİ":page==77?"GEÇİŞ DENETİMİ":page==69?(Living::mode==9?"YOL OLAYI":Living::mode==3||Living::mode==4?"YEREL PAZAR":Living::mode==2||Living::mode==7||Living::mode==8?"YEREL HALK":"SİLAH ZANAATI"):"KARA DUVAR",14,muted,2,1,1.7);
  }
  text(x,top+46,s.name,29,accent,0,0,.44);
  wrap(x,top+82,s.line,(Spirit85::owns(page)||Age84::owned(page)||page==Stealth77::lawPage||World76::owned(page)||Life75::owned(page)||page==78||page==79||Evac25::pageOwned(page)||Lore47::beat>=0)?16:18,600,ivory);
  if(page==78){char k[130];snprintf(k,sizeof(k),"Döngü %d   |   Sevkiyat %d   |   Engellenen %d   |   Yardım %d",Polity23::s.cycle,Polity23::s.exports,Polity23::s.blocked,Polity23::s.aid);text(x,top+155,k,14,green,2);}

  const char*opts[]={s.a,s.b,s.c,s.d};
  for(int i=0;i<options();i++){
   float y=top+175+47*i;
   bool on=answer==i;
   rect(x,y,604,40,on?V{.172,.207,.203}:V{.075,.101,.116},.98);
   if(on)rect(x,y,3,40,accent);
   char a[2]={char('1'+i),0};text(x+19,y+26,a,15,accent,2);
   text(x+51,y+26,opts[i],16,on?ivory:muted,on?2:1);
  }
  if(page==32&&stat(REFLEXES)>=8)text(x,top+140,"Sinyal   /   Kai sol eliyle masanın altındaki düğmeyi arıyor.",14,green,2);
  if(page==41&&stat(INTEL)>=7)text(x,top+140,"Veri   /   Ödeme tek. İkinci kayıt sonradan eklenmiş.",14,green,2);
  if(page==4&&has(SY1))for(int i=0;i<2;i++){
   char z[68];snprintf(z,sizeof(z),"Güven  %+d",trustFor(story.kaiReply,i)+speechGains());
   text(x+575,top+201+i*47,z,14,green,2,2);
  }
  if(has(DATA)&&s.face==1){char z[72];snprintf(z,sizeof(z),"Güven  %+d",story.trust);text(x+585,top+46,z,16,green,2,2);}
  if(live)text(x,top+353,"1 - 3     Seçim           Enter     Onayla",14,muted,2);else {char keys[32];if(options()==1)snprintf(keys,sizeof(keys),"1   /   Enter");else snprintf(keys,sizeof(keys),"1-%d   /   Enter",options());text(left+122,top+300,keys,13,ivory,2,1);}
 }
 bool project(V pos,float&x,float&y){
  V d=forward(),r=norm(cross(d,Y)),u=cross(r,d);
  V v=pos-eye;float z=dot(v,d),f=h*.5f/tanf(fov*PI/360);
  x=w*.5f+dot(v,r)*f/mx(.056,z);y=h*.5f-dot(v,u)*f/mx(.056,z);
  return z>.12&&x>30&&x<w-30&&y>22&&y<h-22;
 }
 struct TagBox{float x,y,r;}; TagBox occupied[32];int numTags=0;
 void marker(V pos,const char*label,V color,bool main){
  float x,y;bool visible=project(pos,x,y);
  if(!visible&&!main)return;
  if(!visible){
   float a=dot(norm(cross(forward(),Y)),pos-eye);
   if(fabsf(a)<3&&dot(pos-eye,forward())>0){x=w*.5f;y=144;}else{x=a>0?w-100:100;y=h*.5;}
  }
  float d=dxz(hero,pos);
  if(d>2||!main){
   char s[104];if(main)snprintf(s,sizeof(s),"%s   %.0f m",label,d);
   else snprintf(s,sizeof(s),"%s",label);
   float len=length(s,2,13,0);
   x=lim(x,len*.5f+14,w-len*.5f-14);
   y=lim(y,71,h-93);
   float px=x,py=y;
   for(int trial=0;trial<7;trial++){
    bool blocked=false;
    for(int t=0;t<numTags;t++)if(fabsf(occupied[t].x-x)<occupied[t].r+len*.5+23&&fabsf(occupied[t].y-y)<54)blocked=true;
    if(!blocked)break;
    float side=trial%2?-1:1;
    x=lim(px+side*(96+41*(trial/2)),len*.5+14,w-len*.5-14);y=lim(py+56*(trial/4),82,h-93);
   }
   if(numTags<32)occupied[numTags++]={x,y,len*.5f};
   if(fabsf(px-x)>1)fiber(px,py,x,y,1.1f,color,.59f);
   rect(x-len*.5f-10,y-41,len+20,25,ink,.88);
   text(x,y-23,s,13,ivory,2,1);
   diamond(x,y,10,ink,.94);diamond(x,y,8,color);diamond(x,y,4,ink);
  }
 }
 #include "duel_ui.hpp"
 void ritualHUD(){
    int i=Age84::s.selected;char k[120];snprintf(k,sizeof(k),"0  %s  /  %s",Age84::tools[i].name,Age84::rhythm?"RİTİM":Age84::cooldown[i]>0?"SOĞUYOR":"HAZIR");
    rect(w*.5f-185,h-158,370,28,ink,.92f);text(w*.5f,h-139,k,15,accent,2,1);
    if(Age84::rhythm){float left=w*.5f-185,top=h-220;rect(left,top,370,58,ink,.95f);for(int n=0;n<4;n++){float x=left+10+n*90;bool on=n==Age84::expected();rect(x,top+5,84,29,on?V{.16f,.31f,.23f}:ink,.98f);const char* labels[]={"1 Kalkan","2 Zayıflat","3 Darbe","4 Çağır"};text(x+42,top+23,labels[n],13,on?green:muted,2,1);}
     float d=Age84::beat-Age84::ritualClock;line(left+12,top+41,346,lim(1-d/Age84::interval()),fabsf(d)<Age84::interval()*.23f?green:accent);
     if(Age84::allyTime>0){snprintf(k,sizeof(k),"Yankı dostu %.0f sn",Age84::allyTime);text(w*.5f,top-9,k,14,green,2,1);}
    }
 }
 void combatHUD(){
  char s[100];float x,y;
  float prevX=-1000,prevY=-1000;
  if(boss())bossMeter();else for(int i=0;i<2;i++){
   auto &e=foes[i];if(e.hp<=0)continue;
   if(project(e.pos+Y*2.18,x,y)){
    x=lim(x,109,w-109);y=lim(y,77,h-131);if(fabsf(prevX-x)<171&&fabsf(prevY-y)<45)y+=46;prevX=x;prevY=y;
    rect(x-83,y-29,166,44,ink,.89);
    const char*t=e.stun>0?"Kilitlendi":e.wind>0?(zone==3&&Grove::shade(Grove::encounter)&&i?"Halkadan çık":i?"Atışa hazırlanıyor":"Darbe geliyor"):zone==3?(Grove::shade(Grove::encounter)?(i?"Yarık Sesi":"Duvar Gölgesi"):(i?"Veri Rahibi":"Mühür Rahibi")):i?"Primus Nişancısı":"Primus Muhafızı";
    if(Realm86::active()&&e.wind<=0&&e.stun<=0)t=Realm86::foeName(i);
    const char*state=Defense22::label(i);if(state)t=state;
    if(marked()&&!state){snprintf(s,sizeof(s),"Açık   /   %.0f can",ceilf(e.hp));t=s;}
    if(Age84::linkTime[i]>0){
     snprintf(s,sizeof(s),"Silahla vur / %.1f sn",Age84::linkTime[i]);t=s;
    }else if(Age84::weak[i]>0)t="Zayıf / Büyüyle bağla";
    bool counter=Defense22::canRiposte(i);
    if(counter){
     snprintf(s,sizeof(s),"Karşı vur / %.2f sn",Defense22::riposte);t=s;
    }
    text(x,y-10,t,13,counter?green:e.wind>0?accent:ivory,2,1);
    line(x-75,y-4,150,e.hp/e.maxHP,e.stun>0?green:blood);
    rect(x-75,y+6,150,3,{.18f,.21f,.23f});
    auto &brain=Defense22::brains[i];
    if(brain.exposed>0)rect(x-75,y+6,150*lim(brain.exposed/1.65f),3,green);
    else rect(x-75,y+6,150*lim(brain.poise/100.f),3,accent);
    if(tracking&&Defense22::selected==i){diamond(x-92,y-9,7,green);diamond(x-92,y-9,3,ink);}
   }else{
    x=dot(norm(cross(forward(),Y)),e.pos-eye)>0?w-46:46;diamond(x,h*.52,13,blood);diamond(x,h*.52,7,ink);
   }
  }
  if(Feel21::marker>0&&Feel21::lastAttack==Feel21::Ranged&&project(Feel21::markPos,x,y)){
   float a=lim(Feel21::marker/.16f);for(int i:{-1,1})for(int j:{-1,1})fiber(x+i*7,y+j*7,x+i*15,y+j*15,2.1f,ivory,a);
  }
  if(Feel21::pending>=0){float u=1-Feel21::wind/Feel21::windTotal;rect(w*.5f-91,h*.72f,182,27,ink,.82f);text(w*.5f,h*.72f+17,"GÜÇ TOPLANIYOR",12,ivory,2,1);line(w*.5f-85,h*.72f+23,170,u,green);}
  if(hitTimer>0&&project(lastHit+Y*(.68-hitTimer),x,y)){
   snprintf(s,sizeof(s),"-%d",int(damage));text(x+38,y-11,s,25,accent,0,1);
  }
  int incoming=Defense22::threat();
  if(incoming>=0){
   const char* names[]={"Darbe","Ağır darbe","Atış","Ritüel"};
   float left=foes[incoming].wind;
   V tint=left<=.19f?blood:accent;
   rect(26,h-280,298,54,ink,.92f);
   snprintf(s,sizeof(s),"%s   /   %.2f sn",names[Defense22::brains[incoming].type],left);
   text(42,h-262,s,13,tint,2);text(307,h-262,"F4",12,muted,2,2);
   text(42,h-242,Defense22::advice(incoming),15,ivory,2);
   line(42,h-234,265,lim(left/Defense22::tell(incoming)),tint);
  }
  rect(26,h-144,298,116,ink,.9);
  snprintf(s,sizeof(s),"CAN  %d    KALKAN  %d    G  Şifa x%d",int(ceilf(hp)),int(guardBuff+skill.absorb),potions);
  text(43,h-119,s,13,ivory,2);line(43,h-109,262,hp/hpMax(),blood);
  snprintf(s,sizeof(s),"%s   %d       SİNYAL   %d",pools[route()],int(charge),int(signal));
  text(43,h-77,s,14,green,2);line(43,h-66,262,charge/energyCap(),green);
  line(43,h-47,262,stamina/100,accent);
  belt();
  if(Defense22::guard||Defense22::feedback>0||Defense22::riposte>0||Defense22::breakTime>0){
   const char *state=Defense22::breakTime>0?"GARD KIRILDI":Defense22::riposte>0?"KARŞI SALDIRI HAZIR":Defense22::feedback>0&&Defense22::result==Defense22::Parried?"SAVUŞTURULDU":Defense22::window>0?"SAVUŞTURMA PENCERESİ":Defense22::guard?"GARD / DAYANIKLILIK":"BLOK";
   V c=Defense22::breakTime>0?blood:Defense22::riposte>0||Defense22::window>0?green:accent;
   float x0=w*.5f-118,y0=h-110;rect(x0,y0,236,32,ink,.84f);text(w*.5f,y0+20,state,13,c,2,1);
   if(Defense22::riposte>0)line(x0+8,y0+28,220,Defense22::riposte/1.05f,c);
   else if(Defense22::breakTime>0)line(x0+8,y0+28,220,Defense22::breakTime/.92f,c);
  }
  if((Kit::ranged(Kit::weapon())||Society::s.tier[Kit::weapon()]||Society::s.mod[Kit::weapon()])&&!Kit::sign()){
   auto a=Kit::arms[Kit::weapon()];snprintf(s,sizeof(s),"%s +%d / %.1f m",a.name,Society::s.tier[Kit::weapon()],a.reach+Society::reachBonus(Kit::weapon()));rect(26,h-218,298,28,ink,.89);text(42,h-199,s,14,green,2);
  }
  if(Kit::sign()){
   if(Kit::lock>0)snprintf(s,sizeof(s),"%s   /   %s    %.1f sn",Kit::arms[Kit::weapon()].name,Kit::signs[Kit::sign()].name,Kit::lock);
   else snprintf(s,sizeof(s),"%s   /   %s    Hazır",Kit::arms[Kit::weapon()].name,Kit::signs[Kit::sign()].name);
   rect(26,h-218,298,28,ink,.89);text(42,h-199,s,14,Kit::lock>0?muted:green,2);
  }
  if(tact||actionCount){
   float a=w/2; float offset=boss()?100:0;
   rect(a-254,35+offset,508,87,ink,.949);
   text(a,63+offset,tact?"TAKTİK MOD    /    TAB İLE UYGULA":"HAMLELER UYGULANIYOR",16,green,2,1);
   const char*actionNames[]={"Hafif","Ağır","Kaçın",kit[route()][3].name,"Şifa",kit[route()][0].name,kit[route()][1].name,kit[route()][2].name};
   for(int i=0;i<3;i++){
    float x=a-160+i*160;rect(x-68,78+offset,136,32,{.12,.16,.19});
    text(x,100+offset,i<actionCount?actionNames[actions[i]]:"-",13,ivory,2,1);
   }
  }else if(InputBuf102::kind>=0||Chain105::best){
   float center=w*.5f;
   rect(center-108,h-74,216,40,ink,.91f);
   if(InputBuf102::kind>=0){
    const char* names[]={"Hafif","Ağır","Kaçın"};
    snprintf(s,sizeof(s),"Sırada / %s",names[InputBuf102::kind]);
    line(center-96,h-42,192,InputBuf102::timer/InputBuf102::Window,accent);
   }else{
    if(Chain105::best==3)snprintf(s,sizeof(s),"3 isabet / Nefes yenilendi");
    else snprintf(s,sizeof(s),"Aynı hedef / %d / 3",Chain105::best);
    line(center-96,h-42,192,Chain105::left/1.25f,green);
   }
   text(center,h-54,s,14,ivory,2,1);
  }
 }
 #include "wild_ui.hpp"
 #include "road_ui.hpp"
 void borderHUD(){
  float m=w*.5f;char b[180];rect(24,22,425,103,ink,.92);rect(24,22,3,103,accent);
  text(43,49,"KARA YOLU / SINIR HATTI",15,accent,2);snprintf(b,sizeof(b),"%s → %s",Border74::name(Border74::s.from),Border74::name(Border74::s.to));text(43,78,b,15,ivory,2);text(43,104,Border74::s.phase==1?"Çıkış kapısına yürü":Border74::reason(),14,green,2);
  snprintf(b,sizeof(b),"%d m  /  %d VK",int(dxz(hero,Border74::target())),g.vk);rect(w-223,22,198,50,ink,.9);text(w-42,52,b,16,ivory,2,2);
  marker(Border74::target()+Y*1.9f,Border74::prompt(),accent,true);
  if(Border74::s.phase==2&&Border74::s.permit==2&&hero.z>0)marker({-5.2f,1.4f,0},"Alt / Bakım tüneli",green,false);
  if(Border74::s.raid==1&&!Border74::s.settled&&Border74::s.clock>0){snprintf(b,sizeof(b),"Arama bitiyor: %.0f sn",ceilf(12-Border74::s.clock));text(m,140,b,16,green,2,1);}
  if(auto p=prompt()){snprintf(b,sizeof(b),"E / %s",p);rect(m-185,h-124,370,42,ink,.9);text(m,h-97,b,16,accent,2,1);}
  rect(m-230,h-62,460,38,ink,.9);text(m,h-38,"WASD  Yürü    Shift  Koş    Alt  Çömel    E  Etkileşim",14,ivory,2,1);
  if(noticeTime>0)text(m,h-155,notice,15,green,2,1);
 }
 void realmMap(){
  rect(0,0,w,h,ink,.95f);float x=w*.5f,y=h*.5f;headings(x-180,78,"KIRIK HAFIZA / RUH ÂLEMİ");
  rect(x-125,y-205,250,410,{.08f,.12f,.19f},1);rect(x-121,y-201,242,402,{.17f,.22f,.30f},.32f);
  auto px=[&](V p){return x+p.x*14;};auto py=[&](V p){return y+p.z*13;};
  for(V p:Realm86Geo::posts)diamond(px(p),py(p),5,muted);
  for(V p:{Realm86Geo::exitAt,Realm86Geo::first,Realm86Geo::battleAt,Realm86Geo::second,Realm86Geo::altar})diamond(px(p),py(p),6,green);
  if(Realm86::s.progress<2)rect(x-110,py({0,0,-4.5f}),220,3,blood);diamond(px(hero),py(hero),8,ivory);circ(px(Realm86::target()),py(Realm86::target()),12,2,accent,1);
  text(x,h-48,Realm86::goal(),18,ivory,2,1);text(x,h-23,"J / Kapat",14,muted,2,1);
 }
 void status(){
  if(Realm86::active()){
   rect(26,24,340,86,ink,.91f);rect(26,24,3,86,accent);headings(46,55,"KIRIK HAFIZA");text(46,84,Realm86::goal(),17,ivory,2);
   if(inFight()){combatHUD();ritualHUD();}else{marker(Realm86::target()+Y*1.7f,Realm86::goal(),accent,true);if(Realm86::s.progress<5)marker(Realm86Geo::exitAt+Y*2.4f,"Vardün eşiği",green,false);}
   if(const char* p=Realm86::prompt()){rect(w*.5f-230,h-102,460,33,ink,.9f);text(w*.5f,h-80,p,16,ivory,2,1);}
   char a[80];snprintf(a,sizeof(a),"Can %.0f / %d   ·   Yankı %.0f%%",hp,hpMax(),Spirit85::s.resonance);text(46,132,a,14,green,2);if(noticeTime>0){
    float wide=length(notice,2,16,0)*.5f+14;
    rect(w*.5f-wide,h-30,wide*2,28,ink,.90f);
    text(w*.5f,h-11,notice,16,ivory,2,1);
   }
   return;
  }
  if(Border74::active()){borderHUD();return;}
  if(zone>=4){questHUD();return;}
  if(zone==3){wildHUD();return;}
  char s[136];
  if(Drill111::active()){
   rect(26,24,346,92,ink,.92f);rect(26,24,3,92,accent);
   if(!Drill111::run.mode)snprintf(s,sizeof(s),"TALİM   %d / 3   %s",Drill111::run.step,Drill111::run.slow?"YARI HIZ":"NORMAL");
   else snprintf(s,sizeof(s),"%s   /   %s",Drill111::lesson(),Drill111::run.slow?"YARI HIZ":"NORMAL");
   headings(44,51,s);text(44,78,Drill111::hint(),16,ivory,2);
   text(44,101,"N / Ders    F4 / Hız    Backspace / Dön",13,muted,2);
   if(Drill111::run.step==3){
    line(44,108,305,lim(Chain105::left/1.25f),green);
   }else if(foes[0].wind>0){
    float total=Defense22::tell(0);
    line(44,108,305,lim(1-foes[0].wind/total),accent);
    float start=349-305*.19f/total;
    rect(start,105,349-start,8,green,.44f);
    rect(start,104,2,10,ivory);
   }
  }else if(!boss()){rect(26,24,312,83,ink,.883);rect(26,24,3,83,accent);
  headings(46,55,chapter());text(46,86,goalText(),18,ivory,2);}
  evacHUD();
  if(Scenes48::rescueTask()&&Scenes48::s.rescue==3){rect(26,112,312,55,ink,.91);snprintf(s,sizeof(s),"İlkin   /   %d%%",int(Scenes48::s.progress/3*100));text(46,133,s,15,ivory,2);line(46,145,268,Scenes48::s.progress/3,green);if(Scenes48::suspicion>.02f)line(46,155,268,Scenes48::suspicion,blood);}
  if(copying()){
   snprintf(s,sizeof(s),"Aktarıcı     /     %d - 3     İsteğe bağlı",g.trace);
   rect(26,112,312,39,ink,.9);text(45,138,s,15,green,2);
  }
  if(showFPS){snprintf(s,sizeof(s),"%d FPS   /   %s",int(fps+.5),qualityName[quality]);rect(w-217,24,191,36,ink,.88);text(w-121,47,s,15,ivory,2,1);}
  if(inFight())combatHUD();
  else{
   if(story.stage!=9){
    V dest=targetPoint();dest.y=story.stage==0||story.stage==2||training()?2.49:story.stage==4||story.stage==5?.91:1.83;
    marker(dest,Scenes48::objective()?Scenes48::label():Evac25::visiting()?"Vapora’ya dönüş":Evac25::task()?Evac25::goalText():story.stage==0?"Eren Kün":story.stage==2?(g.visited?"Kai Valdimyr":"İki bardak"):story.stage==1||story.stage==3?"Kapı":training()?(story.path==0?"Sarka":story.path==1?"Künmelek":"Terminal"):"Eşik",accent,true);
   }
   V lifeTarget;if(Life75::marker(lifeTarget))marker(lifeTarget+Y*1.65f,Life75::targetLabel(),accent,true);else if(World76::marker(lifeTarget))marker(lifeTarget+Y*1.65f,World76::targetLabel(),green,true);else if(Age84::marker(lifeTarget))marker(lifeTarget+Y*1.65f,Age84::targetLabel(),green,true);
   if(Frontier66::available())marker(Frontier66::target()+Y*1.3f,Frontier66::objective(),green,false);
   if(int q=Chronicle49::local();q>=0)marker(Chronicle49::target(q)+Y*1.4,Chronicle49::label(q),green,Chronicle49::s.steps[q]>0);
   if(Evac25::task()){
    for(int j=0;j<3;j++)if(Evac25::s.route[j]==0)marker(Evac25::control[j]+Y*1.37f,Evac25::routes[j],green,false);
    if(Evac25::s.active>=0&&Evac25::s.route[Evac25::s.active]==2){int i=Evac25::s.active;marker(Evac25::routeAt(i)+Y*1.9f,Evac25::survivors[i],green,false);}
    for(int i=0;i<3;i++)if(!(Evac25::s.cache&(1<<i))&&dxz(hero,Evac25::salvageAt[i])<4.5f)marker(Evac25::salvageAt[i]+Y*.8f,"Enkaz malzemesi",green,false);
   }
   if(Evac25::travelAvailable()&&zone==1)marker(Evac25::returnMarket+Y*1.25f,"Obaya dönüş",green,false);
   if(Evac25::hasRelief())marker(Evac25::reliefAt()+Y*1.47f,"Yardım masası",green,false);
   if(zone==1&&rpg.quest<2)marker(arbitrator+Y*2.48,"Esma",accent,false);
   for(int j=0;j<4;j++)if(!(rpg.harvest&(1<<(zone*4+j)))&&(trained(TRACKER)||dxz(hero,caches[zone][j])<3.35||(zone==1&&j==2&&rpg.quest==1)))marker(caches[zone][j]+Y*.94,parts[j],green,false);
   if(zone==1&&!g.book)marker(bookseller+Y*1.91,"Sahaf",green,false);
   if(copying()|| (zone==1&&has(KS4)))marker(relayPoint+Y*2.13,"Aktarıcı",green,false);
   if(findLore())marker(loreSpots[zone]+Y*1.51,"Bellek yankısı",accent,false);
   if(zone==2&&(has(KS1)||rpg.background==0))for(int i=0;i<3;i++)if(!(story.stones&(1<<i)))marker(pillars[i]+Y*2.45,"Mühür",green,false);
   if(zone==1&&story.stage==3&&story.trade!=7)marker(kai+Y*2.25,"Takas",green,false);
   if(zone==2&&story.debt==1)marker(pillars[1]+Y*2.72,"Kai'nin borcu",green,false);
   if(zone==0&&!story.herb)marker(herbSpot+Y*.81,"Şifa otu",green,false);
   if(story.stage==4&&!story.cogs)marker(cog+Y*2.11,"Uyanan",green,false);
   if(sceneTitle>0&&w>1086){
    float l=length(location(),2,14,1.74);
    rect(w/2-l*.5-23,27,l+46,43,ink,.78);
    text(w*.5,55,location(),14,accent,2,1,1.74);
   }
   if(auto s=prompt()){
    float k=length(s,2,18,0)*.5f+44;
    rect(w/2-k,h-113,k*2,50,ink,.93);rect(w/2-k+11,h-103,30,30,accent);
    text(w/2-k+26,h-82,"E",17,ink,2,1);
    text(w/2+17,h-82,s,18,ivory,2,1);
   }
   rect(w/2-391,h-56,782,37,ink,.875);
   text(w/2,h-32,"WASD Yürü    E Etkileşim    I Donanım    P Güçler    U Karakter    O Meslekler    F12 Siyaset    F1 Yardım    Esc Menü",14,ivory,1,1);
  }
  if(inFight()&&noticeTime<=0&&!tact&&!boss()){
   rect(w*.5-309,127,618,36,ink,.85);
   text(w*.5,151,"Sol tık Vur   Sağ tık Ağır   Ctrl Gard   Boşluk Kaç   L Kilitle   Orta tık Değiştir",15,ivory,2,1);
  }
  if(noticeTime>0&&!tact&&!actionCount){
   float wide=length(notice,2,16,0)*.5+23;
   rect(w/2-wide,126,wide*2,42,ink,.92);
   text(w/2,153,notice,16,green,2,1);
  }
 }
 #include "kit_ui.hpp"
 #include "artisan_ui.hpp"
 #include "hub_ui.hpp"
 void drumView(){
  using namespace Drum24;
  float left=36,top=35,Wd=std::min(w-72.f,440.f);
  V tone[]={V{.27f,.88f,.75f},V{.86f,.59f,.22f},V{.64f,.47f,.92f},V{.83f,.85f,.78f}};
  rect(left,top,Wd,118,ink,.94);text(left+20,top+31,"KAM DAVULU",23,ivory,2);
  text(left+20,top+56,storyRite?"Külün içinden sesimizi geri alalım.":"Serbest icra",15,accent,1);
  char buf[120];snprintf(buf,sizeof(buf),"%d BPM   /   %s   /   %s",Raid24::s.tempo,Drum24::practice?"Ritim çalışması":record?"Kayıt":playing?"Döngü":"Serbest",metronome?"Metronom açık":"Metronom kapalı");
  text(left+20,top+84,buf,15,ivory,1);rect(left+20,top+97,Wd-40,3,accent,.24);
  rect(left+20,top+97,(Wd-40)*(1-fmodf(clock/(interval()*2),1.f)),3,accent,.85);
  float panel=std::min(w-72.f,840.f),x=(w-panel)*.5f,y=h-211;
  rect(x,y,panel,184,ink,.92);
  const char* names[]={"1  Merkez","2  Kenar","3  Boğuk","4  Çerçeve"};
  float card=(panel-34)/4;
  for(int i=0;i<4;i++){float xx=x+16+i*card;rect(xx,y+11,card-5,36,tone[i],lane==i&&Drum24::swing>0?.38f:.10f);rect(xx,y+11,3,36,tone[i],.94);text(xx+10,y+34,names[i],16,tone[i],2);}
  if(Drum24::practice){
   float a=x+18,b=x+panel-18,hit=a+panel*.19f,span=b-hit;
   for(int i=0;i<4;i++){float yy=y+61+i*14;rect(a,yy,b-a,1,tone[i],.22);}
   rect(hit,y+51,3,66,ivory,.85);
   for(int i=0;i<notes;i++)if(!scored[i]){float pos=hit+(timeOf(i)-clock)*span/3.5f;if(pos>a&&pos<b)diamond(pos,y+61+pattern[i]*14,6,tone[pattern[i]],.95);}
   snprintf(buf,sizeof(buf),"İsabet %d/%d   /   Seri %d   /   Puan %d%%   /   Rekor %d%%",hits,notes,Drum24::combo,Drum24::quality*100/(notes*2),Raid24::s.best);
   text(x+18,y+130,buf,15,ivory,1);if(feedback>0)text(x+panel-19,y+130,hitMask==2?"KUSURSUZ":hitMask==1?"İYİ":"KAÇTI",15,hitMask>0?green:blood,2,2);
  }else{
   float ww=(panel-36)/16;
   text(x+18,y+66,"16 adım / döngü",14,ivory,1);
   for(int i=0;i<16;i++){float xx=x+18+i*ww;rect(xx,y+76,ww-3,43,step>=0&&step%16==i&&(record||playing)?accent:slate,.29);
    for(int n=0;n<4;n++)if(Raid24::s.loop[i]&(1<<n))rect(xx+3,y+79+n*9,ww-9,6,tone[n],.95);}
   text(x+18,y+138,record?"Vuruşlar sekizlik adımlara yazılıyor. R ile kaydı bitir.":playing?"Döngü çalıyor. Üzerine canlı vuruş ekleyebilirsin.":"1–4 ile çal; R ile kendi ritmini oluştur.",14,ivory,1);
  }
  text(x+18,y+163,"Q Alıştırma    R Kayıt    Boşluk Döngü    M Metronom    Oklar Tempo",14,ivory,1);
  text(x+panel-18,y+178,storyRite?"Enter  Ritüeli bitir":"Esc / 0  Kapat",13,accent,2,2);
 }
#include "lore_ui47.hpp"
 void draw(){
  layout();np=0;numTags=0;
  if(!Artisan::open&&!tree.open&&showBones&&!menu&&!page&&!help&&!journal&&!book)skeletons();
  if(Hub::open)hubView();
  else if(Raid24::active&&!menu){
   float t=Raid24::t;rect(0,0,w,63,{0,0,0},.97);rect(0,h-63,w,63,{0,0,0},.97);
   text(48,40,"I     /     KUZEY OBASI",15,accent,2,0,2);text(w-44,40,"Boşluk    Atla",14,ivory,2,2);
   const char* line=t<4?"Şafaktan önce. Kuzey obası.":t<8.3f?"VERİ RAHİBİ   /   Yalın. Canlı getirilecek. Diğer kayıtları imha edin.":t<12.6f?"Uzakta metalin sesi. Sonra ateş.":t<16.1f?"EREN   /   Oğlum! Uyan!":t<20.8f?"EREN   /   Kalk. Yalın'ı arıyorlar. Norm sustu!":"EREN   /   Kuzey yolunu açık tut. Beni ocağın yanında bul.";
   text(w*.5,h-26,line,19,ivory,1,1);
   float f=t<.6f?1-t/.6f:0;for(float cut:{4.f,8.3f,12.6f,16.1f,20.8f})f=mx(f,.56f*lim(1-fabsf(t-cut)*5));if(f>0)rect(0,0,w,h,{.006f,.01f,.016f},f);
  }else if(Drum24::open&&!menu)drumView();else if(Relic::work.mode&&!menu)workView();else if(Artisan::open&&!menu)craftView();else if(Kit::open&&!menu)gearView();else if(tree.open){if(folio.mode)Life::draw();else constellation();}else if(examine&&!menu&&showHUD){
   rect(w/2-324,h-77,648,45,ink,.88);
   text(w/2,h-49,"Fare   Döndür        Z   Yakınlaş        H   Gizle        Q   Kalite        C   Geri dön",16,ivory,2,1);
   if(noticeTime>0)text(w/2,54,notice,16,green,2,1);
  }
  else if(menu)settings();else if(page==Lore47::logPage)loreLog();else if(book)guide();else if(testimony()&&Lore47::beat<0)interrogation();else if(page)dialogue();else if(help)hints();else if(journal){if(Realm86::active())realmMap();else if(zone>=4)questLog();else if(zone==3)forestMap();else log();}else if(showHUD&&!examine){status();
   if(Slice58::live()&&story.stage<7&&!inFight()&&!overlay()&&prologue<=0){
    float m=w*.5f;int n=Slice58::chapter();
    rect(m-115,19,230,53,ink,.92f);
    for(int i=0;i<5;i++)rect(m-103+42*i,20,38,2,i<=n?accent:muted,.97f);
    text(m,42,Slice58::heading(),13,accent,2,1,.65f);text(m,60,Slice58::hint(),13,ivory,2,1);
   }else if(zone!=3&&Art50::enabled&&Art50::outdoor(zone)&&!inFight()&&!overlay()&&prologue<=0){
    float mid=w*.5f;char stamp[64];
    if(Art50::outdoor(zone))snprintf(stamp,sizeof(stamp),"%02d:%02d  /  %s",Art50::hour,Art50::minute,Art50::phase(zone));
    else snprintf(stamp,sizeof(stamp),"%s",Art50::phase(zone));
    rect(mid-114,20,228,48,ink,.90f);
    // Original rune-inspired knot anchors the world clock.
    diamond(mid-98,44,6,accent);rect(mid-103,43,10,2,accent);
    text(mid+4,39,Art50::district(zone),12,ivory,2,1);
    text(mid+4,57,stamp,12,Art50::daylight>.6f?green:accent,2,1);
   }
   if(!inFight()&&!overlay()&&!arena&&prologue<=0&&Road::s.silence<=0){rect(w-198,h-129,172,27,ink,.87);text(w-36,h-110,"F10  Hikâye günlüğü",13,accent,2,2);}
   if(story.path>=0&&Spirit85::enabled()&&!Border74::active()&&(Spirit85::s.resonance>0||Spirit85::s.active>=0||zone==3)){
    char k[100];float l=w-235,t=zone==3?138:78;V c=Spirit85::tier()>=2?blood:accent;
    rect(l,t,209,56,ink,.89f);snprintf(k,sizeof(k),"Yankı %.0f%% / %s",Spirit85::s.resonance,Spirit85::curse());text(l+104,t+19,k,13,c,2,1);line(l+12,t+25,185,Spirit85::s.resonance/100.f,c);
    int a=Spirit85::s.active;snprintf(k,sizeof(k),a>=0?"F8 · Ruh sadakati %d%%":"F8 · Ruh antlaşmaları",a>=0?Spirit85::s.favor[a]:0);text(l+104,t+47,k,12,green,2,1);
   }
   if(inFight()&&story.path>=0&&Age84::enabled()){
    ritualHUD();
   }else if(!overlay()&&!inFight()&&story.path>=0){rect(w-240,h-159,214,25,ink,.85f);text(w-35,h-142,"8 Ritüeller   9 Dünya",13,accent,2,2);}
   if(story.path>=0&&Implant30::kind()>=0){
    char label[100];int k=Implant30::kind(),q=Artisan::s.worn[11]%3;
    if(Implant30::cooldown>0)snprintf(label,sizeof(label),"6  %s  /  %.0f sn  ·  %d%%",Implant30::names[k],ceilf(Implant30::cooldown),Artisan::s.condition[k+69][q]);
    else snprintf(label,sizeof(label),"6  %s  /  HAZIR  ·  %d%%",Implant30::names[k],Artisan::s.condition[k+69][q]);
    rect(w-320,h-93,294,30,ink,.87f);text(w-35,h-73,label,13,Implant30::cooldown>0?muted:green,2,2);
   }
  }
  if(!menu&&!overlay()&&showHUD&&prologue<=0&& (saveFlash>0||saveError>0)){float v=saveError>0?1:lim(saveFlash*3);V c=saveError>0?blood:green;rect(w-201,h-38,183,27,ink,.84*v);diamond(w-183,h-25,5,c,v);text(w-32,h-19,saveError>0?"Kayıt başarısız":"Kaydedildi",14,c,2,2,0,v);}
  if(!np)return;
  glDisable(DT);glEnable(BLEND);glBlendFunc(0x302,0x303);
  use(programUI);pair("screen",w,h);uni("font",7);uni("faces",10);uni("skyline",15);uni("life",14);uni("pulse",Hub::open?elapsed:tree.time);bind(7,tex,TA);
  glBindVertexArray(vao);glBindBuffer(ARRAY,buf);glBufferData(ARRAY,np*sizeof(Point),points,0x88e0);glDrawArrays(TRI,0,np);glDisable(BLEND);
 }
}
