const starter = `# Welcome to AETHER
fn main():
    let greeting = "Hello from AETHER"
    let answer = 42
    if answer >= 40:
        print(greeting)
`;

const source = document.querySelector("#source");
const gutter = document.querySelector("#gutter");
const output = document.querySelector("#output");
const runButton = document.querySelector("#runBtn");
const engineStatus = document.querySelector("#engineStatus");
const pipelineStatus = document.querySelector("#pipelineStatus");
const bottomStatus = document.querySelector("#bottomStatus");
const resultLabel = document.querySelector("#resultLabel");
const stageButtons = [...document.querySelectorAll(".stage")];
let compiler = null;
let selectedCommand = "check";
let busy = false;

source.value = starter;
function updateGutter() {
  const count = source.value.split("\n").length;
  gutter.textContent = Array.from({length: count}, (_, i) => i + 1).join("\n");
}
source.addEventListener("input", updateGutter);
source.addEventListener("scroll", () => { gutter.scrollTop = source.scrollTop; });
source.addEventListener("keydown", event => {
  if (event.key === "Tab") {
    event.preventDefault();
    const start = source.selectionStart, end = source.selectionEnd;
    source.setRangeText("    ", start, end, "end");
    updateGutter();
  }
  if ((event.ctrlKey || event.metaKey) && event.key === "Enter") {
    event.preventDefault();
    compile(selectedCommand);
  }
});
updateGutter();

function setStatus(text, ready = false) {
  engineStatus.textContent = text;
  pipelineStatus.textContent = text;
  bottomStatus.textContent = text;
  document.querySelector(".top-status i").style.background = ready ? "#80d5ad" : "#e3b86a";
}
function appendOutput(text) {
  output.textContent = text || "(compiler produced no output)";
  output.scrollTop = 0;
}
function selectStage(command) {
  selectedCommand = command;
  stageButtons.forEach(button => button.classList.toggle("active", button.dataset.command === command));
  runButton.innerHTML = '<span>▶</span> ' + (command === "check" ? "Compile" : "Run " + command);
}
stageButtons.forEach(button => button.addEventListener("click", () => selectStage(button.dataset.command)));

async function loadCompiler() {
  try {
    const { default: createAetherModule } = await import("./runtime/aether.js");
    compiler = await createAetherModule({
      print: line => { capturedOut.push(String(line)); },
      printErr: line => { capturedErr.push(String(line)); },
      locateFile: path => new URL("./runtime/" + path, import.meta.url).href
    });
    setStatus("WebAssembly compiler ready", true);
    runButton.disabled = false;
    appendOutput("AETHER compiler loaded successfully.\nSelect a pipeline stage and compile your source.");
    resultLabel.textContent = "READY";
  } catch (error) {
    setStatus("Compiler unavailable");
    appendOutput("The WebAssembly compiler could not be loaded.\n\n" + (error?.stack || error) + "\n\nIf this is a fresh deployment, check the GitHub Actions Web build and Pages deployment logs.");
    resultLabel.textContent = "LOAD ERROR";
  }
}

let capturedOut = [];
let capturedErr = [];
async function compile(command) {
  if (!compiler || busy) return;
  busy = true;
  runButton.disabled = true;
  resultLabel.textContent = "COMPILING";
  appendOutput("Running the AETHER " + command + " pipeline…");
  try {
    capturedOut = [];
    capturedErr = [];
    compiler.FS.writeFile("/main.ae", source.value);
    let exitCode = 0;
    try {
      exitCode = compiler.callMain([command, "/main.ae"]);
    } catch (error) {
      if (typeof error?.status === "number") exitCode = error.status;
      else throw error;
    }
    const stdout = capturedOut.join("\n");
    const stderr = capturedErr.join("\n");
    const combined = [stdout, stderr].filter(Boolean).join("\n");
    appendOutput(combined || (exitCode === 0 ? "AETHER " + command + ": completed with no textual output." : "Compiler exited with code " + exitCode));
    resultLabel.textContent = exitCode === 0 ? "SUCCESS" : "DIAGNOSTICS";
    pipelineStatus.textContent = exitCode === 0 ? command + " completed" : "Compiler reported errors";
    bottomStatus.textContent = exitCode === 0 ? "Compilation stage passed" : "Review compiler diagnostics";
  } catch (error) {
    appendOutput("Compiler invocation failed:\n" + (error?.stack || error));
    resultLabel.textContent = "RUNTIME ERROR";
  } finally {
    busy = false;
    runButton.disabled = false;
  }
}

runButton.addEventListener("click", () => compile(selectedCommand));
document.querySelector("#sampleBtn").addEventListener("click", () => {
  source.value = starter;
  updateGutter();
  appendOutput("Example loaded. Select a pipeline stage and compile.");
  resultLabel.textContent = "READY";
});
document.querySelector("#downloadBtn").addEventListener("click", () => {
  const blob = new Blob([source.value], {type: "text/plain;charset=utf-8"});
  const url = URL.createObjectURL(blob);
  const link = document.createElement("a");
  link.href = url; link.download = "main.ae"; link.click();
  URL.revokeObjectURL(url);
});
document.querySelector("#clearBtn").addEventListener("click", () => {
  appendOutput("Output cleared.");
  resultLabel.textContent = "READY";
});
selectStage("check");
loadCompiler();
