/* Clone side of probe_0xf10: lcdByte stream around menu entry/exit glyph loads.
 *   node probe_0xf10_clone.js
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
 if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
 for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:path.join(__dirname,'symbols_fw.json'),eeprom:eep.slice(),skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
let on=false, stream=[], marks=[];
const orig=s.lcdByte.bind(s);
s.lcdByte=(b,rs)=>{stream.push((rs?'D':'C')+b.toString(16).padStart(2,'0')); return orig(b,rs);};
const adv=ms=>{for(let t=0;t<ms;t+=50)s.advance(50);};
function scenario(label,nav){
 stream=[]; marks.push(label+' start idx='+stream.length);
 adv(12000);
 const m0=stream.length;
 s.key('OK',true); adv(150); s.key('OK',false); adv(700);
 console.log(label,'menu-entry glyph stream:',stream.slice(m0,m0+40).join(' '));
 for(const k of nav){s.key(k,true); adv(200); s.key(k,false); adv(300);}
 const m1=stream.length;
 s.key('OK',true); adv(200); s.key('OK',false); adv(2500);
 console.log(label,'exit glyph stream head:',stream.slice(m1,m1+24).join(' '));
 console.log(label,'final LCD:',JSON.stringify(s.lcdText()));
}
scenario('UNCHANGED',[]);
