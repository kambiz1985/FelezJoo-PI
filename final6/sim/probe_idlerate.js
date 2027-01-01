const fs=require('fs'),path=require('path');
const X='/home/user/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for (const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)) {
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);
}
const sims={};
for (const [tag,hex,sym] of [['O',X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json'],
  ['C',path.join(__dirname,'../hex/x3_335_clone_final.hex'),'/home/user/FelezJoo-PI/final6/sim/symbols_fw.json']]) {
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
  s.T=0; s.n=0; s.t=[];
  sims[tag]=s;
}
const adv=(ms)=>{for(let i=0;i<ms;i+=10)for(const t of ['O','C']){const s=sims[t];s.advance(10);s.T+=10;}};
adv(12000);
for(const t of ['O','C'])sims[t].key('OK',true);
adv(150); for(const t of ['O','C'])sims[t].key('OK',false);
adv(1000);
for(const t of ['O','C']){const s=sims[t];s.n=0;s.t0=s.T;s.onLcdChar=()=>{s.n++;};}
adv(2000);
for(const t of ['O','C'])console.log(t,'LCD chars in 2000 ms:',sims[t].n,'->',(sims[t].n/32).toFixed(1),'line-pairs -> period',(2000/(sims[t].n/32)).toFixed(1),'ms');
