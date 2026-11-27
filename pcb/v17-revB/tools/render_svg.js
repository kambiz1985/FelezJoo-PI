#!/usr/bin/env node
/* Render one SVG to PNG with @resvg/resvg-js (optional raster backend).
 *
 *   npm install @resvg/resvg-js
 *   node tools/render_svg.js in.svg out.png [width_px] [font_dir]
 *
 * resvg is a static Rust SVG renderer: no libcairo / system libs needed.
 * DejaVu fonts are loaded from the given directory when available.
 */
const fs = require('fs');
const path = require('path');

const [, , input, output, widthArg, fontDirArg] = process.argv;
if (!input || !output) {
  console.error('usage: node render_svg.js in.svg out.png [width_px] [font_dir]');
  process.exit(2);
}
let Resvg;
try {
  ({ Resvg } = require('@resvg/resvg-js'));
} catch (e) {
  console.error('@resvg/resvg-js missing. Run: npm install @resvg/resvg-js');
  process.exit(3);
}
const svg = fs.readFileSync(input, 'utf8');
const fontDirs = [
  fontDirArg || '/usr/share/fonts/truetype/dejavu',
  path.resolve(__dirname, '../../../firmware/v17.0/tools/fonts'),
  path.resolve(__dirname, '../../../../firmware/v17.0/tools/fonts'),
].filter(d => fs.existsSync(d));
const opts = {
  fitTo: { mode: 'width', value: Number(widthArg || 2000) },
  font: {
    loadSystemFonts: true,
    fontDirs,
    defaultFontFamily: 'DejaVu Sans',
  },
  background: 'white',
};
try {
  const png = new Resvg(svg, opts).render().asPng();
  fs.writeFileSync(output, png);
  console.log(`${path.basename(output)}: ${png.length} bytes`);
} catch (e) {
  console.error('render failed:', e.message);
  process.exit(4);
}
