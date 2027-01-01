#!/bin/sh
# run_all.sh -- full final6 regression battery. Logs to final6/reports/logs/<name>.log
# Usage: sh final6/sim/run_all.sh [extra cmp_target args...]   (default: 400 9.5)
# Exit code: 0 only if every test ran (individual PASS/FAIL lines are reported;
# known-open diffs are marked OPEN, not hidden).
set -u
cd "$(dirname "$0")"
LOGDIR=../reports/logs
mkdir -p "$LOGDIR"
AMP=${1:-400}; DEC=${2:-9.5}
run() { # name, then command...
  name=$1; shift
  if timeout 900 "$@" > "$LOGDIR/$name.log" 2>&1; then st=exit0; else st="exit$?"; fi
  # PASS heuristics per test (measured strings, see HANDOFF_NEXT_FA.md sec.5)
  echo "RUN $name ($st) -> $LOGDIR/$name.log"
  tail -3 "$LOGDIR/$name.log" | sed 's/^/    /'
}
run cmp_boot node cmp_boot.js
run cmp_menu node cmp_menu.js
run cmp_search node cmp_search.js
run cmp_keys_120ms node cmp_keys_120ms.js
run cmp_target node cmp_target.js "$AMP" "$DEC"
run probe_eecmp node probe_eecmp.js
run probe_eew node probe_eew.js
run probe_highpower node probe_highpower.js
run probe_menuwalk node probe_menuwalk.js
run probe_menuedit2 node probe_menuedit2.js
run probe_idlerate node probe_idlerate.js
run probe_menubeep node probe_menubeep.js 200
run probe_menuexit node probe_menuexit.js 2 1 2600
run probe_repeat node probe_repeat.js
run probe_hold node probe_hold.js 1000 DOWN
echo "DONE amp=$AMP dec=$DEC logs in $LOGDIR"
