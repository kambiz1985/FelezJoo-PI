/* Tone settings 1..12 + low-battery beep block (0x1F50): capture OCR2A/TCCR2A/TCCR2B
 * write values in idle and target phases, both images. Tone via EEPROM byte 10 (probe
 * writes eeprom image directly, like probe_menuedit2 does through the menu).
 *   node probe_tones.js
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
const symf=path.join(__dirname,'symbols_fw.json');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const base=loadEep();
function run(hex,sym,tone,bat){
 const e=base.slice(); e[10]=tone;
 const s=new FelezSim({hex,symbols:sym,eeprom:e,skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:bat});
 const wr={0xB0:[],0xB1:[],0xB3:[]};
 for(const a of [0xB0,0xB1,0xB3]){const h=s.cpu.writeHooks[a];
   s.cpu.writeHooks[a]=(v,o,addr,m)=>{wr[a].push(v&0xff); return h?h(v,o,addr,m):undefined;};}
 for(let t=0;t<14000;t+=50)s.advance(50);
 const idleWr=JSON.parse(JSON.stringify(wr));
 s.stim.fbDecay=9.5;
 for(let t=0;t<1500;t+=50)s.advance(50);
 const tgtWr={}; for(const a of [0xB0,0xB1,0xB3])tgtWr[a]=wr[a].slice(idleWr[a].length);
 const uniq=a=>[...new Set(a)];
 return {idle:{B0:uniq(idleWr[0xB0]),B1:uniq(idleWr[0xB1]),B3:uniq(idleWr[0xB3].slice(-30))},
         tgt:{B0:uniq(tgtWr[0xB0]),B1:uniq(tgtWr[0xB1]),B3:uniq(tgtWr[0xB3].slice(0,60))}};
}
const OH=X+'/x3_reference/x3_335_firmware_full.hex', OS=X+'/sim/symbols_x3.json';
const CH=path.join(__dirname,'../hex/x3_335_clone_final.hex');
for(const bat of [16.5,10.0]){
 console.log('=== bat',bat,'===');
 for(let t=1;t<=12;t++){
  const o=run(OH,OS,t,bat), c=run(CH,symf,t,bat);
  const fmt=r=>`idle[B0:${r.idle.B0} B1:${r.idle.B1} B3:${r.idle.B3.slice(0,6)}...n=${r.idle.B3.length}] tgt[B0:${r.tgt.B0} B1:${r.tgt.B1} B3:${r.tgt.B3.slice(0,8)}...]`;
  console.log('tone',t,'O',fmt(o));
  console.log('        C',fmt(c), JSON.stringify(o)===JSON.stringify(c)?'SAME':'DIFF');
 }
}
