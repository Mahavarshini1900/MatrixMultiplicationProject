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
const fileInput = document.getElementById("input-file");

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

function isPowerOfTwo(n) {
  while (n > 1 && n % 2 === 0) n /= 2;
  return n === 1;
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
    const timingResponse = engine.ccall("measure_matrices", "string", ["string", "number"],
      [input, Number(methodInput.value)]);
    const timing = JSON.parse(timingResponse);
    if (timing.error) throw new Error(timing.error);

    resultText = result.rows.map(row => row.join(" ")).join("\n") + "\n";
    output.textContent = resultText;
    output.hidden = false;
    document.getElementById("multiplications").textContent = result.multiplications.toLocaleString();
    document.getElementById("additions").textContent = result.additionsSubtractions.toLocaleString();
    document.getElementById("matches").textContent = result.matchesDirect ? "PASS" : "FAIL";
    document.getElementById("seconds").textContent = `${timing.seconds.toExponential(3)} s`;
    document.getElementById("repetitions").textContent =
      `Average of ${timing.repetitions.toLocaleString()} timed runs`;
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
fileInput.addEventListener("change", async () => {
  const file = fileInput.files[0];
  if (!file) return;
  try {
    const values = (await file.text()).trim().split(/\s+/);
    const n = Number(values[0]);
    if (!Number.isInteger(n) || n < 1 || n > 128 ||
        values.length !== 1 + 2 * n * n) {
      throw new Error("The file needs n, then n rows of A, then n rows of B.");
    }
    const rows = values.slice(1);
    const format = start => Array.from({ length: n }, (_, i) =>
      rows.slice(start + i * n, start + (i + 1) * n).join(" ")).join("\n");
    sizeInput.value = n;
    matrixA.value = format(0);
    matrixB.value = format(n * n);
    if (!isPowerOfTwo(n) && (methodInput.value === "1" || methodInput.value === "2")) {
      methodInput.value = "4";
    }
    multiply();
  } catch (error) {
    showMessage(error.message || "Could not read the input file.", "error");
  }
});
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
function saveText(text, filename) {
  const file = new Blob([text], { type: "text/plain" });
  const url = URL.createObjectURL(file);
  const link = document.createElement("a");
  link.href = url;
  link.download = filename;
  link.click();
  setTimeout(() => URL.revokeObjectURL(url), 1000);
}
downloadButton.addEventListener("click", () =>
  saveText(resultText, `product_${sizeInput.value}x${sizeInput.value}.txt`));

function showTable(place, headings, rows, secondsColumns) {
  const table = document.createElement("table");
  const header = table.createTHead().insertRow();
  headings.forEach(label => {
    const cell = document.createElement("th");
    cell.scope = "col";
    cell.textContent = label;
    header.appendChild(cell);
  });
  const body = table.createTBody();
  rows.forEach(row => {
    const line = body.insertRow();
    row.forEach((value, index) => {
      const cell = line.insertCell();
      cell.textContent = typeof value === "string" ? value :
        secondsColumns.includes(index)
          ? (Number(value) === 0 ? "below clock resolution" : Number(value).toExponential(3))
          : Number(value).toLocaleString();
    });
  });
  place.replaceChildren(table);
}

const experiments = [
  { button: "run-counts", size: "count-size", status: "count-status",
    place: "count-table", download: "count-csv", filename: "browser_operation_counts.csv",
    headings: ["n", "Direct ×", "Direct +",
      "Strassen ×", "Strassen +/−", "Hybrid ×", "Hybrid +/−"], seconds: [] },
  { button: "run-runtime", size: "runtime-size", status: "runtime-status",
    place: "runtime-table", download: "runtime-csv", filename: "browser_runtime.csv",
    headings: ["n", "Repetitions",
      "Direct (s)", "Strassen (s)", "Hybrid (s)"], seconds: [2, 3, 4] },
  { button: "run-cutoffs", size: null, status: "cutoff-status",
    place: "cutoff-table", download: "cutoff-csv", filename: "browser_cutoff_sweep.csv",
    headings: ["Cutoff n", "Hybrid time (s)"], seconds: [1] },
  { button: "run-arbitrary", size: null, status: "arbitrary-status",
    place: "arbitrary-table", download: "arbitrary-csv",
    filename: "browser_arbitrary_counts.csv",
    headings: ["n", "Whole pad size", "Direct ×", "Direct +",
      "Whole ×", "Whole +/−", "Odd ×", "Odd +/−"], seconds: [] },
  { button: "run-arbitrary-performance", size: "arbitrary-family",
    status: "arbitrary-performance-status", place: "arbitrary-performance-table",
    download: "arbitrary-performance-csv",
    filename: "browser_arbitrary_performance.csv",
    headings: ["Family", "n", "Repetitions", "Direct ×", "Direct +",
      "Whole ×", "Whole +/−", "Odd ×", "Odd +/−",
      "Direct (s)", "Whole (s)", "Odd (s)"], seconds: [9, 10, 11] }
];

experiments.forEach((item, kind) => {
  const button = document.getElementById(item.button);
  const status = document.getElementById(item.status);
  const place = document.getElementById(item.place);
  const download = document.getElementById(item.download);
  let csvText = "";
  download.addEventListener("click", () => saveText(csvText, item.filename));
  button.addEventListener("click", async () => {
    button.disabled = true;
    status.textContent = "Running in this browser…";
    status.className = "message";
    place.replaceChildren();
    download.hidden = true;
    await new Promise(resolve => setTimeout(resolve, 30));
    try {
      const maxN = kind === 2 ? 128 :
        kind === 3 ? 0 : Number(document.getElementById(item.size).value);
      const response = engine.ccall("run_experiment", "string",
        ["number", "number"], [kind, maxN]);
      const result = JSON.parse(response);
      if (result.error) throw new Error(result.error);
      const families = ["2^k+1", "2^(k+1)-1", "3*2^(k-1)"];
      const rows = kind === 4
        ? result.rows.map(row => [families[row[0]], ...row.slice(1)])
        : result.rows;
      showTable(place, item.headings, rows, item.seconds);
      csvText = [item.headings.join(","), ...rows.map(row => row.join(","))].join("\n") + "\n";
      download.hidden = false;
      status.textContent = `Completed ${result.rows.length} rows. Browser results may differ from the saved Mac measurements.`;
      status.className = "message success";
    } catch (error) {
      status.textContent = error.message || "The experiment could not finish.";
      status.className = "message error";
    } finally {
      button.disabled = false;
    }
  });
});

const revision = document.querySelector('meta[name="build-revision"]').content;
createMatrixModule({ locateFile: path => `./${path}?v=${revision}` }).then(module => {
  engine = module;
  engineStatus.textContent = "C++ engine ready";
  engineStatus.classList.add("ready");
  multiplyButton.disabled = false;
  experiments.forEach(item => { document.getElementById(item.button).disabled = false; });
  multiply();
}).catch(() => {
  engineStatus.textContent = "Could not load C++ engine";
  engineStatus.classList.add("failed");
  showMessage("The browser calculation could not start. Please reload the page.", "error");
});
