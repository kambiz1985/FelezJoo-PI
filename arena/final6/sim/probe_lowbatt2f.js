/* Oracle low-batt: per-frame [0x0619] counter + registers at the beep gate
 * (0x43BC call / 0x43C0 skip), and burst start times. */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:(()=>{const e=loadEep();e[0]=100;e[1]=0;return e;})(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:10.0});
let frame=0; const rows=[];
s.pcWatch=new Map([
 [0x43BC>>1,cpu=>{rows.push({t:+(cpu.cycles/20000).toFixed(1),f:frame,gate:'BEEP',cnt:cpu.data[0x619]|(cpu.data[0x61A]<<8),r45:cpu.data[4]|(cpu.data[5]<<8)});}],
 [0x43C0>>1,cpu=>{frame++; if(frame>10580&&frame<10740)rows.push({t:+(cpu.cycles/20000).toFixed(1),f:frame,gate:'skip',cnt:cpu.data[0x619]|(cpu.data[0x61A]<<8),r45:cpu.data[4]|(cpu.data[5]<<8)});}],
]);
for(let t=0;t<20000;t+=50)s.advance(50);
console.log('total frames to 0x43C0:',frame);
for(const r of rows.slice(0,40))console.log(r);
const beeps=rows.filter(r=>r.gate==='BEEP');
console.log('BEEP calls:',beeps.length,'first/last:',beeps[0],beeps[beeps.length-1]);
console.log('beep frame indices:',beeps.map(b=>b.f).join(',').slice(0,300));
