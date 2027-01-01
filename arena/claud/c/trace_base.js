// From claud/c:  node trace_base.js && gcc replay.c -o replay && ./replay < trace.txt
const fs=require('fs'), X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1});
s.advance(12000);
const c=s.cpu,d=c.data,w=a=>d[a]|(d[a+1]<<8),out=[],tick=c.tick.bind(c);
c.tick=()=>{if(c.pc===0x3de2/2){const r=[];for(let i=0;i<128;i++)r.push(w(0x54d+2*i));
  out.push([w(2),d[17],d[0x656],w(0x61b),w(0x561),w(10),d[0x62a],d[0x624],...r].join(' '));}return tick();};
const run=(ms,tgt)=>{s.stim.tgt=tgt;s.advance(ms);};
s.stim.noise=6;run(3000,null);
for(let a=2;a<=16;a+=2)run(400,{amp:a,tau:35,sign:1});
run(3000,{amp:60,tau:35,sign:1});run(2000,null);run(2000,{amp:60,tau:35,sign:-1});run(2000,null);
fs.writeFileSync('trace.txt',out.join('\n'));
