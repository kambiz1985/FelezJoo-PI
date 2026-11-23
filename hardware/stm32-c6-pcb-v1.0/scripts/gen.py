import pcbnew, sys, json
from pcbnew import FromMM as mm
V=lambda x,y: pcbnew.wxPoint(int(x),int(y))
FP='/usr/share/kicad/footprints/'
B=pcbnew.BOARD()
nets={}
def net(n):
    if n not in nets:
        ni=pcbnew.NETINFO_ITEM(B,n); B.Add(ni); nets[n]=ni
    return nets[n]
def lib(path):
    l,n=path.split(':'); return pcbnew.FootprintLoad(FP+l+'.pretty',n)
def setpad(p,shape,sx,sy,drill):
    p.SetShape(shape); p.SetSize(pcbnew.wxSize(mm(sx),mm(sy))); p.SetDrillSize(pcbnew.wxSize(mm(drill),mm(drill)))
def place(ref,path,val,x,y,rot,pn,padsz=None):
    f=lib(path) if isinstance(path,str) else path
    f.SetReference(ref); f.SetValue(val)
    B.Add(f); f.SetPosition(V(mm(x),mm(y))); f.SetOrientationDegrees(rot)
    for p in f.Pads():
        num=p.GetNumber()
        if padsz:
            s=padsz; d=p.GetDrillSize().x/1e6
            if p.GetShape()==pcbnew.PAD_SHAPE_RECT: shape=pcbnew.PAD_SHAPE_RECT
            elif s[0]!=s[1]: shape=pcbnew.PAD_SHAPE_OVAL
            else: shape=pcbnew.PAD_SHAPE_CIRCLE
            if p.GetShape()==pcbnew.PAD_SHAPE_RECT and s[0]==s[1]: shape=pcbnew.PAD_SHAPE_RECT
            p.SetShape(shape); p.SetSize(pcbnew.wxSize(mm(s[0]),mm(s[1])))
        if num in pn and pn[num]: p.SetNet(net(pn[num]))
    f.Reference().SetTextSize(pcbnew.wxSize(mm(1.0),mm(1.0))); f.Reference().SetTextThickness(mm(0.15))
    f.Value().SetVisible(False)
    return f
def module(ref,val,rows,pitch=2.54,pad=1.8,drill=1.0,outline=None):
    """rows: list of (y_offset, [netnames...], [labels...]) pins along +x"""
    f=pcbnew.FOOTPRINT(B); f.SetFPID(pcbnew.LIB_ID('FelezJoo',ref))
    k=1
    for (yo,ns,labels) in rows:
        for i,(n,lb) in enumerate(zip(ns,labels)):
            p=pcbnew.PAD(f); p.SetAttribute(pcbnew.PAD_ATTRIB_PTH); p.SetLayerSet(pcbnew.PAD.PTHMask())
            setpad(p,pcbnew.PAD_SHAPE_CIRCLE,pad,pad,drill); p.SetNumber(str(k)); k+=1
            p.SetPos0(V(mm(i*pitch),mm(yo))); p.SetPosition(V(mm(i*pitch),mm(yo)))
            if n: p.SetNet(net(n))
            f.Add(p)
            t=pcbnew.FP_TEXT(f); t.SetText(lb); t.SetLayer(pcbnew.F_SilkS)
            t.SetTextSize(pcbnew.wxSize(mm(0.8),mm(0.8))); t.SetTextThickness(mm(0.12))
            dy=-1.9 if yo==min(r[0] for r in rows) else 1.9
            t.SetPos0(V(mm(i*pitch),mm(yo+dy))); t.SetTextAngle(900 if len(lb)>2 else 0); f.Add(t)
    if outline:
        x0,y0,x1,y1=outline
        for a,b in [((x0,y0),(x1,y0)),((x1,y0),(x1,y1)),((x1,y1),(x0,y1)),((x0,y1),(x0,y0))]:
            s=pcbnew.FP_SHAPE(f); s.SetShape(pcbnew.SHAPE_T_SEGMENT); s.SetLayer(pcbnew.F_SilkS); s.SetWidth(mm(0.2))
            s.SetStart0(V(mm(a[0]),mm(a[1]))); s.SetEnd0(V(mm(b[0]),mm(b[1]))); f.Add(s)
    f.SetReference(ref); f.SetValue(val)
    return f
