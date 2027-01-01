const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:10.0});
const ev=[]; const h=s.cpu.writeHooks[0xB0];
s.cpu.writeHooks[0xB0]=(v,o,addr,m)=>{ev.push([(s.cpu.cycles/20000).toFixed(1),'pc=0x'+(s.cpu.pc*2).toString(16),'v='+(v&0xff)]); return h?h(v,o,addr,m):undefined;};
for(let t=0;t<13000;t+=50)s.advance(50);
const w=ev.filter(e=>+e[0]>12000);
console.log(w.slice(0,16).map(e=>e.join(' ')).join('\n'));
