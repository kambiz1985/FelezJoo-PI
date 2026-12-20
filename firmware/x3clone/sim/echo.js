'use strict';
const fs=require('fs'),path=require('path');
const {FelezSim}=require('./felezsim.js');
const HERE=__dirname;
const sim=new FelezSim({hex:path.join(HERE,'..','x3_reference','x3_335_firmware_full.hex'),
  symbols:path.join(HERE,'symbols_x3.json'),
  eeprom:Uint8Array.from(fs.readFileSync(path.join(HERE,'..','x3_reference','eeprom_x3_335_full.eep'))),
  skipDataSeed:true});
sim.stim.fbSatUs=10;sim.stim.fbAmp=400;sim.stim.fbDecay=10;sim.stim.fbSign=-1;
for (const t of [9900, 9990, 10050]) {
  sim.advance(t - (sim.cpu.cycles/20000));
  const d=sim.cpu.data;
  console.log(t,'echo=0x0620',d[0x620],'delay=0x062B',d[0x62B],d[0x62C],'0x062C',d[0x62C],'0x062D',d[0x62D],
    'screen',JSON.stringify(sim.lcdText().map(l=>l.trim())));
}