def wirepads(ref,val,pts):
    f=pcbnew.FOOTPRINT(B); f.SetFPID(pcbnew.LIB_ID('FelezJoo',ref))
    for k,(dx,dy,n,lb) in enumerate(pts):
        p=pcbnew.PAD(f); p.SetAttribute(pcbnew.PAD_ATTRIB_PTH); p.SetLayerSet(pcbnew.PAD.PTHMask())
        setpad(p,pcbnew.PAD_SHAPE_CIRCLE,3.5,3.5,1.3); p.SetNumber(str(k+1))
        p.SetPos0(V(mm(dx),mm(dy))); p.SetPosition(V(mm(dx),mm(dy))); p.SetNet(net(n)); f.Add(p)
        t=pcbnew.FP_TEXT(f); t.SetText(lb); t.SetLayer(pcbnew.F_SilkS); t.SetTextSize(pcbnew.wxSize(mm(1.1),mm(1.1))); t.SetTextThickness(mm(0.18))
        t.SetPos0(V(mm(dx),mm(dy+3.0))); f.Add(t)
    f.SetReference(ref); f.SetValue(val); return f

R2W='Resistor_THT:R_Axial_DIN0617_L17.0mm_D6.0mm_P25.40mm_Horizontal'
R='Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P10.16mm_Horizontal'
C='Capacitor_THT:C_Disc_D5.0mm_W2.5mm_P5.00mm'
TO220='Package_TO_SOT_THT:TO-220-3_Vertical'
TO92='Package_TO_SOT_THT:TO-92_Inline_Wide'
D35='Diode_THT:D_DO-35_SOD27_P7.62mm_Horizontal'
D41='Diode_THT:D_DO-41_SOD81_P10.16mm_Horizontal'
P2=(2.2,2.2); P2b=(2.4,2.4); PT=(1.9,2.8); P92=(1.8,2.4)
L=json.load(open(sys.argv[1]))   # placement table

def P(ref,*a,**k):
    x,y,r=L[ref]; return place(ref,a[0],a[1],x,y,r,a[2],**k)

