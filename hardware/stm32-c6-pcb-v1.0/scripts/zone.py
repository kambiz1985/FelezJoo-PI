import pcbnew,sys
from pcbnew import FromMM as mm
b=pcbnew.LoadBoard(sys.argv[1]); W,H=float(sys.argv[3]),float(sys.argv[4])
z=pcbnew.ZONE(b); z.SetLayer(pcbnew.B_Cu); z.SetNet(b.FindNet('GND'))
ol=z.Outline(); ol.NewOutline()
for x,y in [(0.8,0.8),(W-0.8,0.8),(W-0.8,H-0.8),(0.8,H-0.8)]: ol.Append(mm(x),mm(y))
z.SetLocalClearance(mm(0.9)); z.SetMinThickness(mm(0.8))
z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL); z.SetThermalReliefGap(mm(0.8)); z.SetThermalReliefSpokeWidth(mm(1.0))
z.SetIsFilled(False); b.Add(z)
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
pcbnew.SaveBoard(sys.argv[2],b)
