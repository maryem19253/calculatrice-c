(function(){
var MAX_HIST=20;
var exprEl=document.getElementById("expression");
var resultEl=document.getElementById("result");
var errorEl=document.getElementById("errorMsg");
var algoBadge=document.getElementById("algoBadge");
var histCount=document.getElementById("histCount");
var historyList=document.getElementById("historyList");
var themeBtn=document.getElementById("themeToggle");
var exportBtn=document.getElementById("exportBtn");
var clearHistBtn=document.getElementById("clearHistBtn");
var opButtons=document.querySelectorAll("[data-op]");
var current="0";
var previous=null;
var operator=null;
var waitingForNew=false;
var lastResult=null;
var history=[];
try{var sh=JSON.parse(localStorage.getItem("calc_c11_history"));if(Array.isArray(sh)){history=sh.slice(0,MAX_HIST);}}catch(e){}
var theme="dark";
try{var st=localStorage.getItem("calc_c11_theme");if(st==="light"||st==="dark"){theme=st;}}catch(e){}
function applyTheme(t){theme=t;document.documentElement.setAttribute("data-theme",t);themeBtn.textContent=(t==="dark")?"\u2600":"\u263d";try{localStorage.setItem("calc_c11_theme",t);}catch(e){}}
applyTheme(theme);
themeBtn.addEventListener("click",function(){applyTheme(theme==="dark"?"light":"dark");});
function showError(msg){errorEl.textContent=msg;algoBadge.textContent="Erreur";}
function clearError(){errorEl.textContent="";}
function opSymbol(op){if(op==="-"){return "\u2212";}if(op==="*"){return "\u00d7";}if(op==="/"){return "\u00f7";}if(op==="%"){return " mod ";}return op;}
function formatNumber(n){if(!Number.isFinite(n)){return "Erreur";}if(n===0){return "0";}var abs=Math.abs(n);if(abs>=1e12||abs<1e-7){return n.toExponential(6).replace(/\.?0+e/,"e");}return String(Number(n.toPrecision(12)));}
function updateActiveOp(){for(var i=0;i<opButtons.length;i++){var b=opButtons[i];if(operator!==null&&waitingForNew&&b.getAttribute("data-op")===operator){b.classList.add("active");}else{b.classList.remove("active");}}}
function updateDisplay(animate){resultEl.textContent=current;resultEl.classList.remove("compact","tiny");if(current.length>18){resultEl.classList.add("tiny");}else if(current.length>12){resultEl.classList.add("compact");}if(animate){resultEl.classList.remove("pop");void resultEl.offsetWidth;resultEl.classList.add("pop");}updateActiveOp();}
function saveHistory(){try{localStorage.setItem("calc_c11_history",JSON.stringify(history));}catch(e){}}
function renderHistory(){histCount.textContent=history.length+"/"+MAX_HIST;historyList.innerHTML="";if(history.length===0){var empty=document.createElement("li");empty.className="history-empty";empty.textContent="Aucun calcul pour le moment.";historyList.appendChild(empty);return;}for(var i=0;i<history.length;i++){(function(item){var li=document.createElement("li");li.className="history-item";li.title="Cliquer pour reutiliser ce resultat";var top=document.createElement("div");top.className="history-top";var ex=document.createElement("span");ex.className="history-expr";ex.textContent=item.expr;var tg=document.createElement("span");tg.className="history-tag";tg.textContent=item.tag;top.appendChild(ex);top.appendChild(tg);var rs=document.createElement("div");rs.className="history-res";rs.textContent="= "+item.res;li.appendChild(top);li.appendChild(rs);li.addEventListener("click",function(){clearError();current=item.res;lastResult=item.res;previous=null;operator=null;waitingForNew=true;exprEl.textContent=item.expr+" =";algoBadge.textContent=item.tag;updateDisplay(true);});historyList.appendChild(li);})(history[i]);}}
function addHistory(expr,res,tag){history.unshift({expr:expr,res:res,tag:tag});if(history.length>MAX_HIST){history=history.slice(0,MAX_HIST);}saveHistory();renderHistory();}
function puissance(base,exp){if(base===0&&exp<0){return {error:"Erreur : 0 puissance negative"};}if(!Number.isInteger(exp)){return {error:"Puissance : exposant entier requis"};}if(Math.abs(exp)>10000){return {error:"Puissance : exposant trop grand"};}if(exp===0){return {value:1,tag:"Puissance (0 \u00e9t.)"};}var p=(exp<0)?-exp:exp;var res=1;var fac=base;var steps=0;while(p>0){if(p%2===1){res*=fac;}p=Math.floor(p/2);if(p>0){fac*=fac;}steps++;}if(exp<0){res=1/res;}if(!Number.isFinite(res)){return {error:"D\u00e9passement (overflow)"};}return {value:(res===0)?0:res,tag:"Expo rapide ("+steps+" \u00e9t.)"};}
function modulo(a,b){if(!Number.isInteger(a)||!Number.isInteger(b)){return {error:"Modulo : entiers requis"};}if(b===0){return {error:"Erreur : modulo par z\u00e9ro"};}var r=a%b;return {value:(r===0)?0:r,tag:"Modulo C"};}
function racineCarree(x){if(x<0){return {error:"Erreur : racine d\u0027un nombre n\u00e9gatif"};}if(x===0){return {value:0,tag:"Newton-Raphson (0 it\u00e9r.)"};}var g=(x>=1)?x/2:1;var iter=0;for(var i=0;i<100;i++){var next=0.5*(g+x/g);iter++;if(Math.abs(next-g)<=1e-12*Math.max(1,Math.abs(next))){g=next;break;}g=next;}return {value:g,tag:"Newton-Raphson ("+iter+" it\u00e9r.)"};}
function factorielle(n){if(!Number.isInteger(n)||n<0||n>20){return {error:"Factorielle : entier de 0 \u00e0 20"};}var r=BigInt(1);for(var i=2;i<=n;i++){r=r*BigInt(i);}return {text:r.toString(),value:Number(r),tag:"Factorielle BigInt"};}
function calcBinary(a,op,b){var r;if(op==="+"){r=a+b;return Number.isFinite(r)?{value:r,tag:"Addition"}:{error:"D\u00e9passement (overflow)"};}if(op==="-"){r=a-b;return Number.isFinite(r)?{value:r,tag:"Soustraction"}:{error:"D\u00e9passement (overflow)"};}if(op==="*"){r=a*b;return Number.isFinite(r)?{value:r,tag:"Multiplication"}:{error:"D\u00e9passement (overflow)"};}if(op==="/"){if(b===0){return {error:"Erreur : division par z\u00e9ro"};}r=a/b;return Number.isFinite(r)?{value:r,tag:"Division"}:{error:"D\u00e9passement (overflow)"};}if(op==="^"){return puissance(a,b);}if(op==="%"){return modulo(a,b);}return {error:"Op\u00e9ration inconnue"};}
function inputDigit(d){clearError();if(waitingForNew){current=(d===".")?"0.":d;waitingForNew=false;}else{if(d==="."&&current.indexOf(".")!==-1){return;}if(current==="0"&&d!=="."){current=d;}else if(current==="-0"&&d!=="."){current="-"+d;}else if(current.length<22){current+=d;}}updateDisplay(false);}
function inputOperator(op){clearError();var val=Number(current);if(Number.isNaN(val)){return;}if(operator!==null&&!waitingForNew){var mid=calcBinary(previous,operator,val);if(mid.error){showError(mid.error);return;}var midText=formatNumber(mid.value);addHistory(formatNumber(previous)+" "+opSymbol(operator)+" "+formatNumber(val),midText,mid.tag);val=mid.value;current=midText;lastResult=midText;}previous=val;operator=op;waitingForNew=true;exprEl.textContent=formatNumber(previous)+" "+opSymbol(op);algoBadge.textContent=(op==="^")?"Puissance":(op==="%")?"Modulo":"Op\u00e9ration";updateDisplay(false);}
function handleEquals(){clearError();if(operator===null||previous===null){return;}var b=Number(current);var out=calcBinary(previous,operator,b);if(out.error){showError(out.error);return;}var exprText=formatNumber(previous)+" "+opSymbol(operator)+" "+formatNumber(b);var resText=formatNumber(out.value);exprEl.textContent=exprText+" =";current=resText;lastResult=resText;previous=null;operator=null;waitingForNew=true;algoBadge.textContent=out.tag;addHistory(exprText,resText,out.tag);updateDisplay(true);}
function handleUnary(action){clearError();var x=Number(current);if(Number.isNaN(x)){return;}var out=(action==="sqrt")?racineCarree(x):factorielle(x);if(out.error){showError(out.error);return;}var exprText=(action==="sqrt")?("\u221a("+formatNumber(x)+")"):(formatNumber(x)+"!");var resText=out.text?out.text:formatNumber(out.value);exprEl.textContent=exprText+" =";current=resText;lastResult=resText;previous=null;operator=null;waitingForNew=true;algoBadge.textContent=out.tag;addHistory(exprText,resText,out.tag);updateDisplay(true);}
function handleClear(){clearError();current="0";previous=null;operator=null;waitingForNew=false;exprEl.textContent="\u00a0";algoBadge.textContent="Pr\u00eat";updateDisplay(false);}
function handleBack(){clearError();if(waitingForNew){return;}if(current.length<=1||(current.length===2&&current.charAt(0)==="-")){current="0";}else{current=current.slice(0,-1);}updateDisplay(false);}
function handleSign(){clearError();if(current==="0"){return;}current=(current.charAt(0)==="-")?current.slice(1):"-"+current;updateDisplay(false);}
function handleAns(){if(lastResult===null){return;}clearError();current=lastResult;waitingForNew=false;algoBadge.textContent="Ans";updateDisplay(true);}
function flash(sel){var el=document.querySelector(sel);if(!el){return;}el.classList.add("pressed");setTimeout(function(){el.classList.remove("pressed");},120);}
var numBtns=document.querySelectorAll("[data-num]");for(var i=0;i<numBtns.length;i++){numBtns[i].addEventListener("click",function(){inputDigit(this.getAttribute("data-num"));});}
for(var j=0;j<opButtons.length;j++){opButtons[j].addEventListener("click",function(){inputOperator(this.getAttribute("data-op"));});}
var actBtns=document.querySelectorAll("[data-action]");for(var k=0;k<actBtns.length;k++){actBtns[k].addEventListener("click",function(){var a=this.getAttribute("data-action");if(a==="sqrt"||a==="fact"){handleUnary(a);}else if(a==="equals"){handleEquals();}else if(a==="clear"){handleClear();}else if(a==="back"){handleBack();}else if(a==="sign"){handleSign();}else if(a==="ans"){handleAns();}});}
exportBtn.addEventListener("click",function(){if(history.length===0){showError("Historique vide : rien \u00e0 exporter");return;}var lines=[];for(var i=0;i<history.length;i++){var it=history[i];lines.push((i+1)+") "+it.expr+" = "+it.res+" ["+it.tag+"]");}var blob=new Blob([lines.join("\n")+"\n"],{type:"text/plain;charset=utf-8"});var url=URL.createObjectURL(blob);var a=document.createElement("a");a.href=url;a.download="historique.txt";document.body.appendChild(a);a.click();document.body.removeChild(a);setTimeout(function(){URL.revokeObjectURL(url);},200);});
clearHistBtn.addEventListener("click",function(){history=[];saveHistory();renderHistory();clearError();});
document.addEventListener("keydown",function(e){if(e.ctrlKey||e.metaKey||e.altKey){return;}var key=e.key;if(key>="0"&&key<="9"){inputDigit(key);flash("[data-num=\""+key+"\"]");}else if(key==="."||key===","){inputDigit(".");flash("[data-num=\".\"]");}else if("+-*/^%".indexOf(key)!==-1){e.preventDefault();inputOperator(key);flash("[data-op=\""+key+"\"]");}else if(key==="Enter"||key==="="){e.preventDefault();handleEquals();flash("[data-action=\"equals\"]");}else if(key==="Backspace"){e.preventDefault();handleBack();flash("[data-action=\"back\"]");}else if(key==="Escape"||key==="c"||key==="C"){handleClear();flash("[data-action=\"clear\"]");}else if(key==="!"){handleUnary("fact");flash("[data-action=\"fact\"]");}else if(key==="r"||key==="R"){handleUnary("sqrt");flash("[data-action=\"sqrt\"]");}});
renderHistory();
updateDisplay(false);
})();