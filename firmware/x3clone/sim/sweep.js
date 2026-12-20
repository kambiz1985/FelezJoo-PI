'use strict';
const fs=require('fs'),path=require('path');
const {FelezSim}=require('./felezsim.js');
const HERE=__dirname, X3=path.join(HERE,'..','x3_reference');
const kind=process.argv[2]||'orig';
const sim=new FelezSim({
  hex: kind==='orig'?path.join(X3,'x3_335_firmware_full.hex'):path.join(HERE,'..','build','x3clone.hex'),
  symbols: path.join(HERE,kind==='orig'?'symbols_x3.json':'symbols_clone.json'),
  eeprom: Uint8Array.from(fs.readFileSync(path.join(X3,'eeprom_x3_335_full.eep'))),
  skipDataSeed: kind==='orig'});
sim.stim.fbSatUs=10;sim.stim.fbAmp=400;sim.stim.fbDecay=10;sim.stim.fbSign=-1;
sim.advance(11500);
const cases=[
 ['none',null],
 ['t10/20+',{amp:10,tau:20,sign:1}],
 ['t30/40+',{amp:30,tau:40,sign:1}],
 ['t60/200+',{amp:60,tau:200,sign:1}],
 ['t120/400+',{amp:120,tau:400,sign:1}],
 ['t30/40-',{amp:30,tau:40,sign:-1}],
];
for (const [n,t] of cases) {
  sim.stim.tgt=t;
  sim.advance(2500);
  console.log(n.padEnd(10), JSON.stringify(sim.lcdText().map(l=>l.replace(/\s+$/,''))));
  sim.stim.tgt=null; sim.advance(1500);
}
