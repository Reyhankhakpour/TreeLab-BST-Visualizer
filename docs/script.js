'use strict';
class Node { constructor(data){this.data=data;this.left=null;this.right=null;} }
class BST {
 constructor(){this.root=null;}
 insert(value){if(!this.root){this.root=new Node(value);return true;}let p=this.root;while(true){if(value===p.data)return false;let side=value<p.data?'left':'right';if(!p[side]){p[side]=new Node(value);return true;}p=p[side];}}
 path(value){let p=this.root,a=[];while(p){a.push(p);if(p.data===value)break;p=value<p.data?p.left:p.right;}return a;}
 remove(value){let found=false;function del(p,v){if(!p)return null;if(v<p.data)p.left=del(p.left,v);else if(v>p.data)p.right=del(p.right,v);else{found=true;if(!p.left)return p.right;if(!p.right)return p.left;let s=p.right;while(s.left)s=s.left;p.data=s.data;p.right=del(p.right,s.data);}return p;}this.root=del(this.root,value);return found;}
 traverse(order){let a=[];function walk(p){if(!p)return;if(order==='preorder')a.push(p);walk(p.left);if(order==='inorder')a.push(p);walk(p.right);if(order==='postorder')a.push(p);}if(order==='level'){let q=this.root?[this.root]:[];for(let i=0;i<q.length;i++){let p=q[i];a.push(p);if(p.left)q.push(p.left);if(p.right)q.push(p.right);}}else walk(this.root);return a;}
 stats(){function visit(p){if(!p)return {n:0,h:0,l:0,b:true};let a=visit(p.left),b=visit(p.right);return {n:1+a.n+b.n,h:1+Math.max(a.h,b.h),l:!p.left&&!p.right?1:a.l+b.l,b:a.b&&b.b&&Math.abs(a.h-b.h)<=1};}return visit(this.root);}
}
const tree=new BST(), $=id=>document.getElementById(id), svg=$('tree'), input=$('value');let visited=new Set(),current=null,busy=false,zoom=1,fit=true;
function say(t){$('result').textContent=t;}
function el(tag,attrs,text){let e=document.createElementNS('http://www.w3.org/2000/svg',tag);for(let [k,v] of Object.entries(attrs))e.setAttribute(k,v);if(text!==undefined)e.textContent=text;svg.append(e);return e;}
function draw(){let s=tree.stats();$('nodes').textContent=s.n;$('height').textContent=s.h;$('leaves').textContent=s.l;$('balanced').textContent=s.b?'Yes':'No';svg.replaceChildren();let w=Math.max(320,$('viewport').clientWidth,s.n*72+40),h=Math.max(340,s.h*85+30);let scale=fit?Math.min(1,$('viewport').clientWidth/w,$('viewport').clientHeight/h):zoom;svg.setAttribute('width',Math.max(1,w*scale));svg.setAttribute('height',Math.max(1,h*scale));svg.setAttribute('viewBox',`0 0 ${w} ${h}`);if(!tree.root){el('text',{x:w/2,y:160,'text-anchor':'middle',fill:'#665a60'},'Your tree is empty');return;}let pos=new Map(),i=0;function place(p,d){if(!p)return;place(p.left,d+1);pos.set(p,[w/2+(i++-(s.n-1)/2)*72,45+d*85]);place(p.right,d+1);}place(tree.root,0);for(let [p,[x,y]] of pos){for(let c of [p.left,p.right])if(c){let [a,b]=pos.get(c);el('line',{x1:x,y1:y,x2:a,y2:b,stroke:'#9b8a98','stroke-width':2});}}for(let [p,[x,y]] of pos){el('circle',{cx:x,cy:y,r:28,fill:p===current?'#ffe19a':visited.has(p)?'#9edbb6':busy?'#ded6e7': ['#c9b1ed','#f4b3cb','#b8ddf1','#bde4cf'][Math.round((y-45)/85)%4],stroke:'#aa96ba','stroke-width':1.5});el('text',{x,y:y+4,'text-anchor':'middle',fill:'#493956','font-size':String(p.data).length>6?10:14,'font-weight':600},p.data);}}
function reset(){visited.clear();current=null;}
function value(){let v=Number(input.value);if(input.value.trim()===''||!Number.isSafeInteger(v)||v < -2147483648 || v > 2147483647){say('Enter an integer between -2147483648 and 2147483647.');return null;}return v;}
function lock(on){busy=on;document.querySelectorAll('button').forEach(b=>b.disabled=on);input.disabled=on;}
async function animate(path,label,success=true){if(!path.length){say('Tree is empty!');return;}reset();lock(true);try{for(let p of path){current=p;draw();say(label+': '+[...visited,p].map(n=>n.data).join(' → '));await new Promise(r=>setTimeout(r,450));visited.add(p);}current=null;if(!success)visited.clear();draw();say(label+': '+path.map(n=>n.data).join(' → ')+(success?'':' — Not found'));}finally{lock(false);}}
$('form').addEventListener('submit',e=>{e.preventDefault();if(busy)return;let v=value();if(v===null)return;if(tree.stats().n>=100){say('The web demo supports up to 100 nodes.');return;}reset();say(tree.insert(v)?`Inserted ${v}`:`${v} already exists`);draw();input.select();input.focus();});
document.querySelectorAll('[data-action]').forEach(b=>b.addEventListener('click',()=>{if(busy)return;let a=b.dataset.action;if(extra(a))return;if(a==='search'||a==='delete'){let v=value();if(v===null)return;if(a==='search'){let p=tree.path(v);animate(p,'Search',p.at(-1)?.data===v);}else{reset();say(tree.remove(v)?`Deleted ${v}`:`${v} not found`);draw();}}else if(a==='clear'||a==='example'){reset();tree.root=null;if(a==='example')[40,10,70,5,39,45,85,0,43,46,75,86,42].forEach(v=>tree.insert(v));draw();say(a==='clear'?'Tree cleared.':'Example tree loaded.');}else if(a==='min'||a==='max'){let p=tree.root,path=[];while(p){path.push(p);p=a==='min'?p.left:p.right;}animate(path,a==='min'?'Minimum path':'Maximum path');}else animate(tree.traverse(a),{inorder:'Inorder',preorder:'Preorder',postorder:'Postorder',level:'Level Order'}[a]);}));window.addEventListener('resize',draw);draw();

