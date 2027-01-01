// Log when the ORIGINAL enters each main-loop region, with cycle stamps.
const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const freq=+(process.argv[2]||200), pw=+(process.argv[3]||160);
eep[0]=freq&255;eep[1]=freq>>8;eep[2]=pw&255;eep[3]=pw>>8;
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0});
// run to search screen
for(let t=0;t<13000;t+=50){s.advance(50); if(s.lcd.grid[1].join('').startsWith('_')) break;}
console.log('search screen at', s.cpu.cycles/20000, 'ms', JSON.stringify(s.lcdText()));
const REG={0x27d8:'loop_top?',0x2854:'frame',0x2aea:'sum',0x2b70:'baseline',0x2d00:'signal',
 0x3080:'id_fe',0x3564:'audio',0x37c0:'bar',0x3a16:'idle',0x3bb6:'up',0x3de2:'base_upd',
 0x3f38:'ref',0x4170:'sens',0x4450:'okdown',0x44c4:'batt',0x4686:'counter',0x4432:'menu_jmp'};
s.pcWatch=new Map();
const log=[];
for(const [a,n] of Object.entries(REG)) s.pcWatch.set((+a)>>1, (cpu)=>{log.push([cpu.cycles,n,cpu.data[0x61f]]);});
s.advance(120);
// print first 60 entries
for(const [c,n,ph] of log.slice(0,80)) console.log((c/20).toFixed(0).padStart(9), n, 'phase='+ph);
console.log('total',log.length);
