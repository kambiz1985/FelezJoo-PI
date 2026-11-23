import pcbnew,sys,re
from pcbnew import FromMM as mm
b=pcbnew.LoadBoard(sys.argv[1]); s=open(sys.argv[2]).read()
m=re.search(r'\(resolution um (\d+)\)',s); res=int(m.group(1)) if m else 10
k=1000/res  # nm per unit
def P(x,y): return pcbnew.wxPoint(int(float(x)*k),int(-float(y)*k))
for t in list(b.GetTracks()): b.Remove(t)
nets={n.GetNetname():n for n in b.GetNetsByName().values()} if False else None
nt=b.GetNetsByName()
no=s[s.index('(network_out'):]
for nm,body in re.findall(r'\(net\s+("[^"]*"|\S+)(.*?)(?=\(net\s|\Z)',no,re.S):
    nm=nm.strip('"'); net=b.FindNet(nm)
    for lay,w,pts in re.findall(r'\(path\s+(\S+)\s+([\d.]+)\s+([-\d.\s]+)\)',body):
        v=pts.split(); xy=[P(v[i],v[i+1]) for i in range(0,len(v)-1,2)]
        for a,c in zip(xy,xy[1:]):
            t=pcbnew.PCB_TRACK(b); t.SetStart(a); t.SetEnd(c); t.SetWidth(int(float(w)*k))
            t.SetLayer(pcbnew.F_Cu if lay=='F.Cu' else pcbnew.B_Cu)
            if net: t.SetNet(net)
            b.Add(t)
    for vv in re.findall(r'\(via\s+\S+\s+([-\d.]+)\s+([-\d.]+)',body):
        v=pcbnew.PCB_VIA(b); v.SetPosition(P(*vv)); v.SetWidth(mm(2.0)); v.SetDrill(mm(0.9))
        v.SetLayerPair(pcbnew.F_Cu,pcbnew.B_Cu)
        if net: v.SetNet(net)
        b.Add(v)
b.BuildConnectivity(); print('unrouted',b.GetConnectivity().GetUnconnectedCount())
pcbnew.SaveBoard(sys.argv[3],b)
