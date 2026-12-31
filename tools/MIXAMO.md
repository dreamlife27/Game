# Mixamo Animasyon İçe Aktarma Rehberi (`tools/import_mixamo.py`)

Mixamo (`https://www.mixamo.com/`) Adobe ID oturumu gerektirdiği için animasyonlar bu uzaktan ortamdan otomatik indirilemez. Ancak kendi hesabınızla ücretsiz indirdiğiniz `.fbx` kliplerini **tek komutla** VERAXIS'in `Mocap36` boru hattına (`tools/mocap36.py`) uyumlu `30 Hz` `.bvh` formatına çevirebilirsiniz.

## 1. Mixamo İndirme Ayarları
1. [Mixamo](https://www.mixamo.com/) üzerinde bir animasyon seçin (örn. *Walk*, *Running*, *Crouched Walking*, *Idle*, *Sword Slash*).
2. Yürüme / koşma / gizlenme gibi döngüsel kliplerde **In Place** kutusunu işaretleyin.
3. **Download** ayarları:
   - **Format**: `FBX (.fbx)`
   - **Skin**: `Without Skin`
   - **Frames per Second**: `30`
   - **Keyframe Reduction**: `none`
4. Dosyaları `SanatKaynaklari/mixamo/` klasörüne bırakın (örn. `walk.fbx`).

## 2. Blender 4.0 ile Dönüştürme
```bash
blender --background --python tools/import_mixamo.py -- \
  --in SanatKaynaklari/mixamo/walk.fbx \
  --out SanatKaynaklari/Mocap36/mixamo_walk-30hz.bvh \
  --fps 30 \
  --report SanatKaynaklari/mixamo/walk-report.json
```
Script otomatik olarak:
- `mixamorig:` / `mixamorig<N>:` öneklerini temizler,
- `Neck` → `Neck1` eşlemesini yapar (`tools/mocap36.py` tarafından beklenen 17 eklem),
- Varsayılan olarak yatay `Hips` kök kaymasını sıfırlar (gerçek yer değiştirme istenirse `--keep-root-xz` ekleyin),
- `30 Hz` `.bvh` dışa aktarır ve tüm zorunlu eklemlerin mevcut olduğunu doğrular.

## 3. Oyuna Pişirme (Bake)
Yeni `.bvh` klibini [`tools/mocap36.py`](mocap36.py) içindeki `CLIPS` listesine ekleyip (kare aralığını ve `duty` oranını belirleyerek) çalıştırın:
```bash
python3 tools/mocap36.py
```
Bu işlem [`src/mocap36_data.hpp`](../src/mocap36_data.hpp) dosyasını yeniden üretir. Ardından `bash derle.sh` ve `--test-motion36` ile doğrulayın.

## 4. Hızlı Öz-Test (Harici FBX gerekmez)
```bash
blender --background --python tools/import_mixamo.py -- --selftest
```
Sentetik bir Mixamo iskeleti oluşturur, yeniden adlandırır, `.bvh` üretir ve tüm eklemleri doğrular.

> Not: Mixamo kliplerinin kullanım lisansı ve Adobe koşulları için indirdiğiniz sayfadaki güncel Mixamo şartlarını kontrol edin.
