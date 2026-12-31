# VERAXIS — Kara Duvar • V126

Arşivin tamamını çıkart. `baslat.sh` dosyasının bulunduğu klasörde terminal aç ve `bash baslat.sh` çalıştır. İlk açılışta ve kaynak kodu değiştiğinde oyun otomatik derlenir.

- Yakın dövüşü öğrenmek için **Bölümler → Dövüş talimi → Rehberli yakın dövüş talimi** seç. [Dersin adımları](V109-V111.md). F4 ile [yarı hızda çalışabilirsin](V112-V114.md). N ile [kısa alıştırmalara](V115-V117.md) geç.
- Standart savaşlarda F4 ile [saldırı uyarılarını](V118-V120.md) açıp kapatabilirsin.
- F7 → Bölgesel yardım → [Yerel tedarik fiyatı](V121-V123.md) ile ihtiyaç duyulan malzemeleri satabilirsin. [Çantama uygun](V124-V126.md) ile teklifleri karşılaştır.
- Yeni demo için `bash demo.sh --hafif --otomatik-kalite`
- Ana hikâye ve bölüm seçimi için `bash baslat.sh --hafif`
- En yüksek grafik ayarı için `bash baslat.sh --yuksek`
- Pazara doğrudan girmek için `bash baslat.sh --ilk-temas --art-aksam`

Kül ve Kayıt ilk açılışta baskına geçme veya obadaki son akşamı oynama seçimi sunar. Baskın sonrası Eren'i bul. Tahliye günlüğü J, etkileşim E, hikâye günlüğü F10, kamera V, hareket WASD, koşma Shift, kam davulu 0, silah L. Ara sahneyi boşlukla geçebilirsin.

Demo kaydı Omni/VeraxisDemo58 altında tutulur, ana oyun Omni/Veraxis altında. V126 eski V93 (ve önceki desteklenen) kayıtlarını okuyup yeni -v96life.dat dosyalarına kaydeder; eski kayıtları değiştirmez. İlerlemene dokunmadan denemek için demo.sh ile başla.

Zorin OS / Ubuntu x86-64 ve OpenGL 3.3 gerekir. Eksik paketleri `sudo apt install build-essential libsdl2-2.0-0 libgl1 zlib1g-dev` ile bir kez kurabilirsin. Derleme hatalarının ayrıntıları `build/derle.log` dosyasına yazılır.

## V59: Vapora'nın yaşayan pazarı

- Güneybatıdaki SILAH tabelasında Demir'le E ile konuş. Yankı Atıcısı, Kün Tüfeği ve Kam Asası gerçek stoktan alınır. I ile donanım çantasını aç.
- Aynı yerde N ile üretim defterini aç; tarif, kalite, malzeme pazarı ve ekipman yuvalarını kullan. Demir dinlenmeye çıkmışsa da tezgâh kullanılabilir.
- Doğu kenarındaki PAZAR tabelasında Aybike'yi bul. Gerçek depo stoğundan lif, hurda, hücre ve yankı al/sat.
- YÜK (Togan), DEVRE (Umay), NÖBET (Börü), ŞİFA (Suna) çalışanları sabit durmaz: iş yeri, ikinci görev ve dinlenme durakları arasında hareket eder. Togan mevcut sevkiyatın durumunu anlatır.
- Zaman yalnızca oynanış sırasında akar; açık menüde ekonomi ilerlemez. Yaklaşık 30 oyun saniyesinde bir ekonomi adımı işlenir. Bu, gerçek zamanlı bir 24 saat simülasyonu değil, sıkıştırılmış bir oyun döngüsüdür.
- Hızlı test: `bash baslat.sh --ilk-temas --art-aksam --hafif`. Eski demo profili korunmuştur.


## V60–V66: Kayıp İsimler

