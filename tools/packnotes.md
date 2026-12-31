Yüzey atlası ve portreler bu bölüm için özgün olarak üretildi. Ham RGB8 portre atlası 1536 × 1024 boyutunda ve 3 × 2 kareden oluşur. Ham RGB8 yüzey atlası 1254 × 1254 boyutunda ve 2 × 2 malzeme içerir. Dizilim sırasıyla arduvaz, yosunlu kaya, toprak ve bronzdur. Başlangıçta renklerden eğim haritası çıkarılır, mikro ayrıntılar temel malzemelerle birleştirilir.

## Sürüm 3

İki yeni özgün RGB8 atlası 1254 × 1254 piksel, her biri dört malzeme taşır. Kaynak doku çizimleri görsel üretim aracıyla bu proje için hazırlandı. Oyun açılırken tailor.hpp, her birinden kenar payını çıkarıp 618 × 618 çözünürlükte dört katman üretir. Renk ve eğim için ayrı dokular, her katman için bağımsız mip düzeyleri kullanılır. Renkten çıkarılan eğimler yaklaşık bir kabartma verir.

- mantle.rgb katmanlarında sırasıyla işlemeli pelerin, deri, kakmalı çelik ve dokuma kumaş bulunur.
- brush.rgb katmanlarında sırasıyla fırça izli ten, saç, kilim ve boyası dökülen ahşap bulunur.
- faces.rgb yalnızca arayüz çiziminde kullanılır. 3D yüzlerde ten kaplaması, köşe renkleri ve modelin kendisine ait geometri kullanılır. Bir fotoğrafın veya illüstrasyonun yüzü kafanın üstüne sarılmaz.

Zırh, kılıç, kumaş ve karakterler bu projeye özgüdür. Başka oyun dosyalarından çıkarılmış içerik yoktur.

## Sürüm 6

life.rgb bu sürüm için hazırlanmış 1254 × 1254 piksellik RGB8 simge atlasıdır. Dörde dört ızgarada ilk üç satır meslekler, son satır dört karakter dalı içindir. life_ui.hpp simgeyi seçer. ui.frag koyu zemini saydamlaştırıp kullanıcı arayüzünde gösterir.

## Sürüm 12

- **kam.rgb** bu proje için üretilmiş 1254 × 1254 RGB8 atlasıdır. Sol üstte kızıl yün, sağ üstte koyu kürk, sol altta dövülmüş bakır, sağ altta ağaç ve güneş boyalı ham deri bulunur. Dört malzeme 52–55 numaralarını kullanır. **tailor.hpp** bu bölümleri renk ve eğim dokusu dizilerinin 8–11 numaralı katmanlarına yükler. Her etkin katman 618 × 618 çözünürlüğündedir. Normal ve pürüzlülük tahminleri renkten çıkarılır.
- **skyline.rgb** 1672 × 941 piksel RGB8 ana menü resmi. Bu illüstrasyon ve kam atlası görsel üretim aracıyla VERAXIS için hazırlandı. Oyun içi üç boyutlu başlar, giysiler, davul ve ayna C++ geometri yordamlarıyla çizilir.

## Sürüm 13

Yeni iki 1254 × 1254 RGB8 atlası VERAXIS için görsel üretim aracıyla oluşturuldu. Her atlasın dört karesi soldan sağa ve üstten alta okunur. Kaynak dosyalardan kenar payı kesilerek elde edilen 618 × 618 doku katmanları eski katmanlardan bağımsız örneklenir. Sıra şöyledir.

- **tempera.rgb** 12 yağlıboya izi, 13 ahşap, 14 pirinç, 15 yün.
- **sokak.rgb** 16 keçe, 17 kaya, 18 taş yol, 19 kürk.

Bu numaralar GLSL doku dizisindeki katman indisleridir. Sahnedeki malzeme kimlikleri ayrı tutulur. Boya izleri modelin yüzeyine uygulanır. Normal eğimleri boyalı fırça izlerinin genişliğine göre 2 ve 6 piksel aralığından örneklenir. Renk ve eğim dizileri ayrı ayrı yirmi katman taşır.
