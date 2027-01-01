const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require(X+'/sim/felezsim.js');
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
const sym=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
for(const l of fs.readFileSync('../fw/fw.sym','utf8').split(/\r?\n/)){
  const m=l.match(/^([0-9a-f]{8})\s+\S\s+(s_mean|s_id|s_histn|s_refv)$/);
  if(m) sym[m[2]]=(parseInt(m[1],16)-0x800000)&0xFFFF;
}
function mk(hex,s,isOrig,pc,lab){const o={hex,eeprom:eep.slice(),skipDataSeed:true};if(s)o.symbols=s;const x=new FelezSim(o);
  Object.assign(x.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,tgt:null,batVolts:16.5});
  x.rows=[];
  x.pcWatch=new Map([[pc>>1,(c)=>{const d=c.data,Y=d[28]|(d[29]<<8),u=a=>d[a]|(d[a+1]<<8);
    const q=isOrig?[u(Y+0x166),u(Y+0x168),u(Y+50),u(Y+48),u(Y+0x16a)]
                  :[u(sym.s_mean+4),u(sym.s_mean+2),u(sym.s_refv),u(sym.s_refv+2),u(sym.s_mean)];
    x.rows.push(q);
  }]]); return x;}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',true,0x2854,'o');
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',false,sym.fj_frame,'c');
for(let t=0;t<12500;t+=250){o.advance(250);c.advance(250);}
o.stim.tgt={amp:60,tau:90,sign:-1};c.stim.tgt={amp:60,tau:90,sign:-1};
const ow=[],cw=[];
for(let k=0;k<8;k++){
  o.advance(70);c.advance(70);
  ow.push(o.lcd.grid[0].join('').replace(/ /g,'.')); cw.push(c.lcd.grid[0].join('').replace(/ /g,'.'));
}
console.log('frame: o[md2/a/ref0/ref1/c] | c[...]');
for(let k=0;k<8;k++) console.log(k, o.rows[o.rows.length-8+k].join('/'), ow[k], '|', c.rows[c.rows.length-8+k].join('/'), cw[k]);