- **Önerilen giriş:** `bash demo.sh --hafif --otomatik-kalite`. Çoğu sahne düşük donanım için Hafif ayarında; yüksek kalite için `bash demo.sh --yuksek`.
- **Pazar provası:** `bash baslat.sh --ilk-temas --art-aksam --hafif`. Kuzeydeki yeşil “Kayıp İsimler” arşiv işaretine E ile yaklaş. İki farklı kanıtı oku, kayıt noktasına dön, hangi ağa emanet edeceğini seç. Eşik'e geçince tanıkla konuş. F10 hikâye günlüğünde takip edebilirsin.
- **Siyaset:** F12 siyasi ekonomi ekranı. Primus'a düşman bir pakt resmi kimlik iznini engeller; ticaret bazı itibar düzeylerinde kapanabilir. Bakım hendeği ve mevcut kargo rotası ayrı kurallara tabidir.
- Kara Duvar boyunca yeni gruplar daha uzaktan uyarı üretir; ortaya çıkış alanındaki oyuncuya doğrudan doğmaz. Orman haritası J.
- Kontroller: I donanım, N zanaat, L silah çek/kınına koy, V kamera, E etkileşim, F10 hikâye günlüğü, F12 siyaset.
- Test: `bash baslat.sh --test-66 --hafif --sessiz`. Ekran yakalama: `--capture-66`.

## V67: Vapora fiziksel çarşı

- Şifa, kam, devre, silah, yük, pazar ve nöbet cephelerini ayırt edebilirsin. Raflar ve pencere bölmeleri gerçek 3B geometri. Altı mesleğin iş ekipmanları karakter iskeletini takip eder.
- Kayıt şeması V66 ile aynı. Dekor ürünleri stok göstergesi değildir; gerçek stok E ile tüccar ekranındadır.
- Test: `bash baslat.sh --test-67 --hafif --sessiz`.

## V68–V72

- Güncel karakter kaynakları: SanatKaynaklari/VERAXIS-V68-CharacterRig.blend. Oyunda üç farklı LOD ve 100 kemik. Blender dosyasında 8 ek düzenleme kontrolü.
- Yeni PBR kumaş, deri mikro yüzeyi, alaşım, polimer, cam ve mineral cephe. Vapora yeni üst cepheler, servis istasyonları ve işaretler.
- NPC iş geçişleri yumuşatıldı, kılıç çekiliyken hareket ve dönüş test edildi.
- Test: `bash baslat.sh --test-72 --hafif --sessiz` (ya da `--capture-72`). Kayıt şeması V66/V67 ile aynı.

## V74 — Kara Yolu ve Sınır Denetimi

Normal hikâyede bölgeler arasındaki fiziksel transferler artık çıkış noktasından başlar; kapıya yaklaş ve **E** ile kara yoluna gir. Kontrol memurunun yanına yürü ve kimlik, geçiş vergisi, insani malzeme teslimi ya da bakım tünelini seç. Kırmızı bariyerler kapalıyken yürüyüşe izin vermez. Tünel için sol **Alt** ile çömel. Sarı arama hattının gerisine çekilince (kuzeyde, -7 ile -2 arasındaki yol şeridi) baskının yatışmasını bekleyebilirsin. En sonda varış kapısına yaklaş ve E'ye bas.

- Kısayol: `bash baslat.sh --sinir --hafif` — Sınır Kampı → Luxora ambargolu deneme; kişisel kayıt dosyasına yazmaz.
- J + F veya J + T, uygun bölgelerde artık fiziksel çıkışı işaretler. Oba ateşinde başka oba seçimi bir yürüyüş hedefi oluşturur.
- V72 kayıtları ilk çalıştırmada okunabilir; V74 yeni `-v74road.dat` dosyasını kullanır. Önceki kayıt dosyaları korunur.
- V74, sahne tabanlı motorun üstünde ayrı yürünebilir yol sahnesidir; sonsuz, kesintisiz açık dünya değildir. Dijital arşiv/öte boyut ve bazı özel hikâye sekanslarının kendi geçişleri korunur.
- Test komutu: `SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 ./Veraxis --test-74 --hafif --sessiz`. Bu komut normal oyuncu kaydını değiştirmez.

## V75 — Yaşayan İnsanlar

