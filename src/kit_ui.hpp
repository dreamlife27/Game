void gearView(){
 float x=28,y=(h-720)*.5f+28;
 char s[164];const char* names[]={"Silah","Kıyafet","İşleme"};
 rect(x,y,408,664,ink,.969);rect(x,y,408,2,accent);
 text(x+24,y+38,"V E R A X I S    /    DONANIM",15,accent,2);
 snprintf(s,sizeof(s),"%d VK",g.vk);text(x+385,y+39,s,17,green,2,2);
 int eq=Kit::tab<2?Artisan::s.worn[Kit::tab]:-1;bool named=eq>=0&&Artisan::matches(Kit::tab,eq)&&Kit::row==Kit::bag.wear[Kit::tab];
 text(x+22,y+85,named?Relic::title(eq/3,eq%3):Kit::name(Kit::row),named?23:32,named&&Relic::legendary(eq/3,eq%3)?accent:ivory,0);
 for(int j=0;j<3;j++){
  float a=x+22+j*122;bool on=j==Kit::tab;
  rect(a,y+106,118,36,on?V{.121,.271,.264}:V{.071,.119,.135});
  if(on)rect(a,y+140,118,2,green);
  snprintf(s,sizeof(s),"%d    %s",j+1,names[j]);text(a+59,y+130,s,16,on?ivory:muted,2,1);
 }
 for(int i=0;i<Kit::size();i++){
  bool here=i==Kit::row,wearing=Kit::bag.wear[Kit::tab]==i;
  float b=y+160+i*39;
  if(here){rect(x+22,b,362,37,{.157,.216,.225});rect(x+22,b,3,37,accent);}
  diamond(x+43,b+18,5,wearing?green:muted);
  if(!wearing)diamond(x+43,b+18,3,ink);
  text(x+58,b+24,Kit::name(i),16,here?ivory:muted,2);
  if(Kit::owned(i))snprintf(s,sizeof(s),"%s",wearing?"Takılı":"Çanta");
  else if(Kit::tab==0&&Kit::ranged(i))snprintf(s,sizeof(s),"Ustada");
  else snprintf(s,sizeof(s),"%d VK",Kit::price(i));
  text(x+366,b+24,s,14,wearing?green:accent,2,2);
 }
 rect(x+23,y+443,360,1,accent,.47);
 if(Kit::tab==0){
  auto a=Kit::arms[Kit::row];
  snprintf(s,sizeof(s),"%+.0f hasar      %.2f m      %.2f sn / hafif",float(a.hit+Society::damageBonus(Kit::row)),a.reach+Society::reachBonus(Kit::row),(trained(FINESSE)?.404f:.493f)*a.tempo*Society::speedFactor(Kit::row));
 }else if(Kit::tab==1)snprintf(s,sizeof(s),"Takılı    /    %d can     %d Kök     %d Sinyal",hpMax(),stat(ROOT),stat(REFLEXES));
 else snprintf(s,sizeof(s),"Ağır isabet    /    6 sn yenilenme");
 text(x+24,y+476,s,15,green,2);
 if(Kit::tab==0){snprintf(s,sizeof(s),"Kademe %d / 3     %s",Society::s.tier[Kit::row],Living::modules[Society::s.mod[Kit::row]]);text(x+24,y+497,s,14,accent,2);}
 wrap(x+24,y+(Kit::tab==0?520:508),named&&Relic::legendary(eq/3,eq%3)?Relic::legacy[Relic::relicFor(eq/3)].effect:Kit::hint(),14,353,ivory);
 rect(x+22,y+558,362,44,accent);
 text(x+203,y+586,Kit::owned(Kit::row)?"Enter    /    Kuşan":Kit::tab==0&&Kit::ranged(Kit::row)?"Silah ustasından edin":"Enter    /    Satın al ve kuşan",17,ink,2,1);
 text(x+24,y+636,"W S   Seç      A D   Döndür      I veya Esc   Kapat",14,ivory,2);
 if(noticeTime>0){rect(w*.68-197,h-78,394,42,ink,.93);text(w*.68,h-51,notice,14,green,2,1);}
}
void kitClick(int mx,int my){
 int sx,sy;SDL_GetWindowSize(win,&sx,&sy);if(!sx||!sy)return;
 float x=mx*w/sx-28,y=my*h/sy-(h-720)*.5f-28;
 if(x<22||x>384)return;
 if(y>=106&&y<142)Kit::key(30+int((x-22)/122));
 if(y>=160&&y<160+39*Kit::size()){Kit::row=int((y-160)/39);shadowDirty=true;noticeTime=0;}
 if(y>=558&&y<602)Kit::key(40);
}
