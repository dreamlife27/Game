# VERAXIS geliştirme protokolü

## Başlangıç
- Önce README.md, PROJECT_CONTEXT.md, GDD.md, ROADMAP.md ve CHANGELOG.md dosyalarını oku. İlgili sürüm belgelerini ve gerçek kodu da incele.
- Bu depo native C++17 / SDL2 / OpenGL projesidir; ayrı Godot depolarıyla karıştırma.
- Git durumunu, son commit'i ve mevcut testleri incele. Kullanıcının değişikliklerini geri alma, eski kayıtları silme veya force push yapma.

## Uygulama
- Kullanıcı yeni geliştirme istediğinde planla, gerçek kod ve veri değişikliği yap, mümkünse çalıştır ve test et. Sadece tasarım önerisine "tamamlandı" deme.
- Yaşayan dünya mekaniklerini gerçek stok, kasa, NPC rutini, siyasi durum ve kayıt verisine bağla. Fiziksel şehir yollarını koru; ritüel/boyutsal geçişler ayrı kurallardır.
- Kam davulu ve diğer ritüel araçları, üç güç yolu, ruh antlaşmaları ve rezonansla tutarlı olsun. Farklı oyun tarzlarına anlamlı avantaj ve karşılık ver.
- Performans: tek geliştirici/ölçeklenebilir hedef; LOD, GPU skinning, malzeme katmanları ve ayar seçeneklerini koru. Özgün sanat, canlı ama okunaklı renkler, gerçek anatomik oranlar, doğal hareket. Referans oyunların özgün varlıklarını kopyalama.
- Kullanıcı GDD'nin asıl dosyasını sunarsa onu oku; GDD.md şu an geçmiş bağlamdan çıkarılmış tasarım özeti, orijinal GDD değildir.
- Yeni kayıt alanları için eski CRC/yerleşim ve göç testlerini koru. Yeni save dosyası kullan; eski dosya üzerine yazma.

## Test ve Git
- Linux: bash derle.sh; bash baslat.sh --test-86 --hafif --sessiz. Başsız ortamda SDL_VIDEODRIVER=offscreen LIBGL_ALWAYS_SOFTWARE=1 kullanılabilir.
- Yeni sürüm için gerçek mekanik, negatif durum, kayıt yükleme ve regresyon testleri yaz. Yazılım OpenGL testi gerçek GPU FPS ölçümü değildir.
- Yeni sürüm belgesi, CHANGELOG.md ve PROJECT_CONTEXT.md gerçek durumunu güncelle; ROADMAP.md'de tamamlanan ve planlanan işleri ayır.
- Kullanıcı GitHub'a doğrudan push iş akışını istemiştir. Güncel repo ve yetkiyi doğrula, anlamlı commit kullan, remote ilerlemesini kontrol et, çakışma varsa dur. Force push yasak. Testleri ve bilinen açıkları dürüstçe raporla.
- Komutlar, kullanıcıya ait gizli veriler, şifreler/tokenlar ve derleme çıktıları Git'e eklenmez.