- E ile NPC’ye yaklaş ve kişisel hikâyesini aç. F6 insan günlüğü; 1–3/4 veya fare ile seçim.
- 108 kişisel görev: 42 Vardün, 60 Vapora kırsalı ve 6 Batı Pazarı sakini. Görevden sonra kişiye geri dön; kişisel güven veya topluluk itibarını seç.
- **Hızlı deneme:** `bash baslat.sh --hayatlar --hafif` (kayıt değiştirmez).
- Ana oyun: `bash baslat.sh --hafif`. Test: `bash baslat.sh --test-75 --hafif --sessiz`.
- Ayrıntılar V75.md; motor ekranları ve test çıktıları TestKayitlari/V75.

## V76 — Bağlı Dünya Mekanikleri

- **F7** kervan ve şifa defteri. Yerel atölyede gerçek stoklu yük al, sınırları fiziksel geç, varışta kasa ve depoya teslim et.
- Kıtlık fiyatları ve sınır riskini etkiler. Mühürlü yük hareketi yavaşlatır, geç teslimde ücret azalır.
- Kırsal savaş yaraları otomatik toparlanmayı sınırlar; 4 VK / 1 yerel Lif ile şifa veya kişisel iyilik, kamp ateşinde dinlenme.
- Kayıtsız prova: `bash baslat.sh --mekanik --hafif`. Test: `bash baslat.sh --test-76 --hafif --sessiz`.
- V76.md ve TestKayitlari/V76.

## V77 — İz, Gizlilik ve Yerel Güvenlik

- `bash baslat.sh --gizlilik --hafif` ile kayıt dışı orman provası. Alt çömelme; Shift koşma; F2 yerel güvenlik defteri (Shift+F2 eski iskelet görünümü).
- Devriye görüş konisi, görüş engelleri, gece, çömelme ve hareket sesini ayrı değerlendirir. Şüphe çubuğu dolmadan görüş hattını kes. Ses tek başına çatışmayı başlatmaz. Görüşü kaybeden grup son izi araştırır.
- Savaşta görüşü kesip uzaklaş. Aynı dalgaya dönersen yaralanmış veya düşmüş üyeler yenilenmez.
- Yerleşimde çekili silahla saldırı girişimi, tanık varsa önce uyarı, sonraki girişimlerde yerel aranma yaratır. Sivil hasarı yok. F2 ile yerel kaydı incele; ceza için nöbetçiye git. 25 aranma sınır riskini artırır, 40 resmi izin ve ticareti kısıtlar.
- Test: `bash baslat.sh --test-77 --hafif --sessiz`.

## V78–V84 — Kara Duvar'ın Yankıları

- **Kayıtsız ritüel provası:** `bash baslat.sh --rituel --hafif`. On eşya ve başlangıç malzemeleriyle tezgâh yakınında başlar.
- **8:** Ritüel çantası. Sonraki eşya ile on araç arasında dolaş; kuşan, üret veya kaliteyi III'e yükselt. Üretim yerel tezgâh, malzeme, VK ve ticaret izni gerektirir.
- **0 (savaş):** Kuşanılan ritüeli kullan. Kam davulunda canlı ritmi aç/kapat. Üst üste doğru vuruşlarla kalkan, zayıflatma, alan darbesi ve yankı müttefiki. Ekrandaki zaman çizgisi merkezine gelince sırasıyla **1, 2, 3, 4**. Nota başına 6 enerji ve 3 dayanıklılık. Müttefik çağrısı için ayrıca 12 enerji, 22 saniye tekrar süresi. Ritmi bitirmeden taktik modu açılmaz. Savaş dışında eski kamp davulu provası korunur.
- Ağız kopuzu yalnız 9–20 m ve görüş hattında işler; yakın hedefe enerji harcamaz. Diğer ritüellerin menzil ve bedel tablosu çantada.
- **9:** Dünya defteri: bölgesel nüfuz, gerilim, yerel görev, yol uzmanlaşması, implant kalibrasyonu ve Obscura kayıt dışı takası. Görevler yerel tezgâhtan alınır; teslim ve arabulucu tanığı haritada işaretlenir (eski takipli görev/kervan öncelikli).
- **F6:** NPC günlüğü. Kişisel kayıtta tutum görünür; olumlu/olumsuz hafıza ve çevresine aktardığı söylentiler ilişkiyi ve bazı ödemeleri etkiler.
- **Test:** `bash baslat.sh --test-84 --hafif --sessiz`. Önceki kayıtlar korunur. Ayrıntılar V78-V84.md.

