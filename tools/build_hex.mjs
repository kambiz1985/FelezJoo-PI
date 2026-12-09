/*
 * build_hex.mjs - compile main.c (the v3.35 rewrite) to Intel HEX offline.
 *
 * This sandbox has no avr-gcc, no apt and no outbound access to the xpack /
 * zakkemble toolchain tarballs.  @horang-corp/avr-gcc-wasm ships
 * cc1plus / avr-as / avr-ld / avr-objcopy as WebAssembly plus a complete
 * avr-libc (libc.a, libm.a, libgcc.a, crtatmega328p.o) and the AVR headers,
 * so a real ATmega328P image can still be produced here.
 *
 *   npm install @horang-corp/avr-gcc-wasm
 *   node tools/build_hex.mjs main.c firmware/v3.35/FelezJoo_v3.35_rewrite.hex
 *
 * The emscripten virtual filesystem is read-only outside {tmp,home,dev,proc},
 * so every input and output lives under /tmp/build inside the module.
 */
import { readFile, writeFile, mkdir } from "node:fs/promises";
import { dirname, resolve } from "node:path";
import { fileURLToPath, pathToFileURL } from "node:url";

const PKG = "@horang-corp/avr-gcc-wasm";
const here = dirname(fileURLToPath(import.meta.url));
const repo = resolve(here, "..");
const VFS = "/tmp/build";

const WASM = {
  cc1plus: "cc1plus.wasm",
  "avr-as": "avr-as.wasm",
  "avr-ld": "avr-ld.wasm",
  "avr-objcopy": "avr-objcopy.wasm",
};

async function exists(p) {
  try { await readFile(p); return true; } catch { return false; }
}

let pkgDir = null;
for (const base of [resolve(repo, "node_modules", PKG), resolve("/tmp/avrw/node_modules", PKG)]) {
  if (await exists(resolve(base, "assets/manifest.json"))) { pkgDir = base; break; }
}
if (!pkgDir) throw new Error(`cannot find ${PKG}; run: npm install ${PKG}`);

const load = async (name) =>
  (await import(pathToFileURL(resolve(pkgDir, "tools", `${name}.mjs`)).href)).default;

const createCc1plus = await load("cc1plus");
const createAvrAs = await load("avr-as");
const createAvrLd = await load("avr-ld");
const createObjcopy = await load("avr-objcopy");

const MANIFEST = JSON.parse(await readFile(resolve(pkgDir, "assets/manifest.json"), "utf8"));
const asset = (p) => resolve(pkgDir, "assets", p);

/* ---------------- emscripten plumbing ---------------- */
const logs = [];
const wasmCache = new Map();

async function modOpts(tool) {
  if (!wasmCache.has(tool)) {
    wasmCache.set(tool, new Uint8Array(await readFile(resolve(pkgDir, "tools", WASM[tool]))));
  }
  return {
    noInitialRun: true,
    wasmBinary: wasmCache.get(tool),          /* skip the fetch() path */
    locateFile: (p) => pathToFileURL(resolve(pkgDir, "tools",
      p.endsWith(".wasm") ? WASM[tool] : p)).href,
    print: () => {},
    printErr: (l) => l && logs.push(`[${tool}] ${l}`),
    onRuntimeInitialized() {},
  };
}

function put(fs, path, data) {
  const parts = path.split("/").slice(0, -1);
  let cur = "";
  for (const p of parts) {
    if (!p) continue;
    cur += `/${p}`;
    try { fs.mkdir(cur); } catch (e) { if (e?.errno !== 20) { /* exists */ } }
  }
  fs.writeFile(path, data);
}

const putFile = async (fs, path, hostPath) =>
  put(fs, path, new Uint8Array(await readFile(hostPath)));

async function run(tool, factory, args, setup, outPath) {
  const mod = await factory(await modOpts(tool));
  if (setup) await setup(mod.FS);
  try {
    mod.callMain(args);
  } catch (e) {
    const m = String(e?.message || e);
    if (e?.status !== 0 && !/Program terminated with exit\(0\)/.test(m)) {
      throw new Error(`${tool} failed: ${m}\n${logs.slice(-40).join("\n")}`);
    }
  }
  if (!outPath) return undefined;
  try {
    return mod.FS.readFile(outPath);
  } catch {
    throw new Error(`${tool} produced no ${outPath}\n${logs.slice(-40).join("\n")}`);
  }
}

/* ---------------- inputs ---------------- */
const srcArg = process.argv[2] ?? "main.c";
const outArg = process.argv[3] ?? "firmware/v3.35/FelezJoo_v3.35_rewrite.hex";
const source = await readFile(resolve(repo, srcArg), "utf8");

