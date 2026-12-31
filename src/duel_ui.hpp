// Included in namespace UI.
void guide(){
 float x=w*.5-417,y=h*.5-307;
 rect(0,0,w,h,ink,.62);rect(x,y,834,614,ink,.98);rect(x,y,834,3,accent);
 char b[224];snprintf(b,sizeof(b),"KARA DUVAR    /    %s    /    %s",paths[route()],pools[route()]);
 headings(x+34,y+44,b);text(x+34,y+94,"Aktif yetenekler",39,ivory,0);
 text(x+793,y+85,"B   /   Kapat",16,accent,2,2);
 const char *recovery[]={"Vur, hasar al veya kaçın. Hafif vuruşu Norm Dalgası ile tamamla.","E ile Kün kazan. 1 ve 2 ile Taş ve Ok'u birleştir.","E ile Veri kazan. R ardından 2 ile ücretsiz protokol kilidi uygula."};
 text(x+34,y+128,recovery[route()],16,muted);
 for(int i=0;i<4;i++){
  auto &p=kit[route()][i];float t=y+155+i*88;
  rect(x+32,t,770,1,muted,.22);
  diamond(x+65,t+40,22,accent);diamond(x+65,t+40,20,ink);
  text(x+65,t+46,bindKey[i],17,accent,2,1);
  text(x+108,t+27,p.name,18,green,2);
  snprintf(b,sizeof(b),"%s%d %s    /    %.1f sn",i==2&&!freeFlow()?"Tümü, en az ":"",powerCost(i),pools[route()],p.cooldown);
  text(x+796,t+27,b,14,muted,1,2);
  const char* desc=p.text;
  if(!route()&&i==1&&has(ARMOR2))desc="12 sn içinde 48 hasar emer. Ağır darbe %60 güçlenir. Çapa -0,3.";
  if(!route()&&i==0&&has(DN1))desc="Hedefin açığına 7 saniye boyunca %65 ilave hasar ver.";
  if(!route()&&i==2&&has(OVERFLOW))desc="Akım ile patlama. Kontrollü Taşma sayesinde yalnızca 1,4 Çapa harcarsın.";
  if(route()==1&&i==2&&(has(RESIST)||has(SM5)))desc="Yüksek alan hasarı. Direnç, kalıcı can kaybını azaltır.";
  if(route()==1&&i==0&&has(SM4))desc="Taş ve Ok birlikte işlenir. İkisi de etkinken Kün daha yavaş dolar.";
  wrap(x+108,t+54,desc,15,681,ivory);
 }
 rect(x+32,y+511,770,1,muted,.41);
 const char* tip=boss()?advice[story.phase]:"Tab ile en fazla üç hamleyi sırala. Tekrar Tab ile uygula. Yenilenme süreleri oyun zamanıyla ilerler.";
 wrap(x+34,y+542,tip,15,740,accent);
 if(!route())snprintf(b,sizeof(b),"Çapa bedeli   %.1f     /     Norm Basıncı   %d",story.anchor*.1,story.pressure);
 if(route()==1)snprintf(b,sizeof(b),"Derin Sembol izi    /    Azami can kaybı   %d",story.scar);
 if(route()==2)snprintf(b,sizeof(b),"Sistem Hack   %d     /     Veri Silah   %d kullanım",story.hacks,story.erased);
 text(x+34,y+589,b,14,muted,2);
}
void interrogation(){
 float width=mn(580,w*.45),x=w-width-48,y=h*.5f-226;
 auto s=speech();const char*opt[]={s.a,s.b,s.c,s.d};
 rect(x-28,y-18,width+56,484,ink,.944);
 rect(x-28,y-18,width+56,2,accent);
 char cap[130];snprintf(cap,sizeof(cap),"KAPI BEKÇİSİ     /     %d - 3     /     %s",story.phase,trials[story.phase]);
 headings(x,y+23,cap);
 text(x,y+82,s.line,33,ivory,0);
 wrap(x,y+119,advice[story.phase],16,width-8,muted);
 for(int i=0;i<4;i++){
  float t=y+177+i*54;bool on=i==answer;
  rect(x,t,width,46,on?V{.179,.216,.222}:V{.067,.101,.122});
  if(on)rect(x,t,3,46,accent);
  char n[]={char('1'+i),0};text(x+24,t+30,n,16,accent,2);
  text(x+60,t+30,opt[i],17,on?ivory:muted,on?2:1);
 }
 text(x,y+432,"1 - 4    Seçim         Enter    Onayla",14,green,2);
}
void bossMeter(){
 float cx=w*.5f;float width=mn(665,w*.56f),left=cx-width/2;
 char b[158];auto&e=foes[0];
 V color=story.phase==1?green:story.phase==2?accent:blood;
 rect(left,20,width,94,ink,.910);
 snprintf(b,sizeof(b),"KAPI BEKÇİSİ     /     %s",trials[story.phase]);
 text(left+21,47,b,18,ivory,2);
 for(int i=1;i<=3;i++)diamond(left+width-88+i*17,41,6.7,i<story.phase?muted:i==story.phase?color:V{.18,.24,.27});
 line(left+20,59,width-40,e.hp/e.maxHP,fight.seal?muted:color);
 const char *warning=fight.pattern==1?"İki yankı   /   Halkalardan çık":fight.pattern==2?"Kimlik darbesi   /   Alanı terk et":fight.pattern==3?"Dalga geliyor   /   Space ile aş":fight.pattern==4?"SİLİNME   /   Yaklaş ve ağır darbe vur":fight.shock>0?"Dalganın içinden kaçın":fight.seal?"Altın mühre git ve E kullan":"Bekçi savunmasız";
 if(e.stun>0)warning="Bekçi kilitlendi";
 if(fight.clock>0)snprintf(b,sizeof(b),"%s     %.1f sn",warning,fight.clock);
 else snprintf(b,sizeof(b),"%s",warning);
 text(left+20,92,b,15,fight.pattern?accent:green,2);
 if(fight.seal)snprintf(b,sizeof(b),"Kayıp   %d / %d",fight.loss,has(DN4)?120:100);
 else if(story.phase==2)snprintf(b,sizeof(b),"Açık   %.1f sn",fight.wall);
 else snprintf(b,sizeof(b),"%.0f / %.0f",ceilf(e.hp),e.maxHP);
 text(left+width-19,92,b,14,ivory,2,2);
 if(fight.clock>0)rect(left,110,width*lim(fight.clock/fight.limit),4,color);
 if(fight.seal){
  V a=links[fight.rune];float dist=dxz(hero,a);
  if(dist>1.47f)marker(a+Y*2.01f,"ALTIN MÜHÜR",accent,true);
  else{rect(cx-137,h-218,274,41,ink,.95);text(cx,h-191,"E     Kimliğini geri al",18,accent,2,1);}
 }
}
void belt(){
 char s[120];float left=w-451,y=h-150;
 rect(left,y,425,126,ink,.925);
 for(int i=0;i<4;i++){
  float x=left+12+203*(i%2),t=y+10+44*(i/2);
  auto& power=kit[route()][i];bool free=powerCost(i)==0;
  V color=skill.cd[i]>0?muted:charge>=powerCost(i)||free?green:V{.6,.51,.48};
  rect(x,t,196,37,{.092,.133,.15});
  if(skill.cd[i]>0)rect(x,t+34,196*(1-skill.cd[i]/power.cooldown),3,accent);
  else rect(x,t+34,196,2,color,.6);
  text(x+10,t+24,bindKey[i],15,accent,2);
  text(x+30,t+23,power.name,13,ivory,2);
  if(skill.cd[i]>0&&!(has(SM3)&&i==0&&!plus.twice))snprintf(s,sizeof(s),"%.1fs",skill.cd[i]);
  else snprintf(s,sizeof(s),"%d%s",powerCost(i),i==2&&!free?"+":"");
  text(x+187,t+23,s,13,color,2,2);
 }
 text(left+14,y+114,"P   Ağaç     B   Güçler     Tab   Taktik     L   Takip",12,muted,2);
 if(has(BS1)||has(DN5)||has(KB5)||has(FK5)||route()==2){
  char row[164];
  if(!route())snprintf(row,sizeof(row),"Basınç   %d      %s",story.pressure,has(DN5)?(plus.deep?"Biçim kullanıldı":"T   Norm Biçimi"):"");
  if(route()==1)snprintf(row,sizeof(row),"%s    %s",has(KB5)&&!plus.deep?"T   Uçmag":"",has(FK5)&&!g.tradeoff?"Y   Fedakârlık":"");
  if(route()==2)snprintf(row,sizeof(row),"Erozyon %d     Tehdit %d    %s",g.erosion,g.threat,has(KN5)&&!plus.deep?"T   Özerk Modül":"");
  if(plus.morph>0)snprintf(row,sizeof(row),"%s    %.1f sn",!route()?"Norm Biçimi":"Özerk Modül",plus.morph);
  rect(left,y-30,425,28,ink,.89);text(left+14,y-10,row,14,accent,2);
 }
 if(route()&&skill.recharge>0)snprintf(s,sizeof(s),"E    %.1f sn",skill.recharge);
 else snprintf(s,sizeof(s),"%s",!route()?"Vur   /   Akım":route()==1?"E   Kün":"E   Veri");
 text(w-40,y+114,s,13,accent,2,2);
 const char*buff=skill.shield>0?"Veri Zırhı":skill.armor>0?"Norm Zırhı":skill.prime>0?"Ücretsiz kilit":skill.relay>0?"Röle aktif":skill.focus>0?"Açık   +%35":skill.sigil>0?"Sembol hazır":nullptr;
 if(buff){rect(26,h-184,188,30,ink,.92);text(42,h-163,buff,14,green,2);}
}
void skeletons(){
 // Project using the exact pose, including the temporary inspection camera.
 V saved=eye;float oYaw=yaw,oPitch=pitch,oFov=fov;
 if(examine)portraitCamera();
 for(int i=0;i<Rig::total;i++){
  auto& b=Rig::cast[i];V c=b.role==6?green:b.role>=5?blood:accent;
  for(int j=1;j<Rig::Count;j++){
   if((j==Rig::Blade||j==Rig::Grip)&&b.role!=5&&b.role!=7&&b.role!=6)continue;
   if(j==Rig::Mount&&b.role!=6)continue;
   if(b.role==8&&j>=Rig::LHip&&j<=Rig::RHeel)continue;
   float x,y,u,v;
   auto projectBone=[&](V p,float &x,float &y){
    V f=forward(),r=norm(cross(f,Y)),up=cross(r,f);float z=dot(p-eye,f);
    if(z<.15)return false;
    float k=h*.5f/tanf(fov*PI/360)/z;
    x=w/2+dot(p-eye,r)*k;y=h/2-dot(p-eye,up)*k;
    return x> -w&&x<2*w&&y> -h&&y<2*h;
   };
   if(!projectBone(b.pt(j),x,y)||!projectBone(b.pt(b.j[j].parent),u,v))continue;
   float d=sqrtf(sq(x-u)+sq(y-v));if(d<.4)continue;
   float px=(y-v)/d*1.35f,py=(u-x)/d*1.35f;
   auto pt=[&](float a,float b){points[np++]={a,b,0,0,-1,c,.92f};};
   pt(x-px,y-py);pt(x+px,y+py);pt(u+px,v+py);
   pt(x-px,y-py);pt(u+px,v+py);pt(u-px,v-py);
   diamond(x,y,4.6,ink);diamond(x,y,3,ivory);
  }
 }
 eye=saved;yaw=oYaw;pitch=oPitch;fov=oFov;
 rect(w/2-120,h-117,240,28,ink,.91);
 text(w/2,h-98,"F2    /    İskeleti gizle",14,green,2,1);
}