## V85 — Ruhların Bedeli

- Kayıtsız, malzemeli prova: `bash baslat.sh --ruh --hafif`. Vardün'de Kır At yuvasının yanında başlar; dört ruh için hayvan bağları prova amacıyla açık, görevler tamamlanmamıştır.
- **F8:** Ruh defteri (eski düşük kamera hareketi ayarı artık **Shift+F8**, savaşta F8 ile de çalışır). Harita işareti takip edilir; ikinci seçenek sıradaki ruhu ve hedefini seçer. Esc defteri kapatır.
- Üç hayvan ruhunun ilk yemini için mevcut hayvan bağı gerekir (E ile hayvan yanında). İlgili sunağında 1 malzemeyle yemin et; iki farklı kaynaktan kanıt edin; aynı sunağa dön, 2 malzemeyle antlaşmayı kur. Dört ruhu tanıyabilirsin, aynı anda yalnız birinin bonusu çalışır.
- Canlı ritüeller sadakati tüketir ve Kara Duvar yankısını artırır; eski kılıç ve diğer saldırılar bu yeni maliyeti taşımaz. Sunağında sunu yaparak sadakati yenile. Savaş dışı güvenli oba ateşine yaklaş ve F8 > Arın (1 Lif + 1 Yankı) ile yankıyı 35 puan azalt.
- **Test:** `bash baslat.sh --test-85 --hafif --sessiz`. Ayrıntı V85.md.

## V86 — Kırık Hafıza
- Vardün'deki Ulu Kök'ün güneyindeki halka (J haritasında Ruh eşiği). E ile yaklaş, 20 ruh sadakati ve iki Yankı bulundur. F8 ruh antlaşmaları.
- E ile iki hafıza izini oku; aradaki muhafızları yen. Son kararı verip aynı girişten fiziksel dünyaya dön.
- Çatışmada girişe dönmek geri çekilir; yenilgi ruh bağıyla geri döndürür. İlerleme güvenli olarak fiziksel eşikte kaydedilir.
- Test: `bash baslat.sh --test-86 --hafif --sessiz`. Ayrıntı V86.md.

## V87 — Ayboynuz
Karardan sonra orta platformda E ile isteğe bağlı savaşı başlat. Halkalardan çık, saldırıdan sonra karşılık ver. Ayrıntılar [V87.md](V87.md) dosyasında.

## V88–V90
Atölyede 9 ile implantını iki kez kalibre et ve çalışır bir implant tak. F7 ile kervan hatlarını izle. Savaşta davulla zayıflat, aynı hedefe büyüyle hasar ver ve süre dolmadan silahını kullan. [Kurallar ve bedeller](V88-V90.md).

## V91–V93
F7 menüsünde **Bölgesel yardım** ile açıkları incele. Yerel tezgâhta veya bir sakinin yanında bağış yap. Hat kapanırsa kaynak tezgâhında yeni hedef seç. [Ayrıntılar](V91-V93.md).

## V94–V96
Ana menüde Ayarlar bölümünden **Azaltılmış kamera hareketi** ve **Düşük parlama** seçeneklerini ayrı ayrı açabilirsin. Bölümler ekranı yeni kayıtları ve ana dosyası bulunmayan yedekleri de listeler. [Ayrıntılar](V94-V96.md).

## V103–V105
Yakın dövüşte aynı düşmana üst üste üç kez isabet ettirerek en fazla 8 nefes geri kazanabilirsin. Alttaki gösterge sıradaki komutu veya 1,25 saniyelik isabet süresini gösterir. [Ayrıntılar](V103-V105.md).

## V106–V108
Ayboynuz’un ilk darbesini Ctrl ile savuştur. Gardı bırakıp **Karşı vur** işaretli düşmana 1,05 saniye içinde yakın vuruş yap. Sonraki fazlarda ruh halkalarından çık. [Savunma kuralları](V106-V108.md).
