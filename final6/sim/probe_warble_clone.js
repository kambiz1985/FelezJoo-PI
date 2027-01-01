const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:path.join(__dirname,'symbols_fw.json'),eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const ev=[]; const h=s.cpu.writeHooks[0xB1];
s.cpu.writeHooks[0xB1]=(v,o,addr,m)=>{ev.push([(s.cpu.cycles/20000).toFixed(1),v&0xff]); return h?h(v,o,addr,m):undefined;};
let yHits=0;
s.pcWatch=new Map([[0x450>>1,()=>{}],[0x461C>>1,cpu=>{const Y=cpu.data[28]|(cpu.data[29]<<8); if(yHits++<200)console.log('Y@461c t='+(cpu.cycles/20000).toFixed(1),'Y=0x'+Y.toString(16),'word='+(cpu.data[Y]|(cpu.data[Y+1]<<8)));}]]);
for(let t=0;t<14000;t+=50)s.advance(50);
s.stim.batVolts=9.0;
for(let t=0;t<4000;t+=50)s.advance(50);
console.log('B1 writes after drop:',ev.filter(e=>+e[0]>14000).slice(0,40).map(e=>e[0]+':'+e[1]).join(' '));
console.log('LCD now',JSON.stringify(s.lcdText()));
