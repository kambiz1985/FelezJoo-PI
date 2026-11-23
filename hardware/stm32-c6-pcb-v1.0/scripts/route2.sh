#!/bin/bash
# route2.sh in.kicad_pcb out_ses passes  : 2 layers, F.Cu = expensive jumper layer
set -e
python3 -c "
import pcbnew
b=pcbnew.LoadBoard('$1'); pcbnew.ExportSpecctraDSN(b,'r.dsn')"
python3 - <<'PY'
s=open('r.dsn').read()
i=s.index('(boundary')
ar='''(autoroute_settings (fanout off) (autoroute on) (postroute on) (vias on) (via_costs 400) (plane_via_costs 5) (start_ripup_costs 100) (start_pass_no 1)
      (layer_rule F.Cu (active on) (preferred_direction horizontal) (preferred_direction_trace_costs 30.0) (against_preferred_direction_trace_costs 30.0))
      (layer_rule B.Cu (active on) (preferred_direction vertical) (preferred_direction_trace_costs 1.0) (against_preferred_direction_trace_costs 1.0)))
    '''
s=s[:i]+ar+s[i:]
s=s.replace('(class HI\n','(class HI DRAIN\n').replace('(class PWR\n','(class PWR VCC12 VCC18 VCC5 BAT+ GND NA COL\n')
open('r1.dsn','w').write(s)
PY
DISPLAY=:0 timeout 900 java -jar ../freerouting.jar -de r1.dsn -do $2 -mp ${3:-30} -mt 1 > fr.log 2>&1 || true
grep -E "completed|Saving" fr.log | tail -3
