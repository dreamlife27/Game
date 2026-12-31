// The chapter selector reuses each existing slot. A paused game stays in memory.
namespace Hub {
enum Page{HOME,SLOTS,PREFERENCES,BROKEN,LEAVE};
bool open=false,playing=false,mutedCLI=false;
int sensitivity=2;
int tab=HOME,pick=0,latest=0;
float time=0;
char dir[4080]={},error[180]={};
const char* names[]={"Ana hikâye","İlk Temas","Lonca ve meslekler","Vardün","İlk Bedeli","Ferrum Nex","Kara Duvar","Üç mektup","Dövüş talimi"};
const char* detail[]={"Kuzey Obası     /     AHG-01","Batı Pazarı     /     AHG-02","Esma     /     Denge Borcu","Kadim Orman     /     Üç oba","Yol eğitimi     /     AHG-05","Kuzey Kapısı     /     AHG-07","Doğu patikası     /     AHG-09","Sarka     /     AHG-10 - 12","Kızıl Eşik     /     Kayıtsız"};
const char* modes[]={"Hikâye","Dengeli","Zorlu"};
const char* cams[]={"Omuz","Yüksek açı","Birinci şahıs"};
const char* settingsList[]={"Zorluk","Görüntü","Kamera","Ortam sesi","Duvar paraziti","Tam ekran","Gölge","Yansıma","FPS göstergesi","Ses düzeyi","Fare hassasiyeti","Azaltılmış kamera hareketi","Düşük parlama","Efekt sesi","Müzik sesi","Ortam kanalı","Geri dön"};
struct Pref{
 int code=11002,level=1,q=2,cam=0,sound=1,dist=1,full=0,mask=31,last=0,vol=5,speed=2;
} pref;
// Additive trailer kept separate from Pref so legacy 44-byte profil47lore.cfg files load cleanly.
struct AudioPref{
 int code=98001,sfx=5,music=5,ambient=5;
 bool valid()const{return code==98001&&sfx>=0&&sfx<=5&&music>=0&&music<=5&&ambient>=0&&ambient<=5;}
} audioPref;
struct SlotInfo{int status=0,level=0,mins=0,step=0;bool backup=false;};
SlotInfo info[9];
void readProfile();
void readPrefs(){
 char*p=SDL_GetPrefPath("Omni",Slice58::active?"VeraxisDemo58":"Veraxis");if(!p)return;
 snprintf(dir,sizeof(dir),"%s",p);SDL_free(p);
 readProfile();
}
void readProfile(){
 audioPref={};
 char path[4120];snprintf(path,sizeof(path),"%sprofil47lore.cfg",dir);
 FILE*f=fopen(path,"rb");if(!f){snprintf(path,sizeof(path),"%sprofil11.cfg",dir);f=fopen(path,"rb");}
 if(f){
  Pref v{};
  if(fread(&v,sizeof(v),1,f)==1&&v.code==11002&&v.level>=0&&v.level<3&&v.q>=0&&v.q<3&&v.cam>=0&&v.cam<3&&v.last>=0&&v.last<=7){
   pref=v;
   AudioPref ap{};
   if(fread(&ap,sizeof(ap),1,f)==1&&ap.valid())audioPref=ap;
  }
  fclose(f);
 }
 volume=std::clamp(pref.vol,1,5)*.2f;sensitivity=std::clamp(pref.speed,0,4);
 Audio::setBuses(audioPref.sfx*.2f,audioPref.music*.2f,audioPref.ambient*.2f);
 latest=pref.last;difficulty=pref.level;quality=pref.q;distortion=pref.dist;cameraMode=pref.cam;audioOn=pref.sound;
 Feel21::reduced=(pref.mask&64)!=0;
 softFlash=(pref.mask&128)!=0;
 for(int i=1;i<=6;i++)*flags[i]=pref.mask>>(i-1)&1;
}
void savePrefs(){
 if(testing||!*dir)return;
 pref.vol=int(volume*5+.5);pref.speed=sensitivity;pref.level=difficulty;pref.q=quality;pref.dist=distortion;pref.cam=cameraMode;
 audioPref.sfx=std::clamp(int(Audio::sfxGain*5+.5f),0,5);
 audioPref.music=std::clamp(int(Audio::musicGain*5+.5f),0,5);
 audioPref.ambient=std::clamp(int(Audio::ambientGain*5+.5f),0,5);
 if(!mutedCLI&&audioDev)pref.sound=audioOn;
 pref.full=fullscreen;pref.last=latest;pref.mask=(Feel21::reduced?64:0)|(softFlash?128:0);
 for(int i=1;i<=6;i++)pref.mask|=int(*flags[i])<<(i-1);
 char path[4120],tmp[4140];snprintf(path,sizeof(path),"%sprofil47lore.cfg",dir);snprintf(tmp,sizeof(tmp),"%s.tmp.XXXXXX",path);
 Save33::Lock lock(path);
 if(lock.fd>=0){
  int fd=mkstemp(tmp);
  if(fd>=0){
   FILE*f=fdopen(fd,"wb");
   if(f){
    bool ok=fwrite(&pref,sizeof(pref),1,f)==1&&fwrite(&audioPref,sizeof(audioPref),1,f)==1&&!fflush(f)&&!fsync(fileno(f));
    if(fclose(f)==0&&ok&&rename(tmp,path)==0&&Save33::syncDirectory(path))return;
   }else close(fd);
   unlink(tmp);
  }
 }
 snprintf(error,sizeof(error),"Ayarlar yazılamadı. Disk alanını kontrol et.");
}
void scan(){
 for(int j=0;j<8;j++){
  auto &inf=info[j];inf={};
  for(int rev:Slots94::versions){
   if(rev<(j==7?11:j>=5?10:j==4?8:j==3?7:j==2?6:j==1?5:2))break;
   char path[4120];Slots94::path(path,sizeof(path),dir,slotName[j],rev);
   FILE*f=Slots94::open(path,rev,inf.backup);if(!f)continue;
   Memory x{};inf.status=rev;
   if(fread(&x,sizeof(x),1,f)==1&&x.magic==247128)inf.level=std::clamp(x.g.level,1,30);
   if(rev>=11){
    Road::Pact p{};Road::State ss{};
    if(!fseek(f,-long(sizeof(p)+4+sizeof(ss)),SEEK_END)&&fread(&p,sizeof(p),1,f)==1&&p.valid()&&p.seconds<1e8)inf.mins=int(p.seconds/60);
    if(!fseek(f,-long(sizeof(ss)),SEEK_END)&&fread(&ss,sizeof(ss),1,f)==1)inf.step=ss.step;
   }
   fclose(f);break;
  }
 }
 if(!playing&&!info[latest].status){
  latest=0;
  for(int i=1;i<8;i++)if(info[i].status>info[latest].status)latest=i;
 }
}
void set(int pane,int n=0){tab=pane;pick=n;time=0;Audio::event(1);}
void home(){
 if(playing&&(woodland||Road::s.step)&&story.path>=0&&!writeGame()){pauseGame(false);return;}
 if(playing&&slot()!=8)latest=slot();
 savePrefs();open=true;menu=true;lookout=false;cursorMode();scan();set(HOME);
}
void chooseSlot(int i){
 Polity23::preview=false;Raid24::preview=false;
 Road::jump=i>=5&&i<=7?i-4:0;Road::shortcut=i>=4&&i<=7;
 woodland=i==3;directRPG=i==2;directMarket=i==1;arena=i==8;
 storage();
}
void play(int i,bool force=false){
 if(!force&&playing&&slot()==i){open=false;pauseGame(false);camera();return;}
 chooseSlot(i);
 bool found=!force&&!arena&&canContinue();
 if(!force&&!arena&&!found&&saveHealth<0){playing=false;set(BROKEN);return;}
 open=false;menu=false;playing=true;
 if(i!=8)latest=i;
 book=help=journal=examine=lookout=false;showHUD=true;page=0;choice=9;saveFlash=saveError=0;
 prologue=hitPause=0;Grove::encounter=-1;loadedZone=-1;plus=CombatPlus{};fight=Trial{};skill=Effects{};tree=TreeMode{};folio=Folio{};
 tact=tracking=connecting=false;guardBuff=0;signal=stamina=100;charge=0;potions=1;
 actionCount=combo=0;comboTime=swing=hitTimer=evade=castTimer=redHit=attackCD=dashCD=faceLock=slowFx=playTime=iFrames=sceneTitle=noticeTime=0;
 foes[0]=foes[1]=Foe{};
 if(found){resumeGame();if(i==0&&story.stage==0&&!Raid24::s.seen)Scenes48::startOrResume();message(restoredBackup?"Ana kayıt bozuk. Son sağlam yedekten dönüldü.":"Son kontrol noktasına dönüldü.",4);}
 else{reset();if(Slice58::live())Slice58::launch();else if(i==0)Scenes48::startOrResume();}
 pauseGame(false);savePrefs();
}
int rows(){return tab==HOME?4:tab==SLOTS?10:tab==PREFERENCES?17:2;}
void select(int dx=1){
 if(tab==HOME){
  if(!pick)play(playing?slot():latest);
  else if(pick==1)set(SLOTS,playing?slot():latest);
  else if(pick==2)set(PREFERENCES);
  else set(LEAVE);
 }else if(tab==LEAVE){if(!pick)set(HOME);else running=false;}
 else if(tab==BROKEN){
  if(!pick)set(SLOTS);
  else{
   char bad[4120];snprintf(bad,sizeof(bad),"%s.damaged",saveFile);
   if(!access(bad,F_OK)||rename(saveFile,bad)){snprintf(error,sizeof(error),"Hasarlı kayıt ayrılamadı. Dosya korunuyor.");return;}
   play(slot(),true);
  }
 }else if(tab==SLOTS){if(pick==9)set(HOME,1);else play(pick);}
 else{
  if(pick==0)difficulty=(difficulty+3+dx)%3;
  if(pick==1)selectOption(0,dx);
  if(pick==2)cameraMode=(cameraMode+3+dx)%3;
  if(pick==3)selectOption(7);
  if(pick==4)distortion=!distortion;
  if(pick==5)switchFull();
  if(pick==6)selectOption(2);
  if(pick==7)selectOption(5);
  if(pick==8)selectOption(6);
  if(pick==9){
   if(audioDev)SDL_LockAudioDevice(audioDev);
   volume=((int(volume*5+.5)+4+dx)%5+1)*.2f;
   if(audioDev)SDL_UnlockAudioDevice(audioDev);
   Audio::event(1);
  }
  if(pick==10)sensitivity=(sensitivity+5+dx)%5;
  if(pick==11)Feel21::reduced=!Feel21::reduced;
  if(pick==12)softFlash=!softFlash;
  if(pick==13){
   int v=(std::clamp(int(Audio::sfxGain*5+.5f),0,5)+6+dx)%6;
   Audio::setBuses(v*.2f,Audio::musicGain,Audio::ambientGain);
   Audio::event(1);
  }
  if(pick==14){
   int v=(std::clamp(int(Audio::musicGain*5+.5f),0,5)+6+dx)%6;
   Audio::setBuses(Audio::sfxGain,v*.2f,Audio::ambientGain);
   Audio::event(1);
  }
  if(pick==15){
   int v=(std::clamp(int(Audio::ambientGain*5+.5f),0,5)+6+dx)%6;
   Audio::setBuses(Audio::sfxGain,Audio::musicGain,v*.2f);
   Audio::event(1);
  }
  if(pick==16)set(HOME,2);
  savePrefs();
 }
}
void key(int c){
 if(c==41){if(tab==HOME){if(playing)play(slot());else set(LEAVE);}else set(HOME);return;}
 if(c==68){switchFull();savePrefs();return;}
 if(c==82||c==26)pick=(pick+rows()-1)%rows();
 if(c==81||c==22)pick=(pick+1)%rows();
 if(c==40||c==44||c==8)select();
 if((c==79||c==80)&&tab==PREFERENCES)select(c==79?1:-1);
}
}
