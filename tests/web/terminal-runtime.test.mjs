import test from "node:test";
import assert from "node:assert/strict";
import { AetherBrowserRuntime } from "../../web/terminal-runtime.js";

test("project files are mirrored into the isolated terminal workspace",()=>{const runtime=new AetherBrowserRuntime();runtime.replaceProject({"main.ae":"print(42)","src/math.ae":"fn add():","docs/notes.txt":"AETHER"});assert.equal(runtime.readFile("main.ae"),"print(42)");assert.equal(runtime.readFile("src/math.ae"),"fn add():");assert.deepEqual(runtime.list("src"),["math.ae"]);});
test("replacing a project removes stale project files and directories",()=>{const runtime=new AetherBrowserRuntime();runtime.replaceProject({"src/old.ae":"old"});runtime.replaceProject({"main.ae":"new"});assert.equal(runtime.readFile("main.ae"),"new");assert.throws(()=>runtime.readFile("src/old.ae"),/file not found/);assert.deepEqual(runtime.list("/workspace"),["main.ae","sdk/"]);});
