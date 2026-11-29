from PIL import Image, ImageDraw, ImageFont
S=512
im=Image.new("RGB",(S,S),(8,13,24))
d=ImageDraw.Draw(im)
d.rounded_rectangle((28,28,484,484),radius=92,fill=(17,28,46),outline=(86,214,160),width=10)
d.rounded_rectangle((94,112,418,400),radius=26,fill=(9,17,31),outline=(51,78,106),width=8)
d.rectangle((126,152,386,178),fill=(86,214,160))
d.polygon([(220,220),(220,318),(312,269)],fill=(86,214,160))
try:
    font=ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",36)
except OSError:
    font=ImageFont.load_default()
label="QUICK LAUNCH"
bbox=d.textbbox((0,0),label,font=font)
d.text(((S-(bbox[2]-bbox[0]))/2,424),label,font=font,fill=(235,244,250))
im.save("sce_sys/icon0.png",format="PNG",optimize=True)
