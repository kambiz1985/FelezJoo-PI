/* Compare oracle vs clone with a target applied after balance:
 * LCD text, audio registers (TCCR2A/B, OCR2A) and backlight (OCR0A). */
const fs=require('fs'), path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym){const s=new FelezSim({hex,symbols:sym,eeprom:eep,skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});return s;}
const args=process.argv.slice(2).map(Number);
const [amp=400,dec=9.5,t0=14000,t1=3000]=[args[0]||400,args[1]||9.5,args[2]||14000,args[3]||3000];
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json');
const c=mk(path.join(__dirname,'../hex/x3_335_clone_final.hex'),path.join(__dirname,'symbols_fw.json'));
o.stim.fbAmp=amp; c.stim.fbAmp=amp;
for(let t=0;t<t0;t+=200){o.advance(200);c.advance(200);}
o.stim.fbDecay=dec; c.stim.fbDecay=dec;
let lcd=0,aud=0,rows=[];
for(let t=0;t<t1;t+=50){
  o.advance(50); c.advance(50);
  const ro=o.lcd.grid.map(r=>r.join('')).join('|'), rc=c.lcd.grid.map(r=>r.join('')).join('|');
  if(ro!==rc){lcd++; if(rows.length<6)rows.push([t/1000,ro,rc]);}
  const A=(s)=>[s.cpu.data[0xB0],s.cpu.data[0xB1],s.cpu.data[0xB3],s.cpu.data[0x27]];
  const a=A(o),b=A(c);
  if(a.join()!==b.join()){aud++; if(aud<6)console.log('audio diff t='+t/1000,a,b);}
}
console.log('amp',amp,'decay',dec,'LCD diffs',lcd,'audio diffs',aud);
for(const r of rows) console.log(' t='+r[0], JSON.stringify(r[1]), ' vs ', JSON.stringify(r[2]));
console.log('final LCD o:', JSON.stringify(o.lcd.grid.map(r=>r.join(''))));
console.log('final LCD c:', JSON.stringify(c.lcd.grid.map(r=>r.join(''))));
