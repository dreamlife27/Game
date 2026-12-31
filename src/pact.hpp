// Additional state is stored before the old footer. Never change the V10 layout.
struct Pact {
 int magic=110426,returning=0, votes[3]={}, task[3]={}, voice=0, picks=0, ending=0, attempts=0, clean=0, battle=0;
 float cycle=0,power=0,cooldown=0,seconds=0;
 bool valid() const {
  if(magic!=110426||returning<0||returning>7||picks<0||picks>3||ending<0||ending>3||voice<0||voice>3||!(seconds>=0&&cycle>=0&&cycle<120&&power>=0&&power<=10&&cooldown>=0&&cooldown<=20))return false;
  for(int i:votes)if(i<0||i>3)return false;
  for(int i:task)if(i<0||i>3)return false;
  return true;
 }
} pact;
int voted(){return !!pact.votes[0]+!!pact.votes[1]+!!pact.votes[2];}
int district(int index){for(int i=0;i<3;i++)if(!pact.votes[i]&&!index--)return i;return 0;}
const V relays[]={{-4.74,.323,5.17},{4.74,.323,-1.58},{0,.323,-9.1}};
float slit(int i){return 4.95f*sinf(pact.cycle*(.64f+i*.131f)+i*2.14f);}
float planeAt(int i){return 8-i*6.91f;}
float width();
void signalPower();
void siegeTick(float);
void breachWon();

const char* coalition(){
 int a=pact.votes[0],b=pact.votes[1],c=pact.votes[2];
 if(a==1&&b==1)return "Reform cephesi";
 if(a==1&&c==2)return "Synaptik ve Vapora ittifakı";
 if((b==1||b==2)&&c==1)return "Bağımsız obalar";
 return voted()<2?"Meclis toplanıyor":"Bağımsız bölgeler";
}
const char* letter(int i){
 static const char*names[]={"Luxora   /   Genç Kanat","Node Sector   /   Uyananlar","Vapora   /   Meclis"};return names[i];
}
const char* outcome(int i){
 const char* result[][4]={{"Mühürlü","İtiraflar halka açıldı","Kanat bekliyor","Primus üstün geldi"},
  {"Mühürlü","Kapsüller açıldı","Sığınmacılar yolda","Döngü yeniden başladı"},
  {"Mühürlü","Bağımsızlık","İttifak","Meclis çekimser"}};
 return result[i][pact.votes[i]];
}
bool unlocked(int n){
 auto &t=pact.task;
 if(!route())return n==0?t[1]==1:n==1?t[2]==1:t[1]==2;
 if(route()==1)return n==0?t[0]==1:n==1?t[1]==1:t[2]==2;
 return n==0?t[2]==2:n==1?t[1]>1:t[2]==1;
}
const char* endings[][3]={{"Özgür Norm","Yaşayan denge","Son uyku"},{"Açık alfabe","Künmeleklerin emaneti","Boş taş"},{"Sessiz ağ","Bir soru daha","Tek bilinç"}};
const char* cost[][3]={
 {"Yargılamayı kabul et","Sarka ile içeri gir","Yargılamayı reddet"},
 {"Birleşimi dene","Konseyin onayını al","Aktarımı reddet"},
 {"Entegrasyonu reddet","Soruyu açık bırak","Entegrasyonu kabul et"}};
const char* after[][3]={
 {"İlk gün duvarın gölgesi kalktı. İkinci gün çocuklar, kara taşın altında kalmış bir nehir buldu. Üçüncü gün nehir, çocukların adını söyledi.",
 "Sarka avucunu taşa dayıyor. Diğer yüzünde senin avucun var. Bundan böyle bir kapı açılacağı zaman iki taraftan da izin gerekecek.",
 "Norm uykuya döndü. Obanın eşiğinde annen sana sarılıyor. Sesini biliyorsun. Adını hatırlayamıyorsun."},
 {"İlk yeni sembolü bir çoban çiziyor. Kırık kemikleri kaynatıyor. İkinciyi bir asker çiziyor. Konsey senin adını defterden siliyor.",
 "Kitabı kuleye taşıyorsun. Artık yedinci sandalyede sen varsın. Aşağıda bir kadın, çocuğunun ateşini düşürecek işareti kapıya çiziyor.",
 "Son çizgiyi de kazıdın. Bir gün parmakların kendiliğinden bir işaret çiziyor toprağa. Ne anlama geldiğini bilen kalmamış."},
 {"Kapsüller aynı anda açılıyor. İlk gece herkes yıldızları görüyor. İkinci sabah su pompalarını elle çalıştırmayı öğrenmeniz gerekiyor.",
 "Omnis bugün ilk kez bir emrin sonuna soru işareti koydu. Ardından bekledi. Binlerce yıldır hiç kimseye tanımadığı bir süre bu.",
 "Ben gözlerimi kapatıyorum. Biz bütün kıtada gözlerimizi açıyoruz. Tek bir kulübede küçük bir çocuk, sesimizin kime ait olduğunu soruyor."}};
const char* actTitle(){
 if(s.step<=SORTIE)return "AHG-10    FAKSİYON KARARI";
 if(s.step<=OATH)return !route()?"NORM    /    SEKİZİNCİ GİRİŞ":route()==1?"KÜNBİT    /    YASAK İŞARET":"OMNİS    /    DÜĞÜM";
 if(s.step==VOICE)return "AHG-11    NORM'UN SESİ";
 return s.step==CODA?"SONSÖZ    /    VERAXIS":"AHG-12    İLK SES";
}
const char* actName(){
 switch(s.step){
 case LETTERS:return "Üç mektup";
 case WING:return "Genç Kanat";
 case COGS:return "Uyananlar";
 case VOTE:return "Kai Valdimyr";
 case SORTIE:return "Kuzey hattı";
 case TRIAL1:case TRIAL2:case OATH:return !route()?"Sarka Ü'ül":route()==1?"Künmelek":"Omnis";
 case VOICE:return "Kırık frekans";
 case GRID:return pact.picks==0?"Batı rölesi":pact.picks==1?"Doğu rölesi":"Ana röle";
 case FILEZERO:return "NORM_İLK_SES.dat";
 default:return "Son kaydı izle";
 }
}
const char* actHint(){
 switch(s.step){
 case LETTERS:return voted()?"İkinci mektubu seç.":"Sarka'yla mektupları incele.";
 case WING:return "Genç Kanat'la avluda buluş.";
 case COGS:return "Kapsül sırasının sonuna git.";
 case VOTE:return "Oyunu Kai'ye bildir.";
 case SORTIE:return "Kuzey geçidinde savunma seç.";
 case TRIAL1:return "İlk sınama için işarete git.";
 case TRIAL2:return "Tanığınla yüzleş.";
 case OATH:return "Bedeli öğren. J ile sonları gör.";
 case VOICE:return "Havuzdaki sesi dinle.";
 case GRID:return "Işık aralığından geç. E ile bağla.";
 case FILEZERO:return "İlk sesi aç ve bir son seç.";
 default:return "J ile sonucu gör. J ve F ile dön.";
 }
}
