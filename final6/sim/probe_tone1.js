/* Tone 1..8 OCR2A formula: at the sts OCR2A (oracle 0x36F8) read r17, [0x053D]
 * (mag) and the written value. Clone: watch its audio via write hook + read mag
 * symbol. Also lowbatt beep timing (0x1F50) when argv[2]=='low'.
 *   node probe_tone1.js [low]
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const base=loadEep();
const symf=path.join(__dirname,'symbols_fw.json');
const OH=X+'/x3_reference/x3_335_firmware_full.hex', OS=X+'/sim/symbols_x3.json';
const CH=path.join(__dirname,'../hex/x3_335_clone_final.hex');

if(process.argv[2]==='low'){
 for(const [label,hex,sym] of [['ORACLE',OH,OS],['CLONE',CH,symf]]){
  const s=new FelezSim({hex,symbols:sym,eeprom:base.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:10.0});
  const ev=[];
  for(const a of [0xB0,0xB1,0xB3]){const h=s.cpu.writeHooks[a];
    s.cpu.writeHooks[a]=(v,o,addr,m)=>{ev.push([(s.cpu.cycles/20000).toFixed(1),({0xb0:'A',0xb1:'B',0xb3:'O'}[a]),v&0xff]); return h?h(v,o,addr,m):undefined;};}
  for(let t=0;t<20000;t+=50)s.advance(50);
  const w=ev.filter(e=>e[0]>14000);
  console.log(label,'lowbatt writes>14s:',w.length);
  console.log(' ',w.slice(0,60).map(e=>e[0]+':'+e[1]+e[2]).join(' '));
  let prev=null,gaps=[];
  for(const e of w){ if(prev!=null) gaps.push(Math.round((+e[0]-prev)*10)/10); prev=+e[0]; }
  console.log(' gaps:',gaps.slice(0,40).join(','));
 }
 process.exit(0);
}
// tone 1 formula probe
{
 const e=base.slice(); e[10]=1;
 const s=new FelezSim({hex:OH,symbols:OS,eeprom:e,skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const rows=[];
 s.pcWatch=new Map([[0x36F8>>1,(cpu)=>{rows.push({r17:cpu.data[17],mag:cpu.data[0x53D]|(cpu.data[0x53E]<<8),ocr:cpu.data[0xB3],n0627:cpu.data[0x627],n0625:cpu.data[0x625]});}]]);
 for(let t=0;t<14000;t+=50)s.advance(50);
 s.stim.fbDecay=9.5;
 for(let t=0;t<2000;t+=50)s.advance(50);
 console.log('ORACLE tone1 rows (r17,mag,ocr,[0627],[0625]):');
 for(const r of rows.slice(0,8))console.log(r);
}
{
 const e=base.slice(); e[10]=1;
 const s=new FelezSim({hex:CH,symbols:symf,eeprom:e,skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const rows=[]; const h=s.cpu.writeHooks[0xB3];
 s.cpu.writeHooks[0xB3]=(v,o,addr,m)=>{rows.push({mag:s.cpu.data[0x37F]|(s.cpu.data[0x380]<<8),negth:s.cpu.data[0x573],ocr:v&0xff}); return h?h(v,o,addr,m):undefined;};
 for(let t=0;t<14000;t+=50)s.advance(50);
 s.stim.fbDecay=9.5;
 for(let t=0;t<2000;t+=50)s.advance(50);
 console.log('CLONE tone1 rows (mag,ocr) first target writes:');
 console.log(rows.slice(0,10));
}