# ---- TX / coil ----
x,y,r=L['J1']; f=wirepads('J1','COIL/SHIELD',[(0,0,'VCC12','COIL+'),(13,0,'GND','SHLD'),(26,0,'DRAIN','COIL-')]); B.Add(f); f.SetPosition(V(mm(x),mm(y)))
P('R12',R2W,'390R 2W damp',{'1':'VCC12','2':'DRAIN'},padsz=(2.6,2.6))
P('R11',R2W,'390R 2W',{'1':'XC','2':'DRAIN'},padsz=(2.6,2.6))
P('Q2',TO220,'IRF840',{'1':'G2','2':'DRAIN','3':'GND'},padsz=PT)
P('R6',R,'10R',{'1':'NG','2':'G2'},padsz=P2)
P('R5',R,'2K2',{'1':'VCC12','2':'NG'},padsz=P2)
P('Q1',TO92,'BS170',{'1':'NG','2':'TXG','3':'GND'},padsz=P92)
P('R4',R,'4K7',{'1':'3V3S','2':'TXG'},padsz=P2)
P('C15','Capacitor_THT:CP_Radial_D18.0mm_P7.50mm','4700uF 25V',{'1':'VCC12','2':'GND'},padsz=(3.0,3.0))
P('C16','Capacitor_THT:CP_Radial_D18.0mm_P7.50mm','4700uF 25V',{'1':'VCC12','2':'GND'},padsz=(3.0,3.0))
# ---- power ----
x,y,r=L['J2']; f=wirepads('J2','BATTERY 18-24V',[(0,0,'BAT+','BAT+'),(0,8,'GND','BAT-')]); B.Add(f); f.SetPosition(V(mm(x),mm(y)))
P('D1',D41,'1N5819',{'1':'VCC18','2':'BAT+'},padsz=P2b)
P('C47','Capacitor_THT:CP_Radial_D16.0mm_P7.50mm','2200uF 35V',{'1':'VCC18','2':'GND'},padsz=(3.0,3.0))
P('U2',TO220,'L7812',{'1':'VCC18','2':'GND','3':'VCC12'},padsz=PT)
P('C48','Capacitor_THT:CP_Radial_D10.0mm_P5.00mm','1000uF 25V',{'1':'VCC12','2':'GND'},padsz=P2b)
P('U3',TO220,'L7805',{'1':'VCC12','2':'GND','3':'VCC5'},padsz=PT)
P('C45','Capacitor_THT:CP_Radial_D10.0mm_P5.00mm','1000uF 16V',{'1':'VCC5','2':'GND'},padsz=P2b)
P('C8',C,'100nF',{'1':'VCC12','2':'GND'},padsz=P2)
P('C9',C,'100nF',{'1':'VCC5','2':'GND'},padsz=P2)
# ---- front end ----
P('D3',D35,'1N4148',{'1':'VCC12','2':'XC'},padsz=P2)
P('D4',D35,'1N4148',{'1':'XC','2':'VCC12'},padsz=P2)
P('R10',R,'100R',{'1':'XC','2':'N1'},padsz=P2)
P('C11','Capacitor_THT:CP_Radial_D5.0mm_P2.50mm','2u2 50V',{'1':'N1','2':'INV'},padsz=(1.7,2.2))
P('U4','Package_DIP:DIP-8_W7.62mm','LF357N',{'2':'INV','3':'NI','4':'GND','6':'OUT','7':'VP'},padsz=(2.0,2.0))
P('R9',R,'1M',{'1':'INV','2':'OUT'},padsz=P2)
P('C10',C,'4p7',{'1':'INV','2':'OUT'},padsz=P2)
P('R14',R,'4K7',{'1':'VCC12','2':'NI'},padsz=P2)
P('R13',R,'18K',{'1':'NI','2':'GND'},padsz=P2)
P('C12','Capacitor_THT:CP_Radial_D6.3mm_P2.50mm','100uF 16V',{'1':'VCC12','2':'NI'},padsz=(1.7,2.2))
P('R15',R,'10R',{'1':'VCC12','2':'VP'},padsz=P2)
P('C13','Capacitor_THT:CP_Radial_D6.3mm_P2.50mm','100uF 16V',{'1':'VP','2':'GND'},padsz=(1.7,2.2))
P('C14',C,'100nF',{'1':'VP','2':'GND'},padsz=P2)
P('C26',C,'100nF',{'1':'VCC12','2':'GND'},padsz=P2)
P('R8',R,'2K2',{'1':'OUT','2':'SIG'},padsz=P2)
P('R7',R,'1K',{'1':'SIG','2':'GND'},padsz=P2)
P('D5',D35,'BAT85',{'1':'3V3S','2':'SIG'},padsz=P2)
P('D6',D35,'BAT85',{'1':'SIG','2':'GND'},padsz=P2)
# ---- battery sense ----
P('R19',R,'22K',{'1':'VCC18','2':'VBS'},padsz=P2)
P('R20',R,'2K7',{'1':'VBS','2':'GND'},padsz=P2)
P('C18',C,'100nF',{'1':'VBS','2':'GND'},padsz=P2)
# ---- audio ----
P('R16',R,'47R',{'1':'VCC12','2':'NA'},padsz=P2)
P('C17','Capacitor_THT:CP_Radial_D8.0mm_P3.50mm','470uF 16V',{'1':'NA','2':'GND'},padsz=P2)
P('R17',R,'1K',{'1':'NA','2':'COL'},padsz=P2)
P('Q3',TO92,'BC337',{'1':'COL','2':'BASE','3':'GND'},padsz=P92)
P('R18',R,'1K',{'1':'AUD','2':'BASE'},padsz=P2)
x,y,r=L['J3']; f=wirepads('J3','SPEAKER',[(0,0,'NA','SPK+'),(0,7,'COL','SPK-')]); B.Add(f); f.SetPosition(V(mm(x),mm(y)))
# ---- STM32 Black Pill (USB to the left) ----
# WeAct BlackPill v2/v3, chip up, USB to the left (verified vs WeAct pinout diagram)
topl=['5V','G','3V3','B10','B2','B1','B0','A7','A6','A5','A4','A3','A2','A1','A0','R','C15','C14','C13','VB']
top =['VCC5','GND','3V3S','','','','','','TXG','','SIG','VBS','','AUD','','','','','','']
botl=['B12','B13','B14','B15','A8','A9','A10','A11','A12','A15','B3','B4','B5','B6','B7','B8','B9','5V','G','3V3']
bot =['DOWN','RIGHT','UP','LEFT','OK','UTX','URX','','','','','EXP4','EXP5','EXP6','EXP7','EXP8','TP0','5VB','GNDB','3V3B']
x,y,r=L['U1']; f=module('U1','STM32F411 BlackPill',[(0,top,topl),(15.24,bot,botl)],outline=(-4.5,-2.8,51.5,18.0))
B.Add(f); f.SetPosition(V(mm(x),mm(y)))
# ---- ESP32-C6-LCD-1.47 (LCD up, USB to the right) ----
ct=['','UTX','URX','','','','','','']; ctl=['9','18','19','20','23','12','13','RX','TX']
cb=['','','SDA','SCL','IMUINT','OLRES','3V3C','GND','VCC5']; cbl=['5','4','3','2','1','0','3V3','G','5V']
x,y,r=L['U5']; f=module('U5','ESP32-C6-LCD-1.47',[(0,ct,ctl),(17.78,cb,cbl)],outline=(-3.5,-1.3,32.9,19.0))
B.Add(f); f.SetPosition(V(mm(x),mm(y)))
P('C19',C,'100nF',{'1':'3V3S','2':'GND'},padsz=P2)
# ---- headers ----
H='Connector_PinHeader_2.54mm:PinHeader_1x%02d_P2.54mm_Vertical'
P('J4',H%6,'KEYS DOWN RIGHT UP LEFT OK GND',{'1':'DOWN','2':'RIGHT','3':'UP','4':'LEFT','5':'OK','6':'GND'},padsz=(1.9,1.9))
P('J7',H%9,'EXP B4 B5 B6 B7 B8 B9(scope) 5V GND 3V3',{'1':'EXP4','2':'EXP5','3':'EXP6','4':'EXP7','5':'EXP8','6':'TP0','7':'5VB','8':'GNDB','9':'3V3B'},padsz=(1.9,1.9))
P('J5',H%7,'IMU+OLED SDA SCL INT RES 3V3 GND 5V',{'1':'SDA','2':'SCL','3':'IMUINT','4':'OLRES','5':'3V3C','6':'GND','7':'VCC5'},padsz=(1.9,1.9))
for i,(hx,hy) in enumerate(L['_holes']):
    h=lib('MountingHole:MountingHole_3.2mm_M3'); h.SetReference('H%d'%(i+1)); B.Add(h); h.SetPosition(V(mm(hx),mm(hy)))
