const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',
  eeprom:null, skipDataSeed:false});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const h=(a,tag)=>{ s.cpu.writeHooks[a]=(v,old)=>{ console.log(tag+' t='+(s.cpu.cycles/20000).toFixed(1)+'ms ['+a.toString(16)+'] '+old+'->'+v+' pc=0x'+((s.cpu.pc*2)&0xffff).toString(16)); }; };
h(0x0628,'628'); h(0x061f,'61f'); h(0x062c,'62c'); h(0x062d,'62d');
for(let t=0;t<10500;t+=10) s.advance(10);
