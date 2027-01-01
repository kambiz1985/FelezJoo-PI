// Dump the ID/FE data-path state at every frame entry for both firmwares.
const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const amp=+process.argv[2]||60, tau=+process.argv[3]||150, sign=+process.argv[4]||1;
const noise=process.argv[5]===undefined?0:+process.argv[5];
const tgt={amp,tau,sign};
const ORACLE={mean:[0x03F3,0x03F1,0x03EF],refv:[0x02BB,0x02B9,0x02B7],sig:0x053F,ring:[[0x014B,0x0173,0x0377]]};
const CLONE ={mean:[0x041A,0x041C,0x041E],refv:[0x0420,0x0422,0x0424],sig:0x0565,ring:[[0x04DB,0x0503,0x052B]]};
function mk(hex,sym,framePc,map){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise,tgt:null,batVolts:16.5});
  s.f=0; s.log=[]; s.tgtFrame=null;
  const w=a=>s.cpu.data[a]|(s.cpu.data[a+1]<<8);
  s.pcWatch=new Map([[framePc>>1,()=>{
    s.f++;
    s.log.push({f:s.f,
      m:map.mean.map(w), r:map.refv.map(w), sig:w(map.sig),
      rr:map.ring[0].map(b=>Array.from({length:20},(_,i)=>w(b+2*i))),
      lcd:s.lcd.grid.map(x=>x.join('')).join('|')});
    if(s.tgtFrame!==null && s.f===s.tgtFrame) s.stim.tgt=tgt;
  }]]);
  return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854,ORACLE);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame,CLONE);
const idle=g=>g.lcd.split('|')[1].startsWith('_');
const step=()=>{o.advance(5);c.advance(5);};
let t0=Date.now();
while((!o.log.some(idle)||!c.log.some(idle))&&Date.now()-t0<120000) step();
const oi=o.log.findIndex(idle), ci=c.log.findIndex(idle);
o.tgtFrame=o.log[oi].f+8; c.tgtFrame=c.log[ci].f+8;
t0=Date.now();
while(o.f<o.tgtFrame+40&&Date.now()-t0<180000) step();
const O=o.log.slice(oi,oi+40), C=c.log.slice(ci,ci+40);
console.log(`amp ${amp} tau ${tau} noise ${noise}`);
console.log(' i | oracle mean0..2 refv0..2 sig | clone mean0..2 refv0..2 sig | LCD');
for(let i=0;i<Math.min(O.length,C.length);i++){
  const a=O[i],b=C[i];
  const same=JSON.stringify([a.m,a.r,a.sig])===JSON.stringify([b.m,b.r,b.sig]);
  const lsame=a.lcd===b.lcd;
  const rsame=JSON.stringify(a.rr)===JSON.stringify(b.rr);
  if(i<12||!same||!lsame||!rsame)
    console.log((' '+i).slice(-2),'|',a.m.join(','),a.r.join(','),a.sig,'|',b.m.join(','),b.r.join(','),b.sig,'|',(same?'state=':'STATE!'),(rsame?'ring=':'RING!'),(lsame?'lcd=':'LCD!'));
  if(!rsame) console.log('     ring o',JSON.stringify(a.rr),'\n     ring c',JSON.stringify(b.rr));
}
