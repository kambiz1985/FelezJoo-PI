import pcbnew,sys,collections
from pcbnew import FromMM as mm
b=pcbnew.LoadBoard(sys.argv[1]); clr=mm(float(sys.argv[2]) if len(sys.argv)>2 else 0.4)
items=[]
for f in b.GetFootprints():
    for p in f.Pads():
        items.append(('pad',p,f.GetReference()+'.'+p.GetNumber()))
for t in b.GetTracks(): items.append(('via' if t.GetClass()=='PCB_VIA' else 'trk',t,''))
zitems=[]
for z in b.Zones():
    fp=z.GetFilledPolysList(pcbnew.B_Cu)
    for i in range(fp.OutlineCount()):
        items.append(('zone',z,'zone%d'%i)); zitems.append((len(items)-1,fp.Outline(i)))
par=list(range(len(items)))
def fd(i):
    while par[i]!=i: par[i]=par[par[i]]; i=par[i]
    return i
def lay_ok(a,c):
    return any(a.IsOnLayer(l) and c.IsOnLayer(l) for l in (pcbnew.F_Cu,pcbnew.B_Cu))
byn=collections.defaultdict(list)
for i,(k,o,_) in enumerate(items):
    if k!='zone': byn[o.GetNetCode()].append(i)
for n,ids in byn.items():
    if n==0: continue
    for x in range(len(ids)):
        for y in range(x+1,len(ids)):
            a=items[ids[x]][1]; c=items[ids[y]][1]
            if not lay_ok(a,c): continue
            if any(a.IsOnLayer(l) and c.IsOnLayer(l) and a.GetEffectiveShape(l).Collide(c.GetEffectiveShape(l),0) for l in (pcbnew.F_Cu,pcbnew.B_Cu)):
                par[fd(ids[x])]=fd(ids[y])
V2=lambda p: pcbnew.VECTOR2I(int(p[0]),int(p[1]))
for zi,ch in zitems:
    zn=items[zi][1].GetNetCode()
    for i,(k,o,_) in enumerate(items):
        if k=='zone' or o.GetNetCode()!=zn or not o.IsOnLayer(pcbnew.B_Cu): continue
        if k=='pad': pts=[(o.GetPosition(),max(o.GetSize()[0],o.GetSize()[1])//2+mm(1.0))]
        elif k=='via': pts=[(o.GetPosition(),o.GetWidth()//2+mm(1.0))]
        else: pts=[(o.GetStart(),o.GetWidth()//2+mm(0.95)),(o.GetEnd(),o.GetWidth()//2+mm(0.95))]
        if any(ch.Collide(V2(p),int(r)) or ch.PointInside(V2(p)) for p,r in pts): par[fd(i)]=fd(zi)
opens=[]
for n,ids in byn.items():
    if n==0: continue
    g=collections.defaultdict(list)
    for i in ids+[zi for zi,_ in zitems if items[zi][1].GetNetCode()==n]: g[fd(i)].append(items[i][2] or items[i][0])
    if len(g)>1:
        opens.append((b.FindNet(n).GetNetname() if hasattr(b,'FindNet') else n,[sorted(set(v))[:4] for v in g.values()]))
for o in opens: print('OPEN',o)
# clearance
sh=0
cu=[x for x in items if x[0]!='zone']
for i in range(len(cu)):
    for j in range(i+1,len(cu)):
        a=cu[i][1]; c=cu[j][1]
        if a.GetNetCode()==c.GetNetCode(): continue
        if a.GetNetCode()==0 or c.GetNetCode()==0: pass
        for lay in (pcbnew.B_Cu,pcbnew.F_Cu):
            if a.IsOnLayer(lay) and c.IsOnLayer(lay) and a.GetEffectiveShape(lay).Collide(c.GetEffectiveShape(lay),clr-1):
                sh+=1
                if sh<15: print('CLR',lay==pcbnew.B_Cu and 'B' or 'F',a.GetNetname(),c.GetNetname(),cu[i][2],cu[j][2],(a.GetPosition()[0]/1e6,a.GetPosition()[1]/1e6))
print('opens',len(opens),'clearance violations',sh)
