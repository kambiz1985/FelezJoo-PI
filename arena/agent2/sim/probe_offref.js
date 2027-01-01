// Compare every stimSignal() call (off->sample distance + returned value) and
// determine which call filled each of the 70 table slots.
const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const noise=process.argv[2]===undefined?0:+process.argv[2];
const NFR=+process.argv[3]||30;
const TF=+process.argv[4]||18;

function mk(hex,sym,framePc,tbl){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise,tgt:null,batVolts:16.5});
  s.f=0; s.log=[]; s.calls=[]; s.pending=[];
  const w=a=>s.cpu.data[a]|(s.cpu.data[a+1]<<8);
  const orig=s.stimSignal.bind(s);
  s.stimSignal=()=>{
    const tus=s.pulseOffCycle==null?-1:s.cpu.cycles-s.pulseOffCycle;
    const v=orig();
    s.calls.push([tus,v]);
    return v;
  };
  s.pcWatch=new Map([[framePc>>1,()=>{
    s.pending=s.calls; s.calls=[];
    s.f++;
    s.log.push({f:s.f, calls:s.pending,
                tbl:Array.from({length:70},(_,i)=>w(tbl+2*i))});
    if(s.f===TF) s.stim.tgt={amp:60,tau:150,sign:-1};
  }]]);
  return s;
}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854,0x046F);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame,0x036A);
let t0=Date.now();
while(o.f<TF+NFR && Date.now()-t0<600000){o.advance(5);c.advance(5);}

function slotMap(e){
  const calls=e.calls, out=[];
  for(let i=0;i<calls.length && out.length<70;i++)
    if(calls[i][1]===e.tbl[out.length]) out.push(i);
  return out;
}
let shown=0, tot=0;
for(let i=0;i<Math.min(o.log.length,c.log.length);i++){
  const a=o.log[i], b=c.log[i];
  if(a.f!==b.f) break;
  const tblDiff=[]; for(let k=0;k<70;k++) if(a.tbl[k]!==b.tbl[k]) tblDiff.push(k);
  if(!tblDiff.length) continue;
  tot++;
  const na=a.calls.length, nb=b.calls.length;
  const first=[];
  for(let k=0;k<Math.min(na,nb);k++)
    if(a.calls[k][1]!==b.calls[k][1]) first.push(`${k}:v${a.calls[k][1]}/${b.calls[k][1]}(tus ${a.calls[k][0]}/${b.calls[k][0]})`);
  if(shown<3){
    shown++;
    const ma=slotMap(a), mb=slotMap(b);
    console.log(`frame ${a.f}: slots ${tblDiff.join(',')}  calls o=${na} c=${nb}`);
    console.log('   call diffs:', first.slice(0,6).join(' ')||'none');
    console.log('   slot->call o', ma.slice(0,28).join(','));
    console.log('                c', mb.slice(0,28).join(','));
    const k=tblDiff[0];
    const ia=ma[k], ib=mb[k];
    console.log(`   slot ${k}: o call#${ia} tus=${a.calls[ia]?a.calls[ia][0]:'-'} v=${a.tbl[k]}` +
                ` | c call#${ib} tus=${b.calls[ib]?b.calls[ib][0]:'-'} v=${b.tbl[k]}`);
  }
}
console.log(`frames with a table diff: ${tot} of ${Math.min(o.log.length,c.log.length)}`);
