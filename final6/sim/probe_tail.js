const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
 if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
 for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const sym=JSON.parse(fs.readFileSync(path.join(__dirname,'symbols_fw.json'),'utf8')).addr;
function run(hex,symbols,isOrig){
 const s=new FelezSim({hex,symbols,eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const cpu=s.cpu, dv=cpu.dataView, ev=[];
 for(const [addr,name] of [[0x7a,'ADC'],[0x25,'PORTB']]){
  const h=cpu.writeHooks[addr];
  cpu.writeHooks[addr]=(v,old,a,m)=>{ const o=cpu.data[addr];
   if(name==='PORTB'){if((v^o)&4)ev.push([cpu.cycles,(v&4)?'TXoff':'TXon']);}
   else ev.push([cpu.cycles,'ADC='+v.toString(16)]);
   return h?h(v,old,a,m):undefined; };
 }
 const marks=[];
 const thrOf=()=> isOrig? (cpu.data[10]|(cpu.data[11]<<8)) : dv.getUint16(sym.thr,true);
 s.pcWatch=new Map([[isOrig?(0x2854>>1):(sym.fj_frame>>1),(c)=>{marks.push({cyc:c.cycles,thr:thrOf()});}]]);
 for(let t=0;t<22000;t+=50){s.advance(50); if(marks.length>2&&s.lcd.grid[1].join('').startsWith('_'))break;}
 for(let t=0;t<60000&&marks.length<24;t+=100)s.advance(100);
 const i0=marks.findIndex(m=>m.thr!==0);
 const frames=marks.slice(i0,i0+11).map((m,i,arr)=>{
  const a=m.cyc,b=arr[i+1]?arr[i+1].cyc:null;
  const evs=b?ev.filter(e=>e[0]>=a&&e[0]<b):[];
  const t0=evs.find(e=>e[1]==='TXon');
  const li=evs.map(e=>e[1]).lastIndexOf('TXoff');
  return {period:b?(b-a)/20:null, tail: t0?evs.slice(li+1).map(e=>[+(((e[0]-t0[0])/20).toFixed(2)),e[1],e[0]-t0[0]]):[]};
 });
 return frames;
}
const O=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',true);
const C=run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),path.join(__dirname,'symbols_fw.json'),false);
let nd=0;
for(let i=0;i<Math.min(O.length,C.length);i++){
 const o=O[i].tail,c=C[i].tail;
 const so=JSON.stringify(o.map(x=>x[1])), sc=JSON.stringify(c.map(x=>x[1]));
 console.log('frame',i,'period O/C',O[i].period&&O[i].period.toFixed(2),C[i].period&&C[i].period.toFixed(2),'tail lens',o.length,c.length);
 for(let k=0;k<Math.max(o.length,c.length);k++){
  const oe=o[k],ce=c[k];
  if(!oe||!ce||oe[1]!==ce[1]||oe[0]!==ce[0]){
   nd++;
   console.log('  diff k='+k,'O',oe&&oe[1]+'@'+oe[0]+'us(+' +oe[2]+'cyc)','C',ce&&ce[1]+'@'+ce[0]+'us(+' +ce[2]+'cyc)',
     oe&&ce?('delta_us='+(ce[0]-oe[0]).toFixed(2)+' delta_cyc='+(ce[2]-oe[2])):'');
  }
 }
}
console.log('tail event diffs:',nd);