W,Hh=L['_size']
for a,b in [((0,0),(W,0)),((W,0),(W,Hh)),((W,Hh),(0,Hh)),((0,Hh),(0,0))]:
    s=pcbnew.PCB_SHAPE(B); s.SetShape(pcbnew.SHAPE_T_SEGMENT); s.SetLayer(pcbnew.Edge_Cuts); s.SetWidth(mm(0.15))
    s.SetStart(V(mm(a[0]),mm(a[1]))); s.SetEnd(V(mm(b[0]),mm(b[1]))); B.Add(s)
for txt,(tx,ty),lay,sz in L['_texts']:
    t=pcbnew.PCB_TEXT(B); t.SetText(txt); t.SetLayer(pcbnew.B_Cu if lay=='B' else pcbnew.F_SilkS)
    t.SetTextSize(pcbnew.wxSize(mm(sz),mm(sz))); t.SetTextThickness(mm(sz*0.18)); t.SetPosition(V(mm(tx),mm(ty)))
    if lay=='B': t.SetMirrored(True)
    B.Add(t)
# design rules / netclasses
ds=B.GetDesignSettings()
nc=ds.GetNetClasses().GetDefault(); nc.SetTrackWidth(mm(0.8)); nc.SetClearance(mm(0.5)); nc.SetViaDiameter(mm(2.0)); nc.SetViaDrill(mm(0.9))
for name,w,members in [('PWR',1.2,['VCC12','VCC5','VCC18','BAT+','GND','NA','COL']),('HI',1.8,['DRAIN'])]:
    c=pcbnew.NETCLASSPTR(name); c.SetTrackWidth(mm(w)); c.SetClearance(mm(0.6)); c.SetViaDiameter(mm(2.0)); c.SetViaDrill(mm(0.9))
    ds.GetNetClasses().Add(c)
    for m in members: net(m).SetNetClass(c)
B.BuildListOfNets()
pcbnew.SaveBoard(sys.argv[2],B)
print('nets',len(nets),'fps',len(B.GetFootprints()))
