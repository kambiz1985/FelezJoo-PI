Vendored avr8js 0.21.1 CommonJS runtime
=======================================

This directory contains the CommonJS JavaScript build of avr8js 0.21.1
(MIT, https://github.com/wokwi/avr8js), copied from the npm package's
package/dist/cjs directory.

It is intentionally stored under `runtime/` rather than `dist/`: this
workspace excludes directories named `dist` from persisted snapshots, so a
vendored `dist/` directory would disappear between sessions. No npm install
is required; `tools/sim_v16_19_opt.js` requires `runtime/index.js` directly.

Only the CommonJS build and its .d.ts declarations are needed by the
simulator. The upstream ESM build and TypeScript sources are not included.
