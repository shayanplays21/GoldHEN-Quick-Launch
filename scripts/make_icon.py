from PIL import Image, ImageDraw, ImageFont
S=512
im=Image.new("RGB",(S,S),(0,0,0))
d=ImageDraw.Draw(im)
try:
    font=ImageFont.truetype("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf",150)
except OSError:
    font=ImageFont.load_default()
label="GH"
bbox=d.textbbox((0,0),label,font=font)
d.text(((S-(bbox[2]-bbox[0]))/2,145),label,font=font,fill=(245,245,245))
d.rectangle((112,365,400,382),fill=(70,205,110))
im.save("sce_sys/icon0.png",format="PNG",optimize=True)
