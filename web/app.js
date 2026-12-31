import { basicSetup, EditorView } from "https://esm.sh/codemirror@6.0.1";
import { syntaxHighlighting, defaultHighlightStyle } from "https://esm.sh/@codemirror/language@6.10.8";
import { aetherLanguage } from "./aether-language.js";
import { Terminal } from "https://esm.sh/@xterm/xterm@5.5.0";
import { FitAddon } from "https://esm.sh/@xterm/addon-fit@0.10.0";
import { AetherBrowserRuntime } from "./terminal-runtime.js";
import { AetherProjectDatabase, createProject, addProjectFile, updateProjectFile, deleteProjectPath, renameProjectPath, projectDirectories, serializeProject, parseProjectDocument } from "./project-workspace.mjs";

const starter = ["# Welcome to AETHER","fn main():","    let greeting = \"Hello from AETHER\"","    let answer = 42","    if answer >= 40:","        print(greeting)",""].join("\n");
const projectDatabase=new AetherProjectDatabase();
let project=createProject("AETHER Playground",{"main.ae":starter});
let activeFilePath="main.ae", projectLoaded=false, projectSaveTimer=null, openFilePaths=["main.ae"];
let compiler=null, editor=null, terminalRuntime=null, selectedCommand="check", busy=false, capturedOut=[], capturedErr=[];
const output=document.querySelector("#output"), runButton=document.querySelector("#runBtn");
const engineStatus=document.querySelector("#engineStatus"), pipelineStatus=document.querySelector("#pipelineStatus"), bottomStatus=document.querySelector("#bottomStatus"), resultLabel=document.querySelector("#resultLabel");
const footerStatus=document.querySelector("#footerStatus");
function setDirty(value){const mark=document.querySelector("#dirtyMark");if(mark)mark.style.display=value?"inline-block":"none";}
function activatePanel(id){document.querySelectorAll(".bottom-tab").forEach(b=>b.classList.toggle("active",b.dataset.panel===id));document.querySelectorAll(".bottom-content").forEach(p=>p.classList.toggle("active",p.id===id));}
document.querySelectorAll(".bottom-tab").forEach(b=>b.addEventListener("click",()=>activatePanel(b.dataset.panel)));
async function saveProject(){
  try{if(!editor)return;if(activeFilePath&&Object.hasOwn(project.files,activeFilePath))updateProjectFile(project,activeFilePath,editor.state.doc.toString());if(terminalRuntime)terminalRuntime.replaceProject(project.files);project.activeFile=activeFilePath||null;await projectDatabase.put(project);projectLoaded=true;setDirty(false);resultLabel.textContent="SAVED";footerStatus.textContent="Project saved locally (IndexedDB)";}
  catch(error){showOutput("Project save failed: "+error.message);activatePanel("compilerPanel");resultLabel.textContent="SAVE ERROR";}
}
function renderOpenTabs(){
  const host=document.querySelector("#openFileTabs");if(!host)return;host.replaceChildren();
  for(const path of openFilePaths){
    const tab=document.createElement("div");tab.className="file-tab"+(path===activeFilePath?" active":"");tab.title=path;
    const open=document.createElement("button");open.type="button";open.className="file-tab-open";open.dataset.tabPath=path;open.textContent="◇ "+path;
    const close=document.createElement("button");close.type="button";close.className="file-tab-close";close.dataset.closeTab=path;close.textContent="×";close.title="Close tab";
    tab.append(open,close);host.append(tab);
  }
}
document.querySelector("#openFileTabs")?.addEventListener("click",async event=>{
  const close=event.target.closest("[data-close-tab]");
  if(close){const path=close.dataset.closeTab;if(openFilePaths.length===1)return;openFilePaths=openFilePaths.filter(p=>p!==path);if(activeFilePath===path){const next=openFilePaths.at(-1);await openProjectFile(next);}else renderOpenTabs();return;}
  const open=event.target.closest("[data-tab-path]");if(open)await openProjectFile(open.dataset.tabPath);
});
function renderProjectTree(){
  const host=document.querySelector("#projectTree");if(!host)return;host.replaceChildren();
  for(const directory of projectDirectories(project)){const row=document.createElement("div");row.className="project-tree-folder";row.style.paddingLeft=(8+directory.split("/").length*10)+"px";row.textContent="▰ "+directory.split("/").at(-1);host.append(row);}
  for(const path of Object.keys(project.files).sort()){
    const row=document.createElement("div");row.className="project-tree-row"+(path===activeFilePath?" active":"");
    const open=document.createElement("button");open.type="button";open.className="project-tree-open";open.dataset.openFile=path;open.textContent="◇ "+path;open.title=path;
    const rename=document.createElement("button");rename.type="button";rename.className="project-tree-action";rename.dataset.renameFile=path;rename.textContent="↗";rename.title="Rename";
    const remove=document.createElement("button");remove.type="button";remove.className="project-tree-action danger";remove.dataset.deleteFile=path;remove.textContent="×";remove.title="Delete";
    row.append(open,rename,remove);host.append(row);
  }
}
function syncActiveFile(){if(editor&&Object.hasOwn(project.files,activeFilePath))updateProjectFile(project,activeFilePath,editor.state.doc.toString());if(terminalRuntime)terminalRuntime.replaceProject(project.files);}
async function openProjectFile(path,shouldSync=true){
  if(!Object.hasOwn(project.files,path))return;if(shouldSync)syncActiveFile();activeFilePath=path;project.activeFile=path;if(!openFilePaths.includes(path))openFilePaths.push(path);
  editor.dispatch({changes:{from:0,to:editor.state.doc.length,insert:project.files[path]}});
  document.querySelector(".project-breadcrumb strong").textContent=path;
  renderOpenTabs();
  if(terminalRuntime)terminalRuntime.replaceProject(project.files);
  renderProjectTree();setDirty(false);resultLabel.textContent="SAVED";editor.focus();
}
async function initializeProjectWorkspace(){
  try{const saved=await projectDatabase.list();if(shared!==null){project=createProject("Shared AETHER Snippet",{"main.ae":shared});activeFilePath="main.ae";}else if(saved.length){project=saved[0];activeFilePath=project.activeFile||Object.keys(project.files)[0]||"main.ae";}else await projectDatabase.put(project);
    if(!Object.hasOwn(project.files,activeFilePath)){addProjectFile(project,"main.ae",starter);activeFilePath="main.ae";}
    editor.dispatch({changes:{from:0,to:editor.state.doc.length,insert:project.files[activeFilePath]}});
    document.querySelector(".project-breadcrumb strong").textContent=activeFilePath;
    openFilePaths=[activeFilePath];renderOpenTabs();
    projectLoaded=true;renderProjectTree();setDirty(false);footerStatus.textContent="Project workspace ready · IndexedDB";
  }catch(error){renderProjectTree();footerStatus.textContent="Local storage unavailable";showOutput("IndexedDB unavailable: "+error.message+"\nThe editor remains usable, but durable project saving is unavailable.");}
}
document.querySelector("#addFileBtn")?.addEventListener("click",async()=>{
  const path=prompt("New AETHER file path (example: src/math.ae):","src/new_file.ae");if(!path)return;
  try{syncActiveFile();addProjectFile(project,path,"");await openProjectFile(path);await saveProject();}catch(error){alert(error.message);}
});
document.querySelector("#projectTree")?.addEventListener("click",async event=>{
  const open=event.target.closest("[data-open-file]");if(open){await openProjectFile(open.dataset.openFile);return;}
  const rename=event.target.closest("[data-rename-file]");if(rename){const from=rename.dataset.renameFile,to=prompt("Rename or move file to:",from);if(!to||to===from)return;try{syncActiveFile();renameProjectPath(project,from,to);if(activeFilePath===from)activeFilePath=to;await openProjectFile(activeFilePath);await saveProject();}catch(error){alert(error.message);}return;}
  const remove=event.target.closest("[data-delete-file]");if(remove){const path=remove.dataset.deleteFile;if(!confirm("Delete "+path+" from this project?"))return;try{syncActiveFile();deleteProjectPath(project,path);activeFilePath=project.activeFile||Object.keys(project.files)[0]||"";if(activeFilePath)await openProjectFile(activeFilePath,false);else{openFilePaths=[];editor.dispatch({changes:{from:0,to:editor.state.doc.length,insert:""}});renderOpenTabs();}renderProjectTree();await saveProject();}catch(error){alert(error.message);}}
});
document.querySelector("#saveBtn").addEventListener("click",saveProject);
document.querySelector("#newBtn").addEventListener("click",async()=>{let index=1,path;do{path=index===1?"new_file.ae":"new_file_"+index+".ae";index++;}while(Object.hasOwn(project.files,path));try{syncActiveFile();addProjectFile(project,path,"");await openProjectFile(path);await saveProject();}catch(error){alert(error.message);}});
document.querySelector("#uploadBtn").addEventListener("click",()=>document.querySelector("#fileInput").click());
document.querySelector("#fileInput").addEventListener("change",async e=>{const file=e.target.files?.[0];if(!file)return;try{const source=await file.text();let path=file.name.replace(/[^A-Za-z0-9_.-]/g,"_");if(!path.endsWith(".ae"))path+=".ae";syncActiveFile();if(Object.hasOwn(project.files,path))updateProjectFile(project,path,source);else addProjectFile(project,path,source);await openProjectFile(path);await saveProject();}catch(error){alert("Could not open source file: "+error.message);}finally{e.target.value="";}});
document.querySelector("#shareBtn").addEventListener("click",async()=>{const url=new URL(location.href);url.hash="code="+encodeURIComponent(editor.state.doc.toString());try{await navigator.clipboard.writeText(url.href);resultLabel.textContent="LINK COPIED";}catch{showOutput(url.href);activatePanel("compilerPanel");}});
document.querySelector("#exportProjectBtn")?.addEventListener("click",async()=>{try{syncActiveFile();const data=serializeProject(project);const blob=new Blob([data],{type:"application/json"});const url=URL.createObjectURL(blob);const link=document.createElement("a");link.href=url;link.download=(project.name.toLowerCase().replace(/[^a-z0-9]+/g,"-")||"aether-project")+".aether.json";link.click();URL.revokeObjectURL(url);await saveProject();resultLabel.textContent="PROJECT EXPORTED";}catch(error){showOutput("Project export failed: "+error.message);activatePanel("compilerPanel");}});
document.querySelector("#importProjectBtn")?.addEventListener("click",()=>document.querySelector("#projectInput").click());
document.querySelector("#projectInput")?.addEventListener("change",async event=>{const file=event.target.files?.[0];if(!file)return;try{const imported=parseProjectDocument(await file.text());if(!confirm("Import project '"+imported.name+"' with "+Object.keys(imported.files).length+" files?"))return;if(await projectDatabase.get(imported.id))imported.id=crypto.randomUUID();project=imported;activeFilePath=project.activeFile||Object.keys(project.files)[0]||"";openFilePaths=activeFilePath?[activeFilePath]:[];if(!activeFilePath){addProjectFile(project,"main.ae","");activeFilePath="main.ae";}await projectDatabase.put(project);await openProjectFile(activeFilePath,false);projectLoaded=true;resultLabel.textContent="PROJECT IMPORTED";footerStatus.textContent="Imported project · "+project.name;}catch(error){showOutput("Project import rejected: "+error.message);activatePanel("compilerPanel");resultLabel.textContent="IMPORT ERROR";}finally{event.target.value="";}});
const shared=location.hash.startsWith("#code=")?decodeURIComponent(location.hash.slice(6)):null;
const stageButtons=[...document.querySelectorAll(".stage")];
function setStatus(message,ready=false){engineStatus.textContent=message;pipelineStatus.textContent=message;bottomStatus.textContent=message;footerStatus.textContent=message;document.querySelector(".top-status i").style.background=ready?"#80d5ad":"#e3b86a";}
function showOutput(message){output.textContent=message||"(compiler produced no output)";output.scrollTop=0;}
function selectStage(command){selectedCommand=command;stageButtons.forEach(b=>b.classList.toggle("active",b.dataset.command===command));runButton.innerHTML="<span>▶</span> "+(command==="check"?"Compile":"Run "+command);}
stageButtons.forEach(b=>b.addEventListener("click",()=>selectStage(b.dataset.command)));
editor=new EditorView({parent:document.querySelector("#editor"),doc:starter,extensions:[basicSetup,aetherLanguage,syntaxHighlighting(defaultHighlightStyle,{fallback:true}),EditorView.lineWrapping,EditorView.theme({"&":{height:"100%",minHeight:"355px",backgroundColor:"#090e16",color:"#d8e3f1"},".cm-content":{fontFamily:"DM Mono, monospace",fontSize:"12px",lineHeight:"1.8"},".cm-gutters":{fontFamily:"DM Mono, monospace",fontSize:"11px"},".cm-activeLine":{backgroundColor:"#172231"},".cm-activeLineGutter":{backgroundColor:"#172231"},"&.cm-focused .cm-cursor":{borderLeftColor:"#83e4df"}}),EditorView.updateListener.of(update=>{if(update.docChanged){resultLabel.textContent="MODIFIED";setDirty(true);clearTimeout(projectSaveTimer);projectSaveTimer=setTimeout(()=>{if(projectLoaded)saveProject();},1200);}})]});
if(shared!==null)editor.dispatch({changes:{from:0,to:editor.state.doc.length,insert:shared}});
initializeProjectWorkspace();
async function loadCompiler(){try{const {default:createAetherModule}=await import("./runtime/aether.js");compiler=await createAetherModule({print:line=>capturedOut.push(String(line)),printErr:line=>capturedErr.push(String(line)),locateFile:path=>new URL("./runtime/"+path,import.meta.url).href});setStatus("WebAssembly compiler ready",true);runButton.disabled=false;showOutput("AETHER compiler loaded. Edit the source and choose a compiler stage.");resultLabel.textContent="READY";}catch(error){setStatus("Compiler unavailable");showOutput("The WebAssembly compiler could not be loaded.\n"+(error?.stack||error)+"\nCheck the GitHub Actions Web build and Pages deployment logs.");resultLabel.textContent="LOAD ERROR";}}
async function compile(command){if(!compiler||busy)return;busy=true;runButton.disabled=true;resultLabel.textContent="COMPILING";showOutput("Running AETHER "+command+"…");try{capturedOut=[];capturedErr=[];const compilerPath="/"+activeFilePath;let directory="";for(const part of activeFilePath.split("/").slice(0,-1)){directory+="/"+part;try{compiler.FS.mkdir(directory);}catch{}}compiler.FS.writeFile(compilerPath,editor.state.doc.toString());let exitCode=0;try{exitCode=compiler.callMain([command,compilerPath]);}catch(error){if(typeof error?.status==="number")exitCode=error.status;else throw error;}const text=[capturedOut.join("\n"),capturedErr.join("\n")].filter(Boolean).join("\n");showOutput(text||(exitCode===0?"AETHER "+command+" completed with no textual output.":"Compiler exited with code "+exitCode));resultLabel.textContent=exitCode===0?"SUCCESS":"DIAGNOSTICS";pipelineStatus.textContent=exitCode===0?command+" completed":"Compiler reported errors";bottomStatus.textContent=exitCode===0?"Compiler stage passed":"Review compiler diagnostics";}catch(error){showOutput("Compiler invocation failed:\n"+(error?.stack||error));resultLabel.textContent="RUNTIME ERROR";}finally{busy=false;runButton.disabled=false;}}
runButton.addEventListener("click",()=>{activatePanel("compilerPanel");compile(selectedCommand);});
const terminalHost=document.querySelector("#terminal");
terminalRuntime=new AetherBrowserRuntime();
terminalRuntime.replaceProject(project.files);
const terminal=new Terminal({cursorBlink:true,convertEol:true,scrollback:3000,fontFamily:"DM Mono, monospace",fontSize:12,lineHeight:1.45,theme:{background:"#070b11",foreground:"#c7d4e4",cursor:"#83e4df",selectionBackground:"#294657",black:"#101722",red:"#f09b91",green:"#83d6ad",yellow:"#e3c27a",blue:"#8baaff",magenta:"#c6a0e8",cyan:"#83e4df",white:"#dce6f2",brightBlack:"#65758a",brightRed:"#ffaaa0",brightGreen:"#9ae8bd",brightYellow:"#f0d28e",brightBlue:"#a4bbff",brightMagenta:"#d8b2f7",brightCyan:"#9af2ec",brightWhite:"#ffffff"}});
const fitAddon=new FitAddon();terminal.loadAddon(fitAddon);terminal.open(terminalHost);
function terminalPrompt(){terminal.write("\r\n\x1b[38;2;131;228;223maether\x1b[0m › ");}
function terminalPrint(value,color=""){for(const line of String(value??"").replace(/\r/g,"").split("\n")){const prefix=color==="error"?"\x1b[38;2;240;155;145m":color==="accent"?"\x1b[38;2;131;228;223m":color==="muted"?"\x1b[38;2;104;123;145m":"";terminal.writeln(prefix+line+(prefix?"\x1b[0m":""));}}
const terminalHistory=[];let terminalHistoryIndex=0,terminalBuffer="",terminalBusy=false;
function terminalHelp(){terminalPrint(terminalRuntime.execute("help"),"accent");terminalPrint("");terminalPrint("This is an isolated in-browser workspace, not a host shell or Linux environment.","muted");}
async function runTerminalCommand(raw){
  const command=raw.trim();if(!command)return;
  terminalPrint("› "+command,"muted");
  const parts=command.split(/\s+/),head=parts[0];
  try{
    terminalRuntime.writeFile("/workspace/"+activeFilePath,editor.state.doc.toString());
    if(head==="help"){terminalHelp();return;}
    if(head==="clear"){terminal.clear();return;}
    if(head==="edit"&&parts[1]==="main.ae"){editor.focus();terminalPrint("Focused main.ae editor.","accent");return;}
    if(head==="aether"){
      const stage=parts[1];
      if(!["lex","parse","check","ir"].includes(stage)){terminalPrint("Usage: aether <lex|parse|check|ir>","error");return;}
      if(!compiler){terminalPrint("Compiler is not ready.","error");return;}
      selectStage(stage);await compile(stage);terminalPrint(output.textContent);terminalPrint("Finished: aether "+stage,"accent");return;
    }
    if(head==="sdk"){
      if(parts[1]==="tree"){terminalPrint("sdk/\n  README.md\n  manifest-spec.md\n  templates/console/aether.toml\n  templates/console/src/main.ae\n  stdlib/README.md");return;}
      terminalPrint("SDK foundation: manifest contract and starter template are documented.");terminalPrint("Package resolution, implemented standard library and native linking remain pending.","muted");return;
    }
    if(head==="export"){document.querySelector("#downloadBtn").click();terminalPrint("Exported main.ae.","accent");return;}
    const result=terminalRuntime.execute(command);
    if(result?.clear){terminal.clear();return;}
    if(result)terminalPrint(result);
  }catch(error){terminalPrint(error?.message||String(error),"error");}
}
function submitTerminalLine(){const command=terminalBuffer;terminalBuffer="";terminal.write("\r\n");if(command.trim()){terminalHistory.push(command);terminalHistoryIndex=terminalHistory.length;}terminalBusy=true;Promise.resolve(runTerminalCommand(command)).catch(e=>terminalPrint(e?.stack||String(e),"error")).finally(()=>{terminalBusy=false;terminalPrompt();});}
terminal.onData(data=>{if(data==="\r"){submitTerminalLine();return;}if(data==="\u0003"){terminalBuffer="";terminal.write("^C");terminalPrompt();return;}if(data==="\u000c"){terminal.clear();terminalPrompt();return;}if(data==="\u007f"){if(terminalBuffer.length){terminalBuffer=terminalBuffer.slice(0,-1);terminal.write("\b \b");}return;}if(data==="\u001b[A"||data==="\u001b[B"){const up=data==="\u001b[A";terminalHistoryIndex=up?Math.max(0,terminalHistoryIndex-1):Math.min(terminalHistory.length,terminalHistoryIndex+1);terminalBuffer=terminalHistory[terminalHistoryIndex]||"";terminal.write("\r\x1b[2K");terminalPrompt();terminal.write(terminalBuffer);return;}if(data>=" "&&!data.startsWith("\u001b")&&!terminalBusy){terminalBuffer+=data;terminal.write(data);}});
document.querySelector("#terminalClear").addEventListener("click",()=>{terminal.clear();terminal.focus();terminalPrompt();});
document.querySelector("#terminalHelp").addEventListener("click",()=>{terminalHelp();terminal.focus();terminalPrompt();});
const fitTerminal=()=>{try{fitAddon.fit();}catch{}};
if(typeof ResizeObserver!=="undefined"){const terminalObserver=new ResizeObserver(fitTerminal);terminalObserver.observe(terminalHost);}
window.addEventListener("resize",fitTerminal);requestAnimationFrame(()=>{fitTerminal();terminal.writeln("\x1b[38;2;131;228;223mAETHER Studio terminal · xterm.js\x1b[0m");terminal.writeln("Browser workspace adapter. Type help to list commands.");terminalPrompt();});
terminalHost.addEventListener("click",()=>terminal.focus());
document.querySelector("#sampleBtn").addEventListener("click",()=>{editor.dispatch({changes:{from:0,to:editor.state.doc.length,insert:starter}});showOutput("Starter example loaded.");activatePanel("compilerPanel");resultLabel.textContent="READY";setDirty(true);});
document.querySelector("#downloadBtn").addEventListener("click",()=>{const blob=new Blob([editor.state.doc.toString()],{type:"text/plain;charset=utf-8"});const url=URL.createObjectURL(blob);const link=document.createElement("a");link.href=url;link.download=activeFilePath.split("/").at(-1)||"main.ae";link.click();URL.revokeObjectURL(url);});
document.querySelector("#clearBtn").addEventListener("click",()=>{showOutput("Compiler output cleared.");resultLabel.textContent="READY";});
selectStage("check");loadCompiler();