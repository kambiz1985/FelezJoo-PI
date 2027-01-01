/* Step 9.3a-13: OCR2A(0xB3)/TCCR2A(0xB0)/TCCR2B(0xB1) write sequences, both images.
 * Phases: (a) first search frames after entry, (b) idle, (c) target (cmp_target timing).
 *   node probe_step13.js [amp] [decay]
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
function run(hex,sym,label){
 const s=new FelezSim({hex,symbols:sym,eeprom:eep.slice(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:amp,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const ev=[];
 for(const a of [0xB0,0xB1,0xB3]){const h=s.cpu.writeHooks[a];
   s.cpu.writeHooks[a]=(v,o,addr,m)=>{ev.push([s.cpu.cycles,a,v&0xff]); return h?h(v,o,addr,m):undefined;};}
 for(let t=0;t<14000;t+=50)s.advance(50);
 s.stim.fbDecay=dec;
 for(let t=0;t<3000;t+=50)s.advance(50);
 const seg=(t0,t1,name)=>{const w=ev.filter(e=>e[0]>=t0*20000&&e[0]<t1*20000);
   console.log(label,name,'writes='+w.length);
   return w;};
 const a=seg(10500,11600,'entry10500-11600');
 console.log(' ',a.slice(0,40).map(e=>((e[0]/20000)-10500).toFixed(1)+':'+({0xb0:'A',0xb1:'B',0xb3:'O'}[e[1]])+e[2]).join(' '));
 const b=seg(13000,14000,'idle13000-14000');
 console.log(' ',b.slice(0,30).map(e=>((e[0]/20000)-13000).toFixed(1)+':'+({0xb0:'A',0xb1:'B',0xb3:'O'}[e[1]])+e[2]).join(' '));
 const c=seg(14000,15000,'target14000-15000');
 console.log(' ',c.slice(0,40).map(e=>((e[0]/20000)-14000).toFixed(1)+':'+({0xb0:'A',0xb1:'B',0xb3:'O'}[e[1]])+e[2]).join(' '));
 return {ev,a,b,c};
}
const O=run(X+'/x3_reference/x3_335_firmware_full.hex',X+'/sim/symbols_x3.json','ORACLE');
const C=run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),symf,'CLONE');
function cmpSeq(o,c,name){
 const os=o.map(e=>e[1]+':'+e[2]), cs=c.map(e=>e[1]+':'+e[2]);
 let n=0; while(n<Math.min(os.length,cs.length)&&os[n]===cs[n])n++;
 console.log(name,'common prefix (addr:val) =',n,'of',os.length,'/',cs.length);
 if(os.length!==cs.length||n<os.length){console.log(' first diff at',n,'O:',os.slice(Math.max(0,n-2),n+4).join(' '),' C:',cs.slice(Math.max(0,n-2),n+4).join(' '));}
 // time diffs over common prefix
 let mx=0,exact=0; for(let i=0;i<n;i++){const dt=Math.abs(o[i][0]-c[i][0]); if(o[i][0]===c[i][0])exact++; mx=Math.max(mx,dt);}
 console.log(' time: exact',exact+'/'+n,'max |dt| cycles='+mx+' ('+(mx/20000).toFixed(2)+'ms)');
}
cmpSeq(O.a,C.a,'entry');
cmpSeq(O.b,C.b,'idle');
cmpSeq(O.c,C.c,'target');
