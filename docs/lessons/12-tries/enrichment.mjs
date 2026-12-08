
import {createTrie,snapshot,operate} from "./trie-model.mjs";
import {draw} from "./trie-renderer.mjs";
import {routes,longestPrefix,unicodeInfo,sharedDictionary,radixFrames} from "./exploration-model.mjs";
const $=id=>document.getElementById(id);
const set=(id,s)=>{$(id).textContent=s};
const listen=(id,event,fn)=>$(id).addEventListener(event,fn);
const el=(tag,s)=>{const x=document.createElement(tag);if(s!==undefined)x.textContent=s;return x};
// Navigation and deep links: keep native details usable without JS.
function openHash(){let id;try{id=decodeURIComponent(location.hash.slice(1))}catch{return}const target=$(id);if(!target)return;let cur=target.closest("details");while(cur){cur.open=true;cur=cur.parentElement.closest("details")}if(target.closest("details"))requestAnimationFrame(()=>target.scrollIntoView({block:"start"}))}
window.addEventListener("hashchange",openHash);openHash();
if(typeof IntersectionObserver==="function"){const links=[...document.querySelectorAll(".trie-toc a")],sections=[...document.querySelectorAll(".trie-content>section[id]")];const visible=new Set();const observer=new IntersectionObserver(entries=>{for(const e of entries){if(e.isIntersecting)visible.add(e.target);else visible.delete(e.target)}const current=sections.find(s=>visible.has(s));if(current)for(const link of links){if(link.hash==="#"+current.id)link.setAttribute("aria-current","location");else link.removeAttribute("aria-current")}}, {rootMargin:"0px 0px -65% 0px"});sections.forEach(s=>observer.observe(s));
}
function sharing(){try{const n=Number($("share-n").value),l=Number($("share-l").value),p=Number($("share-p").value);const words=sharedDictionary(n,l,p),t=createTrie(words),s=snapshot(t),upper=1+n*l;
 set("share-result","Keys: "+n+" · Total key characters: "+n*l+" · Nodes: "+s.rows.length+" · Upper bound: "+upper+" · Reduction: "+(100*(upper-s.rows.length)/upper).toFixed(1)+"% · Lookup: "+operate(t,"contains",words[0],false).stats.lookups+" child lookups. Dictionary: "+words.join(", "));
 draw($("share-tree"),s.rows);
 }catch(e){set("share-result",e.message);$("share-tree").replaceChildren()}}
listen("share-run","click",sharing);sharing();
function routing(){try{const bits=$("route-query").value,match=longestPrefix(bits);const prefixes=new Set([""]);for(const [p] of routes)for(let i=1;i<=p.length;i++)prefixes.add(p.slice(0,i));const rows=[...prefixes].sort().map(prefix=>({prefix,terminal:routes.some(([p])=>p===prefix)}));const deepest=[...prefixes].filter(p=>bits.startsWith(p)).sort((a,b)=>b.length-a.length)[0];draw($("route-tree"),rows,match[0],deepest);
 set("route-result","Most specific match: "+(match[0]||"ε")+" → "+match[1]+" · Traversed prefix: "+(deepest||"ε"));
 const table=el("table"),head=el("thead"),tr=el("tr");["Prefix","Route","Matches?"].forEach(x=>tr.append(el("th",x)));head.append(tr);table.append(head);const body=el("tbody");for(const [p,d] of routes){const row=el("tr");row.append(el("td",p||"ε"),el("td",d),el("td",bits.startsWith(p)?p===match[0]?"Selected":"Yes":"No"));body.append(row)}table.append(body);$("route-table").replaceChildren(table)
 }catch(e){set("route-result",e.message);$("route-tree").replaceChildren();$("route-table").replaceChildren()}}
listen("route-query","input",routing);routing();
function unicode(){const value=$("unicode-input").value,u=unicodeInfo(value);set("unicode-result",u.points+" code point(s) · "+u.bytes+" UTF-8 bytes"+(u.graphemes===null?"":" · "+u.graphemes+" grapheme(s)")+" · NFC: "+u.nfcBytes+" bytes ("+u.nfc+") · NFD: "+u.nfdBytes+" bytes ("+u.nfd+")");$("unicode-rows").replaceChildren(...u.rows.map(row=>{const tr=el("tr");tr.append(el("td",row.symbol),el("td",row.code),el("td",row.bytes));return tr}))}
listen("unicode-input","input",unicode);listen("unicode-compose","click",()=>{$("unicode-input").value="ā";unicode()});listen("unicode-decompose","click",()=>{$("unicode-input").value="a\u0304";unicode()});unicode();
let radixIndex=0,frames=[];
function radixReset(){radixIndex=0;try{frames=radixFrames($("radix-query").value);set("radix-match",frames[0]);$("radix-step").disabled=frames.length<=1}catch(e){frames=[];set("radix-match",e.message);$("radix-step").disabled=true}}
listen("radix-query","input",radixReset);listen("radix-rewind","click",radixReset);listen("radix-step","click",()=>{radixIndex=Math.min(radixIndex+1,frames.length-1);set("radix-match","Step "+(radixIndex+1)+"/"+frames.length+" · "+frames[radixIndex]);$("radix-step").disabled=radixIndex===frames.length-1});radixReset();
// Notes stay local and can be exported; failure to access storage does not disable tools.
const notes=[...document.querySelectorAll(".investigation-note")],key="bs0013-week12-v2-investigations";let saved={};try{const data=JSON.parse(localStorage.getItem(key)||"{}");if(data&&typeof data==="object"&&!Array.isArray(data))saved=data}catch{}
for(const n of notes){if(typeof saved[n.dataset.title]==="string")n.value=saved[n.dataset.title];n.addEventListener("input",()=>{saved[n.dataset.title]=n.value;try{localStorage.setItem(key,JSON.stringify(saved))}catch{}})}
listen("investigation-export","click",()=>{const text="# Week 12 — Independent investigations\n\n"+notes.map(n=>"## "+n.dataset.title+"\n\n"+(n.value||"(not recorded)")+"\n").join("\n");const url=URL.createObjectURL(new Blob([text],{type:"text/markdown;charset=utf-8"}));const a=el("a");a.href=url;a.download="week12-investigations.md";document.body.append(a);a.click();a.remove();setTimeout(()=>URL.revokeObjectURL(url),1000)});
