{
for(const a of document.querySelectorAll('.film[data-id]'))a.addEventListener('click',e=>{if(e.ctrlKey||e.metaKey||e.shiftKey||a.classList.contains('gra'))return;e.preventDefault();
 const f=document.createElement('iframe');f.src='https://www.youtube-nocookie.com/embed/'+a.dataset.id+'?autoplay=1&rel=0';f.title=a.getAttribute('aria-label');f.allow='autoplay; encrypted-media; picture-in-picture; fullscreen';f.allowFullscreen=true;f.referrerPolicy='strict-origin-when-cross-origin';
 const d=document.createElement('div');d.className='film gra';d.append(f);a.replaceWith(d);f.focus()});
const F=[...document.querySelectorAll('.fra')],K=[...document.querySelectorAll('.fr a')],wyb=i=>{F.forEach((f,k)=>f.hidden=k!=i);K.forEach((a,k)=>{a.classList.toggle('wyb1',k==i);a.setAttribute('aria-current',k==i)})};
K.forEach((a,i)=>a.addEventListener('click',e=>{e.preventDefault();wyb(i);if(F[i].getBoundingClientRect().top>innerHeight*.6)F[i].scrollIntoView({block:'nearest'})}));wyb(Math.max(0,['#fr0','#fr1','#fr2','#fr3'].indexOf(location.hash)));
const jz=document.querySelector('.jez');document.addEventListener('click',e=>{if(!jz.contains(e.target))jz.open=false});document.addEventListener('keydown',e=>{if(e.key=='Escape'&&jz.open){jz.open=false;jz.querySelector('summary').focus()}});jz.querySelectorAll('a').forEach(a=>a.addEventListener('click',()=>{if(location.hash&&!a.hash)a.href+=location.hash}));
let L=[];const d=document.querySelector('dialog'),im=d.querySelector('img'),p=d.querySelector('p');let n=0;
const pokaz=i=>{n=(i+L.length)%L.length;im.src=L[n].href;im.alt=p.textContent=L[n].title||L[n].textContent.trim()};
for(const g of document.querySelectorAll('#factions,#campaign,#multiplayer,#screens,#versions')){const G=[...g.querySelectorAll('.zr a,.pow')];G.forEach((a,i)=>a.addEventListener('click',e=>{if(e.ctrlKey||e.metaKey||e.shiftKey)return;e.preventDefault();L=G;bp.style.visibility=bn.style.visibility=G.length>1?'':'hidden';pokaz(i);d.showModal()}))}
const [bp,bz,bn]=d.querySelectorAll('button');bp.onclick=()=>pokaz(n-1);bn.onclick=()=>pokaz(n+1);bz.onclick=()=>d.close();
d.addEventListener('keydown',e=>{if(e.key=='ArrowLeft')pokaz(n-1);if(e.key=='ArrowRight')pokaz(n+1)});im.onclick=()=>d.close();
}