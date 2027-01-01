const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym,pc){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});
  s.rise=[]; s.frames=[];
  s.watch=pc;
  return s;
}
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854);
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame);
// sample PB2 (TX) each small step and record rising edges + frame entries
function run(s,pc){
  const step=20; const edges=[],frames=[]; let last=(s.cpu.data[0x25]>>2)&1;
  for(let i=0;i<120000;i++){
    const pcNow=s.cpu.pc>>1;
    if(pcNow===pc) frames.push(s.cpu.cycles);
    s.advance(1);
    const v=(s.cpu.data[0x25]>>2)&1;
    if(v&&!last) edges.push(s.cpu.cycles);
    last=v;
    if(edges.length>25) break;
  }
  return {edges,frames};
}
const ro=run(o,0x2854), rc=run(c,symF.fj_frame);
const d=a=>a.slice(1).map((v,i)=>v-a[i]);
console.log('o edges',ro.edges.slice(2,8));
console.log('c edges',rc.edges.slice(2,8));
console.log('o periods',d(ro.edges).slice(1,7));
console.log('c periods',d(rc.edges).slice(1,7));
console.log('o frame starts',d(ro.frames).slice(-4));
console.log('c frame starts',d(rc.frames).slice(-4));
