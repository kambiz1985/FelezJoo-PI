import pcbnew,os,sys,math,collections,subprocess,json
from pcbnew import FromMM as mm
src=sys.argv[1]; out=sys.argv[2]; os.makedirs(out,exist_ok=True)
b=pcbnew.LoadBoard(src)
# ---- gerbers + drill
g=os.path.join(out,'gerber'); os.makedirs(g,exist_ok=True)
pc=pcbnew.PLOT_CONTROLLER(b); po=pc.GetPlotOptions()
po.SetOutputDirectory(g); po.SetPlotFrameRef(False); po.SetUseGerberProtelExtensions(False); po.SetSubtractMaskFromSilk(False)
for l,n in [(pcbnew.B_Cu,'B_Cu'),(pcbnew.F_Cu,'F_Cu_JUMPERS'),(pcbnew.F_SilkS,'F_Silk'),(pcbnew.Edge_Cuts,'Edge_Cuts')]:
    pc.SetLayer(l); pc.OpenPlotfile(n,pcbnew.PLOT_FORMAT_GERBER,n); pc.PlotLayer()
pc.ClosePlot()
d=pcbnew.EXCELLON_WRITER(b); d.SetOptions(False,False,pcbnew.wxPoint(0,0),False); d.SetFormat(True); d.CreateDrillandMapFilesSet(g,True,False)
# ---- PDF layers (for print composition)
t=os.path.join(out,'_tmp'); os.makedirs(t,exist_ok=True)
po.SetOutputDirectory(t); po.SetAutoScale(False); po.SetScale(1); po.SetMirror(False)
po.SetDrillMarksType(pcbnew.PCB_PLOT_PARAMS.SMALL_DRILL_SHAPE); po.SetPlotValue(True); po.SetPlotReference(True)
for l,n in [(pcbnew.B_Cu,'bcu'),(pcbnew.F_Cu,'fcu'),(pcbnew.F_SilkS,'silk'),(pcbnew.Edge_Cuts,'edge')]:
    pc.SetLayer(l); pc.OpenPlotfile(n,pcbnew.PLOT_FORMAT_PDF,n); pc.PlotLayer()
pc.ClosePlot()
# ---- jumpers
pads=[(f.GetReference()+'.'+p.GetNumber(),p) for f in b.GetFootprints() for p in f.Pads()]
ft=[x for x in b.GetTracks() if x.GetClass()!='PCB_VIA' and x.GetLayer()==pcbnew.F_Cu]
vias=[x for x in b.GetTracks() if x.GetClass()=='PCB_VIA']
key=lambda p:(round(p[0]/1e4),round(p[1]/1e4))
par={}
def fd(a):
    par.setdefault(a,a)
    while par[a]!=a: a=par[a]
    return a
cnt=collections.Counter()
for s in ft:
    a,c=key(s.GetStart()),key(s.GetEnd()); par[fd(a)]=fd(c); cnt[a]+=1; cnt[c]+=1
grp=collections.defaultdict(list)
for k in list(par): grp[fd(k)].append(k)
def name(k):
    x,y=k[0]*1e4,k[1]*1e4
    for n,p in pads:
        if math.hypot(p.GetPosition()[0]-x,p.GetPosition()[1]-y)<mm(1.0): return n
    return 'VIA@(%.1f,%.1f)'%(x/1e6,y/1e6)
J=[]
for r,ks in grp.items():
    ends=[k for k in ks if cnt[k]==1 or not name(k).startswith('VIA@') or any(v.GetPosition()[0]//1e4==k[0] for v in [])]
    ends=[k for k in ks if cnt[k]==1 or not name(k).startswith('VIA@')]
    net=[s.GetNetname() for s in ft if key(s.GetStart()) in ks][0]
    J.append((net,[name(k) for k in ends],[(k[0]/100,k[1]/100) for k in ends]))
J.sort(key=lambda j:(j[2][0][1],j[2][0][0]))
json.dump(J,open(os.path.join(t,'jumpers.json'),'w'))
# ---- nets / BOM
nets=collections.defaultdict(list)
for n,p in pads:
    if p.GetNetname(): nets[p.GetNetname()].append(n)
json.dump({k:sorted(v) for k,v in nets.items()},open(os.path.join(t,'nets.json'),'w'),indent=0)
bom=collections.defaultdict(list)
for f in b.GetFootprints():
    if f.GetReference().startswith('H'): continue
    bom[(f.GetValue(),f.GetFPID().GetLibItemName().wx_str() if hasattr(f.GetFPID().GetLibItemName(),'wx_str') else str(f.GetFPID().GetLibItemName()))].append(f.GetReference())
json.dump([[k[0],k[1],sorted(v)] for k,v in bom.items()],open(os.path.join(t,'bom.json'),'w'))
print('jumpers',len(J),'vias',len(vias))
