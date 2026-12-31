# VERAXIS yol haritası

## Doğrulanmış taban
- [x] V86: Kırık Hafıza ruh düzlemi (sınırlı dikey dilim; ayrıntı V86.md).

- [x] [V87 — Ayboynuz](V87.md) ile iki karar sonrası isteğe bağlı üç faz, görsel uyarılar, ritüel ve yol avantajları, güvenli kayıt ve tek ödül.
- [x] V86 arşiv kararı, ruh düzleminde kayıt ve yenilgi dönüşü V87 testine eklendi.
- [ ] Kesintisiz oyuncu girdisiyle tam tur, denge ve fiziksel GPU performansı.

## [V88–V90 birleşik sürümü](V88-V90.md)
- [x] **V88 — Sibernetik dönüşüm:** implant/beden değişimi, görünür sonuç, nimet/bedel, NPC ve kontrol kapısı tepkileri; mevcut kalibrasyonla uyum.
- [x] **V89 — Dinamik siyaset:** ittifak, ambargo, sevkiyat, baskın ve krizlerin birbirini etkilemesi; kalıcı ancak geri alınabilir dünya durumu, gerçek stok ve sınır kuralları.
- [x] **V90 — Hibrit kombinasyon:** ritüel, büyü, uzak/yakın silah etkileşimleri; okunaklı efekt, kaynak ve risk, üç yol, karşı oyun ve denge.

## [V91–V93 birleşik sürümü](V91-V93.md)
- [x] V91 ile bölgesel stok ve ihtiyaç göstergeleri.
- [x] V92 ile yerinde bağış, yerel baskı ve tanık hafızası.
- [x] V93 ile kapalı hatlarda süreyi koruyan yeni teslim noktası.

## [V94–V96 birleşik sürümü](V94-V96.md)
- [x] V94 ile ana menüde güncel kayıtları ve yedekleri bulma.
- [x] V95 ile adım salınımını ve çatışma kamerasının hareketini azaltma.
- [x] V96 ile bağımsız düşük parlama ayarı ve kalıcı tercihler.

## [V97 görsel, ses ve savaş cila sürümü](V97.md)
- [x] Ruh düzlemi giriş ofseti, portal kamera koruması, muhafız/Ayboynuz kontrastı ve aktif `Yankı Bağı` halkası.
- [x] 5-tap Karis average soft-knee bloom (`shaders/bloom.frag`).
- [x] `Yankı Bağı` ve `Ayboynuz` faz geçişlerinde ses/kıvılcım/hitstop geri bildirimi.
- [x] `sound.hpp` bağımsız SFX/Müzik/Ortam kazançları ve `-1 dBTP` soft limiter + doğrulanmış derleyici uyarı temizliği.

## [V98 ses ayarları ve erişilebilirlik](V98.md)
- [x] Bağımsız `Efekt sesi / Müzik sesi / Ortam kanalı` Ayarlar kaydırıcıları ve eski `profil47lore.cfg` uyumlu `AudioPref` eklentisi.
- [x] Duraklatma/menüde yumuşak müzik/ortam kısma (`Audio::setPaused`).
- [x] `Ayboynuz` tehlike halkalarında renk körü dostu 4 yönlü çentik işaretleri.

## [V99 performans ve canlı renk güncellemesi](V99.md)
- [x] `baslat.sh` NVIDIA PRIME offload (`--intel` ile kapatılabilir).
- [x] `shadowMap`/`mirror` VRAM bütçeleri, `zone==3` gölge seyreltme ve otomatik uyarlamalı çözünürlük (`--sabit-cozunurluk`).
- [x] `post.frag` erken çıkış/adım optimizasyonu + canlı filmik doygunluk ve `scene.frag` 4-tap PCF.
- [ ] Gerçek **GeForce 940M / Intel HD 520** donanımında canlı FPS doğrulaması.

