const ROOT="/workspace";
function tokenize(input){
  const tokens=[];let token="",quote=null,escaped=false;
  for(const ch of input){
    if(escaped){token+=ch;escaped=false;continue;}
    if(ch==="\\"&&quote!=="'"){escaped=true;continue;}
    if(quote){if(ch===quote)quote=null;else token+=ch;continue;}
    if(ch==="'"||ch==='"'){quote=ch;continue;}
    if(/\s/.test(ch)){if(token){tokens.push(token);token="";}continue;}
    if(ch===">"){if(token){tokens.push(token);token="";}tokens.push(">");continue;}
    token+=ch;
  }
  if(escaped)token+="\\";
  if(quote)throw new Error("Unclosed quote");
  if(token)tokens.push(token);
  return tokens;
}
export class AetherBrowserRuntime{
  constructor(){this.cwd=ROOT;this.files=new Map();this.directories=new Set(["/","/workspace","/workspace/sdk","/workspace/sdk/templates","/workspace/sdk/templates/console","/workspace/sdk/templates/console/src","/workspace/sdk/stdlib"]);this.files.set("/workspace/main.ae","");}
  replaceProject(files){
    this.files.clear();
    this.directories=new Set(["/","/workspace","/workspace/sdk","/workspace/sdk/templates","/workspace/sdk/templates/console","/workspace/sdk/templates/console/src","/workspace/sdk/stdlib"]);
    for(const [relativePath,content] of Object.entries(files||{})){
      const full=this.resolve("/workspace/"+relativePath);
      const parts=full.split("/").filter(Boolean);let current="";
      for(const part of parts.slice(0,-1)){current+="/"+part;this.directories.add(current);}
      this.files.set(full,String(content));
    }
  }
  resolve(path="."){if(!path||path===".")return this.cwd;const parts=(path.startsWith("/")?path:this.cwd+"/"+path).split("/");const out=[];for(const p of parts){if(!p||p===".")continue;if(p==="..")out.pop();else out.push(p);}return "/"+out.join("/");}
  exists(path){return this.files.has(path)||this.directories.has(path);}
  writeFile(path,value){const full=this.resolve(path);if(this.directories.has(full))throw new Error("is a directory: "+path);const parent=full.slice(0,full.lastIndexOf("/"))||"/";if(!this.directories.has(parent))throw new Error("parent directory does not exist: "+parent);this.files.set(full,String(value));}
  readFile(path){const full=this.resolve(path);if(this.directories.has(full))throw new Error("is a directory: "+path);if(!this.files.has(full))throw new Error("file not found: "+path);return this.files.get(full);}
  list(path="."){const full=this.resolve(path);if(!this.directories.has(full))throw new Error("not a directory: "+path);const prefix=full==="/" ? "/" : full+"/";const names=new Set();for(const dir of this.directories){if(dir!==full&&dir.startsWith(prefix)){const rest=dir.slice(prefix.length);if(rest&&!rest.includes("/"))names.add(rest+"/");}}for(const file of this.files.keys()){if(file.startsWith(prefix)){const rest=file.slice(prefix.length);if(rest&&!rest.includes("/"))names.add(rest);}}return [...names].sort();}
  mkdir(path){const full=this.resolve(path);if(this.exists(full))throw new Error("already exists: "+path);const parent=full.slice(0,full.lastIndexOf("/"))||"/";if(!this.directories.has(parent))throw new Error("parent directory does not exist: "+parent);this.directories.add(full);}
  remove(path,recursive=false){const full=this.resolve(path);if(full==="/"||full===ROOT)throw new Error("refusing to remove protected directory");if(this.files.has(full)){this.files.delete(full);return;}if(this.directories.has(full)){const descendants=[...this.directories].filter(x=>x.startsWith(full+"/"));const files=[...this.files.keys()].filter(x=>x.startsWith(full+"/"));if((descendants.length||files.length)&&!recursive)throw new Error("directory not empty (use rm -r)");for(const x of descendants)this.directories.delete(x);for(const x of files)this.files.delete(x);this.directories.delete(full);return;}throw new Error("path not found: "+path);}
  changeDirectory(path){const full=this.resolve(path);if(!this.directories.has(full))throw new Error("not a directory: "+path);this.cwd=full;}
  execute(line){
    const args=tokenize(line);if(!args.length)return "";
    let redirect=null;const redirectAt=args.indexOf(">");if(redirectAt!==-1){if(redirectAt!==args.length-2)throw new Error("usage: command > file");redirect=args[redirectAt+1];args.splice(redirectAt);}
    const [cmd,...rest]=args;let result="";
    switch(cmd){
      case "pwd":result=this.cwd;break;
      case "ls":{const path=rest.find(x=>!x.startsWith("-"))||".";result=this.list(path).join("  ");break;}
      case "cd":this.changeDirectory(rest[0]||ROOT);break;
      case "cat":if(!rest.length)throw new Error("usage: cat <file>");result=rest.map(x=>this.readFile(x)).join("\n");break;
      case "touch":if(!rest.length)throw new Error("usage: touch <file>");for(const p of rest){const full=this.resolve(p);if(!this.files.has(full))this.writeFile(p,"");}break;
      case "mkdir":{const recursive=rest.includes("-p");for(const p of rest.filter(x=>!x.startsWith("-"))){const full=this.resolve(p);if(recursive){const parts=full.split("/").filter(Boolean);let current="";for(const part of parts){current+="/"+part;if(!this.directories.has(current))this.directories.add(current);}}else this.mkdir(p);}break;}
      case "rm":{const recursive=rest.includes("-r")||rest.includes("-rf")||rest.includes("-fr");const paths=rest.filter(x=>!x.startsWith("-"));if(!paths.length)throw new Error("usage: rm [-r] <path>");for(const p of paths)this.remove(p,recursive);break;}
      case "echo":result=rest.join(" ");break;
      case "clear":return {clear:true,output:""};
      case "help":result="Browser workspace commands:\n  pwd, ls [path], cd [path], cat <file>\n  touch <file>, mkdir [-p] <dir>, rm [-r] <path>\n  echo <text> [> file], clear\n  aether <lex|parse|check|ir>, sdk, export";break;
      default:throw new Error("command not found: "+cmd);
    }
    if(redirect){this.writeFile(redirect,result);return "";}
    return result;
  }
}
