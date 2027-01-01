const fs=require('fs'),path=require('path');
const X=path.join(__dirname,'../../firmware/x3clone');
const {FelezSim}=require('./felezsim.js');
function loadEep(){const e=new Uint8Array(1024).fill(255);
 for(const l of fs.readFileSync(X+'/x3_reference/x3_335_eeprom_full.hex','utf8').split(/\r?\n/)){
  if(l[0]!==':'||l.substr(7,2)!=='00')continue;const n=parseInt(l.substr(1,2),16),a=parseInt(l.substr(3,4),16);
  for(let i=0;i<n;i++)e[a+i]=parseInt(l.substr(9+2*i,2),16);}return e;}
function run(hex,sym,label){
 const s=new FelezSim({hex,symbols:sym,eeprom:loadEep(),skipDataSeed:true});
 Object.assign(s.stim,{fbSatUs:10,fbAmp:400,fbDecay:10,fbSign:-1,noise:0,batVolts:16.5});
 const ev=[]; const o=s.lcdByte.bind(s); let armed=false;
 s.lcdByte=(b,rs)=>{ if(armed)ev.push([+(s.cpu.cycles/20000).toFixed(1),rs?'D':'C',b]); return o(b,rs); };
 const adv=ms=>{for(let t=0;t<ms;t+=10)s.advance(10);};
 adv(14000); s.key('OK',true); adv(120); s.key('OK',false);
 for(let i=0;i<40;i++){ if(s.lcdText()[1].includes('About'))break; s.key('DOWN',true); adv(200); s.key('DOWN',false); adv(300); }
 ev.length=0; armed=true; const t0=s.cpu.cycles/20000;
 s.key('RIGHT',true); adv(17000); s.key('RIGHT',false); adv(500); armed=false;
 const bursts=[]; let cur=[];
 for(const e of ev){ if(cur.length&&e[0]-cur[cur.length-1][0]>20){bursts.push(cur);cur=[];} cur.push(e); }
 if(cur.length)bursts.push(cur);
 console.log('==',label,'bursts',bursts.length);
 bursts.forEach((b,i)=>{ const txt=b.filter(e=>e[1]==='D').map(e=>String.fromCharCode(e[2])).join('');
   if(txt.includes('METALL')||txt.includes('Password')||txt.includes('OFF')||i<2) console.log(i,'+'+(b[0][0]-t0).toFixed(0),'ms','"'+txt.slice(0,40)+'"'); });
 console.log(label,'final',JSON.stringify(s.lcdText()));
}
run(path.join(__dirname,'../hex/x3_335_clone_final.hex'),path.join(__dirname,'symbols_fw.json'),'CLONE-HOLD');
