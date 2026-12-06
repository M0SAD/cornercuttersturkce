from PIL import Image, ImageDraw, ImageFont
import math
RED=(227,10,23); DARK=(150,0,10); W=(255,255,255)
def star(d,cx,cy,R,r,rot=-90,fill=W):
    pts=[]
    for i in range(10):
        a=math.radians(rot+i*36); rr=R if i%2==0 else r
        pts.append((cx+rr*math.cos(a), cy+rr*math.sin(a)))
    d.polygon(pts,fill=fill)
def icon(S=1024):
    im=Image.new('RGBA',(S,S),(0,0,0,0)); d=ImageDraw.Draw(im)
    m=int(S*0.04); rad=int(S*0.2)
    d.rounded_rectangle([m,m,S-m,S-m],rad,fill=RED)
    # dama bandı (alt)
    band_top=int(S*0.70); n=8; cell=(S-2*m)/n
    mask=Image.new('L',(S,S),0); md=ImageDraw.Draw(mask); md.rounded_rectangle([m,m,S-m,S-m],rad,fill=255)
    chk=Image.new('RGBA',(S,S),(0,0,0,0)); cd=ImageDraw.Draw(chk)
    rows=2; ch=(S-m-band_top)/rows
    for r in range(rows):
        for c in range(n):
            col=W if (r+c)%2==0 else (25,25,25)
            cd.rectangle([m+c*cell, band_top+r*ch, m+(c+1)*cell, band_top+(r+1)*ch], fill=col)
    im.paste(chk,(0,0),Image.composite(chk.split()[3],Image.new('L',(S,S),0),mask))
    d=ImageDraw.Draw(im)
    # hilal ve yıldız
    cx,cy=S*0.42,S*0.37; R=S*0.24
    d.ellipse([cx-R,cy-R,cx+R,cy+R],fill=W)
    r2=R*0.8; ox=cx+R*0.25
    d.ellipse([ox-r2,cy-r2,ox+r2,cy+r2],fill=RED)
    star(d,S*0.70,cy,S*0.11,S*0.044,rot=180)
    return im
big=icon()
sizes=[256,128,64,48,32,24,16]
big.resize((256,256),Image.LANCZOS).save('kurulum/art/yama.ico',sizes=[(s,s) for s in sizes])
big.resize((256,256),Image.LANCZOS).save('kurulum/art/preview.png')
# sihirbaz yan görseli 164x314 ve başlık 150x57
S=4
side=Image.new('RGB',(164*S,314*S),RED); d=ImageDraw.Draw(side)
for y in range(314*S):  # dikey degrade
    t=y/(314*S); c=tuple(int(RED[i]*(1-t)+DARK[i]*t) for i in range(3)); d.line([(0,y),(164*S,y)],fill=c)
cx,cy,R=82*S,105*S,44*S
d.ellipse([cx-R,cy-R,cx+R,cy+R],fill=W); r2=R*0.8; ox=cx+R*0.25
# hilalin içi degrade rengiyle doldurulmalı: yaklaşık
t=cy/(314*S); bg=tuple(int(RED[i]*(1-t)+DARK[i]*t) for i in range(3))
d.ellipse([ox-r2,cy-r2,ox+r2,cy+r2],fill=bg)
star(d,cx+R*1.05,cy,20*S,8*S,rot=180)
n=8; cell=164*S/n
for r in range(2):
    for c in range(n):
        d.rectangle([c*cell,(250+r*12)*S,(c+1)*cell,(262+r*12)*S],fill=W if (r+c)%2==0 else (25,25,25))
try: f=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf',17*S); f2=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',12*S)
except: f=f2=ImageFont.load_default()
d.text((82*S,180*S),"TÜRKÇE",font=f,fill=W,anchor='mm'); d.text((82*S,202*S),"YAMA",font=f,fill=W,anchor='mm')
d.text((82*S,225*S),"Corner Cutters",font=f2,fill=(255,225,225),anchor='mm')
side.resize((164,314),Image.LANCZOS).save('kurulum/art/side.bmp')
hdr=Image.new('RGB',(150*S,57*S),W); d=ImageDraw.Draw(hdr)
ic=icon(256).resize((46*S,46*S),Image.LANCZOS); hdr.paste(ic,(100*S,5*S),ic)
hdr.resize((150,57),Image.LANCZOS).save('kurulum/art/header.bmp')
