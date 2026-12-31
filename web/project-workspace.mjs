export const PROJECT_SCHEMA_VERSION = 1;
export const PROJECT_LIMITS = Object.freeze({ maxFiles: 500, maxFileBytes: 2_097_152, maxProjectBytes: 10_485_760, maxPathLength: 240 });
const encoder = new TextEncoder();
const timestamp = () => new Date().toISOString();

export function normalizeProjectPath(value) {
  if (typeof value !== "string" || !value.trim()) throw new TypeError("A path is required.");
  if (value.length > PROJECT_LIMITS.maxPathLength) throw new RangeError("Path is too long.");
  if (value.includes("\0") || value.includes("\\")) throw new Error("Null bytes and backslashes are forbidden in project paths.");
  if (value.startsWith("/") || /^[A-Za-z]:/.test(value)) throw new Error("Absolute paths are forbidden.");
  const parts = value.split("/");
  if (parts.some(p => !p || p === "." || p === "..")) throw new Error("Empty, dot and traversal path segments are forbidden.");
  if (parts.some(p => p.startsWith(".") && p !== ".gitignore")) throw new Error("Hidden path segments are reserved.");
  if (parts.some(p => /[<>:"|?*\x00-\x1f]/.test(p))) throw new Error("Path contains unsupported characters.");
  return parts.join("/");
}
function textSize(path, source) {
  if (typeof source !== "string") throw new TypeError("Project files must be UTF-8 text.");
  const size = encoder.encode(source).byteLength;
  if (size > PROJECT_LIMITS.maxFileBytes) throw new RangeError("File exceeds the 2 MiB limit: " + path);
  return size;
}
export function createProject(name = "Untitled AETHER Project", files = { "src/main.ae": "" }) {
  const clean = String(name).trim();
  if (!clean || clean.length > 100) throw new Error("Project name must contain 1–100 characters.");
  const project = { schemaVersion: 1, id: globalThis.crypto?.randomUUID?.() ?? "aether-" + Date.now().toString(36), name: clean, createdAt: timestamp(), updatedAt: timestamp(), activeFile: null, files: Object.create(null) };
  for (const [path, source] of Object.entries(files)) addProjectFile(project, path, source);
  project.activeFile = Object.keys(project.files)[0] ?? null;
  return project;
}
export function validateProject(input) {
  if (!input || typeof input !== "object" || Array.isArray(input)) throw new TypeError("Invalid project document.");
  if (input.schemaVersion !== 1) throw new Error("Unsupported project schema version: " + input.schemaVersion);
  if (typeof input.id !== "string" || !input.id || typeof input.name !== "string" || !input.name.trim()) throw new Error("Invalid project identity.");
  if (!input.files || typeof input.files !== "object" || Array.isArray(input.files)) throw new Error("Project files must be an object.");
  const entries = Object.entries(input.files);
  if (entries.length > PROJECT_LIMITS.maxFiles) throw new RangeError("Project file count limit exceeded.");
  const files = Object.create(null); let total = 0;
  for (const [rawPath, source] of entries) {
    const path = normalizeProjectPath(rawPath);
    if (Object.hasOwn(files, path)) throw new Error("Duplicate normalized path: " + path);
    if (entries.some(([other]) => other !== rawPath && (other.startsWith(path + "/") || path.startsWith(other + "/")))) throw new Error("File/directory path collision: " + path);
    total += textSize(path, source); files[path] = source;
  }
  if (total > PROJECT_LIMITS.maxProjectBytes) throw new RangeError("Project exceeds the 10 MiB source limit.");
  const activeFile = input.activeFile == null ? null : normalizeProjectPath(input.activeFile);
  if (activeFile && !Object.hasOwn(files, activeFile)) throw new Error("Active file does not exist.");
  return { schemaVersion: 1, id: input.id, name: input.name.trim(), createdAt: input.createdAt || timestamp(), updatedAt: input.updatedAt || timestamp(), activeFile, files };
}
export function addProjectFile(project, rawPath, source = "") {
  const path = normalizeProjectPath(rawPath);
  if (Object.hasOwn(project.files, path)) throw new Error("File already exists: " + path);
  if (Object.keys(project.files).some(existing => existing.startsWith(path + "/") || path.startsWith(existing + "/"))) throw new Error("File/directory path collision: " + path);
  if (Object.keys(project.files).length >= PROJECT_LIMITS.maxFiles) throw new RangeError("Project file count limit reached.");
  const size = textSize(path, source);
  const total = Object.values(project.files).reduce((n, value) => n + encoder.encode(value).byteLength, 0);
  if (total + size > PROJECT_LIMITS.maxProjectBytes) throw new RangeError("Project exceeds the 10 MiB source limit.");
  const parts = path.split("/");
  for (let i = 1; i < parts.length; i++) if (Object.hasOwn(project.files, parts.slice(0, i).join("/"))) throw new Error("A file occupies a required directory path.");
  project.files[path] = source; project.activeFile ??= path; project.updatedAt = timestamp(); return path;
}
export function updateProjectFile(project, rawPath, source) {
  const path = normalizeProjectPath(rawPath);
  if (!Object.hasOwn(project.files, path)) throw new Error("File not found: " + path);
  const size = textSize(path, source);
  const other = Object.entries(project.files).reduce((n, [key, value]) => n + (key === path ? 0 : encoder.encode(value).byteLength), 0);
  if (other + size > PROJECT_LIMITS.maxProjectBytes) throw new RangeError("Project exceeds the 10 MiB source limit.");
  project.files[path] = source; project.updatedAt = timestamp();
}
export function projectDirectories(project) {
  const result = new Set();
  for (const path of Object.keys(project.files)) { const parts = path.split("/"); for (let i = 1; i < parts.length; i++) result.add(parts.slice(0, i).join("/")); }
  return [...result].sort();
}
export function renameProjectPath(project, fromValue, toValue) {
  const from = normalizeProjectPath(fromValue), to = normalizeProjectPath(toValue);
  if (from === to) return;
  const parent = to.split("/").slice(0, -1).join("/");
  if (parent && !projectDirectories(project).includes(parent)) throw new Error("Destination directory does not exist: " + parent);
  const isFile = Object.hasOwn(project.files, from);
  const moves = isFile ? [[from, to]] : Object.keys(project.files).filter(p => p.startsWith(from + "/")).map(p => [p, to + p.slice(from.length)]);
  if (!moves.length) throw new Error("File or folder not found: " + from);
  if (!isFile && to.startsWith(from + "/")) throw new Error("Cannot move a folder inside itself.");
  for (const [oldPath, newPath] of moves) if (oldPath !== newPath && Object.hasOwn(project.files, newPath) && !moves.some(([source]) => source === newPath)) throw new Error("Destination already exists: " + newPath);
  const movedSources = moves.map(([oldPath]) => project.files[oldPath]);
  for (const [oldPath] of moves) delete project.files[oldPath];
  for (let i = 0; i < moves.length; i++) project.files[moves[i][1]] = movedSources[i];
  if (project.activeFile && (project.activeFile === from || project.activeFile.startsWith(from + "/"))) project.activeFile = to + project.activeFile.slice(from.length);
  project.updatedAt = timestamp();
}
export function deleteProjectPath(project, rawPath) {
  const path = normalizeProjectPath(rawPath);
  const targets = Object.keys(project.files).filter(p => p === path || p.startsWith(path + "/"));
  if (!targets.length) throw new Error("File or folder not found: " + path);
  for (const target of targets) delete project.files[target];
  if (project.activeFile && (project.activeFile === path || project.activeFile.startsWith(path + "/"))) project.activeFile = Object.keys(project.files)[0] ?? null;
  project.updatedAt = timestamp(); return targets.length;
}
export function serializeProject(project) {
  const valid = validateProject(project);
  return JSON.stringify({ ...valid, files: Object.fromEntries(Object.entries(valid.files).sort(([a], [b]) => a.localeCompare(b))) }, null, 2);
}
export function parseProjectDocument(source) {
  if (typeof source !== "string" || encoder.encode(source).byteLength > PROJECT_LIMITS.maxProjectBytes * 2) throw new RangeError("Project document is too large.");
  let parsed; try { parsed = JSON.parse(source); } catch { throw new Error("Invalid project JSON."); }
  return validateProject(parsed);
}
export class AetherProjectDatabase {
  constructor(name = "aether-studio") { this.name = name; this.opening = null; }
  open() {
    if (!globalThis.indexedDB) return Promise.reject(new Error("IndexedDB is unavailable."));
    if (!this.opening) this.opening = new Promise((resolve, reject) => {
      const request = indexedDB.open(this.name, 1);
      request.onupgradeneeded = () => { if (!request.result.objectStoreNames.contains("projects")) request.result.createObjectStore("projects", { keyPath: "id" }); };
      request.onsuccess = () => resolve(request.result);
      request.onerror = () => reject(request.error || new Error("Could not open project database."));
      request.onblocked = () => reject(new Error("Project database upgrade is blocked by another tab."));
    });
    return this.opening;
  }
  async put(project) {
    const valid = validateProject(project), db = await this.open();
    return new Promise((resolve, reject) => { const tx = db.transaction("projects", "readwrite"); tx.objectStore("projects").put(valid); tx.oncomplete = () => resolve(valid.id); tx.onerror = () => reject(tx.error || new Error("Project save failed.")); tx.onabort = () => reject(tx.error || new Error("Project save aborted.")); });
  }
  async get(id) {
    const db = await this.open();
    return new Promise((resolve, reject) => { const tx = db.transaction("projects", "readonly"), req = tx.objectStore("projects").get(id); req.onsuccess = () => resolve(req.result ? validateProject(req.result) : null); req.onerror = () => reject(req.error || new Error("Project read failed.")); });
  }
  async list() {
    const db = await this.open();
    return new Promise((resolve, reject) => { const tx = db.transaction("projects", "readonly"), req = tx.objectStore("projects").getAll(); req.onsuccess = () => resolve(req.result.map(validateProject).sort((a,b) => b.updatedAt.localeCompare(a.updatedAt))); req.onerror = () => reject(req.error || new Error("Project list failed.")); });
  }
  async delete(id) {
    const db = await this.open();
    return new Promise((resolve, reject) => { const tx = db.transaction("projects", "readwrite"); tx.objectStore("projects").delete(id); tx.oncomplete = resolve; tx.onerror = () => reject(tx.error || new Error("Project delete failed.")); });
  }
}
