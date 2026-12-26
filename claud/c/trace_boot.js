// node trace_boot.js  : checks fj_echo_delay.h formulas against the original
const fs=require('fs'), X=__dirname+'/../../firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
let n=0,bad=0;
for(const [fbSatUs,fbDecay,fbAmp] of [[6,10,150],[10,10,400],[20,10,900]]){
  const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs,fbAmp,fbDecay,fbSign:-1,noise:3});
  const c=s.cpu,d=c.data,tick=c.tick.bind(c);let done=false;
  c.tick=()=>{if(c.pc===0xd4a/2&&!done){done=true;const f=Math.fround;n++;
    if(Math.trunc(f(f(d[0x620]*f(1.6))+f(3.7)))!==d[0x62b])bad++;}return tick();};
  for(let k=0;k<120&&!done;k++)s.advance(100);
  const a=s.adcStarts.filter(x=>x.ch===0);let ph=0;
  for(const p of s.pb2Events.filter(e=>e.level===1)){
    const w=a.filter(x=>x.cycle>p.cycle&&x.cycle<p.cycle+3400);if(w.length<7||ph>=14)continue;
    for(let k=0;k<7;k++){n++;if(w[k].cycle-p.cycle!==87+32*ph+(k?428+432*(k-1):0))bad++;}ph++;}
}
console.log('checks',n,'mismatch',bad);process.exit(bad?1:0);
