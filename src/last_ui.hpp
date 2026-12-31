void recordPage(){
 using namespace Road;
 auto &p=pact;bool end=s.step==CODA;
 float x=w*.5-459,y=h*.5-306;char line[158];
 if(end)rect(0,0,w,h,accent,1,-15);
 rect(0,0,w,h,{.004,.013,.022},end?.21:.71);
 rect(x,y,918,612,ink,.95);rect(x,y,918,2,accent);
 text(x+43,y+51,end?"SONSÖZ    /    KARA DUVAR":"GÜNLÜK    /    ÜÇ MEKTUP",14,accent,2,0,2.4);
 snprintf(line,158,"Sv %d   /   %s     %02d sa %02d dk",g.level,paths[route()],int(p.seconds/3600),int(p.seconds/60)%60);
 text(x+870,y+51,line,15,green,2,2);
 text(x+42,y+112,end?endings[route()][p.ending-1]:actTitle(),33,ivory,0,0,.7);
 const char* info=actHint();
 if(end)info=after[route()][p.ending-1];
 if(s.step==GRID)info="Her ışık perdesinde hareket eden aralıktan geç. R ile Norm seni korur, Künbit geçidi genişletir, Omnis ışınları kapatır. Her röleyi E ile etkinleştir.";
 if(s.step==LETTERS)info="İki mektup seçebilirsin. İlki için Sarka'yla konuş. Diğer iki bölgeden yalnızca birinin çağrısına yetişebileceksin.";
 wrap(x+43,y+157,info,18,826,ivory);
 rect(x+43,y+239,828,1,muted,.39);
 text(x+43,y+277,"BÖLGELER",14,accent,2,0,1.6);
 text(x+449,y+277,coalition(),17,green,2);
 for(int j=0;j<3;j++){
  text(x+43,y+312+j*28,letter(j),15,muted);
  text(x+449,y+312+j*28,outcome(j),15,p.votes[j]?ivory:muted,2);
 }
 rect(x+43,y+392,828,1,muted,.32);
 text(x+43,y+425,"YOLUN BEDELİ",14,accent,2,0,1.6);
 snprintf(line,sizeof(line),"Tespit   %d     /     %s",p.attempts,p.battle==2?"Muhafızlar yenildi":p.battle==3?"Mühürlü geçiş":"Kuzey hattı");
 text(x+868,y+425,line,14,green,2,2);
 for(int j=0;j<3;j++){
  bool ok=unlocked(j);float off=x+46+j*277;
  text(off,y+467,endings[route()][j],18,end&&p.ending==j+1?accent:ivory,2);
  text(off,y+496,end&&p.ending==j+1?"Seçtiğin son":ok?"Açık":cost[route()][j],14,ok?green:muted);
 }
 rect(x+43,y+541,828,1,muted,.29);
 text(x+43,y+578,"J    Kapat        F    Vardün'e git",15,accent,2);
 text(x+870,y+578,end?"Dön    /    Üç obada ustaları dinle":"F5    Sabitle     /     F9    Sabit kayda dön",14,muted,2,2);
}
