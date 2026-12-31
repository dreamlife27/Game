float hubX(){return mx(48,w*.078);}
float hubY(){return .5f*h+(Hub::tab==Hub::HOME?-47:Hub::rows()==2?-12:-206);}
float gap(){return Hub::tab==Hub::HOME?62:Hub::rows()==2?58:Hub::tab==Hub::PREFERENCES?27:46;}
void hubPointer(int x,int y,bool click){
 int a,b;SDL_GetWindowSize(win,&a,&b);if(!a||!b)return;
 float u=x*w/a-hubX(),v=y*h/b-hubY();
 if(u>=0&&u<(Hub::tab==Hub::HOME?394:529)&&v>=0&&v<gap()*Hub::rows()){
  Hub::pick=int(v/gap());if(click)Hub::select();
 }
}
void hubView(){
 using namespace Hub;
 float x=hubX(),y=hubY(),l=tab==HOME?394:529;
 rect(0,0,w,h,accent,1,-16);
 for(int i=0;i<70;i++){
  float a=fmodf(i*.618f+elapsed*.008f,1.f),b=fmodf(i*.3791f+10000-elapsed*.022f,1.f);
  if(a>.42)diamond(a*w,b*h,1+(i%4)*.41f,accent,.31f+.27f*sinf(elapsed+i));
 }
 if(tab==HOME){
  float t=y-189;
  text(x+4,t,Slice58::active?"V111 / KÜL VE KAYIT":"V111 / KARA DUVAR",13,accent,2,0,1.1);
  rect(x+207,t-5,144,1,accent,.59);diamond(x+358,t-5,4,accent);
  text(x-3,t+91,"VERAXIS",78,ivory,0,0,5.1);
  text(x+4,t+135,"KARA DUVAR",21,accent,2,0,8.6);
 }else{
  text(x,y-77,"VERAXIS    /    KARA DUVAR",13,accent,2,0,2.5);
  text(x-2,y-26,tab==SLOTS?"Bölümler":tab==PREFERENCES?"Ayarlar":tab==BROKEN?"Kayıt okunamadı":"Oyundan çıkılsın mı?",34,ivory,0);
  if(tab==BROKEN)wrap(x,y+162,"Ana dosya ve yedek açılamadı. Yeni başlangıç seçersen bozuk dosya .damaged uzantısıyla korunur.",16,510,accent);
 }
 const char* mainList[]={playing?"Oyuna dön":info[latest].status?"Devam et":"Hikâyeye başla","Bölümler","Ayarlar","Çıkış"};
 auto on=[](bool f){return f?"Açık":"Kapalı";};
 const char* gains[]={"%20","%40","%60","%80","%100"};
 const char* busGains[]={"%0","%20","%40","%60","%80","%100"};
 const char* speeds[]={"%50","%75","%100","%125","%150"};
 const char* values[]={modes[difficulty],qualityName[quality],cams[cameraMode],audioDev?on(audioOn):"Aygıt yok",on(distortion),on(fullscreen),on(showShadow),on(showMirror),on(showFPS),gains[std::clamp(int(volume*5+.5)-1,0,4)],speeds[sensitivity],on(Feel21::reduced),on(softFlash),busGains[std::clamp(int(Audio::sfxGain*5+.5f),0,5)],busGains[std::clamp(int(Audio::musicGain*5+.5f),0,5)],busGains[std::clamp(int(Audio::ambientGain*5+.5f),0,5)],""};
 for(int i=0;i<rows();i++){
  float v=y+i*gap(),base=v+gap()*.64;bool hot=i==pick;
  V col=hot?ivory:muted;
  if(hot){
   rect(x,v,l,gap()-2,{.105,.203,.213},.86);
   rect(x,v,3,gap()-2,accent);diamond(x+22,base-5,4.5f,accent);
  }
  rect(x+3,v+gap()-1,l-3,1,muted,.19);
  if(tab==HOME){
   text(x+43,base,mainList[i],22,col,2);
   if(!i)text(x+l-20,base,names[playing?slot():latest],14,accent,2,2);
  }else if(tab==SLOTS){
   text(x+41,base,i==9?"Geri dön":names[i],17,col,2);
   if(i<9){
    char t[100];auto a=info[i];
    if(playing&&i==slot())snprintf(t,sizeof(t),"Oturum açık");
    else if(a.backup)snprintf(t,sizeof(t),"V%d / Yedek kayıt",a.status);
    else if(a.status==11)snprintf(t,sizeof(t),"%sSv %d    /    %d dk",a.step==Road::CODA?"Bitti    /    ":"",a.level,a.mins);
    else if(a.status)snprintf(t,sizeof(t),"V%d kaydı    /    Devam",a.status);
    else snprintf(t,sizeof(t),"%s",detail[i]);
    text(x+l-14,base,t,14,a.status?green:hot?accent:muted,1,2);
   }
  }else if(tab==PREFERENCES){
   text(x+41,base,settingsList[i],16,col,2);text(x+l-15,base,values[i],15,hot?accent:green,2,2);
  }else text(x+41,base,!i?"Geri dön":tab==LEAVE?"Oyundan çık":"Yeni başlangıç",19,col,2);
 }
 if(tab==HOME){
  const char* tip[]={playing?"Açık oturumu kaldığın yerden sürdür.":info[latest].status?"Son kontrol noktasını yükle.":"Şamanın oğlu olarak Kuzey Obası'nda uyan.","Her bölümün ilerlemesi ayrı kaydedilir.","Zorluk, kamera, ses ve görüntüyü ayarla.","Masaüstüne dön."};
  text(x+1,y+285,tip[pick],16,ivory);
 }else if(tab==PREFERENCES){
  const char* hint=pick==11?"Adım salınımını kapatır, darbe hareketini azaltır.":pick==12?"Ekran parlamasını ve darbe ışıklarını azaltır.":pick==13?"Savaş, adım ve kam davulu efekt kanalını ayarlar.":pick==14?"Harmonik ve sinematik müzik kanalını ayarlar.":pick==15?"Rüzgâr, su ve duvar ortam seslerini ayarlar.":"Zorluk alınan hasarı ve arşivdeki geçişleri etkiler.";
  text(x,y+478,hint,15,muted);
 }else if(tab==SLOTS)text(x,y+492,pick<9?detail[pick]:"Her başlangıcın kendi kontrol noktası vardır.",15,muted);
 if(*Hub::error)text(w*.5,45,Hub::error,15,accent,2,1);
 text(x,h-35,"Yön tuşları veya fare     /     Enter   Seç     /     Esc   Geri",14,muted,2);
 text(w-49,h-35,"V 1 1 1     /     L I N U X",12,ivory,2,2,1.6);
}
