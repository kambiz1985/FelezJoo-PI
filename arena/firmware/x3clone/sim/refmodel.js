'use strict';
/* Reference model for the x3 3.35 classifier display.
 * Only what CLASSIFIER_SPEC.md marks [P] or [E] is implemented here.
 *   ID    = min(trunc(100*A/B), 99)                      [P]
 *   class = FE iff 25 <= ID <= 75, else NON-FE           [E] empirical
 * FE magnitude is deliberately NOT modelled: the transformation is unknown. */

function isqrt32(n) {           /* matches 0x5170: integer sqrt of a u32 */
  let rem = n >>> 0, root = 0, bit = 1 << 30;
  while (bit > rem) bit >>>= 2;
  while (bit !== 0) {
    if (rem >= root + bit) { rem -= root + bit; root = (root >>> 1) + bit; }
    else root >>>= 1;
    bit >>>= 2;
  }
  return root;
}

function idFromAB(A, B) {
  if (!B) return null;                 /* see spec §7 item 4 - not modelled */
  const id = Math.trunc((100 * A) / B);
  return Math.min(id, 99);
}

/* [E] empirical band. Returns null when the rule is not applicable. */
function classify(id) {
  if (id === null || id === undefined) return null;
  return (id >= 25 && id <= 75) ? 'FE' : 'NON-FE';
}

module.exports = { isqrt32, idFromAB, classify };