function extra(a){
 if(a==='random'){
  let raw=prompt('Number of nodes (1–100):','10');if(raw===null)return true;
  let n=Number(raw);if(!Number.isInteger(n)||n<1||n>100){say('Enter a number from 1 to 100.');return true;}
  let values=Array.from({length:100},(_,i)=>i);for(let i=99;i>0;i--){let j=Math.floor(Math.random()*(i+1));[values[i],values[j]]=[values[j],values[i]];}
  tree.root=null;values.slice(0,n).forEach(v=>tree.insert(v));reset();fit=true;draw();say('Random tree generated!');return true;
 }
 if(a==='balance'){
  if(!tree.root){say('Tree is empty!');return true;}let old=tree.stats().h,values=tree.traverse('inorder').map(p=>p.data);tree.root=null;
  function build(l,r){if(l>r)return;let m=Math.floor((l+r)/2);tree.insert(values[m]);build(l,m-1);build(m+1,r);}build(0,values.length-1);reset();fit=true;draw();say(`Tree balanced! Height: ${old} → ${tree.stats().h}`);return true;
 }
 if(a==='save'){
  if(!tree.root){say('Tree is empty!');return true;}let blob=new Blob([tree.traverse('preorder').map(p=>p.data).join(' ')+'\n'],{type:'text/plain'});let url=URL.createObjectURL(blob),link=document.createElement('a');link.href=url;link.download='my_tree.txt';document.body.append(link);link.click();link.remove();setTimeout(()=>URL.revokeObjectURL(url),1000);say('Tree file prepared for download.');return true;
 }
 if(a==='load'){$('file').click();return true;}
 if(['in','out','fit'].includes(a)){
  if(a==='fit')fit=true;else{if(fit){zoom=Number(svg.getAttribute('width'))/Number(svg.getAttribute('viewBox').split(' ')[2]);fit=false;}zoom=Math.max(.02,Math.min(4,zoom*(a==='in'?1.2:1/1.2)));}draw();return true;
 }return false;
}
$('file').addEventListener('change',async e=>{
 let file=e.target.files[0];e.target.value='';if(!file||busy)return;lock(true);
 try{if(file.size>100000)throw Error('File is too large.');let raw=(await file.text()).trim(),tokens=raw?raw.split(/\s+/):[];
 if(tokens.length>100||tokens.some(t=>!/^[-+]?\d+$/.test(t)||Number(t)<-2147483648||Number(t)>2147483647))throw Error('Invalid file or more than 100 nodes.');
 let next=new BST();for(let t of tokens)if(!next.insert(Number(t)))throw Error('Duplicate values in file.');tree.root=next.root;reset();fit=true;draw();say('Tree loaded successfully!');
 }catch(err){say('Load failed: '+err.message);}finally{lock(false);}
});
