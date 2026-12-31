void traceLog(){
 using namespace Road;
 auto &t=Road::data;
 float x=w*.5-468,y=h*.5-316;char buf[240];
 rect(0,0,w,h,{.006,.011,.02},.81);rect(x,y,936,632,ink,.977);rect(x,y,936,2,accent);
 text(x+36,y+53,"KARA DUVAR",32,ivory,0,0,1.8);
 text(x+897,y+49,Road::location(),15,green,2,2,.98);
 const char* phases[]={"Kuzey kapısı","Derin Katman","Kayıp Veri","Ses kırılması","Kayıp Şehir","Dönüş"};
 int n=s.step==DONE?6:s.step==BACK?5:s.step>=IMAGE?4:s.step>=SOUND?3:s.step>=HUNT?2:s.step>=SARKA?1:0;
 rect(x+40,y+93,793,2,muted,.34);
 for(int j=0;j<6;j++){
  float u=x+46+j*156;V c=j<n?green:j==n?accent:muted;
  diamond(u,y+94,8,c);if(j>=n)diamond(u,y+94,4,ink);text(u-6,y+126,phases[j],14,c,2);
 }
 text(x+36,y+173,nextTitle(),22,accent,0);
 snprintf(buf,sizeof(buf),"İPUCU    %d / 5",evidence());text(x+896,y+173,buf,16,green,2,2);
 rect(x+38,y+193,858,1,muted,.36);
 auto row=[&](int k,const char* name,int v,int col){
  float u=x+38+col*444,z=y+228+29*k;
  snprintf(buf,sizeof(buf),"%d",v);text(u,z,name,15,muted);text(u+412,z,buf,16,v>0?green:ivory,2,2);
 };
 row(0,"Önceki görevler ve yol kayıtları",clues()+s.echo+3*int(route()==2&&s.overrideChoice>0),0);
 row(1,"Sarka   /   Silme emri",t.asked,0);
 row(2,"Sol terminal   /   Eksik dakika",t.log,0);
 row(3,"YG-12   /   IV. Çağ arşivi",2*t.smoke,0);
 row(4,"Vapora   /   Kai Valdimyr",2*t.kai,0);
 row(5,"YG-08   /   Obscura",t.pact==1?3:t.pact==2?2:0,0);
 row(6,"Duvar   /   Yarık ve kristal",t.read+(t.crystal==1),0);
 row(7,"İzleyicinin gönderdiği kayıt",t.logsSent,0);
 row(0,"Sarka güveni   /   Altıncı giriş için 30",t.sarka,1);
 row(1,"Techmenders   /   Üst kademe",t.upper,1);row(2,"Techmenders   /   Alt kademe",t.lower,1);
 row(3,"Obscura",g.obscura,1);row(4,"Kai",story.trust,1);row(5,"Norm Basıncı",story.pressure,1);
 row(6,"Kimlik kaybı",s.loss,1);row(7,"Yankı",stat(INSIGHT),1);
 rect(x+38,y+460,858,80,{.054,.126,.14});
 const char* msg=nextGuide();
 if(s.step==NORTH)msg="Öndeki mühendise başvur. Doğu borularındaki bakım kapağı iki hücre, uygun eğitim veya Genç Kanat belgesiyle açılır.";
 if(s.step==HUNT)msg="Sol terminal ve sağ arşiv atölyede. Kai ve Obscura için sağdaki Vapora hattını kullan. Beş ipucuyla kuzeydeki kapıya git.";
 if(s.step==PORT)msg="Kai tezgâhın solunda. Obscura sağda, doğu kapısında. Dönüş treni en ileride.";
 if(zone>=16&&zone<=18){
  snprintf(buf,sizeof(buf),"Burada 60 saniye bir saat. Katmanlarda geçen saatler    I   %.2f     II   %.2f     III   %.2f     /     F3    Görüntü paraziti",t.hours[0],t.hours[1],t.hours[2]);msg=buf;
 }
 if(zone==17)msg="Silinme noktaları kırmızıya dönünce içlerinde kalmak 3 kimlik kaybı verir. Mavi aralıkları bekle veya çevresinden yürü.";
 if(s.step==DONE){snprintf(buf,sizeof(buf),"AHG-10 için J ile kapat ve Sarka ile konuş.   %s.   %s    %s",souvenir(),t.heard?"Sarka'nın altıncı girişini öğrendin.":"",t.pact==1?"Obscura izleyicisi açık.":"");msg=buf;}
 wrap(x+56,y+492,msg,16,819,ivory);
 text(x+38,y+594,zone>=16?"J    Katmana dön":"J    Kapat      /      F    Vardün'e dön",15,accent,2);
 text(x+895,y+594,t.pact==1?"Obscura   /   İzleyici açık":t.pact==2?"Obscura   /   Kısmi anlaşma":"Otomatik kayıt",14,green,2,2);
}
