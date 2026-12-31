 // A separate spoiler-gated story journal. J remains the tactical/map log.
 void loreLog(){
  using namespace Lore47;
  float x=w*.5f-465,y=h*.5f-328;
  rect(0,0,w,h,ink,.60f);rect(x,y,930,656,ink,.985f);rect(x,y,930,3,accent);
  text(x+26,y+34,"VERAXIS / HİKÂYE GÜNLÜĞÜ",14,accent,2,0,1.22f);
  text(x+26,y+73,"Külün altında",31,ivory,0);
  text(x+900,y+33,"F10 / ESC  Kapat",14,muted,2,2);
  rect(x+26,y+91,878,1,muted,.25f);
  text(x+26,y+115,"ANA GÖREV ZİNCİRİ",13,muted,2);
  int active=Lore47::chapter();
  selected=std::clamp(selected,0,active);
  for(int i=0;i<12;i++){
   float row=y+128+i*36;
   bool on=selected==i,locked=i>active;
   rect(x+24,row,290,32,on?V{.15,.23,.24}:V{.075,.10,.12},locked?.5f:.9f);
   if(on)rect(x+24,row,3,32,accent);
   char num[7];snprintf(num,sizeof(num),"%02d",i+1);
   text(x+36,row+22,num,13,locked?muted:i==active?accent:green,2);
   text(x+66,row+22,locked?"Henüz keşfedilmedi":chapters[i].name,14,locked?muted:ivory,on?2:1);
   if(i==active)diamond(x+300,row+16,4,accent);
  }
  float rx=x+338;
  const auto &c=chapters[selected];
  text(rx,y+120,c.act,14,accent,2);
  text(rx,y+158,c.name,28,ivory,0);
  text(rx,y+190,"NEDEN BURADAYIM?",13,accent,2);
  wrap(rx,y+213,c.why,16,558,ivory);
  text(rx,y+296,"DOĞRULANANLAR / KAYIT",13,green,2);
  wrap(rx,y+319,fact(selected),16,558,ivory);
  text(rx,y+402,"AÇIK SORU",13,accent,2);
  wrap(rx,y+425,Lore47::question(selected),16,558,ivory);
  text(rx,y+487,selected==active?"ŞİMDİ NE YAPACAĞIM?":"BU BÖLÜMDEKİ ROTA",13,accent,2);
  wrap(rx,y+510,selected==active?context():c.hint,16,558,ivory);
  rect(x+26,y+576,878,1,muted,.25f);
  char b[110];snprintf(b,sizeof(b),"BÖLÜM %02d/12   |   %s   |   %d anlatı / %d yan olay",active+1,story.path<0?"Yol seçilmedi":paths[route()],__builtin_popcount(s.seen),Chronicle49::completed());
  text(x+26,y+604,b,14,green,2);
  text(x+26,y+632,Frontier66::s.stage>0?Frontier66::objective():*Chronicle49::recap(selected)?Chronicle49::recap(selected):"Yukarı / Aşağı: bölüm  |  Enter: mevcut  |  J: görev haritası",13,muted);
 }
 void lorePointer(int xx,int yy,bool click){
  if(!click)return;
  int a,b;SDL_GetWindowSize(win,&a,&b);if(a<=0||b<=0)return;
  float x=w*.5f-465,y=h*.5f-328,u=xx*w/a,v=yy*h/b;
  if(u>x+732&&u<x+910&&v>y+10&&v<y+50){openPage(0);return;}
  if(u<x+24||u>x+314||v<y+128||v>=y+560)return;
  int i=int((v-y-128)/36);
  if(i<=Lore47::chapter()&&i>=0)Lore47::selected=i;
 }
