'use strict';
const fs=require('fs'),path=require('path');
const {FelezSim}=require('./felezsim.js');
const HERE=__dirname, X3=path.join(HERE,'..','x3_reference');
function run(kind){
  const ee=Uint8Array.from(fs.readFileSync(path.join(X3,'eeprom_x3_335_full.eep')));
  const sim=new FelezSim({
    hex: kind==='orig'?path.join(X3,'x3_335_firmware_full.hex'):path.join(HERE,'..','build','x3clone.hex'),
    symbols: path.join(HERE,kind==='orig'?'symbols_x3.json':'symbols_clone.json'),
    eeprom: ee, skipDataSeed: kind==='orig'});
  sim.stim.fbSatUs=10;sim.stim.fbAmp=400;sim.stim.fbDecay=10;sim.stim.fbSign=-1;
  sim.advance(11500);
  sim.key('OK',true); sim.advance(300); sim.key('OK',false); sim.advance(500);
  sim.key('RIGHT',true); sim.advance(250); sim.key('RIGHT',false); sim.advance(400);
  sim.key('DOWN',true); sim.advance(250); sim.key('DOWN',false); sim.advance(400);
  sim.key('RIGHT',true); sim.advance(250); sim.key('RIGHT',false); sim.advance(400);
  sim.key('OK',true); sim.advance(300); sim.key('OK',false); sim.advance(1200);
  const e=new Uint8Array(64); for(let i=0;i<64;i++) e[i]=sim.eepromBackend.readMemory(i);
  return {ee:e, lcd:sim.lcdText().map(l=>l.replace(/\s+$/,''))};
}
const a=run('orig'), b=run('clone');
let diff=0, first=-1;
for(let i=0;i<64;i++) if(a.ee[i]!==b.ee[i]){ diff++; if(first<0)first=i; }
console.log('orig  ', Array.from(a.ee.slice(0,24)).map(x=>x.toString(16).padStart(2,'0')).join(' '), a.lcd);
console.log('clone ', Array.from(b.ee.slice(0,24)).map(x=>x.toString(16).padStart(2,'0')).join(' '), b.lcd);
console.log(`EEPROM bytes 0..63 differing: ${diff}${first>=0?' (first at 0x'+first.toString(16)+')':''}`);
