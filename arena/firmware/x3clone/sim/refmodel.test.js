'use strict';
const assert = require('assert');
const { isqrt32, idFromAB, classify } = require('./refmodel.js');

/* Every point below was logged from the original image at runtime.
 * A/B come from the address watch (t15/t17); ID/class from the LCD. */
const CASES = [
  { tau: 20,  A: 22,  B: 96,  id: 22, cls: 'NON-FE' },
  { tau: 35,  A: 113, B: 257, id: 43, cls: 'FE' },
  { tau: 45,  A: 182, B: 340, id: 53, cls: null },      /* held out */
  { tau: 60,  A: 274, B: 440, id: 62, cls: 'FE' },
  { tau: 90,  A: 416, B: 570, id: 72, cls: 'FE' },
  { tau: 120, A: 512, B: 649, id: 78, cls: null },      /* held out */
  { tau: 200, A: 657, B: 759, id: 86, cls: null },      /* held out */
  { tau: 300, A: 743, B: 821, id: 90, cls: 'NON-FE' },
  /* held-out class points (ID taken from the LCD, band not tuned on them) */
  { tau: 50,  A: 0,   B: 1,   id: 56, cls: 'FE',     idOnly: true },
  { tau: 110, A: 0,   B: 1,   id: 77, cls: 'NON-FE', idOnly: true },
  { tau: 200, A: 0,   B: 1,   id: 86, cls: 'NON-FE', idOnly: true },
];

let n = 0;
for (const c of CASES) {
  if (!c.idOnly) {
    assert.strictEqual(idFromAB(c.A, c.B), c.id, `ID mismatch at tau ${c.tau}`);
    n++;
  }
  if (c.cls !== null) {
    assert.strictEqual(classify(c.id), c.cls, `class mismatch at tau ${c.tau}`);
    n++;
  }
}

/* isqrt spot checks against integer squares */
for (const [v, r] of [[0,0],[1,1],[99,9],[100,10],[65535,255],[1024,32],[4000000,2000]]) {
  assert.strictEqual(isqrt32(v), r, `isqrt32(${v})`);
  n++;
}
/* clamp: A >= B collapses to 99 */
assert.strictEqual(idFromAB(1000, 1000), 99); n++;
assert.strictEqual(idFromAB(2000, 1000), 99); n++;

console.log(`refmodel: ${n} assertions passed`);
