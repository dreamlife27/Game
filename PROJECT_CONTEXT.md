# VERAXIS / Kara Duvar — Kalıcı proje bağlamı
Son doğrulanmış oynanabilir taban V96. V86 kaynak tabanı v86-native etiketiyle izlenir. GitHub ilk yüklemesinde ham RGB dokulardaki anahtar benzeri bayt dizileri temizlendi. Bu belge yeni sohbetlerde projeyi devralmak için kullanılır.

## Kimlik
Doğukan'ın özgün Türk şamanizmi + cyberpunk mitolojik aksiyon RPG'si. 2.5D/3B; omuz, yüksek açı ve birinci kişi kamera seçenekleri. Tek kıta/üç bölge hedefi, Kara Duvar, Omnis, Norm (Künbit), Veri Rahipleri, Çarklar, Dişliler, Buglar. Referanslar yalnızca tasarım kalitesi ve tür özelliği için: Dishonored, Cyberpunk 2077, Transistor, Hyper Light Drifter, SOMA, Hades, Signalis, Observer. Mevcut depo Godot değil; C++17 native özel motor.

## Gerçek altyapı
- src/main.cpp giriş, src/game.hpp oynanış/kayıt/etkileşim, src/scene.hpp geometri, src/renderer.hpp işlem hattı, src/actors.hpp karakter; shaders/ GLSL; data/ çalışma zamanı varlıkları; SanatKaynaklari/ Blender, malzeme, mocap kaynakları; tools/ üretim ve test yardımcıları.
- V58: Kül ve Kayıt demosu, oba baskını, başlangıç rehberi. V59 Vapora pazarı ve ticaret. V60–66 Kayıp İsimler, politik paktlar, efekt ve performans. V67–72 görsel geometri, 63 PBR katmanı, 100 oyun kemiği/LOD ve yön dönüş düzeltmeleri.
- V74: fiziksel sınırlar, risk, harç, ambargo, kargo, bakım yolu. V75: 108 ayrı NPC geçmişi, kişisel görev ve ilişki sonuçları (dört ortak mekanik şablon).
- V76: stok/baskı, gerçek kervan, teslim, yara ve tedavi. V77: görüş, ses, şüphe, yerel aranma ve düşman devamlılığı.
- V78–84: söylenti, dokuz yerleşim krizi, sözleşme, implant kalibrasyon, üç güç yolu, 10 ritüel ekipmanı, ritim ve müttefik. Ayrıntı V78-V84.md.
- V85: Böri, Kır At, Gök Kartal, Eşikteki Yankı paktları, sadakat/bedel, 0–100 rezonans, dört yozlaşma seviyesi.
- V86: Vardün Ulu Kök yanında geçit, 2 Yankı ve 20 sadakat koşulu, iki iz, 125/95 canlık iki muhafız, karar sunağı, fiziksel dönüş. Outnodes özgür bırakma veya Techmenders arşivleme. src/realm86* ve src/checks86.hpp. V86.md ayrıntıları.
- V86 gerçek test: Linux x86-64, Mesa llvmpipe; V86 ve V59,66,72,74,75,76,77,84,85 regresyonları geçti. Arşiv tercihi ve ölüm dönüşü ayrı otomatik senaryoda denenmedi. Fiziksel GPU FPS ölçülmedi.
- V87: İki karardan sonra orta platformda isteğe bağlı Ayboynuz. src/boss87.hpp ve src/realm86* savaş ve çizim kodunu içerir. V87.md ile src/checks87.hpp kapsamı açıklar. V86 ilerleme değeri 4 korunur, zafer 5 olarak ayrı V87 yuvasına yazılır.
- V87 doğrulaması: Linux x86-64 Mesa llvmpipe ile V87 ve 10 regresyon geçti. Arşivleme, yenilgi, içeride kayıt, eski yuva, üç yol, davul ve ödül tekrarına karşı kontroller V87.md içinde.
- V88–V90 birleşik sürüm. src/convergence90.hpp kalibrasyon ve kervan ilişkilerini, src/hybrid90.hpp hedef bazlı bitirişleri yönetir. V90 ayrı kayıt yuvası ve mevcut CRC yerleşimini kullanır. Ayrıntılar V88-V90.md ve src/checks90.hpp içinde.
- V91–V93 birleşik sürüm. F7 bölgesel yardım, yerinde bağış ve kaynakta yeniden yönlendirme src/relief93.hpp ile src/world76.hpp içinde. V93 ayrı kayıt yuvası kullanır. V91-V93.md ve src/checks93.hpp ayrıntıları içerir.
- V94–V96 birleşik sürüm. src/slots94.hpp kayıt sürümlerinin ortak listesidir. Yeni sürüm eklerken Hub taraması ve eski kayıt geçişini birlikte doğrula. V96 ayrı kayıt yuvası kullanır. Kamera hareketi ve düşük parlama profil tercihleridir. V94-V96.md ve src/checks96.hpp kapsamı açıklar.
- V97 görsel/ses/cila sürümü (kayıt şeması değişmedi, V96 yuvası korunur). `realm86_geo.hpp` giriş ofseti, `realm86_draw.hpp` muhafız/Ayboynuz kontrastı, portal kamera koruması ve aktif `Yankı Bağı` halkası; `shaders/bloom.frag` 5-tap Karis average soft-knee; `hybrid90.hpp`/`game.hpp` hibrit kombo ve faz geçiş geri bildirimi; `sound.hpp` bağımsız SFX/Müzik/Ortam kazançları ve `-1 dBTP` `softLimit()`. Doğrulama `src/checks97.hpp` (`--test-97` / `--capture-97`) ve `V97.md`.
- V98 ses arayüzü ve erişilebilirlik sürümü (oyun kayıt şeması değişmedi). `hub.hpp`/`hub_ui.hpp` ile Ayarlar ekranına `Efekt sesi / Müzik sesi / Ortam kanalı` eklendi (`AudioPref` eklentisi eski 44-baytlık `profil47lore.cfg` ile uyumlu). `sound.hpp`/`main.cpp` duraklatma kısma (`Audio::setPaused`), `realm86_draw.hpp` `Ayboynuz` çemberlerinde 4 yönlü renk körü dostu çentikler. Doğrulama `src/checks98.hpp` (`--test-98` / `--capture-98`) ve `V98.md`.
- Yeni seslendirme/AAA modelleri veya tam açık dünya streaming yok. Şehir geçidi bir yürünebilir koridor/ayrı sahne. Sanat ve ruh düşmanları prosedürel prototip; NPC'ler serbest üretken AI değil. Yaratıcı hedefler ile uygulanmış özellikler birbirine karıştırılmamalı.

## Sonraki oturum
Önce mevcut HEAD ve dosyaları doğrula; README.md ile BASLA.md'yi aç; V98.md, V97.md, V94-V96.md, V91-V93.md, V88-V90.md, V87.md, V86.md, V85.md, V78-V84.md ile ilgili kaynakları incele. V98 sonrası için ROADMAP.md sürekli hedeflerini ve güncel kullanıcı önceliğini kontrol et. GDD.md tasarım özeti ve hedefler; orijinal GDD geldiğinde karşılaştır. Gerçek test ve commit ile bitir.
