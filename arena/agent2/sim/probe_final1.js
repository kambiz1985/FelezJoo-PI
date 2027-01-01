const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const noise=+process.argv[2]||0;
function mk(hex,sym,framePc,tbl){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise,tgt:null,batVolts:16.5});
  s.f=0; s.log=[]; s.tgtFrame=null; s.tus=[]; s.mk=null;
  const w=a=>s.cpu.data[a]|(s.cpu.data[a+1]<<8);
  const orig=s.stimSignal.bind(s);
  s.stimSignal=()=>{s.tus.push(s.pulseOffCycle==null?-1:s.cpu.cycles-s.pulseOffCycle);return orig();};
  s.pcWatch=new Map([[framePc>>1,()=>{s.f++;
    if(s.f===s.tgtFrame){s.stim.tgt={amp:60,tau:150,sign:-1}; s.mk=s.tus.length;}
    s.log.push({f:s.f, sig:s.stim.tgt?1:0,
      tbl:Array.from({length:70},(_,i)=>w(tbl+2*i)),
      tus:s.tus.slice(s.mk===null?0:s.mk)});
    if(s.mk!==null) s.mk=s.tus.length;
    lcd:0;
  }]]);
  return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854,0x046F);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame,0x036A);
const idle=g=>g.tbl[0]===2496&&false;
let t0=Date.now();
while(o.f<20&&c.f<20&&Date.now()-t0<120000){o.advance(5);c.advance(5);}
o.tgtFrame=o.f+8; c.tgtFrame=c.f+8;
t0=Date.now();
while(o.f<o.tgtFrame+30&&Date.now()-t0<180000){o.advance(5);c.advance(5);}
let shown=0;
for(let i=0;i<Math.min(o.log.length,c.log.length);i++){
  const a=o.log[i], b=c.log[i];
  if(a.f!==b.f) break;
  const d=[]; for(let k=0;k<70;k++) if(a.tbl[k]!==b.tbl[k]) d.push(k+':'+a.tbl[k]+'/'+b.tbl[k]);
  if(d.length&&shown<4){shown++;
    console.log('frame',a.f,'tbl',d.join(' '));
    for(const item of d){const k=+item.split(':')[0];
      console.log('   sample',k,'tus o',a.tus[k],'c',b.tus[k]);}
  }
}
console.log('frames compared',Math.min(o.log.length,c.log.length));
