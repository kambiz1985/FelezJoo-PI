const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
let hits=[]; s.pcWatch=new Map([[0x4354>>1,cpu=>hits.push(+(cpu.cycles/20000).toFixed(1))]]);
for(let t=0;t<14000;t+=50)s.advance(50);
console.log('0x4354 hits by 14s:',hits.length,hits.slice(0,10));
s.stim.fbDecay=7; s.stim.fbAmp=800;
for(let t=0;t<3000;t+=50)s.advance(50);
console.log('after target+idle... hits total:',hits.length);
s.stim.fbDecay=10;
for(let t=0;t<2000;t+=50)s.advance(50);
console.log('after decay back to 10: hits total:',hits.length,'last:',hits.slice(-3));
