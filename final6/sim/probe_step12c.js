/* Oracle-only: registers at detection block 0x2CBC..0x2D42 around stimulus switch.
 * Hooks: 0x2CD4 (limit/iron load), 0x2CFE (compare lhs vs thr), 0x2D06 (sig set), 0x2D22 (after).
 *   node probe_step12c.js [amp] [decay]
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
 if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
 for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const amp=+(process.argv[2]||400), dec=+(process.argv[3]||9.5);
const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep,skipDataSeed:true});
Object.assign(s.stim,{fbSatUs:10,fbAmp:amp,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
const d=s.cpu.data, u16=a=>d[a]|(d[a+1]<<8), R=n=>d[n];
let cur=null;
s.pcWatch=new Map();
const on=(addr,fn)=>s.pcWatch.set(addr>>1,fn);
on(0x2cbc,c=>{const t=c.cycles/20000; if(t>13800&&t<14600){cur={t:+t.toFixed(1),avg:R(2)|(R(3)<<8),thr:R(10)|(R(11)<<8),neg:R(17),limit:u16(0x61d),iron:u16(0x61b),flag062B:d[0x62b]}; console.log('2CBC t='+cur.t+' avg='+cur.avg+' thr='+cur.thr+' neg(r17)='+cur.neg+' limit[061D]='+cur.limit+' iron[061B]='+cur.iron);}});
on(0x2cfe,c=>{const t=c.cycles/20000; if(t>13800&&t<14600){const lhs=R(26)|(R(27)<<8); console.log('  2CFE t='+t.toFixed(1)+' lhs(r26)='+lhs+' thr='+cur.thr+' lhs<thr='+(lhs<cur.thr)+' avg+150+3neg='+((cur.avg+150+3*cur.neg)&0xffff)+' avg-150+3neg='+((cur.avg-150+3*cur.neg)&0xffff));}});
on(0x2d06,c=>{const t=c.cycles/20000; if(t>13800&&t<14600)console.log('  2D06 SIG-SET t='+t.toFixed(1));});
on(0x2d22,c=>{const t=c.cycles/20000; if(t>13800&&t<14600)console.log('  2D22 after-sig t='+t.toFixed(1)+' sig[053F]='+u16(0x53f)+' iron[061B]='+u16(0x61b));});
for(let t=0;t<14600;t+=50){s.advance(50); if(Math.abs(s.cpu.cycles/20000-14000)<25 && s.stim.fbDecay===10) s.stim.fbDecay=dec;}
