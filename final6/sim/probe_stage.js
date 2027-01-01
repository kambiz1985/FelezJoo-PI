const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:path.join(__dirname,'symbols_fw.json'),eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const cpu=s.cpu,L=[];
const ST=JSON.parse(fs.readFileSync(path.join(__dirname,'symbols_fw.json'),'utf8')).addr.stage;
const h=cpu.writeHooks[ST];
cpu.writeHooks[ST]=(v,o,a,m)=>{L.push([cpu.cycles,v]); return h?h(v,o,a,m):undefined;};
for(let t=0;t<20000;t+=50){s.advance(50); if(s.lcd.grid[1].join('').startsWith('_')) break;}
L.length=0; s.advance(220);
const t0=L.find(x=>x[1]===1)[0];
const names={1:'after frame',2:'after sum',3:'after idle',4:'after baseline',5:'after pacing',6:'after battery'};
for(const [c,v] of L) console.log(names[v].padEnd(15), ((c-t0)/20).toFixed(1));
