import json,subprocess,sys,os
from PIL import Image, ImageDraw, ImageFont, ImageChops
T='out/_tmp'; DPI=600; W,H=125,100
def lay(n):
    subprocess.run(['pdftoppm','-r',str(DPI),'-png','-singlefile','%s/b2j-%s.pdf'%(T,n),'/tmp/c_'+n],check=True)
    return Image.open('/tmp/c_%s.png'%n).convert('L')
L={n:lay(n) for n in ['bcu','fcu','silk','edge']}
bb=ImageChops.invert(L['edge']).getbbox()
mmpx=DPI/25.4; pad=int(1*mmpx)
crop=lambda im: im.crop((bb[0]-pad,bb[1]-pad,bb[2]+pad,bb[3]+pad))
L={k:crop(v) for k,v in L.items()}
A4=(int(210*mmpx),int(297*mmpx))
try: F=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',int(3.2*mmpx)); Fs=ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf',int(2.4*mmpx))
except: F=Fs=ImageFont.load_default()
def page(img,title,lines,mirror=False):
    p=Image.new('RGB',A4,'white'); d=ImageDraw.Draw(p)
    if mirror: img=img.transpose(Image.FLIP_LEFT_RIGHT)
    x0=int(20*mmpx); y0=int(30*mmpx); p.paste(img,(x0,y0))
    d.text((x0,int(10*mmpx)),title,fill='black',font=F)
    y=y0+img.size[1]+int(8*mmpx)
    # 50 mm scale bar
    d.rectangle((x0,y,x0+int(50*mmpx),y+int(2*mmpx)),fill='black')
    for i in range(6): d.line((x0+int(i*10*mmpx),y-int(2*mmpx),x0+int(i*10*mmpx),y+int(2*mmpx)),fill='black',width=4)
    d.text((x0+int(52*mmpx),y-int(1*mmpx)),'50 mm  (check with ruler: must be exactly 50 mm)',fill='black',font=Fs)
    y+=int(7*mmpx)
    for t in lines: d.text((x0,y),t,fill='black',font=Fs); y+=int(4*mmpx)
    return p
def mask(im): return im.point(lambda v:255 if v<128 else 0)
# 1. toner copper (bottom) - black copper, outline
cu=Image.new('RGB',L['bcu'].size,'white'); cu.paste((0,0,0),mask=mask(L['bcu'])); cu.paste((0,0,0),mask=mask(L['edge']))
p1=page(cu,'FelezJoo STM32+C6 v1.0 - BOTTOM COPPER - toner transfer (print at 100%, do not scale)',[
 'Board %dx%d mm, single sided. Print on glossy/toner paper with a LASER printer, Actual size / 100%%.'%(W,H),
 'Use this page as-is (NOT mirrored): the copper text looks mirrored on paper - that is correct.',
 'Place toner side on the copper, iron, soak, peel, etch. Small white dots = drill centres.'])
# 2. placement / drilling guide (component side view)
pl=Image.new('RGB',L['silk'].size,'white')
pl.paste((255,200,160),mask=mask(L['bcu'])); pl.paste((0,0,150),mask=mask(L['silk'])); pl.paste((0,150,0),mask=mask(L['fcu'])); pl.paste((0,0,0),mask=mask(L['edge']))
J=json.load(open('%s/jumpers.json'%T)); d=ImageDraw.Draw(pl)
ox,oy=bb[0]-pad,bb[1]-pad
lines=['Component side view. Orange = copper underneath, blue = parts, GREEN = insulated jumper wires:']
for i,(net,names,pts) in enumerate(J):
    nm=[];[nm.append(n) for n in names if n not in nm]
    x,y=pts[0]; px=x*mmpx-ox+mmpx*1.5; py=y*mmpx-oy-mmpx*3
    d.text((px,py),'W%d'%(i+1),fill=(0,120,0),font=Fs)
    lines.append('  W%d  net %-6s : %s'%(i+1,net,'  <->  '.join(nm)))
lines.append('Jumpers: thin insulated wire soldered on the copper side between the listed pads.')
p2=page(pl,'FelezJoo STM32+C6 v1.0 - PARTS PLACEMENT, DRILLING and JUMPERS (top view)',lines)
# 3. silk (optional top toner transfer) mirrored
sk=Image.new('RGB',L['silk'].size,'white'); sk.paste((0,0,0),mask=mask(L['silk'])); sk.paste((0,0,0),mask=mask(L['edge']))
p3=page(sk,'OPTIONAL - component-side legend for toner transfer (already mirrored)',['Iron onto the component side after drilling, align the holes.'],mirror=True)
p1.save(sys.argv[1],'PDF',resolution=DPI,save_all=True,append_images=[p2,p3])
p1.save('out/copper_print.png',dpi=(DPI,DPI)); p2.resize((p2.size[0]//3,p2.size[1]//3)).save('out/placement_preview.png'); cu.resize((cu.size[0]//3,cu.size[1]//3)).save('out/copper_preview.png')
print('ok',cu.size, cu.size[0]/mmpx, cu.size[1]/mmpx)
