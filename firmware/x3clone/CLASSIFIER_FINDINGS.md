# ID/FE classifier: oracle data and what it does not yet tell us

Status: **not derived, not implemented.** This note records the measurements so
the next attempt starts from data instead of from scratch. No firmware change
came out of this session.

Oracle: `firmware/x3clone/classifier_oracle.json`, 120 rows, produced by
`sim/` against the ORIGINAL FULL image `x3_335_firmware_full.hex`
`f22364bcb6f7f451d64d36317189b986741b2fde609277f09da679d5beaccffc`, corrected
S/H harness, grid = sign {-1,+1} x amp {8.7,15.2,26.4,46.1,80.3} x tau
{5,8,12,16,20,25,30,35,45,60,75,90}.

## What the oracle establishes

### 1. ID is a function of decay shape, not amplitude

At fixed tau the ID is the same across amplitude, e.g.

| tau | amp 26.4 | amp 46.1 | amp 80.3 |
|---|---|---|---|
| 30 | - | 38 | 38 |
| 60 | 61 | 61 | 62 |
| 90 | 71 | 72 | 72 |

So ID is a shape/discrimination index, not a strength reading. That is why the
ratio to magnitude drifts (0.32 -> 0.17): magnitude grows with amplitude while
ID tracks tau.

### 2. The class is time-dependent, and my first sample was wrong

Polling every 150 ms with a ferrous target (sign -1, amp 80.3):

```
tau 35   ID:43 NON-FE:-72 | ID:43 FE:-72 | ID:43 FE:-73 | ... (settles FE)
tau 60   ID:62 NON-FE:-68 | ID:62 FE:-68 | ...             (settles FE)
tau 90   ID:72 NON-FE:-65 | ID:73 FE:-65 | ...             (settles FE)
```

The first displayed frame says NON-FE and the next frame says FE. The `cls`
column in `classifier_oracle.json` is the FIRST class seen, so it reads NON-FE
for every row; the steady state for every sign -1 row that displays anything is
FE. Treat `cls` in the JSON accordingly - it is a transient, not a verdict.

### 3. ID jitters by one count frame to frame

tau 90 alternates 72/73; tau 35 goes 43 then 44. Any "reproduce every ID to the
digit" test must therefore compare against a *specific frame*, or accept a
one-count band. Comparing a single sampled instant will produce spurious
mismatches.

### 4. The grid never reaches FERRO, and non-ferrous targets never respond

No row in 120 produced FERRO. Worse, every sign +1 (non-ferrous) row shows no
response at all - the display stays `S15 D20F200 P160`. Under this stimulus
model the original only reacts to a *reduction* in the summed window, i.e. the
iron/negative path. So this grid cannot characterise FERRO, and it cannot
characterise the non-ferrous accept path either.

That is the blocker: the iron-reject decision (defect 3) needs stimuli that
actually reach FERRO, and my parameterisation does not produce them. The
stimulus model's `sign`/`tau`/`amp` axes are not the same axes the firmware
classifies on.

## What is needed next

1. Widen the stimulus axes so FERRO is reachable - most likely the class depends
   on the ratio of early to late window energy, so the grid has to sweep decay
   *shape* independently of total energy (e.g. two-exponential or piecewise
   decay), not just amp x tau.
2. Fix the time base: sample the steady-state class, and compare ID against a
   fixed frame index.
3. Only then attempt the float routine near `0x0547`. The magnitude is already
   PROVEN (`0x3ADA`: `(sum - thr) / 3`, clamped 999). ID and the signed FE value
   are computed elsewhere and were not located.

## Harness defect found while doing this

`equiv.js`'s `decision()` looks for `FE` / `NON-FE` / `FERRO` on line 2 only,
but the original prints the ID/FE line on **line 1**. So the sweep's
"class diffs 0" never actually compared a class - it compared two NONE values.
That number should not be trusted, and the check needs fixing before it is used
as evidence again.
