'use strict';
const fs=require('fs'),path=require('path');
const {FelezSim}=require('./felezsim.js');
const HERE=__dirname;
for (const [name,hex,ee] of [['orig','x3_335_firmware_full.hex','eeprom_x3_335_full.eep'],
                             ['clone',null,null]]) {
  const sim=new FelezSim({hex: hex?path.join(HERE,'..','x3_reference',hex):path.join(HERE,'..','build','x3clone.hex'),
    symbols: hex?path.join(HERE,'symbols_x3.json'):path.join(HERE,'symbols_clone.json'),
    eeprom:Uint8Array.from(fs.readFileSync(path.join(HERE,'..','x3_reference','eeprom_x3_335_full.eep'))),
    skipDataSeed: !!hex});
  sim.stim.fbSatUs=10;sim.stim.fbAmp=400;sim.stim.fbDecay=10;sim.stim.fbSign=-1;
  sim.advance(12000);
  const us=(c)=>c/20;
  console.log(name,'edges',sim.pb2Events.length,'first@',sim.pb2Events.length?us(sim.pb2Events[0].cycle).toFixed(0)+'us':'none',
    'n<9875ms',sim.pb2Events.filter(e=>us(e.cycle)<9875000).length);
}
