# Mesh2Motion CC0 Animasyon Kaynağı

Bu klasördeki `30 Hz` `.bvh` klipleri [Mesh2Motion/mesh2motion-app](https://github.com/Mesh2Motion/mesh2motion-app) (`static/assets/human/animations/*.glb`) deposundan alınmış ve [`tools/import_mesh2motion.py`](../../tools/import_mesh2motion.py) ile Blender 4.0 üzerinden dönüştürülmüştür.

- **Lisans:** CC0 1.0 Universal (kaynak depodaki `LICENSE-CC0.MD` uyarınca sanat varlıkları, rigler ve animasyonlar CC0'dır).
- **Uyumluluk:** Tüm klipler [`tools/mocap36.py`](../../tools/mocap36.py) `parse()` doğrulamasından geçti (`required_joints_ok: true`, `mocap36_parse_ok: true`, `mocap36_scale ≈ 1.024`).

| Dosya | Kare (`30 Hz`) | Süre | Kullanım alanı |
| --- | ---: | ---: | --- |
| `m2m_walk-30hz.bvh` | 40 | 1.33 s | Yürüme döngüsü |
| `m2m_idle-subtle-30hz.bvh` | 62 | 2.07 s | Doğal bekleme |
| `m2m_crouch-walk-30hz.bvh` | 60 | 2.00 s | Çömelerek gizli yürüyüş |
| `m2m_sword-regular-a-30hz.bvh` | 11 | 0.37 s | Kılıç saldırı vuruşu |
| `m2m_sword-block-30hz.bvh` | 30 | 1.00 s | Savunma / blok duruşu |
| `m2m_roll-30hz.bvh` | 45 | 1.50 s | Kaçınma yuvarlanması |
| `m2m_sword-regular-b-30hz.bvh` | 14 | 0.47 s | Kombo 2 geniş yatay savurma |
| `m2m_sword-regular-c-30hz.bvh` | 41 | 1.37 s | Kombo 3 bitiriş savurması |
| `m2m_hit-chest-30hz.bvh` | 10 | 0.33 s | Düşman göğüs darbesi / sendeleme |
| `m2m_two-handed-overhead-slam-30hz.bvh` | 44 | 1.47 s | Ağır saldırı / düşman baş üstü darbesi |

> Not: `tools/bake_m2m_actions.py` bu klasördeki 7 savaş/eylem klibini `src/m2m_actions_data.hpp` içine pişirmiştir (`Y`-up eksen düzeltmeli). Mevcut CMU `Mocap36` verisi korunmuştur.
