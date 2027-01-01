const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep.slice(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});
const hooks=s.cpu.writeHooks;
const log=[];
const old=hooks[0xB0];
hooks[0xB0]=(v)=>{ if(old) old(v); if(v===0x83||v===0x00) log.push({pc:'0x'+(s.cpu.pc>>1).toString(16),v,cyc:s.cpu.cycles}); };
for(let i=0;i<9000;i++) s.advance(1);
const seen=new Set();
for(const e of log){ const k=e.pc+e.v; if(!seen.has(k)){seen.add(k); console.log(e.pc,'TCCR2A='+e.v,'t='+(e.cyc/20e6).toFixed(3)+'s');} }
