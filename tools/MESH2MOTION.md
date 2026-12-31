# Mesh2Motion CC0 Animasyon İçe Aktarma Rehberi (`tools/import_mesh2motion.py`)

[Mesh2Motion](https://github.com/Mesh2Motion/mesh2motion-app) kodu **MIT**, tüm animasyon/model/rig varlıkları **CC0** lisanslıdır (oturum açmadan indirilebilir).

## Doğrulanan Kemik Eşlemesi
`static/assets/human/animations/*.glb` dosyaları UE5/Mannequin benzeri kemik adları (`pelvis`, `spine_01..03`, `neck_01`, `head`, `clavicle_l/r`, `upperarm_l/r`, `lowerarm_l/r`, `hand_l/r`, `thigh_l/r`, `calf_l/r`, `foot_l/r`, `ball_l/r`) kullanır. [`tools/import_mesh2motion.py`](import_mesh2motion.py) bunları [`tools/mocap36.py`](mocap36.py) için gereken 17 `Mocap36` eklemine birebir eşler.

## `EXT_meshopt_compression` Notu
Mesh2Motion `.glb` dosyaları `EXT_meshopt_compression` ile sıkıştırılmıştır. Blender 4.0.2 doğrudan açamadığı için önce `@gltf-transform/cli` + `meshoptimizer` (veya `@gltf-transform/core`) ile sıkıştırma açılır; script `gltf-transform` aracını bulursa bunu otomatik yapar.

## Kullanım
```bash
blender --background --python tools/import_mesh2motion.py -- \
  --in SanatKaynaklari/mesh2motion/walk.glb \
  --out SanatKaynaklari/Mocap36/m2m_walk-30hz.bvh \
  --fps 30 \
  --report SanatKaynaklari/mesh2motion/walk-report.json
```

Öz-test (harici GLB gerekmez):
```bash
blender --background --python tools/import_mesh2motion.py -- --selftest
```

Dönüştürülen `.bvh` dosyalarını [`tools/mocap36.py`](mocap36.py) içindeki `CLIPS` listesine ekleyip `python3 tools/mocap36.py` ile [`src/mocap36_data.hpp`](../src/mocap36_data.hpp) içine pişirebilirsiniz.
