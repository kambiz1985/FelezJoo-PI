const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const TF=+process.argv[2]||18, NFR=+process.argv[3]||6;
function mk(hex,sym,framePc){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  s.f=0; s.log=[]; s.calls=[]; s.pending=[];
  const orig=s.stimSignal.bind(s);
  s.stimSignal=()=>{
    const lastOff=s.pb2Events.filter(e=>e.level===1).pop();
    s.calls.push([s.cpu.cycles-s.pulseOffCycle, s.cpu.cycles-s.adcStarts[s.adcStarts.length-1].cycle,
                  lastOff?s.cpu.cycles-lastOff.cycle:-1, s.cpu.cycles-s.adcStarts[s.adcStarts.length-1].adscCycle]);
    return orig();
  };
  s.pcWatch=new Map([[framePc>>1,()=>{s.pending=s.calls; s.calls=[]; s.f++;
    s.log.push({f:s.f,calls:s.pending});
    if(s.f===TF) s.stim.tgt={amp:60,tau:150,sign:-1};}]]);
  return s;
}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame);
let t0=Date.now();
while(o.f<TF+NFR && Date.now()-t0<600000){o.advance(5);c.advance(5);}
for(let i=0;i<Math.min(o.log.length,c.log.length);i++){
  const a=o.log[i].calls, b=c.log[i].calls;
  for(let k=0;k<Math.min(a.length,b.length);k++){
    if(a[k][0]!==b[k][0]){
      console.log(`frame ${o.log[i].f} call ${k}: [tUs, sinceAdcStart, sinceLastOff, sinceAdsc]`);
      console.log('   o',a[k].join(','),'\n   c',b[k].join(','));
      break;
    }
  }
}
