const sizeInput = document.getElementById("size");
const methodInput = document.getElementById("method");
const matrixA = document.getElementById("matrix-a");
const matrixB = document.getElementById("matrix-b");
const message = document.getElementById("message");
const output = document.getElementById("matrix-c");
const counts = document.getElementById("counts");
const downloadButton = document.getElementById("download");
const multiplyButton = document.getElementById("multiply");
const fileInput = document.getElementById("input-file");
const openPublished = document.getElementById("open-published");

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
  const rows = text.trim().split(/\r?\n/);
  if (rows.length !== n) {
    throw new Error(`${name} needs ${n} rows with ${n} numbers in each row (1–1000).`);
  }
  const values = [];
  for (const row of rows) {
    const cells = row.trim().split(/\s+/);
    if (cells.length !== n || cells.some(value => !/^\d+$/.test(value) ||
        Number(value) < 1 || Number(value) > 1000)) {
      throw new Error(`${name} needs ${n} rows with ${n} numbers in each row (1–1000).`);
    }
    values.push(...cells);
  }
  return values;
}

function isPowerOfTwo(n) {
  while (n > 1 && n % 2 === 0) n /= 2;
  return n === 1;
}

function clearResult() {
  output.hidden = true;
  counts.hidden = true;
  downloadButton.hidden = true;
  resultText = "";
}

function multiply() {
  clearResult();
  if (!engine) {
    showMessage("The calculation is still loading.");
    return;
  }

  const n = Number(sizeInput.value);
  if (!Number.isInteger(n) || n < 1 || n > 128) {
    showMessage("Enter a whole-number matrix size from 1 to 128.", "error");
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
      `Average of ${timing.repetitions.toLocaleString()} runs`;
    counts.hidden = false;
    downloadButton.hidden = false;
    showMessage(result.matchesDirect
      ? `Used ${methodInput.selectedOptions[0].text} for this ${n} × ${n} multiplication.`
      : "The selected method did not match Direct multiplication.",
      result.matchesDirect ? "" : "error");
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
  clearResult();
  try {
    const lines = (await file.text()).trim().split(/\r?\n/);
    const n = Number(lines[0].trim());
    if (!Number.isInteger(n) || n < 1 || n > 128 ||
        lines.length !== 2 * n + 1) {
      throw new Error("The file needs n on the first line, then n rows for A and n rows for B.");
    }
    const a = lines.slice(1, n + 1).join("\n");
    const b = lines.slice(n + 1).join("\n");
    entries(a, n, "Matrix A");
    entries(b, n, "Matrix B");
    sizeInput.value = n;
    matrixA.value = a;
    matrixB.value = b;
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
    showMessage("Enter a whole-number matrix size from 1 to 128 first.", "error");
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
          ? (Number(value) === 0 ? "too short to measure" : Number(value).toExponential(3))
          : Number(value).toLocaleString();
    });
  });
  place.replaceChildren(table);
}

const experiments = [
  { button: "run-counts", size: "count-size", status: "count-status",
    place: "count-table", download: "count-csv", filename: "browser_operation_counts.csv",
    headings: ["n", "Direct additions", "Direct multiplications",
      "Strassen additions/subtractions", "Strassen multiplications",
      "Hybrid additions/subtractions", "Hybrid multiplications"], seconds: [] },
  { button: "run-runtime", size: "runtime-size", status: "runtime-status",
    place: "runtime-table", download: "runtime-csv", filename: "browser_runtime.csv",
    headings: ["n", "Repetitions",
      "Direct (s)", "Strassen (s)", "Hybrid (s)"], seconds: [2, 3, 4] },
  { button: "run-cutoffs", size: null, status: "cutoff-status",
    place: "cutoff-table", download: "cutoff-csv", filename: "browser_cutoff_sweep.csv",
    headings: ["Cutoff n", "Repetitions", "Average seconds"], seconds: [2] },
  { button: "run-arbitrary", size: null, status: "arbitrary-status",
    place: "arbitrary-table", download: "arbitrary-csv",
    filename: "browser_arbitrary_counts.csv",
    headings: ["n", "Whole pad size", "Direct multiplications", "Direct additions",
      "Whole multiplications", "Whole additions/subtractions",
      "Odd multiplications", "Odd additions/subtractions"], seconds: [] },
  { button: "run-arbitrary-performance", size: "arbitrary-family",
    status: "arbitrary-performance-status", place: "arbitrary-performance-table",
    download: "arbitrary-performance-csv",
    filename: "browser_arbitrary_performance.csv",
    headings: ["Family", "n", "Repetitions", "Direct multiplications", "Direct additions",
      "Whole multiplications", "Whole additions/subtractions",
      "Odd multiplications", "Odd additions/subtractions",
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
    status.textContent = "Running…";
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
      let rows = result.rows;
      if (kind === 0) {
        rows = rows.map(row => [row[0], row[2], row[1], row[4], row[3], row[6], row[5]]);
      } else if (kind === 4) {
        rows = rows.map(row => [families[row[0]], ...row.slice(1)]);
      }
      showTable(place, item.headings, rows, item.seconds);
      csvText = [item.headings.join(","), ...rows.map(row => row.join(","))].join("\n") + "\n";
      download.hidden = false;
      status.textContent = `Table ready (${result.rows.length} rows).`;
      status.className = "message";
    } catch (error) {
      status.textContent = error.message || "The experiment could not finish.";
      status.className = "message error";
    } finally {
      button.disabled = false;
    }
  });
});

const revision = document.querySelector('meta[name="build-revision"]').content;
function showEngineError() {
  if (location.protocol === "file:" || location.hostname === "127.0.0.1") {
    showMessage("This file is only the website source. Open the GitHub Pages version below to use the buttons.", "error");
    openPublished.hidden = false;
  } else {
    showMessage("The C++ calculation did not load. Try refreshing the page.", "error");
  }
}

if (typeof createMatrixModule !== "function") {
  showEngineError();
} else {
  createMatrixModule({ locateFile: path => `./${path}?v=${revision}` }).then(module => {
    engine = module;
    multiplyButton.disabled = false;
    experiments.forEach(item => { document.getElementById(item.button).disabled = false; });
    multiply();
  }).catch(showEngineError);
}
