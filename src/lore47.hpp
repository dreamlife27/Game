namespace Lore47 {
bool enabled(){return (!testing||testMode)&&!arena&&!Polity23::preview&&!Motion26::preview&&!Raid24::preview;}
// Episodes are attached to real interaction pages, not timed popups. Shortcuts
// do not pretend the player witnessed the raid. Proof is a required new interaction.
int trigger(int pg){
 if(pg==1&&Raid24::s.seen)return HOME;
 if(pg==Evac25::pEvidence)return DEATH;
 if(pg==Evac25::pConvoy)return DEPARTURE;
 if(pg==4&&Evac25::s.departed)return MARKET;
 if(pg==35)return RELAY;
 if(pg==37&&zone>=0&&zone<=2)return MEM_HOME+zone;
 if(pg==5)return COG;
 if(pg==6&&Evac25::s.departed)return BORDER;
 if(pg==9)return PATH;
 if(pg!=71)return -1;
 using namespace Road;
 switch(Road::s.step){
  case PRICE_N:case PRICE_K:case PRICE_O:return PRICE;
  case AUDIENCE:return !Road::s.sub?TEMPLE:-1;
  case NORTH:return FERRUM;
  case Road::SARKA:return !Road::s.sub?SARKA:-1;
  case PORT:return stationIndex()==MASK&&Road::s.sub==1?SHADOW:-1;
  case HUNT:return stationIndex()==LAUNCH&&evidence()>=5?PROOF:-1;
  case IMAGE:return WALL;
  case GLASS:return CRYSTAL;
  case BACK:return RETURN;
  case Road::LETTERS:return voted()==0?LETTERS:-1;
  case TRIAL1:return ALLY;
  case Road::VOICE:return VOICE;
  case FILEZERO:return !Road::s.sub?FILE:-1;
  case CODA:return EPILOGUE;
  default:return -1;
 }
}
void onPage(int pg){
 clearRuntime();
 if(!pg||pg==logPage||!enabled())return;
 int b=trigger(pg);
 if(b>=0&&!(s.seen&(1u<<b)))beat=b;
}
const char* titles[COUNT]={
 "Külün altındaki ev","İki emir, tek isim","Basamaktaki veda","İki bardak, bir takip",
 "Üçüncü alıcı","İlkin'in tanığı","Eşiğin arkasındaki ses","Üç ayrı bedel",
 "Gücün ilk faturası","Üç kez aynı nefes","Kâğıtta olmayan kat","Altı ölüm fişi",
 "İki mühür ve araç kaydı","Kayıp Şehir'in yankısı","Anının sahibi","Geri dönen kişi",
 "İki tren, üç çağrı","Son bağlılık","İlk sesin sorusu","İsimlerin hakkı","Külün ardından",
 "Üç düğüm","Vapora defteri","Kırık komut","İlk Gölgelerin izinde"
};
// Each card fits the existing gameplay / dialogue panel. More than one card
// is an actual player-advanced conversation, not an automatic text dump.
Speech talk(int face){
 const char* who=titles[beat];
 const char* next="Devam et";
 switch(beat){
 case HOME:
  if(line==0)return {face,"Eren Kün","Babanın elinde, çocukken davulun kasnağına bağladığın bakır halka var. “Bir evi taş ya da kablo ayakta tutmaz. İçeride birinin dönmeni beklemesi tutar.”",next};
  if(line==1)return {face,"Eren Kün","Yalın bu obanın merceklerini on bir yıldır onarır. Bu gece rahipler adını bağırdı. Fakat önceki gün onu bir sistem görevlisi değil, komşumuz olarak gördün.",next};
  return {face,"Eren Kün","Bileğindeki Norm da aynı anda sustu. Ne suçlu olduğumuzu biliyorum ne de olduğunu. Önce insanları çıkaracağız. Sonra beyaz kil bırakan sevk arabasının izini sür.", "Babama söz ver."};
 case DEATH:
  if(line==0)return {face,"Yanmış kayıt çadırı","Kâğıdın üzerinde Yalın'ın tamir ettiği merceklerin kırık damgası var. Ölüm kaydı on bir kış öncesine ait. Kenarında bu sabah için düzenlenmiş ikinci bir emir: CANLI.",next};
  return {face,"Tülin'in tanıklığı","Bir birlik kuyuyu tuttu, öteki defterlerimizi yaktı. Aynı emrin adamları gibi değillerdi. Yalın'ın nerede olduğunu bilmiyorum. Bu kopyayı düşmana verirsek başka evler de yanabilir.","Fişi incele."};
 case DEPARTURE:
  if(line==0)return {face,"Sevk arabası","Eren ellerini kendi önünde taşıyor. Ne zincir var ne de iten biri. Aracın arka kapısına bakıp kısa kısa iki kez, uzun bir kez vuruyor.",next};
  return {face,"Kahramanın iç sesi","Seni gördü mü? İki insanı kurtarmak için mi biniyor, birilerini satmaya mı? Tek bildiğin basamağı kendi açtığı. Onun niyetini gördüğün hareketten ayır.","Gözümü arabadan ayırma."};
 case MARKET:
  if(line==0)return {face,"Kai Valdimyr","Beyaz kil, kuzeyin su yolundan gelir. Kasası boş bir sevk arabası da burada tartıldı. Plakası sonra başka bir kervana satılmış. İki iz aynı yere çıkmıyor.",next};
  if(line==1)return {face,"Kai Valdimyr","Kuzeyden gelen gerçek araç, Node Sector bakım hattına damga bırakmış. Numara boş bir kapsüle ait. Babanın orada olduğuna söz veremem. Aracı izlemeye oradan başla.",next};
  return {face,"Kai Valdimyr","Bilgiyi saklamak için bedel alıyorum; konuşmak için değil. Biri adını önceden bekliyor olabilir. İki yükün izini kontrol et. Aktarıcıdaki kaydı da istersen araştır.","Teklifini dinle."};
 case RELAY:
  return {face,"Aktarıcı / zaman damgası","Üçüncü cevap alışverişten önce hazırlanmış. Bu bir kehanet değil; biri kuzeyden gelecek birini bekliyor. Gönderilecek kopyanın kimde kalacağına şimdi sen karar vereceksin.","Alıcıyı seç."};
 case COG:
  if(line==0&&Scenes48::s.rescue==4)return {face,"Uyanan","İlkin’in yeniden kapsüle konulmasını engelledin. O burada tek değil; hepimiz yirmi iki saat çalışıyoruz, iki saat dua ediyoruz. Benim tanıklığımı da alabilirsin, ama ismimi yayımlamak zorunda değilsin.",next};
  if(line==0)return {face,"Uyanan","Kapsülde yirmi iki saat çalıştırılıyoruz. Kalan iki saat dua. Bir kadın kapağın dışarıdan açıldığını söyledi. Bana adını verdi: İlkin. Onu tekrar kayda geçirmek onu bulmalarını sağlar.",next};
  return {face,"Uyanan / tanık","Seni gittiği yöne gönderebilirim. Beni de bir numaraya çevirecek misin? Tanıklığımı kaydet ama adımı yazmak zorunda değilsin.",
   "Adını sakla. Yalnız tanıklığı yaz. (+Çarklar)","Adı değil bakım numarasını işaretle. (+Primus)"};
 case BORDER:
  return {face,"Kapsül bakım yankısı","Kapağın dış tarafında yeni bir çentik, içeride yardım çağrısı var. Bu, Yalın'ın arandığı sabahın kaydı olabilir. Duvar bu sesi tekrar ediyor. Fakat Eren'in sesini duymak, Eren'in burada olduğunu kanıtlamaz.","Sesi dinleyip karar ver."};
 case PATH:
  if(line==0)return {face,paths[route()],route()==0?"Norm bir cihazın mülkü değil. Onu taşıdıkça sana ait olmayan anıları kendi anın sanabilirsin. Akımı yönet; kendini kaybetme.":route()==1?"Künbit, şaman işaretini bedenine işler. Gücü herkes öğrenebilir; ama bazı işaretler üzerinde kalıcı bedel bırakır.":"Omnis sana bir ağın erişimini veriyor. Sinyal arttıkça ağ senin adına düşünmeye başlayabilir. Gücün kadar iraden de sınanacak.",next};
  return {face,"Kahramanın iç sesi","Bugün yalnızca hangi silahı taşıyacağını seçmedin. Seni kimlerin tanıyacağını ve hangi kapıdan geçeceğini de seçtin. Diğer iki yol bu yolculukta sana kapalı.","İlk devriyeyi aş."};
 case PRICE:
  if(line==0)return {face,paths[route()],route()==0?"Sarka: Güç alırken duvar seni de okuyor. Gözlerindeki ışığı gören biri senden korkabilir. Bunu saklamak ile kontrol etmek aynı şey değil.":route()==1?"Künmelek: İşaret bir bedende yer açmak zorunda. Kimin adına bir şey eksilteceğine sen karar ver. Öğrenmek de fedakârlıktır.":"Omnis: Tercihiniz kayıtlı. Bir güzergâh önerisi masum görünebilir; fakat onu sizin adınıza değiştirirsem karar kime ait olur?","Mesajı oku."};
  if(line==1)return {face,"İlkin / yazılı mesaj","Yalın beni kapsülden çıkardı. Bana hangi adı kullanacağımı sormuştu. İlk defa bir bakım görevlisi bir emri değil cevabımı bekledi. Eren'in peşindesin; ben hâlâ içerideki insanları arıyorum.",next};
  return {face,"İlkin / yazılı mesaj","Bana yardım edeceksen özgürlüğümü bana sormadan benim adıma ilan etme. Luxora'da söyledikleriyle Ferrum'da olanı karşılaştır. Sistem bizi bir sayı olarak görmekten vazgeçmeli.", "Bedelimi belirle."};
 case TEMPLE:
  if(line==0)return {face,"Bellek Sunumu / karşılaştırma","Mermer avluda üç merhum için üç ayrı yâd kaydı çalıyor. Hepsinde aynı öksürük. Aynı nefes ve sandalye sesi. Üç farklı insanın sesi tek kalıptan çıkarılmış.",next};
  if(line==1)return {face,"Verena Lux","İlk dinlediğimde annesine gerçekten oğlunun sesini taşıdığımı sandım. İkinci dinleyişte fark ettim. Primus'a gönderilen itiraf mührüyle bu makaralar aynı kayıt zincirinde.",next};
  return {face,"Verena Lux","Bu kopya kanıt olabilir. Ama üstündeki adlar yaşayanları ele verebilir. İstersen bana mühürlü bir nüsha bırak. İstersen kimlikleri kapatıp yalnız ses kalıbını koru.",
    "Kimlikleri kapat. (+Obscura)","Mühürlü kopyayı Verena'ya bırak. (+Synaptik)"};
 case FERRUM:
  return {face,"Ferrum Nex / vardiya listesi","Üst kademe kapıları imzayla, alt kademe işçileri nöbetle açar. Kağıtta görünmeyen Derin Katman'a enerji gidiyor. Yalın'ın eski bakım yetkisini burada sınayabilir, sevk çizelgesini bulabilirsin.","İniş yolunu seç."};
 case SARKA:
  if(line==0&&Chronicle49::s.choices[0])return {face,"Sarka Ü'ül","Yalın’ın kırık merceğini incelediğini biliyorum. On bir kış önce altı Çark kapsüllerden uyandı. Yalın nabızlarını ölü gösterdi; Eren onları kıyıya taşıdı. Her biri adını değiştirmeyi kabul etti.",next};
  if(line==0)return {face,"Sarka Ü'ül","On bir kış önce altı Çark kapsüllerden uyandı. Bakım teknisyeni Yalın, nabızlarını ölü gösterdi. Eren onları kıyıya taşıdı. Her biri adını değiştirmeyi kabul etti.",next};
  if(line==1)return {face,"Sarka Ü'ül","Yalın bir yardım çağrısına eski hesabıyla cevap verdi. Bir kapağı açtı; ölü bir teknisyen bir anda işlem yaptı. Primus onu canlı istedi. Tapınak eski tanıkların adını. Oba iki emrin ortasında kaldı.",next};
  return {face,"Sarka Ü'ül","Bunları anlatabilirim ama Eren'in niyetini bilmiyorum. Arşivde silme saatini ve sevk mühürlerini araştır. Beş iz bir araya geldiğinde araç kaydını açabiliriz.","Kanıtları araştır."};
 case PROOF:
  if(line==0)return {face,"Derin Katman / sevk çizelgesi","Eren mahkûm satırında değil. GÖNÜLLÜ TEŞHİS TANIĞI. İki tahliye mührü aynı araç kaydına bağlanıyor. Kayıttaki eksik parçayı iki çıkış mührüyle eşleştir.",next};
  if(line==1)return {face,"Araç kaydı / doğrulama",wrong?"İki tahliye mührü aynı araçta. Mahkûm kaydı boş. Bu yüzden ilk kanıt tahliyeye, Eren'in unvanı gönüllü tanıklığa işaret eder. Hangi nüshayı seçiyorsun?":"Sevk çizelgesi iki çıkış ve gönüllü tanık gösteriyor. Üç kayıt kopyasından hangisi bu fiziksel kanıtlarla tutarlı?",
   "Tek çıkış / mahkûm kaydı","İki çıkış / gönüllü tanık","Üç çıkış / bakım emri"};
  if(line==2)return {face,"Eren / araç ses dökümü","“İki araba geçecek. İkincinin arka tekeri köprüden inmeden ağzımı açmam.” Görevli buluşma yerini soruyor. “Ben ayrıldığımda kimse yoktu.”",next};
  if(line==3)return {face,"Sarka Ü'ül","Tülin duman yüzünden buluşma yerini değiştirmişti. Eren bunu biliyor muydu? Kayıt yalnız iki arabayı pazarlıkla çıkardığını ve yeri söylediğini kanıtlar. Niyetine kesin hüküm veremeyiz.",next};
  return {face,"Kayıt / tanıkların hakkı","Bu dökümü sakla. Kimlikleri ifşa etmeden dışarıya kopyalayabilir ya da yalnız kendi arşivinde muhafaza edebilirsin. İki seçim de Duvar yolunu açar.",
    "Anonim kopya paylaş. (+Outnodes, +Obscura)","Özel arşivde tut. (+Sarka güveni)"};
 case WALL:
  return {face,"Kayıp Şehir","Bir adım önce Eren'in sesini duyduysan da bu yer bir yankı tutuyor. Karşındaki yüz seninkine benziyor. Sana bir kanıt gösterebilir; senin yerine karar veremez.","Yankıya nasıl yaklaşacağını seç."};
 case CRYSTAL:
  return {face,"Bilgi Kristali","Kadın çocuğun elini kapatıyor. Bu, senin değil bir başkasının vedası. Dokunursan o anıyı taşıyabilirsin; ama kendi kimliğinden bir parça eksilecek.","Hatıranın bedelini seç."};
 case RETURN:
  return {face,"Sarka Ü'ül","Burası bir mezarlık değil, unutamadığımız bir yer. Dönmen önemli; ne getirdiğin kadar neyi içeride bıraktığın da önemli. İnsanların kendi adlarına karar verebilmesini sağlamalıyız.","Getirdiğin izi göster."};
 case LETTERS:
  if(line==0)return {face,"Sarka Ü'ül","Luxora'da Genç Kanat itirafların satışını durdurmak istiyor. Node Sector'de Uyananlar ikinci kez uyutulmak üzere. Vapora kendi limanı için oy kullanacak.",next};
  return {face,"Sarka Ü'ül","İki tren hakkımız var. Üç çağrının ikisini yanıtlayacağız. Gidemediğin kişinin kararı da dünyada kalacak. Herkesi kurtaracağına söz verme; kimin yanında duracağını seç.","İlk mektubu seç."};
 case ALLY:
  return {face,paths[route()],route()==0?"Sarka'nın Duvar'da kalan parçası yalnız bir yankı değil; onun hatırasını taşıyor. İkisini birden koruyabilecek misin?":route()==1?"Konsey, işaretlerini yalnız kimin taşıyacağını değil, kimin öğreneceğini de belirlemek istiyor. Bir bilginin kapısını kapatmak onu güvenli kılmaz.":"Omnis'in arşivi aynı anda iki ayrı emri taşıyor. Öncelik kimin rızası: ağın, herkesin, yoksa senin mi?","Son sınamalara başla."};
 case VOICE:
  return {face,"İlk ses / Y.420","Veri Çöküşü'nde Omnis'in önüne bir çelişki kondu: kayıt ölü diyorsa ama nabız atıyorsa, hangisi gerçek? Yalın'ın açtığı boşluk aynı eski çelişkiyi yeniden canlandırdı.","Sese kendi cevabını ver."};
 case FILE:
  if(line==0)return {face,"Sıfır Arşivi","Bir arşiv yaşamı tanımlayabilir; yaşam arşivin iznine bağlı olmamalı. İlk sesin açılması, herkesi istemeden kayıt altına alma yetkisi vermez.",next};
  return {face,"Kahramanın iç sesi",s.record==1?"Eren'in kaydını kimlikleri silerek paylaştın. Şimdi aynı sorunun kıta ölçeğindeki karşılığına geldin.":s.record==2?"Eren'in kaydını özel tuttun. Şimdi kimin sesini açık bırakacağını ve hangi bedeli taşıyacağını belirle.":"İlk ses karşında. Yalın'ın ölü kaydı, Çarkların kapsülleri ve senin seçtiğin güç aynı soruyu soruyor: birini kim tanımlar?","Dosyayı aç."};
 case MEM_HOME:
  return {face,"Bellek yankısı / Outnodes","Düğümlerin ilki doğuşu, ikincisi ayrılığı, üçüncüsü dönüşü hatırlatır. Kam davulu bir anahtar değil; insanların birbirinin sesini tanıdığı bir emanet. Obalılar makineleri reddetmez, kimliklerini onlara teslim etmeyi reddeder.","Yankıyı sakla."};
 case MEM_MARKET:
  return {face,"Bellek yankısı / Vapora","Liman meclisinin en eski defterinde üç kalem var: mal, geçit, hatıra. Verinin parayla alınıp satılması, arşivin bir pazar olmasına yol açmış. Bir ismin alıcısı bugün yarının düşmanı olabilir.","Yankıyı sakla."};
 case MEM_NODE:
  return {face,"Bellek yankısı / Node Sector","22 saat kapsül, 2 saat ritüel. Çarkların emeği kentin altyapısını besliyor; yüzleri değil yalnız vardiya kodları geçitlerde okunuyor. Bir kişinin adını hatırlaması bile sistem için kayıt dışı bir olay.","Yankıyı sakla."};
 case SHADOW:
  return {face,"Beşinci Gölge","Üçüncü alıcı cevabı Yalın'ın hesabı tekrar açılırsa kullanılmak için hazırlandı. Adını önceden bilmiyorduk. Kara Duvar'dan bozulmadan dönenlere dair rivayetler var; bunu kanıt sanma. Bizim de sana açmadığımız defterler var.","Teklifi değerlendir."};
 case EPILOGUE:
  return {face,"Kuzeye dönen haber",Road::pact.ending?"Bittiğini sandığın şey bir başlangıç. Kuzey obasının geleceği şimdi seçtiğin yola, yanıtladığın mektuplara ve açtığın geçitlere bağlı. Tarihi insanlar yaşayacak, kayıtlar değil.":"Sarka defterini açıyor. Son hüküm senin ağzından çıkmadan yazılmayacak.","Sonucu gör."};
 default:return {face,who,"","Devam et"};
 }
}
bool advance(int a){
 if(beat<0)return false;
 int b=beat;
 // A failed verification does not close the page or consume evidence.
 if(b==PROOF&&line==1&&a!=1){wrong=true;answer=0;return true;}
 int count= b==HOME||b==MARKET||b==TEMPLE||b==SARKA||b==PRICE?3:b==PROOF?5:b==DEATH||b==DEPARTURE||b==COG||b==PATH||b==LETTERS||b==FILE?2:1;
 if(++line<count){answer=0;return true;}
 s.seen|=uint32_t(1)<<b;
 using namespace Polity23;
 if(b==COG){s.witness=a+1;if(a==0)change(Cogs,6);else change(Primus,3);}
 if(b==TEMPLE){s.temple=a+1;if(a==0)change(Obscura,5);else {change(Synaptics,5);Road::s.syn+=3;}}
 if(b==PROOF){s.record=a+1;if(a==0){change(Outnodes,5);change(Obscura,5);}else Road::data.sarka+=8;}
 beat=-1;line=0;answer=0;wrong=false;checkpoint();return true;
}
}
namespace Lore47 {
struct Chapter{const char*name,*act,*why,*question,*hint;};
const Chapter chapters[]={
 {"Uyanma","I / Külün altında","Evini kaybettin. Kimlerin öldüğünü ve neden saldırıldığını anlamadan düşmanı tanımlayamazsın.","Yalın neden ölüm kaydında? Eren neden gitti?","Kuzey Obası: Yalın ve mercek; sonra Eren, tahliye hatları, yanmış fiş, sevk arabası ve teker izi."},
 {"İlk Temas","I / Külün altında","Beyaz kil ve sevk arabasının izi Vapora pazarına uzanıyor. Kai ulaşım ağına ve alıcılara erişiyor.","Kayıt kime ulaştı? Eren'in gerçek aracı hangisi?","Vapora: iki bardaklı masa, Kai, iki yük kasası ve sevk defteri; isteğe bağlı bakır aktarıcı."},
 {"Sınır","I / Külün altında","Bakım hattında kapsüller ve Kara Duvar karşı karşıya. Çarkların hayatı arşiv ve ibadet düzenine bağlı.","Ölü kayıtlar nasıl yaşayan birini saklıyor?","Node Sector: bakım etiketi, kapsül kilidi, İlkin’e refakat. Uyanan isteğe bağlı; sonra Duvar."},
 {"Yol Ayrımı","I / Külün altında","Duvarın çağrısı üç farklı güce açılır. Her yol yalnızca bir savaş stili değil, farklı bir kimlik ve sorumluluktur.","Gücün sahibi kim olacak?","Kızıl Eşik: bir yolu seç, devriyeyi aş, eğitimle bedelini öğren."},
 {"İlk Bedeli","II / Bir gücün fiyatı","Gücün günlük hayatına etkisini sınayacaksın. İzi taşıyan beden, ondan korkan toplum ve seçtiğin bedel birbirine bağlı.","Güç başkalarına ne pahasına yardım eder?","Yol eğitimi: Norm Havuzu, Umay'ın Korucuları veya Entegrasyon Merkezi."},
 {"Luxora","II / Bir gücün fiyatı","Veri Rahipleri belleği kutsal sayıyor. Ancak ağın hangi kaydı saklayıp hangisini sattığını anlamalısın.","Tapınak töreni ile Primus emirleri nasıl bağlanıyor?","Luxora: izin al, Verena'yla görüş. Genç Kanat isteğe bağlı; kuzey treni Ferrum'a gider."},
 {"Ferrum Nex","III / Ölülerin kaydı","Primus'un güvenlik gücü üretim altyapısına dayanır. Resmî olmayan Derin Katman'da sevk ve ölüm kayıtlarına erişmek mümkün.","Eren bir mahkûm mu, tanık mı?","Ferrum: mühendis, işçi veya menfez ile in; Sarka'yı bul."},
 {"Veri Çöküşü'nün İzi","III / Ölülerin kaydı","Sarka ve Derin Katman kayıtlarıyla birbiriyle uyuşmayan beş izi birleştir. Kayıt doğru mu, anlamı doğru mu, ayır.","Eren'in araç içindeki görüşmesi neyi kanıtlıyor?","Derin Katman: J ile kaynaklar; beş izden sonra kuzey terminalinde kayıt doğrulaması."},
 {"Kara Duvar'ın İçi","III / Ölülerin kaydı","İlk sesin adresi Duvar'ın Kayıp Veri katmanında. İçeri giren kendi hatıralarını da tehlikeye atıyor.","Yankı bir insanın anısı mı, kendisi mi?","Mavi yarık: Ses Kırılması, Kayıp Şehir ve isteğe bağlı Norm Ormanı; sonra Sarka'ya dön."},
 {"Faksiyon Kararı","IV / İki tren","Üç ayrı toplum senden yardım istiyor. İki tren hakkı, dünyayı tümüyle kurtaramayacağını gösteriyor.","Kime nasıl yardım edeceksin ve kimi geride bırakacaksın?","Sarka'nın mektuplarından ikisini seç, kuzey hattını aç ve kendi yolunun son sınamasını geç."},
 {"Norm'un Sesi","V / İlk ses","Bedenin ve politik bağların şekillendi. Omnis'in ilk kez duyduğu ses sana bir emir değil bir soru bırakıyor.","Bir bilinç adına başka biri karar verebilir mi?","Son bağlılık sınamalarının ardından havuzdaki sese yanıt ver."},
 {"İlk Ses","V / İlk ses","Sıfır Arşivi artık elinde. Yalın vakasının ortaya çıkardığı çelişkiyi üç güç yolundan yalnız seçtiğin yolla çözebilirsin.","Kimin rızası olmadan adı ya da belleği yeniden yazılabilir?","Üç röleyi geç, dosyayı aç, önceki kararlarına göre açık sonlardan birini seç."}
};
int chapter(){
 int k=Road::s.step;
 if(k>=Road::GRID)return 11;
 if(k>=Road::VOICE)return 10;
 if(k>=Road::LETTERS)return 9;
 if(k>=Road::WAIT)return 8;
 if(k>=Road::HUNT)return 7;
 if(k>=Road::NORTH)return 6;
 if(k>=Road::GATE)return 5;
 if(k>=Road::LESSON||story.stage>=8)return 4;
 if(story.stage>=5)return 3;
 if(story.stage==4)return 2;
 if(story.stage>=2)return 1;
 return 0;
}
// Recaps are computed from actually persisted milestones. A chapter start in a
// separate slot cannot retroactively invent playthrough decisions.
const char* fact(int i){
 static char buf[720];
 const auto& e=Evac25::s;const auto& p=Road::pact;
 switch(i){
 case 0:
  if(Scenes48::morning())return Scenes48::s.intro==0?"Baskından önceki akşam. Yalın ile konuş.":Scenes48::s.intro<4?"Yalın İlkin’i bir kapsülden çıkardı. Obada erzak ve mercek hazırlanıyor.":"Eren’in öğüdünü dinledin. Çadırına dön; sabah henüz gelmedi.";
  if(!Raid24::s.seen)return "Bu kayıt baskının oynandığı başlangıcı içermiyor veya baskın henüz tamamlanmadı.";
  if(!e.choice)return "Baskın gerçekleşti. Yalın'ın fişi henüz doğrulanmadı.";
  snprintf(buf,sizeof(buf),"Yalın 11 yıl önce ölü kaydedilmiş; bugün canlı isteniyor. Tahliye %d/3. %s %s",Evac25::rescued(),e.convoy?"Eren kendi isteğiyle araca bindi.":"Eren henüz sevk edilmedi.",e.trail?"Beyaz kil izi Vapora'ya gidiyor.":"");return buf;
 case 1:
  if(story.stage<3)return "Kai'nin teklifini ve aracın bakım hattındaki izini henüz öğrenmedin.";
  if(Scenes48::s.ledger)return "İki araba aynı kayıtla taşındı. Beyaz kil ve kazınmış mühür sahte sevki ortaya çıkardı. Bu, kaçırılanların Node hattına götürüldüğüne bir iz; Eren’in niyetini kanıtlamıyor.";
  return g.receipt==4?"Kai'nin izini aldın; üçüncü aktarımı araştırmadan geçtin. Alıcı bilinmiyor.":g.receipt?"Kai'nin üç kayıt hattını gördün. Üçüncü cevap görüşmeden önce hazırlanmış.":"Kai'nin bilgisi seni Node Sector'e yönlendirdi. Aktarıcı isteğe bağlı.";
 case 2:
  if(Scenes48::s.rescue==4)return Scenes48::s.alarm?"İlkin’i kapsüle yeniden nakledilmeden çıkardın. Devriye sizi gördü; Primus düşmanlığı arttı. İlkin güvenli çıkışı kendi seçti.":Scenes48::s.method==1?"İlkin’i rızası olmadan kapsüle geri göndermelerini engelledin. Bakım yetkisiyle sessizce çıkardın; Çarkların güveni arttı.":"İlkin’i acil tahliye kaydıyla çıkardın; tanıklar var. Primus ilişkisi zedelendi, Çarkların güveni arttı.";
  return s.witness==1?"İlkin'in dışarıdan açılan bir kapsülden çıktığını öğrendin. Tanığının adını sakladın.":s.witness==2?"İlkin'in tanıklığını bakım numarasıyla işaretledin. Primus'a daha görünür bir iz kaldı.":story.stage>=5?"Kara Duvar ile karşılaştın. İlkin'in tanığını duymadıysan kaydı açık bir soru olarak tut.":"Henüz kapsül ve Duvar kaydını incelemedin.";
 case 3:
  return story.path<0?"Üç güç yolu henüz açık. Birini seçince diğerleri bu kayıtta kapanır.":story.path==0?"Norm'u seçtin: basınç ve kimlik kaybına karşı kendini tutacaksın.":story.path==1?"Künbit'i seçtin: işaretlerin kullanımı ve kalıcı nitelik bedeli.":"Omnis'i seçtin: sisteme erişim, erozyon ve irade çatışması.";
 case 4:
  return !Road::s.cost?"İlk bedeli henüz tamamlamadın.":story.path==0?"Norm'un bedelini kabul ettin; basıncını yönetmek zorundasın.":story.path==1?"Künbit'in kalıcı nitelik bedeli işlendi.":"Omnis müdahale hakkını sınadın. Kararların sisteme işleniyor.";
 case 5:
  return s.temple==1?"Aynı nefesin üç törende kullanıldığını gözlemledin; anonim kopyayı sakladın.":s.temple==2?"Aynı nefesin üç törende kullanıldığını gördün; mühürlü kopyayı Verena'ya bıraktın.":Road::s.step>=Road::NORTH?"Luxora geçilmiş. Ek tören incelemesi bu kayıtta tamamlanmamış.":"Verena'nın tören kayıtlarını henüz incelemedin.";
 case 6:
  return Road::data.access==1?"Resmî yolun reddinden sonra 7. bölme menfeziyle indin.":Road::data.access==2?"Teknik işçiye güvenerek Derin Katman'a indin.":Road::data.access==3?"Bakım kapağından geçtin.":"Derin Katman'a erişim henüz doğrulanmadı.";
 case 7:
  if(s.record)return s.record==1?"İki mühür ile gönüllü tanıklık eşleşti. Eren iki arabayı çıkardı; eski buluşma yerini söyledi. Kopya anonim paylaşıldı. Orada kalanları bilip bilmediği kesin değil.":"İki mühür ile gönüllü tanıklık eşleşti. Eren iki arabayı çıkardı; eski yeri söyledi. Özel kayıt saklandı. Niyeti kesin değil.";
  snprintf(buf,sizeof(buf),"Birleşen izler %d/5. %s Eren'in pazarlığının kaydı doğrulanmadı.",Road::evidence(),seen(SARKA)?"Sarka altı sahte ölümü ve Yalın'ın yardım çağrısını anlattı.":"");return buf;
 case 8:
  snprintf(buf,sizeof(buf),"%s %s %s",Road::data.seat?"Ses Kırılması'nı geçtin.":"İlk katman henüz doğrulanmadı.",Road::data.reflection==1?"Kendi yüzüne yaklaştın.":Road::data.reflection==2?"Yankıyı izleyip gizli yolu öğrendin.":Road::data.reflection==3?"Geri çekildin.":"",Road::data.crystal==1?"Başkasının anısını aldın; kimlik kaybı yaşadın.":Road::data.crystal==2?"Anıyı sahibine bıraktın.":"");return buf;
 case 9:
  snprintf(buf,sizeof(buf),"Yanıtlanan çağrı %d/2. Luxora: %s. Node: %s. Vapora: %s. %s",Road::voted(),Road::outcome(0),Road::outcome(1),Road::outcome(2),Road::voted()==2?"Cevapsız kalan çağrı için ayrı bir tren yok.":"");return buf;
 case 10:
  return p.voice?"İlk sese yanıt verdin. Bu karar arşivdeki taramaları ve geçiş biçimini etkiliyor.":"Son bağlılığın ve ilk sese yanıtın henüz tamamlanmadı.";
 default:
  if(p.ending&&story.path>=0){snprintf(buf,sizeof(buf),"Son: %s. %s",Road::endings[route()][p.ending-1],Road::after[route()][p.ending-1]);return buf;}
  snprintf(buf,sizeof(buf),"Arşiv röleleri %d/3. Son karar henüz verilmedi. Yalnız seçtiğin yolun ve açtığın kararların sonları gösterilecek.",p.picks);return buf;
 }
}
bool document(){return beat==DEATH||beat==DEPARTURE||beat==RELAY||beat==BORDER||beat==PROOF||beat==WALL||beat==CRYSTAL||beat==VOICE||beat==FILE||beat==EPILOGUE||beat>=MEM_HOME||(beat==PRICE&&line>0)||(beat==PATH&&line>0)||(beat==TEMPLE&&line==0);}
const char* question(int i){if(i==7&&s.record)return "Eren, Tülin'in buluşma yerini değiştirdiğini biliyor muydu?";if(i==0&&Evac25::s.convoy)return "Eren kendi isteğiyle bindi. Pazarlığı neydi?";if(i==11&&Road::pact.ending)return "Verdiğin karar insanların gündelik hayatını nasıl değiştirecek?";return chapters[i].question;}
const char* context(){
 if(Chronicle49::projection())return Chronicle49::guide(3);
 if(Evac25::visiting())return "Yardımın sonucunu yerinde gör; Vapora'ya dönüş ana hedefi korur.";
 if(zone==3&&Road::s.step)return "Serbest keşif. J, sonra F: ana görev noktasına dön.";
 if(zone>=4)return Road::s.step==Road::HUNT&&Road::evidence()>=5?(s.record?"Kayıt eşleşti. Kuzey terminalinde Vardün'e git seçeneğini onayla.":"Kuzey terminalinde sevk mühürleri ve araç kaydını doğrula."):Road::guide();
 return goalText();
}
void openLog(){
 if(!enabled()||inFight()||overlay()||lookout||prologue>0||Road::s.silence>0)return;
 openPage(logPage);selected=chapter();
}
void logKey(int code){
 if(code==41||code==67||code==13){openPage(0);return;}
 if(code==82||code==26||code==80||code==4)selected=std::max(0,selected-1);
 if(code==81||code==22||code==79||code==7)selected=std::min(chapter(),selected+1);
 if(code==40||code==44)selected=chapter();
}
}
