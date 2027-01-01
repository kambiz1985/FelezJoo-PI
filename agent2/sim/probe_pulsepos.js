const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json');
function edges(s){
  const out=[]; let last=(s.cpu.data[0x25]>>2)&1;
  for(let i=0;i<400000 && out.length<60;i++){
    s.advance(1);
    const v=(s.cpu.data[0x25]>>2)&1;
    if(v&&!last) out.push(s.cpu.cycles);
    last=v;
  }
  return out;
}
// settle to steady state first
for(let i=0;i<6000;i++){o.advance(1);c.advance(1);}
const eo=edges(o), ec=edges(c);
const doo=eo.slice(1).map((v,i)=>v-eo[i]), dcc=ec.slice(1).map((v,i)=>v-ec[i]);
console.log('o deltas', doo.slice(28,42));
console.log('c deltas', dcc.slice(28,42));
console.log('o sum per 14', doo.slice(28,42).reduce((a,b)=>a+b,0), 'c', dcc.slice(28,42).reduce((a,b)=>a+b,0));
