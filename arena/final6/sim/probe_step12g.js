/* cmp_target-identical chunking (200ms to 14000, then 50ms). Per-frame detection
 * records: oracle hooks 0x2CBC/0x2D06; clone stage writes + dbg avg/sum + iron/sig.
 *   node probe_step12g.js [amp] [decay]
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const eep=loadEep(); const amp=+(process.argv[2]||400), dec=+(process.argv[3]||9.5);
const symf=path.join(__dirname,'symbols_fw.json'); const sc=JSON.parse(fs.readFileSync(symf,'utf8')).addr;
// oracle
{
 const s=new FelezSim({hex:X+'/x3_reference/x3_335_firmware_full.hex',symbols:X+'/sim/symbols_x3.json',eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:amp,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const d=s.cpu.data,u16=a=>d[a]|(d[a+1]<<8); let sigset=false;
 s.pcWatch=new Map();
 s.pcWatch.set(0x2cbc>>1,c=>{const t=c.cycles/20000; if(t>13800&&t<14700)console.log('O det t='+t.toFixed(1)+' avg='+(d[2]|d[3]<<8)+' thr='+(d[10]|d[11]<<8)+' ironOld='+u16(0x61b)+' limit='+u16(0x61d));});
 s.pcWatch.set(0x2d06>>1,c=>{const t=c.cycles/20000; if(t>13800&&t<14700)console.log('O SIGSET t='+t.toFixed(1));});
 for(let t=0;t<14000;t+=200)s.advance(200); s.stim.fbDecay=dec;
 for(let t=0;t<700;t+=50)s.advance(50);
}
// clone
{
 const s=new FelezSim({hex:path.join(__dirname,'../hex/x3_335_clone_final.hex'),symbols:symf,eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:amp,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const d=s.cpu.data,u16=a=>d[a]|(d[a+1]<<8); const ST=sc.stage; let lastStage=0;
 const h=s.cpu.writeHooks[ST];
 s.cpu.writeHooks[ST]=(v,o,a,m)=>{ if(v===2){const t=s.cpu.cycles/20000; if(t>13800&&t<14700)console.log('C sumdone t='+t.toFixed(1)+' sum='+u16(sc.sum)+' avg(dbg prev)='+u16(sc.avg)+' thr='+u16(sc.thr)+' iron='+u16(sc.iron));} return h?h(v,o,a,m):undefined;};
 // sig is fj_s[4]; find via fj_sig_u8? fj_sig_u8 mirrors s_sig after detection; hook its writes
 const frames=[];
 for(let t=0;t<14000;t+=200)s.advance(200); s.stim.fbDecay=dec;
 for(let t=0;t<700;t+=50){s.advance(50); const tt=14000+t+50; if(tt>13800) console.log('C sample t='+tt+' LCD1='+JSON.stringify(s.lcd.grid[1].join(''))+' OCR2A='+d[0xb3]+' TCCR2A='+d[0xb0]);}
}
