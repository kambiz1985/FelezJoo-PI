const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0});
const addrs=process.argv.slice(2).map(a=>parseInt(a,0));
const cpu=s.cpu; const log=[];
for(const a of addrs){ const h=cpu.writeHooks[a];
  cpu.writeHooks[a]=(v,o,ad,m)=>{log.push([a,v,o,cpu.pc*2,cpu.cycles]); return h?h(v,o,ad,m):undefined;};}
for(let t=0;t<14000;t+=50){s.advance(50); if(s.lcd.grid[1].join('').startsWith('_')) break;}
s.advance(200);
const seen=new Set();
for(const [a,v,o,pc,cy] of log){const k=a+':'+pc; if(seen.has(k))continue; seen.add(k);
  console.log('write 0x'+a.toString(16)+' = 0x'+v.toString(16)+' (old 0x'+o.toString(16)+') at pc 0x'+pc.toString(16)+' t='+(cy/20000).toFixed(1)+'ms');}
console.log('total writes',log.length);
