const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const sym=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
function mk(hex,s){const o={hex,eeprom:eep.slice(),skipDataSeed:true};if(s)o.symbols=s;const x=new FelezSim(o);
  Object.assign(x.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});return x;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json');
const u16=(s,a)=>{const d=s.cpu.data;return d[a]|(d[a+1]<<8);};
const Y=s=>{const d=s.cpu.data;return d[28]|(d[29]<<8);};
for(let t=0;t<12500;t+=250){o.advance(250);c.advance(250);}
o.stim.tgt={amp:60,tau:90,sign:-1};c.stim.tgt={amp:60,tau:90,sign:-1};
for(let k=0;k<4;k++){o.advance(700);c.advance(700);
  const y=Y(o);
  const oa=u16(o,y+0x168), ob=u16(o,y+50), oc=u16(o,y+0x16a), oe=u16(o,y+48);
  console.log('a o/c',oa,u16(c,sym.avg*0+0x0)===undefined?'':u16(c,0x420+2),' b o/c',ob,' c o/c',oc,u16(c,0x420),' e o/c',oe,u16(c,0x426+2),
    ' ratio o/c',(oc/oa).toFixed(4),' ID o/c',(100*oc/oa).toFixed(2));
}