/* 1. cc1plus : C -> AVR assembly --------------------------------------- */
const asmText = await run("cc1plus", createCc1plus, [
  "-quiet",
  "-imultilib", "avr5",
  "-D__AVR_ATmega328P__",
  "-D__AVR_DEVICE_NAME__=atmega328p",
  "-DF_CPU=20000000UL",
  "-isystem", `${VFS}/sysroot/gcc/include`,
  "-isystem", `${VFS}/sysroot/avr/include`,
  `${VFS}/build/main.c`,
  "-mn-flash=1",
  "-mno-skip-bug",
  "-dumpbase", "main.c",
  "-mmcu=avr5",
  "-auxbase-strip", `${VFS}/build/main.s`,
  "-Os",
  "-std=gnu11",
  "-ffunction-sections",
  "-fdata-sections",
  "-Wall",
  "-o", `${VFS}/build/main.s`,
], async (fs) => {
  for (const h of MANIFEST.headerFiles) {
    await putFile(fs, VFS + h, asset(`fs/${h.replace(/^\//, "")}`));
  }
  put(fs, `${VFS}/build/main.c`, source);
}, `${VFS}/build/main.s`);

/* 2. avr-as ------------------------------------------------------------ */
const obj = await run("avr-as", createAvrAs,
  ["-mmcu=atmega328p", "-o", `${VFS}/build/main.o`, `${VFS}/build/main.s`],
  (fs) => put(fs, `${VFS}/build/main.s`, asmText),
  `${VFS}/build/main.o`);

/* 3. avr-ld ------------------------------------------------------------ */
/* main.c is a bare-metal program with its own main(), interrupt vectors and
   LCD driver.  The builder package ships the Arduino core and libraries
   because it targets .ino sketches; none of that is linked here.  Only the C
   runtime (crt, libc, libm, libgcc) is used, and avr-libc's EEPROM helpers are
   not in the trimmed libc, which is why main.c implements them itself.      */
const objPaths = [];
const libPaths = MANIFEST.libs.map((p) => VFS + p);

const elf = await run("avr-ld", createAvrLd, [
  "-m", "avr5",
  "-T", `${VFS}/ldscripts/avr5.xn`,
  "-Tdata=0x800100",              /* SRAM starts at 0x100, not 0x60 */
  "--gc-sections",
  "-o", `${VFS}/build/main.elf`,
  `${VFS}/libs/crtatmega328p.o`,
  `${VFS}/build/main.o`,
  ...objPaths,
  "-L", `${VFS}/libs`,
  "-lm", "-lc", "-lgcc",
], async (fs) => {
  put(fs, `${VFS}/build/main.o`, obj);
  await putFile(fs, `${VFS}/ldscripts/avr5.xn`, asset("ldscripts/avr5.xn"));
  await putFile(fs, `${VFS}/libs/crtatmega328p.o`, asset("libs/crtatmega328p.o"));
  for (const p of [...objPaths, ...libPaths]) {
    await putFile(fs, p, asset(p.slice(VFS.length + 1)));
  }
}, `${VFS}/build/main.elf`);

/* 4. avr-objcopy ------------------------------------------------------- */
const hexBuf = await run("avr-objcopy", createObjcopy,
  ["-O", "ihex", "-R", ".eeprom", `${VFS}/build/main.elf`, `${VFS}/build/main.hex`],
  (fs) => put(fs, `${VFS}/build/main.elf`, elf),
  `${VFS}/build/main.hex`);

/* the EEPROM image (magic 0xF339 + defaults) is what a programmer needs
   alongside the flash, so emit it as Intel HEX for .eeprom as well          */
const eepBuf = await run("avr-objcopy", createObjcopy,
  ["-O", "ihex", "-j", ".eeprom", `${VFS}/build/main.elf`, `${VFS}/build/main.eep`],
  (fs) => put(fs, `${VFS}/build/main.elf`, elf),
  `${VFS}/build/main.eep`).catch(() => null);

const hex = new TextDecoder().decode(hexBuf);
let flash = 0;
for (const line of hex.split(/\r?\n/)) {
  if (!line || line[0] !== ":") continue;
  if (parseInt(line.slice(7, 9), 16) === 0) flash += parseInt(line.slice(1, 3), 16);
}

if (logs.length) console.log(logs.join("\n"));

const abs = resolve(repo, outArg);
await mkdir(dirname(abs), { recursive: true });
await writeFile(abs, hex);

if (eepBuf) {
  const eepPath = abs.replace(/\.hex$/i, ".eep");
  await writeFile(eepPath, new TextDecoder().decode(eepBuf));
  console.log(`wrote ${eepPath.replace(repo + "/", "")}`);
}

console.log(`wrote ${outArg}`);
console.log(`flash ${flash} / 32768 bytes  (${(100 * flash / 32768).toFixed(1)}% used)`);
