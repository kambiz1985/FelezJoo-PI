const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function run(hex,sym,pc){
  const opt={hex,eeprom:eep.slice(),skipDataSeed:true}; if(sym)opt.symbols=sym;
  const s=new FelezSim(opt);
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  let n=0, chans=[];
  const h=s.cpu.writeHooks[0x7a];
  s.cpu.writeHooks[0x7a]=(v,o,a,m)=>{const old=s.cpu.data[0x7a];
    if(((v^old)&0x40)&&(v&0x40)){n++; chans.push(s.cpu.data[0x7c]&0x0f);} return h&&h(v,o,a,m);};
  s.per=[]; 
  s.pcWatch=new Map([[pc>>1,()=>{s.per.push([n,chans.slice(-n)]); n=0; chans=[];}]]);
  for(let t=0;t<9000;t+=250)s.advance(250);
  return s.per.slice(-4).map(([c,ch])=>c+':'+ch.join('')).slice(0,4);
}
const o=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=run('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame);
console.log('oracle per-frame ADC:',o[1]||o[0]);
console.log('clone  per-frame ADC:',c[1]||c[0]);
