namespace Scenes48 {
void runtime(){suspicion=walkPhase=clock=0;moving=false;}
bool enabled(){return (!testing||testMode)&&slot()==0&&!Raid24::preview&&!Polity23::preview&&!Motion26::preview;}
bool morning(){return enabled()&&zone==0&&story.stage==0&&!Raid24::s.started&&s.intro<5;}
bool marketTask(){return enabled()&&zone==1&&story.stage==3&&!s.ledger;}
bool rescueTask(){return enabled()&&zone==2&&story.stage==4&&s.rescue<4;}
bool objective(){return morning()||marketTask()||rescueTask();}
V ilkin(){int i=std::min(2,int(s.progress));return mix(route[i],route[i+1],lim(s.progress-i));}
V patrol(){return {5.21f,.323f,5.2f+3.0f*sinf(clock*.42f)};}
float patrolYaw(){return cosf(clock*.42f)>=0?PI:0;}
bool danger(){
 if(s.rescue!=3||s.method!=1||s.alarm)return false;
 V p=patrol();V d=planar(hero-p);
 return len(d)<2.05f&&!Polity23::crouch&&dot(norm(d),V{sinf(patrolYaw()),0,-cosf(patrolYaw())})>-.20f;
}
V target(){
 if(morning()){switch(s.intro){case 0:return morningYalin;case 1:return bench;case 2:return supply;case 3:return eren;default:return Raid24::bed;}}
 if(marketTask())return !(s.market&1)?cargo[0]:!(s.market&2)?cargo[1]:ledgerAt;
 if(rescueTask())return s.rescue==0?tag:s.rescue==1?panel:s.rescue==2?holding:route[std::min(3,int(s.progress)+1)];
 return hero;
}
const char* goal(){
 if(morning()){const char* a[]={"Yalın'ı bul","Kün merceğini ayarla","Obanın erzağını hazırla","Eren'e dön","Çadırına dön ve uyu"};return a[s.intro];}
 if(marketTask())return s.market==3?"Sevk defterini doğrula":"Yük izlerini karşılaştır";
 if(rescueTask()){const char* a[]={"Bakım etiketini incele","Kapsül kilidini aç","İlkin'e ulaş","İlkin'i güvene götür"};return a[s.rescue];}
 return "";
}
const char* label(){
 if(morning()){const char* a[]={"Yalın","Mercek tezgâhı","Erzak sandığı","Eren Kün","Yatak"};return a[s.intro];}
 if(marketTask())return s.market==3?"Sevk defteri":"Mühürlü yük";
 return s.rescue==0?"Bakım etiketi":s.rescue==1?"Kilit paneli":s.rescue==2?"İlkin":"Güvenli geçit";
}
int near(){
 if(morning())return dxz(hero,target())<1.75f?880+s.intro:-1;
 if(marketTask()){
  for(int i=0;i<2;i++)if(!(s.market&(1<<i))&&dxz(hero,cargo[i])<1.55)return 885+i;
  if(s.market==3&&dxz(hero,ledgerAt)<1.6)return 887;
  if(dxz(hero,exitPoint)<2.44)return 895;
 }
 if(!enabled()||zone!=2||story.stage!=4)return -1;
 if(rescueTask()){
  if(s.rescue<3&&dxz(hero,target())<1.8f)return 888+s.rescue;
  if(s.rescue==3&&dxz(hero,ilkin())<1.65)return 891;
  if(dxz(hero,border)<2.44)return 896;
 }
 if(s.rescue==4&&dxz(hero,route[3])<1.65)return 892;
 return -1;
}
const char* prompt(int i){
 switch(i){case 880:return "Yalın ile konuş";case 881:return "Merceği ayarla";case 882:return "Erzak seç";case 883:return "Eren ile konuş";case 884:return "Dinlen";
 case 885:case 886:return "Yükü incele";case 887:return "Sevk defterini aç";case 888:return "Bakım etiketini oku";case 889:return "Kilidi çöz";case 890:return "İlkin'i çağır";
 case 891:return "İlkin / yanında kal";case 892:return "İlkin / güvenli geçit";case 895:return "Sevk araştırması tamamlanmalı";case 896:return "Önce İlkin'i kurtar";default:return nullptr;}
}
bool owns(int p){return p>=87&&p<=95;}
void interact(int i){
 if(i>=880&&i<=883){openPage(87+i-880);return;}
 if(i==884){s.intro=5;s.positionZone=-1;Raid24::begin();return;}
 if(i==885||i==886){s.market|=1<<(i-885);Audio::event(1);message(i==885?"Sol araba: açık renk kil, dışarıdan kazınmış mühür.":"Sağ araba: kurumlu metal, yük tartısı kayıtla uyuşuyor.",5);checkpoint();return;}
 if(i==887){openPage(91);return;}
 if(i==888){s.rescue=1;Audio::event(1);message("Bakım etiketi: kapsül 22-02 / RIZA KAYDI YOK. Acil çıkış yetkisi mevcut.",5);checkpoint();return;}
 if(i==889){openPage(92);return;}
 if(i==890){openPage(93);return;}
 if(i==891){message("İlkin: Yanımda kal. Devriye geçene kadar eğilebilirsin.",3);return;}
 if(i==892){openPage(94);return;}
 if(i==895||i==896){message(i==895?"Önce sahte sevki doğrula.":"İlkin'in kapsüle dönüşünü engelle.",3);return;}
}
Speech talk(){
 switch(page){
 case 87:return {-1,"Yalın / baskından önceki akşam","Dışarıdan bir kapsül açtım. İçindeki kadın adının İlkin olduğunu söyledi. Kimseyi kurtardığımı ilan etmeyeceğim. Önce merceği güvenli kanala ayarla; burada isimler izin olmadan kaydedilmez.","Yardım edeceğim."};
 case 88:return {-1,"Kün merceği / bakım tezgâhı","Üç ayar var. Yalın bilgiyi taşıyan ama kimseyi sisteme bağlamayan kanalı istedi. Hangi devreyi seçiyorsun?","Merkezi kimlik aktarımı","Yerel, bağlantısız mercek","Sürekli uzak yükleme"};
 case 89:return {-1,"Erzak sandığı","Tek bir yedek paket var. Şifacı Tülin ertesi gün pansuman yapacak; işçiler geçit aletlerini onarıyor. Hangisine ayıracaksın?","Tülin'e pansuman paketi","İşçilere onarım paketi"};
 case 90:return {-1,"Eren Kün / ocağın yanı","Yalın'ın işine karıştığını biliyorum. Bir insan kendi adını seçemiyorsa özgür değildir. Bir gün benim söylediğim bir şeyle gördüğün bir şey çelişirse, ikisini de araştır. Şimdi uyu; sabah konuşacağız.","Sözü hatırla."};
 case 91:return {-1,"Vapora / sevk defteri","İki arabanın kaydı aynı, yükleri farklı. Gördüğün izlerden hangisi alışverişin örtü olarak kullanıldığını destekliyor?","Kurumlu, tartısı doğru araba","Açık renk kil ve kazınmış mühür","Her iki araçta aynı tartı"};
 case 92:return {-1,"Node / 22-02 kapsül kilidi","Etiketinde rıza kaydı olmayan kişi nakledilmek üzere. Bakım yetkisiyle kapıyı sessizce açabilir ya da herkese açık acil tahliye çağrısı başlatabilirsin.","Yerel bakım yetkisi / gizli","Acil çıkış / açık kayıt","Merkezi rıza kaydını bekle"};
 case 93:return {-1,"İlkin","Yalın beni ilk çıkardığında adımı kendim söyledim. Sonra beni yine buldular. Bana emir verme; güvenli çıkışa kadar yanımda yürür müsün?","Birlikte yürüyelim."};
 case 94:return {-1,"İlkin / güvenli geçit",s.alarm?"Bizi gördüler. Yine de geçide ulaştık. Şimdi kendi yolumu seçebilirim.":s.method==1?"Adımı ilan etmedin. Çarklar beni kendi isteğimle dinlesin. Buradan ötesi benim kararım.":"Acil çıkış herkesin önünde kayda girdi. Bu kez tanıklar var. Yine de nereye gideceğimi ben seçiyorum.","Burada yollarımız ayrılıyor."};
 default:return {-1,"","","Kapat"};
 }
}
void apply(int p,int a){
 switch(p){
 case 87:s.intro=1;break;
 case 88:if(a!=1){openPage(88);message("Mercek reddetti: kimlik taşınmamalı.",3);return;}s.intro=2;Audio::event(1);break;
 case 89:s.provision=a+1;s.intro=3;break;
 case 90:s.intro=4;break;
 case 91:if(a!=1){openPage(91);message("Yüklerdeki kil ve mühür izine tekrar bak.",3);return;}s.ledger=1;Polity23::change(Polity23::Cogs,3);g.gxp+=5;message("Sahte mühür doğrulandı. +5 deneyim",4);break;
 case 92:if(a==2){openPage(92);message("Rıza kaydı yok; bu seçenek kapıyı açmaz.",3);return;}s.method=a+1;s.rescue=2;if(a==1)Polity23::change(Polity23::Primus,-3);break;
 case 93:s.rescue=3;s.progress=0;message("İlkin'den uzaklaşma. ALT ile eğil; güvenli geçide yönel.",5);break;
 case 94:return;
 }
 checkpoint();
}
void startOrResume(){
 if(!enabled()||zone!=0||story.stage!=0||Raid24::s.seen)return;
 if(s.intro==5||Raid24::s.started){Raid24::begin();return;}
 if(s.positionZone!=0)positionAt({0,.296f,10.65f});
 message("Bir gece önce / Obanın son sakin akşamı",4);
}
void tick(float dt){
 if(!enabled())return;
 clock+=dt;moving=false;
 if(!rescueTask()||s.rescue!=3||page)return;
 V p=ilkin();float d=dxz(hero,p);
 if(danger())suspicion=mn(1.f,suspicion+dt*.65f);else suspicion=mx(0.f,suspicion-dt*.55f);
 if(suspicion>=.999f&&!s.alarm){s.alarm=1;Polity23::change(Polity23::Primus,-5);message("Devriye sizi teşhis etti. İlkin'i yine de geçide götür.",5);checkpoint();}
 int k=std::min(2,int(s.progress));V next=route[k+1];
 if(d<3.65f&&d>.24f&&dot(planar(hero-p),norm(planar(next-p)))>-.2f&&(suspicion<.88f||s.alarm)){
  float step=dt*(Polity23::crouch?.65f:1.12f)/dxz(route[k],next);
  s.progress=mn(3.f,s.progress+step);walkPhase+=dt*5;moving=true;
 }
 if(s.progress>=3.f){
  s.rescue=4;moving=false;Polity23::change(Polity23::Cogs,s.method==1?10:7);g.gxp+=10;checkpoint();message("İlkin güvenli geçitte. +10 deneyim / Çarklar itibarı",6);
 }
}
void remember(){s.positionZone=-1;if(objective()&&!Raid24::active&&legal(hero)){s.positionZone=zone;s.position=hero;s.view=yaw;}}
void restorePosition(){if(s.positionZone==zone&&objective()&&legal(s.position)){positionAt(s.position);yaw=s.view;camera();}}
}
