'use strict';
const fs=require('fs'),path=require('path');
const {FelezSim}=require('./felezsim.js');
const HERE=__dirname;
for (const v of [10,16.2,20]) {
  const sim=new FelezSim({hex:path.join(HERE,'..','x3_reference','x3_335_firmware_full.hex'),
    symbols:path.join(HERE,'symbols_x3.json'),
    eeprom:Uint8Array.from(fs.readFileSync(path.join(HERE,'..','x3_reference','eeprom_x3_335_full.eep'))),
    skipDataSeed:true});
  sim.stim.fbSatUs=10;sim.stim.fbAmp=400;sim.stim.fbDecay=10;sim.stim.fbSign=-1;
  sim.stim.batVolts=v;
  sim.advance(11500);
  console.log(v, JSON.stringify(sim.lcdText().map(l=>l.trim())), 'raw=',(v*1000/27.74).toFixed(1));
}
