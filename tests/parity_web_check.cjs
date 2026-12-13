/*
 * Parity check: JS web core vs actual C++17 --ranking output.
 * Usage: node tests/parity_web_check.cjs <cpp_ranking_output.txt>
 * Loads web/app.js core (no DOM), computes ranking, compares to C++ text output.
 */
"use strict";
const fs = require("fs");
const path = require("path");

const core = require(path.join(__dirname, "..", "web", "app.js"));

const cppFile = process.argv[2];
if (!cppFile) {
  console.error("Usage: node tests/parity_web_check.cjs <cpp_ranking_output.txt>");
  process.exit(2);
}

function parseCppRanking(text) {
  const rows = [];
  const re = /^(\d+)\s+(L\d+)\s+(.+?)\s+([0-9]+\.[0-9]+)\s+([0-9]+\.[0-9]+)\s+([0-9]+\.[0-9]+)\s*$/;
  for (const line of text.split(/\r?\n/)) {
    const m = line.match(re);
    if (m) rows.push({ rank: +m[1], id: m[2], m1: m[4], m2: m[5], s: m[6] });
  }
  return rows;
}

const cpp = parseCppRanking(fs.readFileSync(cppFile, "utf8"));
const js = core.buildRanking(core.cloneDataset()).map((c) => ({
  id: c.id,
  m1: c.skorM1.toFixed(2),
  m2: c.skorM2.toFixed(2),
  s: c.skorAkhir.toFixed(2),
}));

let pass = 0, fail = 0;
const n = Math.max(cpp.length, js.length);
for (let i = 0; i < n; i++) {
  const a = cpp[i], b = js[i];
  const ok = a && b && a.id === b.id && a.m1 === b.m1 && a.m2 === b.m2 && a.s === b.s;
  if (ok) pass++; else {
    fail++;
    console.log(`[FAIL] rank ${i + 1}: C++=${a ? `${a.id}/${a.m1}/${a.m2}/${a.s}` : "NONE"} ` +
      `JS=${b ? `${b.id}/${b.m1}/${b.m2}/${b.s}` : "NONE"}`);
  }
}

const cases = [
  { name: "VALID normal", expectedStatus: "VALID", rec: { id: "T1", nama: "T", periode: "2026-P1", areaHa: 1, hasilPanenKgPerHa: 5000, kualitas: 70, frekuensiPanen: 3, volumeAirM3: 800, pupukKg: 400, jamOrang: 250 } },
  { name: "DATA_INCOMPLETE kosong nama", expectedStatus: "DATA_INCOMPLETE", rec: { id: "T2", nama: "", periode: "2026-P1", areaHa: 1, hasilPanenKgPerHa: 5000, kualitas: 70, frekuensiPanen: 3, volumeAirM3: 800, pupukKg: 400, jamOrang: 250 } },
  { name: "INVALID hasil negatif", expectedStatus: "INVALID", rec: { id: "T3", nama: "T", periode: "2026-P1", areaHa: 1, hasilPanenKgPerHa: -5, kualitas: 70, frekuensiPanen: 3, volumeAirM3: 800, pupukKg: 400, jamOrang: 250 } },
  { name: "INVALID kualitas 150", expectedStatus: "INVALID", rec: { id: "T4", nama: "T", periode: "2026-P1", areaHa: 1, hasilPanenKgPerHa: 5000, kualitas: 150, frekuensiPanen: 3, volumeAirM3: 800, pupukKg: 400, jamOrang: 250 } },
];
for (const tc of cases) {
  const c = core.cloneDataset()[0];
  Object.assign(c, tc.rec);
  core.deriveFields(c);
  const st = core.validateRecord(c).status;
  const ok = st === tc.expectedStatus;
  if (ok) pass++; else { fail++; console.log(`[FAIL] status ${tc.name}: JS=${st} expected=${tc.expectedStatus}`); }
}

console.log(`PARITY: PASSED ${pass} / FAILED ${fail} (ranking rows ${cpp.length}, status cases ${cases.length})`);
process.exit(fail === 0 ? 0 : 1);
