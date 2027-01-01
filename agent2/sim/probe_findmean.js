const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep.slice(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
const w=a=>s.cpu.data[a]|(s.cpu.data[a+1]<<8);
let n=0;
const snaps={};
s.pcWatch=new Map([[0x2854>>1,()=>{n++;
  if(n===20) snaps.a=Array.from({length:0x700},(_,i)=>w(i));
  if(n===30) s.stim.tgt={amp:60,tau:150,sign:-1};
  if(n===40) snaps.b=Array.from({length:0x700},(_,i)=>w(i));
}]]);
let t=0; while(n<41&&t++<400) s.advance(250);
const A=snaps.a,B=snaps.b;
const cand=[];
for(let i=0x100;i<0x700;i++) if(A[i]<60&&B[i]>250&&B[i]<900) cand.push('0x'+i.toString(16)+' '+A[i]+'->'+B[i]);
console.log(cand.join('\n'));
