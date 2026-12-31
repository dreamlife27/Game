# Değişiklik günlüğü

## Linux başlatıcısı
`baslat.sh` ve `demo.sh` ilk çalıştırmada ve kaynaklar değiştiğinde otomatik derleme yapar. Derleme başarısız olursa önceki çalıştırılabilir dosya korunur ve oyun başlatılmaz.

## V124–V126 — Tedarik karşılaştırması
F7 yerel tedarik ekranında yerleşim ihtiyaçları toplam ödemeye göre sıralanır. Malzeme, ticaret izni ve yerel kasaya göre filtrelenebilir. [Ayrıntılar](V124-V126.md)

## V121–V123 — Yerel tedarik
F7 üzerinden kıtlık yaşayan yerleşimlere ücretli malzeme satışı eklendi. Ödeme yerel kasadan yapılır. [Ayrıntılar](V121-V123.md)

## V118–V120 — Saldırı uyarıları
Standart savaşlarda saldırı türü, geri sayım, gard önerileri ve ritüel alanı uyarısı görünür. F4 ile kapatılabilir. [Ayrıntılar](V118-V120.md)

## V115–V117 — Kısa alıştırmalar
N ile karşı saldırı ve üçlü seri ayrı çalışılabilir. Seri sayacı ve süre çubuğu eklendi. Tekrar seçimi dersi korur. [Ayrıntılar](V115-V117.md)

## V112–V114 — Talimde zamanlama ve rekorlar
Rehberli talime F4 ile yarı hız, renkli zamanlama çubuğu ve milisaniye geri bildirimi eklendi. Normal ve destekli turların oturum rekorları ayrı tutuluyor. [Ayrıntılar](V112-V114.md)

## V109–V111 — Rehberli yakın dövüş talimi
Dövüş talimine tek rakipli bir ders eklendi. Gard, zamanında savuşturma, karşı saldırı ve üç isabet çalışılabilir. Sonuç ekranından ders tekrarlanabilir. [Ayrıntılar](V109-V111.md).

## V106–V108 — Hedefli karşı saldırı
Savuşturma bonusu artık doğru hedefte tüketilir. Ayboynuz’un ilk darbesi bloklanabilir ve dengesi tekrar kırılabilir. Hedef işareti karşı saldırı süresini gösterir. [Savunma ve testler](V106-V108.md).

## V103–V105 — Komut ve isabet takibi
110 ms sınırındaki geçerli girdilerin kare sonunda silinmesi düzeltildi. Aynı hedefe üç yakın isabet nefes kazandırır. Savaş göstergesi bekleyen komutu ve seri süresini izler. [Ayrıntılar](V103-V105.md).

## V102 — Kombo 1/2/3, düşman sendeleme/ağır vuruş ve `110 ms` girdi tamponu
4 yeni CC0 Mesh2Motion klibi (`SlashB`, `SlashC`, `HitChest`, `HeavySlam`) eklenip toplam 7 klip `src/m2m_actions_data.hpp` içine pişirildi. Oyuncu kombo 1/2/3 + ağır vuruş çeşitliliği, düşman/boss `HitChest` sendeleme ve `HeavySlam` saldırı animasyonları ile `InputBuf102` (`110 ms`) savaş girdi tamponu eklendi. [Ayrıntılar ve doğrulama](V102.md).

## V101 — CC0 Mesh2Motion savaş ve kaçınma animasyonları
`SanatKaynaklari/Mesh2Motion/` altındaki `Slash`, `Block` ve `Roll` CC0 klipleri `Z`-up → `Y`-up eksen düzeltmesiyle `tools/bake_m2m_actions.py` tarafından `src/m2m_actions_data.hpp` içine pişirildi ve `src/m2m_actions.hpp` + `src/rig.hpp` ile oyuncu savurma (kombo aynalamalı), yüksek blok ve alçak kaçınma animasyonlarına bağlandı (`--no-m2m-actions` ile kapatılabilir). Mevcut CMU `Mocap36` klipleri ve kayıt yuvaları korundu. [Ayrıntılar ve doğrulama](V101.md).

## Mesh2Motion CC0 animasyon hattı (`tools/import_mesh2motion.py`)
`Mesh2Motion/mesh2motion-app` reposundaki `EXT_meshopt_compression` sıkıştırmalı CC0 `.glb` kliplerini Blender 4.0 ile `Mocap36` uyumlu `30 Hz` `.bvh` dosyalarına çeviren araç eklendi (`tools/MESH2MOTION.md`). Altı gerçek klip (`walk`, `idle-subtle`, `crouch-walk`, `sword-regular-a`, `sword-block`, `roll`) dönüştürülüp `SanatKaynaklari/Mesh2Motion/` altında `mocap36.py:parse()` doğrulamasıyla saklandı; mevcut `src/mocap36_data.hpp` ve kayıt şeması değiştirilmedi.

