const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function run(hex,symbols){
  const opt={hex,eeprom:eep.slice(),skipDataSeed:true}; if(symbols)opt.symbols=symbols;
  const s=new FelezSim(opt);
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
  const cpu=s.cpu; const tx=[];
  const h=cpu.writeHooks[0x25];
  cpu.writeHooks[0x25]=(v,o,a,m)=>{ if((v^cpu.data[0x25])&4) tx.push([cpu.cycles,(v&4)?0:1]); const r=h&&h(v,o,a,m); return r; };
  for(let t=0;t<12000;t+=100)s.advance(100);
  const cyc=cpu.cycles; s.advance(6000); const end=cyc+6e6*20;
  const on=tx.filter(e=>e[1]===1&&e[0]>=cyc).map(e=>e[0]);
  const per=[];for(let i=1;i<on.length;i++){const d=on[i]-on[i-1]; if(d>50000*20||d>80000*20)per.push(d);}
  const all=[];for(let i=1;i<on.length;i++)all.push(on[i]-on[i-1]);
  const d0=all.slice(0,15).map(d=>(d/20).toFixed(2));
  let c=0; for(let i=0;i<14&&i<all.length;i++) c+=all[i];
  return {n:on.length, first:on[0], deltas:d0, per14:(c/20).toFixed(2)};
}
const sym='symbols_fw.json';
const o=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=run('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex',sym);
console.log('oracle per14',o.per14,'deltas',o.deltas.join(' '));
console.log('clone  per14',c.per14,'deltas',c.deltas.join(' '));