## [V100 derin GPU/RAM optimizasyonu ve Mixamo boru hattı](V100.md)
- [x] `R11F_G11F_B10F` (`4B/px`) HDR render hedefleri ve otomatik `RGBA16F` geri dönüşü.
- [x] `S3TC DXT1` 4 sRGB albedo atlası (`--sikistirmasiz`) ve gerçek GPU `1×/2×/4×` anizotropi (yazılım GL'de otomatik kapalı).
- [x] 5-tap doğrusal Gauss bloom, `scene.frag` `mapped()`/`pow()`/`inversesqrt` sadeleştirmesi ve `%17–%18` daha düşük `cast_upload_bytes` (`cpu_cast_ms` `%14–%39` hızlı).
- [x] Blender 4.0 Mixamo `.fbx` → `Mocap36` `.bvh` dönüştürücü (`tools/import_mixamo.py` + `tools/MIXAMO.md`).
- [x] Blender 4.0 Mesh2Motion CC0 `.glb` → `Mocap36` `.bvh` dönüştürücü (`tools/import_mesh2motion.py`) ve doğrulanmış 6 klip (`SanatKaynaklari/Mesh2Motion/`).
- [ ] Gerçek **GeForce 940M / Intel HD 520** donanımında canlı FPS doğrulaması; seçilen Mesh2Motion/Mixamo kliplerinin `src/mocap36_data.hpp` içine pişirilmesi ve oyun içi test edilmesi.

## [V101 CC0 Mesh2Motion savaş ve kaçınma animasyonları](V101.md)
- [x] `Z`-up → `Y`-up eksen düzeltmeli `tools/bake_m2m_actions.py` ve `src/m2m_actions_data.hpp` (`Slash`, `Block`, `Roll`).
- [x] `src/rig.hpp` oyuncu savurma (kombo aynalamalı), yüksek blok ve palto-temiz alçak kaçınma entegrasyonu (`--no-m2m-actions`).
- [x] `--test-101` / `--capture-101` çekili kılıç görsel doğrulaması + `--test-motion36/35/100/97/87/86` regresyonları.
- [ ] Gerçek **GeForce 940M / Intel HD 520** donanımında canlı FPS ve oynanış hissi testi.

## [V102 kombo, düşman tepkileri ve `110 ms` girdi tamponu](V102.md)
- [x] 4 yeni CC0 Mesh2Motion klibi (`SlashB`, `SlashC`, `HitChest`, `HeavySlam`) — toplam 7 pişmiş savaş/eylem klibi.
- [x] Oyuncu kombo 1/2/3 + ağır vuruş çeşitliliği ve düşman/boss `HitChest` sendeleme / `HeavySlam` saldırısı (`src/rig.hpp`).
- [x] `InputBuf102` (`110 ms`) savaş girdi tamponu ve süre aşımı / sıfırlama testleri (`src/game.hpp`, `src/checks102.hpp`).
- [ ] Gerçek **GeForce 940M / Intel HD 520** donanımında canlı FPS ve savaş hissi testi.

## [V103–V105 komut ve isabet takibi](V103-V105.md)
- [x] V103 ile kare sınırında girdi zamanlaması ve bekleyen komutun iptali.
- [x] V104 ile hedef başına isabet serisi ve tek ödül.
- [x] V105 ile komut ve isabet sürelerinin savaş ekranında gösterimi.
- [ ] GeForce 940M ve Intel HD 520 üzerinde farklı kare hızlarında giriş hissi ve okunabilirlik testi.

## [V106–V108 hedefli karşı saldırı](V106-V108.md)
- [x] V106 ile savuşturulan düşmana özel karşı saldırı.
- [x] V107 ile Ayboynuz boynuz darbesine gard ve tekrar denge kırılması.
- [x] V108 ile hedef üzerinde geri sayım ve denge göstergeleri.

## [V109–V111 rehberli yakın dövüş talimi](V109-V111.md)
- [x] V109 ile tek Primus karşısında gard alıştırması.
- [x] V110 ile savuşturma zamanlaması ve hedefli karşı saldırı.
- [x] V111 ile üç isabet, tur özeti ve yeniden deneme.
- [ ] İlk kez oynayanlarla yönergelerin okunabilirliğini ve zamanlamayı değerlendir.

## [V112–V114 talim zamanlaması](V112-V114.md)
- [x] V112 ile yarı hız ve hız seçerek tekrar.
- [x] V113 ile görsel zamanlama ve erken blok geri bildirimi.
- [x] V114 ile normal ve destekli turlar için ayrı rekorlar.

## [V115–V117 kısa alıştırmalar](V115-V117.md)
- [x] V115 ile karşı saldırı alıştırması.
- [x] V116 ile üçlü seri, isabet sayacı ve süre çubuğu.
- [x] V117 ile ders bazında rekor ve tekrar.

## [V118–V120 saldırı uyarıları](V118-V120.md)
- [x] V118 ile saldırı önceliği ve geri sayım.
- [x] V119 ile yön ve dayanıklılığa göre gard önerisi.
- [x] V120 ile ritüel alanı uyarısı ve F4 seçeneği.
- [ ] Farklı çözünürlüklerde ve oyuncularla uyarıların okunabilirliğini değerlendir.

## [V121–V123 yerel tedarik](V121-V123.md)
- [x] V121 ile stok açığına bağlı fiyat teklifi.
- [x] V122 ile tezgâh veya yerel sakin üzerinden ticaret denetimi.
- [x] V123 ile kasa, depo ve oyuncu bakiyesinin kayıtla korunması.
- [ ] Uzun oyunlarda satış ve bağış tercihlerini değerlendir.

## [V124–V126 tedarik karşılaştırması](V124-V126.md)
- [x] V124 ile dokuz yerleşimde ihtiyaç ve ödeme sıralaması.
- [x] V125 ile sayfalama ve teklife geçiş.
- [x] V126 ile çanta, izin ve kasa filtresi.

## Sürekli hedefler
Grafik/anatomi kalitesi, PBR ve sanat kimliği, NPC davranış çeşitliliği, ana hikâye ve dünya canlılığı, erişilebilirlik, donanım testleri. Orijinal GDD'yi depoya alıp fark analizi yap. Bu yol haritası tamamlanma garantisi değil.
