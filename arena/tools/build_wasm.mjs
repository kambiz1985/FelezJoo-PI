/*
 * build_wasm.mjs -- build the FelezJoo x3 clone firmware to Intel HEX without
 * avr-gcc, using the @horang-corp/avr-gcc-wasm WebAssembly toolchain
 * (cc1plus + avr-as + avr-ld + avr-objcopy + avr-libc).
 *
 * This sandbox has no avr-gcc and no apt access, so this is the only way to
 * produce a real ATmega328P image here.
 *
 *   npm install @horang-corp/avr-gcc-wasm          (into ./node_modules or /tmp/avrw)
 *   node final6/tools/build_wasm.mjs final6/src final6/hex/x3_335_clone_final \
 *        final6/src/fj_main.c final6/src/fj_boot.c final6/src/fj_hw.c \
 *        final6/src/fj_lcd_hw.c final6/src/fj_search.c
 *
 * NOTE (honest limitation): the shipped frontend is cc1plus (C++), so the
 * sources are compiled as C++.  They are written as plain C99 and stay valid
 * C++ (no designated initialisers, explicit casts only).
 */
import { readFile, writeFile, mkdir, readdir } from "node:fs/promises";
import { dirname, resolve, basename, relative, join } from "node:path";
import { pathToFileURL } from "node:url";

const PKG = process.env.AVRWASM || "/tmp/avrw/node_modules/@horang-corp/avr-gcc-wasm";
const VFS = "/tmp/build";
const WASM = { cc1plus: "cc1plus.wasm", "avr-as": "avr-as.wasm", "avr-ld": "avr-ld.wasm", "avr-objcopy": "avr-objcopy.wasm" };
const load = async (n) => (await import(pathToFileURL(resolve(PKG, "tools", `${n}.mjs`)).href)).default;
const createCc1plus = await load("cc1plus");
const createAvrAs = await load("avr-as");
const createAvrLd = await load("avr-ld");
const createObjcopy = await load("avr-objcopy");
const MANIFEST = JSON.parse(await readFile(resolve(PKG, "assets/manifest.json"), "utf8"));
const asset = (p) => resolve(PKG, "assets", p);

function put(fs, path, data) {
  const parts = path.split("/").slice(0, -1);
  let cur = "";
  for (const p of parts) { if (!p) continue; cur += `/${p}`; try { fs.mkdir(cur); } catch {} }
  fs.writeFile(path, data);
}
const putFile = async (fs, path, host) => put(fs, path, new Uint8Array(await readFile(host)));

const wasmCache = new Map();
async function run(tool, factory, args, setup, outPath) {
  const logs = [];
  if (!wasmCache.has(tool)) wasmCache.set(tool, new Uint8Array(await readFile(resolve(PKG, "tools", WASM[tool]))));
  const mod = await factory({
    noInitialRun: true,
    wasmBinary: wasmCache.get(tool),
    locateFile: (p) => pathToFileURL(resolve(PKG, "tools", p.endsWith(".wasm") ? WASM[tool] : p)).href,
    print: () => {},
    printErr: (l) => l && logs.push(`[${tool}] ${l}`),
  });
  if (setup) await setup(mod.FS);
  try { mod.callMain(args); } catch (e) {
    const m = String(e?.message || e);
    if (e?.status !== 0 && !/Program terminated with exit\(0\)/.test(m))
      throw new Error(`${tool} failed: ${m}\n${logs.join("\n")}`);
  }
  if (outPath !== null && logs.some((l) => /error|undefined reference/.test(l)))
    throw new Error(`${tool} reported errors:\n${logs.join("\n")}`);
  if (!outPath) return undefined;
  try { return mod.FS.readFile(outPath); }
  catch { throw new Error(`${tool} produced no ${outPath}\n${logs.join("\n")}`); }
}

/* usage: node build_wasm.mjs <include-dir> <out-prefix> src1.c ... */
const incRoot = resolve(process.argv[2]);
const outPrefix = resolve(process.argv[3]);
const srcs = process.argv.slice(4).map((s) => resolve(s));

