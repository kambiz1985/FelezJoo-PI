const fs=require('fs');
const X='/workspace/project/FelezJoo-PI/firmware/x3clone';
const {FelezSim}=require(X+'/sim/felezsim.js');
const symF=JSON.parse(fs.readFileSync('symbols_fw.json','utf8')).addr;
const eep=new Uint8Array(1024).fill(255);
for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;
  const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)eep[a+i]=parseInt(l.substr(9+2*i,2),16);}
function mk(hex,sym,framePc,addr){
  const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
  Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5,tgt:null});
  s.f=0; s.log=[];
  const w=a=>s.cpu.data[a]|(s.cpu.data[a+1]<<8);
  s.pcWatch=new Map([[framePc>>1,()=>{s.f++;
    s.log.push({f:s.f, mean:[w(addr.m0),w(addr.m1),w(addr.m2)],
                refv:[w(addr.r0),w(addr.r1),w(addr.r2)],
                sig:w(addr.sig), thr:addr.thr?w(addr.thr):0, lcd:s.lcd.grid.map(r=>r.join('')).join('|')});
  }]]);
  return s;
}
const o=mk(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json',0x2854,
           {m0:0x03F3,m1:0x03F1,m2:0x03EF,r0:0x02BB,r1:0x02B9,r2:0x02B7,sig:0x053F,thr:0});
const c=mk('/workspace/project/FelezJoo-PI/final5/hex/x3_335_clone.hex','symbols_fw.json',symF.fj_frame,
           {m0:symF.mean,m1:symF.mean+2,m2:symF.mean+4,r0:symF.refv,r1:symF.refv+2,r2:symF.refv+4,sig:symF.s_sig,thr:symF.thr});
const g=s=>s.lcd.grid.map(r=>r.join(''));
for(let t=0;t<15000;t+=200){o.advance(200);c.advance(200);}
o.key('OK',true); c.key('OK',true); o.advance(120); c.advance(120);
o.key('OK',false); c.key('OK',false); o.advance(400); c.advance(400);
for(let k=0;k<3;k++){
  o.key('DOWN',true); c.key('DOWN',true); o.advance(150); c.advance(150);
  o.key('DOWN',false); c.key('DOWN',false); o.advance(300); c.advance(300);
}
o.key('RIGHT',true); c.key('RIGHT',true); o.advance(150); c.advance(150);
o.key('RIGHT',false); c.key('RIGHT',false); o.advance(300); c.advance(300);
o.key('OK',true); c.key('OK',true); o.advance(150); c.advance(150);
o.key('OK',false); c.key('OK',false);
const f0o=o.f, f0c=c.f;
o.advance(6000); c.advance(6000);
const lo=o.log.filter(e=>e.f>f0o-1), lc=c.log.filter(e=>e.f>f0c-1);
for(let i=0;i<Math.min(lo.length,lc.length)&&i<8;i++){
  const a=lo[i], b=lc[i];
  console.log(`f${a.f}: o mean ${a.mean} refv ${a.refv} sig ${a.sig} thr ${a.thr} | c mean ${b.mean} refv ${b.refv} sig ${b.sig} thr ${b.thr}`);
  console.log(`      o ${JSON.stringify(g({lcd:{grid:a.lcd.split('|').map(s=>s.split(''))}}))}`.slice(0,60));
  console.log(`      o "${a.lcd}"\n      c "${b.lcd}"`);
}
