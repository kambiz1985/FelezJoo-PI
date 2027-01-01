const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  s.t1=0; s.pb=0;
  let v=0;
  Object.defineProperty(s,'pulseOffCycle',{
    get(){return v;},
    set(x){ if(x===s.cpu.cycles && s.t1Armed){s.t1++;} else {s.pb++;} v=x; }
  });
  s.t1Armed=false;
  return s;
}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json');
const t0=Date.now();
while(o.cpu.cycles<2000000 && Date.now()-t0<300000){o.advance(50);c.advance(50);}
console.log('oracle: Timer1-sets',o.t1,'PB2-sets',o.pb);
console.log('clone : Timer1-sets',c.t1,'PB2-sets',c.pb);
