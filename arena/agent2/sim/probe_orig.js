// Measure the frame structure of the ORIGINAL x3 3.35 FULL.
const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const freq=+(process.argv[2]||200), pw=+(process.argv[3]||160), ms=+(process.argv[4]||600);
eep[0]=freq&255;eep[1]=freq>>8;eep[2]=pw&255;eep[3]=pw>>8;
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0});
let prev='';
for(let t=20;t<=12000;t+=20){s.advance(20);const x=s.lcdText().join('|');if(x!==prev){console.log(t,'LCD',JSON.stringify(x));prev=x;}}
// continue: record edges
const t0=s.cpu.cycles; s.advance(ms);
const edges=s.pb2Events.filter(e=>e.cycle>=t0);
console.log('edges in next window:',edges.length);
const pulses=[];
for(let i=0;i<edges.length;i++) if(edges[i].level===0) pulses.push(edges[i].cycle);
const us=pulses.map(c=>(c-t0)/20);
console.log('pulse-on times us:',us.map(v=>v.toFixed(1)).join(' '));
const d=[];for(let i=1;i<us.length;i++)d.push((us[i]-us[i-1]).toFixed(0));
console.log('deltas us:',d.join(' '));
