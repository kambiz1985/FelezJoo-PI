const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:800,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const D=s.cpu.data, w16=a=>D[a]|(D[a+1]<<8);
let rows=[];
s.pcWatch=new Map([
 [0x2E48>>1,cpu=>{const Y=D[28]|(D[29]<<8);
   rows.push({t:+(cpu.cycles/20000).toFixed(1),s0:w16(0x541),s1:w16(0x543),s2:w16(0x545),
     Y46:w16(Y+46),Y48:w16(Y+48),Y50:w16(Y+50)});}],
 [0x306A>>1,cpu=>{const Y=D[28]|(D[29]<<8);
   const m=Y-150; rows.push({t:+(cpu.cycles/20000).toFixed(1),mean0:w16(m),mean1:w16(m-2),mean2:w16(m-4),histn:D[Y-140]});}],
]);
for(let t=0;t<14000;t+=50)s.advance(50);
rows=[];
s.stim.fbDecay=7;
for(let t=0;t<1200;t+=50)s.advance(50);
for(const r of rows.slice(-8))console.log(r);
console.log('LCD',JSON.stringify(s.lcdText()));
