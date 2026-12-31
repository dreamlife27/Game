# VERAXIS — Kara Duvar (Native V96)

Türk şamanizmi ve cyberpunk dünyasını birleştiren özgün aksiyon RPG prototipi. Bu kaynak ağacı C++17, SDL2 ve OpenGL kullanan sürümdür; Godot projesi değildir.

## Zorin OS / Ubuntu, x86-64

```bash
sudo apt install build-essential libsdl2-2.0-0 libgl1 zlib1g-dev
bash derle.sh
bash baslat.sh --hafif
```

Derleme çıktısı Git'e dahil edilmez; çalışma zamanı verileri, shader'lar ve sanat kaynakları depoda tutulur.

## Test

```bash
bash baslat.sh --test-86 --hafif --sessiz
bash baslat.sh --test-96 --hafif --sessiz
bash baslat.sh --test-93 --hafif --sessiz
bash baslat.sh --test-90 --hafif --sessiz
bash baslat.sh --test-87 --hafif --sessiz
```

- [Başlangıç ve kontroller](BASLA.md)
- [V94–V96 kayıt seçimi ve görüntü konforu](V94-V96.md)
- [V91–V93 bölgesel yardım](V91-V93.md)
- [V88–V90 sibernetik kol, kervan ittifakları ve Yankı Bağı](V88-V90.md)
- [V87 Ayboynuz](V87.md)
- [V86 değişiklikleri](V86.md)
- [V85 ruh antlaşmaları](V85.md)
- [V78–V84 geliştirmeleri](V78-V84.md)
- Oyun içi test görselleri: `TestKayitlari/V86/`

V86, Kırık Hafıza ruh âlemi, fiziksel geçit, iki düşman, hikâye kararı ve önceki kayıtların uyumluluğunu ekler. Prototip; nihai AAA görsellik veya performans iddiası yoktur.
