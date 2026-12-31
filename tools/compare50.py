"""Convert real --capture-art50 PPM output into unaltered PNGs and labeled review contact sheet."""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFont
root=Path(__file__).resolve().parents[1]
out=root/'Goruntuler'/'V50'
out.mkdir(parents=True,exist_ok=True)
paths=sorted(root.glob('v50-*.ppm'))
assert len(paths)==10, 'Run the V50 capture test first'
w,h=640,360
sheet=Image.new('RGB',(w*2,(h+28)*5),(15,22,26))
draw=ImageDraw.Draw(sheet)
font_path=Path("/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf")
font=ImageFont.truetype(str(font_path),15) if font_path.exists() else ImageFont.load_default()
labels=['V49: yüz','V50: yüz','V49: pazar','V50: pazar / gündüz','V50: pazar / gece','V50: pazar / yağmur','V50: yüksek açı','V50: Primus','V50: Kuzey Obası','V50: oyun arayüzü']
for i,p in enumerate(paths):
    im=Image.open(p).convert('RGB');im.save(out/(p.stem+'.png'))
    im.thumbnail((w,h),Image.Resampling.LANCZOS)
    x=i%2*w;y=i//2*(h+28)
    sheet.paste(im,(x,y));draw.text((x+8,y+h+5),labels[i],fill='white',font=font)
sheet.save(out/'karsilastirma.png')
