/* Step 9.3a-12: around the cmp_target stimulus switch (t=14000ms, decay 10 -> argv),
 * record per-frame entry cycles, thr/avg/sum, stage (clone), bar and LCD row1
 * changes in both images. Also records first search-frame entry times.
 *   node probe_step12.js [amp] [decay]
 */
const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
const eep=loadEep();
const amp=+(process.argv[2]||400), dec=+(process.argv[3]||9.5);
const symf=path.join(__dirname,'symbols_fw.json');
const sc=JSON.parse(fs.readFileSync(symf,'utf8')).addr;
function state(s,isOrig){
 const d=s.cpu.data, dv=s.cpu.dataView, u16=a=>dv.getUint16(a,true);
 if(isOrig){const Y=d[28]|(d[29]<<8);
  return {sum:u16(Y+42),thr:d[10]|(d[11]<<8),avg:d[2],idx:d[0x62a],bar:d[0x62b],iron:u16(0x61b),sig:u16(0x53f)};}
 return {sum:s.cpu.dataView.getUint16(sc.sum,true),avg:d[sc.avg],thr:u16(sc.thr),idx:d[sc.idx],bar:d[sc.bar],iron:u16(sc.iron),sig:d[sc.stage]===0?-1:-1};
}
function run(hex,sym,isOrig,label){
 const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:amp,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const frames=[]; // cycles of frame-top entries (after baseline frames too)
 s.pcWatch=new Map([[ (isOrig?0x2854>>1:sc.fj_frame>>1), c=>frames.push(c.cycles) ]]);
 const rows=[];
 let prevRow='', prevSt='';
 for(let t=0;t<15000;t+=5){
   s.advance(5);
   if(Math.abs(t-13995)<1){ /* switch happens between this and next 5ms */ }
   if(t===13995){ s.stim.fbDecay=dec; }
   if(t>=13900){
     const row=s.lcd.grid[1].join('');
     const st=state(s,isOrig);
     const key=[st.sum,st.thr,st.avg,st.bar,st.iron].join('/');
     if(row!==prevRow||key!==prevSt){
       rows.push({t:t+5,rowText:row,st,cyc:s.cpu.cycles,frameIdx:frames.length-1});
       prevRow=row; prevSt=key;
     }
   }
 }
 const rel=frames.map(c=>+((c-frames[0])/20000).toFixed(2));
 // frames near switch: cycle of switch = 14000ms*20000
 const sw=14000*20000;
 const near=frames.filter(c=>c>sw-500000&&c<sw+600000).map(c=>((c-sw)/20000).toFixed(1)+'ms');
 console.log('==',label,'first frames(ms rel):',rel.slice(0,8).join(', '));
 console.log('==',label,'frame entries near switch (rel ms):',near.join(', '));
 console.log('==',label,'changes t>=13900 (5ms sampling):');
 for(const r of rows) console.log(' t='+r.t+' frame#'+r.frameIdx+' sum='+r.st.sum+' avg='+r.st.avg+' thr='+r.st.thr+' bar='+r.st.bar+' iron='+r.st.iron+' LCD1='+JSON.stringify(r.rowText));
 return {frames,rows};
}
run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',true,'ORACLE');
run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),symf,false,'CLONE');
