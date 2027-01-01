const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const which=process.argv[2]||'orig';
const s=new FelezSim({hex: which==='orig'?X+'/x3_reference/x3_335_firmware_full.hex':path.join(__dirname,'../hex/x3_335_clone_final.hex'),
  symbols: which==='orig'?X+'/sim/symbols_x3.json':path.join(__dirname,'symbols_fw.json'),eeprom:eep.slice(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const cpu=s.cpu,ev=[];
for(const [addr,name] of [[0x7a,'ADC'],[0x25,'PORTB']]){const h=cpu.writeHooks[addr];
  cpu.writeHooks[addr]=(v,o,a,m)=>{const old=cpu.data[addr];
    if(name==='PORTB'){if((v^old)&4)ev.push([cpu.cycles,(v&4)?'TXoff':'TXon']);}
    else ev.push([cpu.cycles,'ADC='+v.toString(16)]); return h?h(v,o,a,m):undefined;};}
for(let t=0;t<20000;t+=50){s.advance(50); if(s.lcd.grid[1].join('').startsWith('_')) break;}
s.advance(80);
const t0=ev.length; const start=ev.findIndex(e=>e[1]==='TXon');
const base=ev[start][0];
for(let i=Math.max(0,start-4);i<start+8;i++) console.log(which, ((ev[i][0]-base)/20).toFixed(2), ev[i][1]);
