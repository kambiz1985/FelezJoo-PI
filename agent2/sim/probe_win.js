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
function mk(hex,sym,framePc,tbl,stored){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise,tgt:null,batVolts:16.5});
  s.f=0; s.log=[]; s.tgtFrame=null;
  const w=a=>s.cpu.data[a]|(s.cpu.data[a+1]<<8);
  s.pcWatch=new Map([[framePc>>1,()=>{
    s.f++;
    const sum=[0,1,2].map(j=>{let t=0;for(let i=0;i<12;i++)t+=w(tbl+2*(18*j+i));return t;});
    s.log.push({f:s.f,sum, st:stored?stored.map(w):null,
      tbl:Array.from({length:70},(_,i)=>w(tbl+2*i)),
      lcd:s.lcd.grid.map(x=>x.join('')).join('|')});
    if(s.tgtFrame!==null && s.f===s.tgtFrame) s.stim.tgt={amp:60,tau:150,sign:-1};
  }]]);
  return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854,0x046F,[0x0541,0x0543,0x0545]);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame,0x036A,null);
const idle=g=>g.lcd.split('|')[1].startsWith('_');
const step=()=>{o.advance(5);c.advance(5);};
let t0=Date.now();
while((!o.log.some(idle)||!c.log.some(idle))&&Date.now()-t0<120000) step();
const oi=o.log.findIndex(idle), ci=c.log.findIndex(idle);
o.tgtFrame=o.log[oi].f+8; c.tgtFrame=c.log[ci].f+8;
t0=Date.now();
while(o.f<o.tgtFrame+40&&Date.now()-t0<180000) step();
const O=o.log.slice(oi,oi+30), C=c.log.slice(ci,ci+30);
for(let i=0;i<Math.min(O.length,C.length);i++){
  const a=O[i],b=C[i];
  const d=[]; for(let k=0;k<70;k++) if(a.tbl[k]!==b.tbl[k]) d.push(k+':'+a.tbl[k]+'/'+b.tbl[k]);
  if(d.length) console.log(String(i).padStart(2),"f",a.f,b.f,'tbl diffs',d.join(' '));
}
