const sizeInput = document.getElementById("size");
const methodInput = document.getElementById("method");
const matrixA = document.getElementById("matrix-a");
const matrixB = document.getElementById("matrix-b");
const message = document.getElementById("message");
const output = document.getElementById("matrix-c");
const counts = document.getElementById("counts");
const downloadButton = document.getElementById("download");
const multiplyButton = document.getElementById("multiply");
const engineStatus = document.getElementById("engine-status");

let engine;
let resultText = "";

function showMessage(text, kind = "") {
  message.textContent = text;
  message.className = `message ${kind}`;
}

function loadExample(n) {
  sizeInput.value = n;
  if (n === 2) {
    matrixA.value = "1 2\n3 4";
    matrixB.value = "5 6\n7 8";
    methodInput.value = "1";
  } else {
    matrixA.value = "1 2 3\n4 5 6\n7 8 9";
    matrixB.value = "2 1 1\n1 2 1\n1 1 2";
    methodInput.value = "4";
  }
  multiply();
}

function entries(text, n, name) {
  const values = text.trim().split(/\s+/);
  if (values.length !== n * n || values.some(value => !/^\d+$/.test(value) ||
      Number(value) < 1 || Number(value) > 1000)) {
    throw new Error(`${name} needs ${n} rows of ${n} positive integers (1–1000).`);
  }
  return values;
}

function multiply() {
  output.hidden = true;
  counts.hidden = true;
  downloadButton.hidden = true;
  if (!engine) {
    showMessage("The C++ engine is still loading.");
    return;
  }

  const n = Number(sizeInput.value);
  if (!Number.isInteger(n) || n < 1 || n > 128) {
    showMessage("Choose a whole-number matrix size from 1 to 128.", "error");
    return;
  }

  try {
    const a = entries(matrixA.value, n, "Matrix A");
    const b = entries(matrixB.value, n, "Matrix B");
    const input = `${n}\n${a.join(" ")}\n${b.join(" ")}`;
    const response = engine.ccall("multiply_matrices", "string", ["string", "number"],
      [input, Number(methodInput.value)]);
    const result = JSON.parse(response);
    if (result.error) throw new Error(result.error);

    resultText = result.rows.map(row => row.join(" ")).join("\n") + "\n";
    output.textContent = resultText;
    output.hidden = false;
    document.getElementById("multiplications").textContent = result.multiplications.toLocaleString();
    document.getElementById("additions").textContent = result.additionsSubtractions.toLocaleString();
    document.getElementById("matches").textContent = result.matchesDirect ? "PASS" : "FAIL";
    counts.hidden = false;
    downloadButton.hidden = false;
    showMessage(result.matchesDirect
      ? `Computed ${n} × ${n} product with ${methodInput.selectedOptions[0].text}.`
      : "The selected method did not match Direct multiplication.",
      result.matchesDirect ? "success" : "error");
  } catch (error) {
    showMessage(error.message || "Could not multiply these matrices.", "error");
  }
}

document.getElementById("matrix-form").addEventListener("submit", event => {
  event.preventDefault();
  multiply();
});
document.getElementById("sample-2").addEventListener("click", () => loadExample(2));
document.getElementById("sample-3").addEventListener("click", () => loadExample(3));
document.getElementById("fill-ones").addEventListener("click", () => {
  const n = Number(sizeInput.value);
  if (!Number.isInteger(n) || n < 1 || n > 128) {
    showMessage("Choose a whole-number matrix size from 1 to 128 first.", "error");
    return;
  }
  const row = Array(n).fill("1").join(" ");
  matrixA.value = Array(n).fill(row).join("\n");
  matrixB.value = matrixA.value;
  multiply();
});
downloadButton.addEventListener("click", () => {
  const file = new Blob([resultText], { type: "text/plain" });
  const url = URL.createObjectURL(file);
  const link = document.createElement("a");
  link.href = url;
  link.download = `product_${sizeInput.value}x${sizeInput.value}.txt`;
  link.click();
  URL.revokeObjectURL(url);
});

createMatrixModule().then(module => {
  engine = module;
  engineStatus.textContent = "C++ engine ready";
  engineStatus.classList.add("ready");
  multiplyButton.disabled = false;
  multiply();
}).catch(() => {
  engineStatus.textContent = "Could not load C++ engine";
  engineStatus.classList.add("failed");
  showMessage("The browser calculation could not start. Please reload the page.", "error");
});
