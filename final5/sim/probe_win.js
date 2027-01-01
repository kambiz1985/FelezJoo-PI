const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:3,tgt:null,batVolts:16.5});return s;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','/workspace/project/FelezJoo-PI/agent2/sim/symbols_fw.json');
const w=(s,a)=>{const d=s.cpu.data;return d[a]|(d[a+1]<<8);};
const sums=(s,a)=>{const r=[];for(let j=0;j<3;j++){let t=0;for(let i=0;i<12;i++)t+=w(s,a+2*(18*j+i));r.push(t);}return r;};
for(let t=0;t<12500;t+=250){o.advance(250);c.advance(250);}
o.stim.tgt={amp:60,tau:90,sign:-1}; c.stim.tgt={amp:60,tau:90,sign:-1};
for(let k=0;k<6;k++){o.advance(700);c.advance(700);
 console.log('t',12.5+0.7*(k+1));
 console.log('  tbl o',[...Array(6)].map((_,i)=>w(o,0x370+2*i)).join(','),'| c',[...Array(6)].map((_,i)=>w(c,0x370+2*i)).join(','));
 console.log('  sum o',sums(o,0x46f).join(','),'| c',sums(c,0x370).join(','));
 console.log('  batt o',o.lcd.grid[1].join('').slice(12),'| c',c.lcd.grid[1].join('').slice(12));
}
