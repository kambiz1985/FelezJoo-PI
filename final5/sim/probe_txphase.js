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
  const ev=[]; const h=s.cpu.writeHooks[0x25];
  s.cpu.writeHooks[0x25]=(v,o,a,m)=>{const old=s.cpu.data[0x25];
    if((v^old)&4) ev.push([s.cpu.cycles,(v&4)?1:0]); return h&&h(v,o,a,m);};
  let nf=0, f0=null, out=null;
  s.pcWatch=new Map([[pc>>1,()=>{nf++; if(nf===25){f0=s.cpu.cycles; ev.length=0;}
    if(nf===26&&out===null){const ad=s.adcStarts.filter(x=>x.cycle>=f0&&x.ch===0).slice(0,6).map(x=>x.cycle-f0);
      out={tx:ev.map(([c,v])=>[(c-f0),v]), ad};}}]]);
  const t0=Date.now();
  while(out===null && Date.now()-t0<60000) s.advance(5);
  return out;
}
const o=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=run('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame);
console.log('first ADC starts rel frame entry  o',o.ad.join(' '),'| c',c.ad.join(' '));
console.log('first 4 TX edges o',JSON.stringify(o.tx.slice(0,4)),'| c',JSON.stringify(c.tx.slice(0,4)));
