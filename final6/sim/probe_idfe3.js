const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:loadEep(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:800,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const ev=[]; const orig=s.lcdByte.bind(s);
s.lcdByte=(b,rs)=>{ev.push([s.cpu.cycles,rs,b]); return orig(b,rs);};
for(let t=0;t<14000;t+=50)s.advance(50);
ev.length=0;
s.stim.fbDecay=7;
for(let t=0;t<2000;t+=50)s.advance(50);
// find first frame where row0 'I' written after 14000ms: dump stream from first 'ID' init
const cyc0=14000*20000;
const w=ev.filter(e=>e[0]>=cyc0);
// locate first data 'I'(0x49) or 'D'(0x44) in row0 area: just dump first 120 events after 15000ms and a steady 300ms window at 15900
function dump(t0,t1,label){
 const seg=w.filter(e=>e[0]>=t0*20000&&e[0]<t1*20000);
 console.log('==',label,seg.length,'events');
 console.log(seg.map(e=>(e[1]?'D':'C')+e[2].toString(16).padStart(2,'0')).join(' ').slice(0,900));
}
dump(14000,14300,'first target frames');
console.log('final',JSON.stringify(s.lcdText()));
