# VERAXIS — Kara Duvar (Native V126)

Türk şamanizmi ve cyberpunk dünyasını birleştiren özgün aksiyon RPG prototipi. Bu kaynak ağacı C++17, SDL2 ve OpenGL kullanan sürümdür; Godot projesi değildir.

## Zorin OS / Ubuntu, x86-64

ZIP arşivini tamamen çıkart. `baslat.sh` dosyasının bulunduğu klasörde terminal aç ve çalıştır.

```bash
bash baslat.sh
```

İlk açılışta oyun otomatik derlenir. İlk derleme birkaç dakika sürebilir. Sonraki açılışlarda kaynaklar ve derleme betiği değişmediyse oyun doğrudan başlar. `bash demo.sh` aynı denetimi kullanır. Başlatıcı yalnızca yerel dosyaları denetler. Yeni sürüm için güncel ZIP'i indir.

Eksik paket varsa aşağıdaki komutu bir kez çalıştırıp oyunu yeniden başlat.

```bash
sudo apt install build-essential libsdl2-2.0-0 libgl1 zlib1g-dev
```

Derleme günlüğü `build/derle.log` dosyasındadır. İstenirse `bash derle.sh` ile yeniden derleme zorlanabilir.

## Test

```bash
bash baslat.sh --test-111 --hafif --sessiz
bash baslat.sh --test-108 --hafif --sessiz
bash baslat.sh --test-105 --hafif --sessiz
bash baslat.sh --test-102 --hafif --sessiz
bash baslat.sh --test-86 --hafif --sessiz
bash baslat.sh --test-96 --hafif --sessiz
bash baslat.sh --test-93 --hafif --sessiz
bash baslat.sh --test-90 --hafif --sessiz
bash baslat.sh --test-87 --hafif --sessiz
```

- [Başlangıç ve kontroller](BASLA.md)
- [V124–V126 tedarik karşılaştırması](V124-V126.md) — `bash baslat.sh --test-126 --hafif --sessiz`
- [V121–V123 yerel tedarik](V121-V123.md) — `bash baslat.sh --test-123 --hafif --sessiz`
- [V118–V120 saldırı uyarıları](V118-V120.md) — `bash baslat.sh --test-120 --hafif --sessiz`
- [V115–V117 kısa alıştırmalar](V115-V117.md) — `bash baslat.sh --test-117 --hafif --sessiz`
- [V112–V114 yarı hız ve savuşturma zamanlaması](V112-V114.md) — `bash baslat.sh --test-114 --hafif --sessiz`
- [V109–V111 rehberli yakın dövüş talimi](V109-V111.md)
- [V106–V108 hedefli karşı saldırı](V106-V108.md)
- [V103–V105 komut ve isabet takibi](V103-V105.md)
- [V102 kombo ve düşman tepkileri](V102.md) · [V101 savaş animasyonları](V101.md)
- [V100 grafik optimizasyonu](V100.md) · [V99 performans](V99.md) · [V98 ses seçenekleri](V98.md) · [V97](V97.md)
- [V94–V96 kayıt seçimi ve görüntü konforu](V94-V96.md)
- [V91–V93 bölgesel yardım](V91-V93.md)
- [V88–V90 sibernetik kol, kervan ittifakları ve Yankı Bağı](V88-V90.md)
- [V87 Ayboynuz](V87.md)
- [V86 değişiklikleri](V86.md)
- [V85 ruh antlaşmaları](V85.md)
- [V78–V84 geliştirmeleri](V78-V84.md)
- Oyun içi test görselleri: `TestKayitlari/V86/`

V86, Kırık Hafıza ruh âlemi, fiziksel geçit, iki düşman, hikâye kararı ve önceki kayıtların uyumluluğunu ekler. Prototip; nihai AAA görsellik veya performans iddiası yoktur.