async function* walk(dir) {
  for (const e of await readdir(dir, { withFileTypes: true })) {
    const p = join(dir, e.name);
    if (e.isDirectory()) yield* walk(p);
    else yield p;
  }
}

const sysrootSetup = async (fs) => {
  for (const h of MANIFEST.headerFiles) await putFile(fs, VFS + h, asset(`fs/${h.replace(/^\//, "")}`));
  for await (const f of walk(incRoot)) await putFile(fs, `${VFS}/inc/${relative(incRoot, f)}`, f);
};

const objects = [];
for (const src of srcs) {
  const name = basename(src).replace(/\.(c|cpp|ino)$/, "");
  const source = await readFile(src, "utf8");
  const asm = await run("cc1plus", createCc1plus, [
    "-quiet", "-imultilib", "avr5",
    "-D__AVR_ATmega328P__", "-D__AVR_DEVICE_NAME__=atmega328p", "-DF_CPU=20000000UL", "-DFJ_T0=520",
    "-isystem", `${VFS}/sysroot/gcc/include`, "-isystem", `${VFS}/sysroot/avr/include`,
    "-I", `${VFS}/inc`,
    `${VFS}/build/${name}.c`,
    "-mn-flash=1", "-mno-skip-bug", "-dumpbase", `${name}.c`, "-mmcu=avr5",
    "-auxbase-strip", `${VFS}/build/${name}.s`, "-Os",
    "-ffunction-sections", "-fdata-sections", "-Wall", "-Wno-unused-parameter",
    "-o", `${VFS}/build/${name}.s`,
  ], async (fs) => { await sysrootSetup(fs); put(fs, `${VFS}/build/${name}.c`, source); }, `${VFS}/build/${name}.s`);
  const obj = await run("avr-as", createAvrAs, ["-mmcu=atmega328p", "-o", `${VFS}/build/${name}.o`, `${VFS}/build/${name}.s`],
    (fs) => put(fs, `${VFS}/build/${name}.s`, asm), `${VFS}/build/${name}.o`);
  objects.push([`${VFS}/build/${name}.o`, obj]);
}

const libPaths = MANIFEST.libs.map((p) => VFS + p);
const elf = await run("avr-ld", createAvrLd, [
  "-m", "avr5", "-T", `${VFS}/ldscripts/avr5.xn`, "-Tdata=0x800100", "--gc-sections",
  "-o", `${VFS}/build/fw.elf`, `${VFS}/libs/crtatmega328p.o`, ...objects.map(([p]) => p),
  "-L", `${VFS}/libs`, "-lm", "-lc", "-lgcc",
], async (fs) => {
  for (const [p, data] of objects) put(fs, p, data);
  await putFile(fs, `${VFS}/ldscripts/avr5.xn`, asset("ldscripts/avr5.xn"));
  await putFile(fs, `${VFS}/libs/crtatmega328p.o`, asset("libs/crtatmega328p.o"));
  for (const p of libPaths) await putFile(fs, p, asset(p.slice(VFS.length + 1)));
}, `${VFS}/build/fw.elf`);

const hex = await run("avr-objcopy", createObjcopy, ["-O", "ihex", "-R", ".eeprom", `${VFS}/build/fw.elf`, `${VFS}/build/fw.hex`],
  (fs) => put(fs, `${VFS}/build/fw.elf`, elf), `${VFS}/build/fw.hex`);

await mkdir(dirname(outPrefix), { recursive: true });
await writeFile(`${outPrefix}.hex`, Buffer.from(hex));
await writeFile(`${outPrefix}.elf`, Buffer.from(elf));
let flash = 0;
for (const line of Buffer.from(hex).toString().split(/\r?\n/))
  if (line[0] === ":" && parseInt(line.slice(7, 9), 16) === 0) flash += parseInt(line.slice(1, 3), 16);
console.log(`OK ${outPrefix}.hex  flash=${flash} bytes (${((100 * flash) / 32768).toFixed(1)}% of 32k)`);