## V100 — Derin GPU/RAM optimizasyonu ve Mixamo boru hattı
HDR hedefleri `RGBA16F` yerine `R11F_G11F_B10F` (`-50%` VRAM/bant genişliği) oldu; 4 renk atlasında isteğe bağlı `S3TC DXT1` (`--sikistirmasiz` ile kapatılabilir) ve gerçek GPU'da `1×/2×/4×` anizotropik filtreleme (`llvmpipe`/`SwiftShader` üzerinde otomatik kapalı) eklendi. `bloom.frag` 5-tap doğrusal Gauss'a geçti, `scene.frag` `pow()`/`mapped()`/`feelPos` maliyetleri azaltıldı, dinamik `cast_upload_bytes` `%17–%18` ve `cpu_cast_ms` `%14–%39` düştü. Mixamo `.fbx` → `Mocap36` `.bvh` dönüştürücü (`tools/import_mixamo.py`) eklendi ve Blender 4.0 ile doğrulandı. [Ayrıntılar ve ölçümler](V100.md).

## V99 — GeForce 940M / Intel HD 520 / 4 GB RAM performans ve canlı renkler
`baslat.sh` NVIDIA PRIME offload ekledi; `shadowMap`/`mirror` VRAM bütçeleri düşürüldü, mobil/entegre GPU'lar için otomatik uyarlamalı çözünürlük açıldı (`--sabit-cozunurluk` ile kapatılabilir), `post.frag` ve `scene.frag` ağır döngüleri erken çıkış/4-tap PCF ile hafifletildi ve renkleri solduran eski ton eğrisi canlı filmik eğriyle değiştirildi. `llvmpipe` sabit `1280×720` benchmark'ında `%13–%19.5` hızlanma ölçüldü. [Ayrıntılar ve ölçümler](V99.md).

## V98 — Bağımsız ses kanalları, profil sürekliliği ve erişilebilirlik
Ayarlar menüsüne `Efekt sesi / Müzik sesi / Ortam kanalı` (`%0–%100`) eklendi; eski 44-baytlık `profil47lore.cfg` ile tam uyumlu `AudioPref` eklentisi, duraklatma/menüde ses kısma ve `Ayboynuz` tehlike halkalarında renk körü dostu 4 yönlü çentikler uygulandı. [Ayrıntılar ve doğrulama](V98.md).

## V97 — Görsel okunabilirlik, Karis bloom, hibrit kombo ve güvenli ses
Ruh düzlemi girişi ve muhafız/Ayboynuz kontrastı iyileştirildi, portal halka-kamera çakışması giderildi, `bloom.frag` Karis average yumuşak eşiğe yükseltildi, `Yankı Bağı` için dünya-içi halka ve ses/darbe geri bildirimi eklendi, `sound.hpp` içine bağımsız SFX/Müzik/Ortam kanalları ile `-1 dBTP` soft limiter kuruldu ve doğrulanmış derleyici uyarıları temizlendi. Kayıt düzeni bozulmadı. [Ayrıntılar ve doğrulama](V97.md).

## V94–V96 — Kayıt seçimi ve görüntü konforu
Ana menü artık V66 sonrasındaki kayıtları bulur. Kamera salınımı ve ekran parlaması ayrı ayrı azaltılabilir. İki ayar da profilde saklanır. [Kullanım ve doğrulama](V94-V96.md).

## V91–V93 — Bölgesel yardım
F7 defterinde dokuz yerleşimin stokları görünür. Yerinde bağışlar depoya ulaşır ve tanıkların hafızasına işlenir. Kapalı hatlardaki yükler kaynakta yeniden yönlendirilebilir. [Kurallar ve kayıt geçişi](V91-V93.md).

## V88–V90 — Birleşik sürüm
- V88 ile kalibrasyona bağlı sibernetik kol, güven tepkileri, ek tarama ve aşınma geldi.
- V89 ile ittifaklar sevkiyatları korur. Baskınlar yükü azaltır, teslimatlar gerilimi düşürür.
- V90 ile ritüel, büyü ve silah aynı hedefte Yankı Bağı oluşturur. [Sürüm belgesi](V88-V90.md).

## V87 — Ayboynuz
Kırık Hafıza kararından sonra üç aşamalı isteğe bağlı mücadele eklendi. Davul ritmi ruh düzleminde görünür. Zafer ödülü tek seferliktir. V86 kayıtları ayrı V87 yuvasına geçer. [Oynanış ve test kapsamı](V87.md).

## V86 — Kırık Hafıza (2026-12-31)
Ruh geçidi, yeni alan, iki düşman, hafıza izleri, karar ve siyasi sonuç, rezonans, geri çekilme, güvenli kayıt. V86.md; testler TestKayitlari/V86 (Git dışında kalan günlükler önceki ZIP'te). V85 geçişi ve 9 regresyon başarılı. Eksik kapsam PROJECT_CONTEXT.md'de.

## V85 ve önceki sürümler
- V85: V85.md
- V78–84: V78-V84.md
- V77: V77.md
- V76: V76.md
- V75: V75.md
- V74: V74.md
- V68–72: V68-V72.md
- V67: V67.md
- V60–66: V60-V66.md
- V59: V59.md
- V51–58: V58.md

## Repo devralma
Kalıcı proje bağlamı, geliştirme protokolü, GDD çalışma özeti ve yol haritası eklendi; bu dokümantasyon değişikliği yeni oynanış sürümü değildir.

## GitHub ilk yükleme güvenliği
Ham RGB doku verisindeki erişim anahtarı benzeri bayt dizileri yerel piksel interpolasyonuyla temizlendi; boyutlar ve varlık formatı korundu. Bu, yeni grafik güncellemesi değildir.
