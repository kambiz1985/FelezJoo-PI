const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function run(hex,sym,N){
  const opt={hex,eeprom:eep.slice(),skipDataSeed:true}; if(sym)opt.symbols=sym;
  const s=new FelezSim(opt);
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  const seq=[]; const h=s.cpu.writeHooks[0x7a];
  s.cpu.writeHooks[0x7a]=(v,o,a,m)=>{const old=s.cpu.data[0x7a];
    if(((v^old)&0x40)&&(v&0x40)&&seq.length<N) seq.push([s.cpu.pc<<1, s.cpu.data[0x7c]&0x0f]);
    return h&&h(v,o,a,m);};
  const t0=Date.now();
  while(seq.length<N && Date.now()-t0<60000) s.advance(1);
  return seq;
}
const N=400;
const o=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',N);
const c=run('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',N);
console.log('oracle n='+o.length+' clone n='+c.length);
for(let i=0;i<Math.min(o.length,c.length);i++){
  const same=(o[i][1]===c[i][1]);
  if(o[i][1]!==0||c[i][1]!==0) console.log(i,'o pc=0x'+o[i][0].toString(16)+' ch'+o[i][1],'| c pc=0x'+c[i][0].toString(16)+' ch'+c[i][1], same?'':'  <<< CH DIFF');
}
