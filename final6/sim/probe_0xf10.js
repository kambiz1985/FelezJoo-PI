/* Step 9.3a-12b: what does 0xF10(index, flashPtr) do on the bus?
 * Oracle only. Two menu-exit scenarios (changed / unchanged), plus boot glyph
 * loads. Records during each 0xF10 call: duration, lcdByte(rs,byte) stream,
 * write counts per data addr 0x20..0xFF, EEPROM writes, grid before/after.
 *   node probe_0xf10.js
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const eep=loadEep();
function mkOracle(recordBoot){
 const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 s.rec={inF10:false,t0:0,lcd:[],wr:new Map(),ee:[],lpms:[],entries:[]};
 const origLcd=s.lcdByte.bind(s);
 s.lcdByte=(b,rs)=>{ if(s.rec.inF10) s.rec.lcd.push([+((s.cpu.cycles-s.rec.t0)/20000).toFixed(2),rs,b]); return origLcd(b,rs); };
 const eb=s.eepromBackend, ow=eb.writeMemory.bind(eb);
 eb.writeMemory=(a,v)=>{ if(s.rec.inF10)s.rec.ee.push([a,v]); return ow(a,v); };
 for(let a=0x20;a<=0xFF;a++){const h=s.cpu.writeHooks[a];
   s.cpu.writeHooks[a]=(v,o,addr,m)=>{ if(s.rec.inF10)s.rec.wr.set(addr,(s.rec.wr.get(addr)||0)+1); return h?h(v,o,addr,m):undefined; };}
 s.pcWatch=new Map();
 s.pcWatch.set(0xF10>>1,c=>{const d=c.data;
   s.rec.entries.push({t:+(c.cycles/20000).toFixed(1),r26:d[26]|d[27]<<8,retPc:((d[0x5d]|d[0x5e]<<8)*2)&0xffff});
   if(!s.rec.inF10){s.rec.inF10=true; s.rec.t0=c.cycles; s.rec.lcd=[]; s.rec.wr.clear(); s.rec.ee=[]; s.rec.grid0=s.lcdText().join('|');}});
 s.pcWatch.set(0xF3C>>1,c=>{const d=c.data; if(s.rec.inF10)s.rec.lpms.push((d[30]|d[31]<<8).toString(16)+':'+d[26].toString(16));});
 s.pcWatch.set(0xF4A>>1,c=>{ if(s.rec.inF10){const dur=(c.cycles-s.rec.t0)/20000;
   console.log(' 0xF10 call dur='+dur.toFixed(2)+'ms gridSame='+(s.rec.grid0===s.lcdText().join('|')));
   console.log('  lcdByte stream (rs,byte):',s.rec.lcd.map(x=>(x[1]?'D':'C')+x[2].toString(16).padStart(2,'0')).join(' '));
   console.log('  lpm reads (addr:byte):',s.rec.lpms.join(' '));
   console.log('  eeprom writes:',JSON.stringify(s.rec.ee));
   const wr=[...s.rec.wr.entries()].sort((a,b)=>b[1]-a[1]).slice(0,8).map(x=>'0x'+x[0].toString(16)+'x'+x[1]).join(' ');
   console.log('  top data writes:',wr);
   s.rec.inF10=false; s.rec.lpms=[];}});
 return s;
}
function scenario(label,nav){
 console.log('==',label);
 const s=mkOracle(false);
 const adv=ms=>{for(let t=0;t<ms;t+=50)s.advance(50);};
 adv(12000);
 s.key('OK',true); adv(150); s.key('OK',false); adv(700);
 for(const k of nav){s.key(k,true); adv(200); s.key(k,false); adv(300);}
 console.log(' before OK LCD:',JSON.stringify(s.lcdText()));
 s.rec.entries.length=0;
 s.key('OK',true); adv(200); s.key('OK',false); adv(2500);
 console.log(' entries:',JSON.stringify(s.rec.entries));
 console.log(' after LCD:',JSON.stringify(s.lcdText()));
}
scenario('UNCHANGED exit (no edit)',[]);
scenario('CHANGED exit (Delay row2 + RIGHT)',['DOWN','DOWN','RIGHT']);
// boot glyph stream: oracle vs clone lcdByte during first 300ms
for(const [label,hex,sym] of [
 ['ORACLE boot',X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json'],
 ['CLONE  boot',path.join(__dirname,'../hex/x3_335_clone_final.hex'),path.join(__dirname,'symbols_fw.json')]]){
 const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const stream=[]; const orig=s.lcdByte.bind(s);
 s.lcdByte=(b,rs)=>{stream.push((rs?'D':'C')+b.toString(16).padStart(2,'0')); return orig(b,rs);};
 s.advance(300);
 console.log(label,'lcdByte first300ms count',stream.length);
 console.log(' ',stream.join(' '));
}
