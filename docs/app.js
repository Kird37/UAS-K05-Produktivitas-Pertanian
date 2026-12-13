/*
 * K05 - Demo web statis (JavaScript).
 * Meniru formula C++17 (src/m1.cpp, src/m2.cpp, src/scoring.cpp, src/sorter.cpp)
 * agar hasil numerik/status dapat dibandingkan. Implementasi algoritma utama tetap C++17.
 */
(function () {
  "use strict";

  // Dataset sintetis fiktif (30 record). Sumber: data/dataset_synthetic.csv (seed 42).
  var DATASET = [{"id":"L001","nama":"Lahan Alfa","periode":"2026-P1","areaHa":2.15,"hasilPanenKgPerHa":6715.41,"kualitas":46.93,"frekuensiPanen":1,"totalHasilKg":14438.13,"volumeAirM3":783.82,"pupukKg":575.02,"jamOrang":197.91,"efisiensiAir":19.28,"efisiensiPupuk":24.1,"efisiensiTenagaKerja":69.7,"status":"VALID"},{"id":"L002","nama":"Lahan Bravo","periode":"2026-P1","areaHa":1.11,"hasilPanenKgPerHa":5366.45,"kualitas":45.82,"frekuensiPanen":3,"totalHasilKg":5956.76,"volumeAirM3":565.63,"pupukKg":372.63,"jamOrang":110.46,"efisiensiAir":10.36,"efisiensiPupuk":17.07,"efisiensiTenagaKerja":53.68,"status":"VALID"},{"id":"L003","nama":"Lahan Charlie","periode":"2026-P1","areaHa":2.26,"hasilPanenKgPerHa":4986.56,"kualitas":68.11,"frekuensiPanen":4,"totalHasilKg":11269.63,"volumeAirM3":1690.83,"pupukKg":283.84,"jamOrang":333.7,"efisiensiAir":6.66,"efisiensiPupuk":37.12,"efisiensiTenagaKerja":35.71,"status":"VALID"},{"id":"L004","nama":"Lahan Delta","periode":"2026-P1","areaHa":1.24,"hasilPanenKgPerHa":4617.71,"kualitas":60.44,"frekuensiPanen":3,"totalHasilKg":5725.96,"volumeAirM3":410.85,"pupukKg":254.46,"jamOrang":313.45,"efisiensiAir":13.6,"efisiensiPupuk":22.72,"efisiensiTenagaKerja":18.32,"status":"VALID"},{"id":"L005","nama":"Lahan Echo","periode":"2026-P1","areaHa":2.43,"hasilPanenKgPerHa":7357.93,"kualitas":72.68,"frekuensiPanen":3,"totalHasilKg":17879.77,"volumeAirM3":1110.83,"pupukKg":331.68,"jamOrang":238.62,"efisiensiAir":16.71,"efisiensiPupuk":51.63,"efisiensiTenagaKerja":69.74,"status":"VALID"},{"id":"L006","nama":"Lahan Foxtrot","periode":"2026-P1","areaHa":2.19,"hasilPanenKgPerHa":7331.45,"kualitas":59.8,"frekuensiPanen":4,"totalHasilKg":16055.88,"volumeAirM3":1582.91,"pupukKg":663.69,"jamOrang":205.31,"efisiensiAir":10.38,"efisiensiPupuk":24.75,"efisiensiTenagaKerja":79.2,"status":"VALID"},{"id":"L007","nama":"Lahan Golf","periode":"2026-P1","areaHa":1.27,"hasilPanenKgPerHa":5283.67,"kualitas":63.21,"frekuensiPanen":4,"totalHasilKg":6710.26,"volumeAirM3":839.1,"pupukKg":282.93,"jamOrang":183.39,"efisiensiAir":7.56,"efisiensiPupuk":22.16,"efisiensiTenagaKerja":37.29,"status":"VALID"},{"id":"L008","nama":"Lahan Hotel","periode":"2026-P1","areaHa":1.33,"hasilPanenKgPerHa":7443.23,"kualitas":58.74,"frekuensiPanen":3,"totalHasilKg":9899.5,"volumeAirM3":600.33,"pupukKg":342.16,"jamOrang":323.3,"efisiensiAir":16.02,"efisiensiPupuk":27.33,"efisiensiTenagaKerja":30.43,"status":"VALID"},{"id":"L009","nama":"Lahan India","periode":"2026-P1","areaHa":1.17,"hasilPanenKgPerHa":7276.36,"kualitas":50.7,"frekuensiPanen":4,"totalHasilKg":8513.34,"volumeAirM3":542.46,"pupukKg":183.17,"jamOrang":282.91,"efisiensiAir":14.61,"efisiensiPupuk":46.55,"efisiensiTenagaKerja":29.74,"status":"VALID"},{"id":"L010","nama":"Lahan Juliet","periode":"2026-P1","areaHa":1.18,"hasilPanenKgPerHa":4575.33,"kualitas":40,"frekuensiPanen":1,"totalHasilKg":5398.89,"volumeAirM3":762.85,"pupukKg":137.15,"jamOrang":155.59,"efisiensiAir":7.29,"efisiensiPupuk":37.43,"efisiensiTenagaKerja":37.12,"status":"VALID"},{"id":"L011","nama":"Lahan Kilo","periode":"2026-P1","areaHa":1.25,"hasilPanenKgPerHa":5058.21,"kualitas":68.65,"frekuensiPanen":4,"totalHasilKg":6322.76,"volumeAirM3":500.72,"pupukKg":284.13,"jamOrang":153.27,"efisiensiAir":13.09,"efisiensiPupuk":21.44,"efisiensiTenagaKerja":42.57,"status":"VALID"},{"id":"L012","nama":"Lahan Lima","periode":"2026-P1","areaHa":1.43,"hasilPanenKgPerHa":6428.47,"kualitas":55.75,"frekuensiPanen":4,"totalHasilKg":9192.71,"volumeAirM3":552.39,"pupukKg":408.3,"jamOrang":187.62,"efisiensiAir":17.13,"efisiensiPupuk":23.49,"efisiensiTenagaKerja":47.96,"status":"VALID"},{"id":"L013","nama":"Lahan Mike","periode":"2026-P1","areaHa":0.96,"hasilPanenKgPerHa":5367.02,"kualitas":75.94,"frekuensiPanen":2,"totalHasilKg":5152.34,"volumeAirM3":436.47,"pupukKg":321.08,"jamOrang":120.53,"efisiensiAir":12.33,"efisiensiPupuk":16.17,"efisiensiTenagaKerja":42.92,"status":"VALID"},{"id":"L014","nama":"Lahan November","periode":"2026-P1","areaHa":1.21,"hasilPanenKgPerHa":7541.83,"kualitas":48.54,"frekuensiPanen":1,"totalHasilKg":9125.61,"volumeAirM3":604.96,"pupukKg":416.13,"jamOrang":202.13,"efisiensiAir":15.83,"efisiensiPupuk":23.27,"efisiensiTenagaKerja":46.95,"status":"VALID"},{"id":"L015","nama":"Lahan Oscar","periode":"2026-P1","areaHa":1.94,"hasilPanenKgPerHa":5214.51,"kualitas":65.72,"frekuensiPanen":1,"totalHasilKg":10116.15,"volumeAirM3":769.55,"pupukKg":537.72,"jamOrang":240.04,"efisiensiAir":12.66,"efisiensiPupuk":18.35,"efisiensiTenagaKerja":43.6,"status":"VALID"},{"id":"L016","nama":"Lahan Papa","periode":"2026-P1","areaHa":1.9,"hasilPanenKgPerHa":6865.57,"kualitas":63.96,"frekuensiPanen":4,"totalHasilKg":13044.58,"volumeAirM3":1204.61,"pupukKg":487.12,"jamOrang":330.63,"efisiensiAir":10.73,"efisiensiPupuk":26.22,"efisiensiTenagaKerja":40.26,"status":"VALID"},{"id":"L017","nama":"Lahan Quebec","periode":"2026-P1","areaHa":1.94,"hasilPanenKgPerHa":4294.67,"kualitas":66.98,"frekuensiPanen":2,"totalHasilKg":8331.66,"volumeAirM3":1223,"pupukKg":669.91,"jamOrang":452.62,"efisiensiAir":6.35,"efisiensiPupuk":13.18,"efisiensiTenagaKerja":18.22,"status":"VALID"},{"id":"L018","nama":"Lahan Romeo","periode":"2026-P1","areaHa":2.44,"hasilPanenKgPerHa":7833.8,"kualitas":74.41,"frekuensiPanen":2,"totalHasilKg":19114.47,"volumeAirM3":1075.56,"pupukKg":440.19,"jamOrang":584.73,"efisiensiAir":16.7,"efisiensiPupuk":41.65,"efisiensiTenagaKerja":33.47,"status":"VALID"},{"id":"L019","nama":"Lahan Sierra","periode":"2026-P1","areaHa":1.41,"hasilPanenKgPerHa":4050.45,"kualitas":50.42,"frekuensiPanen":3,"totalHasilKg":5711.13,"volumeAirM3":1016.43,"pupukKg":263.41,"jamOrang":343.07,"efisiensiAir":5.94,"efisiensiPupuk":21.72,"efisiensiTenagaKerja":16.65,"status":"VALID"},{"id":"L020","nama":"Lahan Tango","periode":"2026-P1","areaHa":2.16,"hasilPanenKgPerHa":7121.91,"kualitas":70.52,"frekuensiPanen":4,"totalHasilKg":15383.33,"volumeAirM3":683.07,"pupukKg":457.7,"jamOrang":280.74,"efisiensiAir":24.04,"efisiensiPupuk":35.2,"efisiensiTenagaKerja":57.56,"status":"VALID"},{"id":"L021","nama":"Lahan Uniform","periode":"2026-P1","areaHa":1.23,"hasilPanenKgPerHa":4052.91,"kualitas":40,"frekuensiPanen":2,"totalHasilKg":4985.08,"volumeAirM3":931.77,"pupukKg":308.3,"jamOrang":114.06,"efisiensiAir":5.38,"efisiensiPupuk":16.48,"efisiensiTenagaKerja":45.09,"status":"VALID"},{"id":"L022","nama":"Lahan Victor","periode":"2026-P1","areaHa":2.46,"hasilPanenKgPerHa":4754.79,"kualitas":51.39,"frekuensiPanen":2,"totalHasilKg":11696.78,"volumeAirM3":1760.43,"pupukKg":334.68,"jamOrang":397.65,"efisiensiAir":6.23,"efisiensiPupuk":36.98,"efisiensiTenagaKerja":29.18,"status":"VALID"},{"id":"L023","nama":"Lahan Whiskey","periode":"2026-P1","areaHa":1.21,"hasilPanenKgPerHa":3705.49,"kualitas":40.98,"frekuensiPanen":3,"totalHasilKg":4483.64,"volumeAirM3":939.66,"pupukKg":315.36,"jamOrang":151.59,"efisiensiAir":4.94,"efisiensiPupuk":13.25,"efisiensiTenagaKerja":27.99,"status":"VALID"},{"id":"L024","nama":"Lahan Xray","periode":"2026-P1","areaHa":0.88,"hasilPanenKgPerHa":7023.01,"kualitas":43.2,"frekuensiPanen":1,"totalHasilKg":6180.25,"volumeAirM3":728.74,"pupukKg":171.36,"jamOrang":166.11,"efisiensiAir":9.01,"efisiensiPupuk":38.02,"efisiensiTenagaKerja":35.96,"status":"VALID"},{"id":"L025","nama":"Lahan Yankee","periode":"2026-P1","areaHa":0.83,"hasilPanenKgPerHa":5998.86,"kualitas":74.5,"frekuensiPanen":2,"totalHasilKg":4979.05,"volumeAirM3":279.28,"pupukKg":85.52,"jamOrang":202.83,"efisiensiAir":17.55,"efisiensiPupuk":59.39,"efisiensiTenagaKerja":24.4,"status":"VALID"},{"id":"L026","nama":"Lahan Zulu","periode":"2026-P1","areaHa":1.73,"hasilPanenKgPerHa":5674.24,"kualitas":77.67,"frekuensiPanen":2,"totalHasilKg":9816.44,"volumeAirM3":736.22,"pupukKg":296.52,"jamOrang":312.03,"efisiensiAir":13.62,"efisiensiPupuk":32.57,"efisiensiTenagaKerja":32.26,"status":"VALID"},{"id":"L027","nama":"Lahan Arjuna","periode":"2026-P1","areaHa":1.38,"hasilPanenKgPerHa":5389.28,"kualitas":45.31,"frekuensiPanen":3,"totalHasilKg":7437.21,"volumeAirM3":1208.93,"pupukKg":411.08,"jamOrang":163.44,"efisiensiAir":6.42,"efisiensiPupuk":19.33,"efisiensiTenagaKerja":44.95,"status":"VALID"},{"id":"L028","nama":"Lahan Bima","periode":"2026-P1","areaHa":1.43,"hasilPanenKgPerHa":5203.99,"kualitas":70.43,"frekuensiPanen":2,"totalHasilKg":7441.71,"volumeAirM3":1025.01,"pupukKg":217.03,"jamOrang":246.79,"efisiensiAir":7.15,"efisiensiPupuk":33.32,"efisiensiTenagaKerja":28.47,"status":"VALID"},{"id":"L029","nama":"Lahan Cakra","periode":"2026-P1","areaHa":0.89,"hasilPanenKgPerHa":7870.83,"kualitas":83.46,"frekuensiPanen":4,"totalHasilKg":7005.04,"volumeAirM3":751.38,"pupukKg":216.41,"jamOrang":111.14,"efisiensiAir":9.55,"efisiensiPupuk":33.51,"efisiensiTenagaKerja":65.6,"status":"VALID"},{"id":"L030","nama":"Lahan Darma","periode":"2026-P1","areaHa":2.14,"hasilPanenKgPerHa":7870.83,"kualitas":83.46,"frekuensiPanen":4,"totalHasilKg":16843.58,"volumeAirM3":1658.89,"pupukKg":664.06,"jamOrang":473.28,"efisiensiAir":10.15,"efisiensiPupuk":25.36,"efisiensiTenagaKerja":35.59,"status":"VALID"}];

  // ---------------------------------------------------------------
  // Core algorithm (mirror of C++17). Pure functions, no DOM.
  // ---------------------------------------------------------------
  var M1_W = { hasil: 0.50, kualitas: 0.30, frekuensi: 0.20 };
  var M2_W = { air: 0.35, pupuk: 0.35, tenaga: 0.30 };

  function benefit(x, minVal, maxVal) {
    if (maxVal === minVal) return 50.0;
    return 100.0 * (x - minVal) / (maxVal - minVal);
  }

  function cloneRecord(r) {
    return {
      id: r.id, nama: r.nama, periode: r.periode,
      areaHa: r.areaHa, hasilPanenKgPerHa: r.hasilPanenKgPerHa, kualitas: r.kualitas,
      frekuensiPanen: r.frekuensiPanen, totalHasilKg: r.totalHasilKg,
      volumeAirM3: r.volumeAirM3, pupukKg: r.pupukKg, jamOrang: r.jamOrang,
      efisiensiAir: r.efisiensiAir, efisiensiPupuk: r.efisiensiPupuk,
      efisiensiTenagaKerja: r.efisiensiTenagaKerja,
      status: r.status, statusReason: r.statusReason || "",
      skorM1: 0.0, skorM2: 0.0, skorAkhir: 0.0, skorTerhitung: false
    };
  }

  function cloneDataset() { return DATASET.map(cloneRecord); }

  // Mirror of menu.cpp validateCandidate (used when adding/editing records).
  function validateRecord(c) {
    var id = (c.id || "").trim();
    var nama = (c.nama || "").trim();
    var periode = (c.periode || "").trim();
    if (!id || !nama || !periode) {
      return { status: "DATA_INCOMPLETE", reason: "field wajib kosong (id/nama/periode)" };
    }
    var positives = [c.areaHa, c.hasilPanenKgPerHa, c.totalHasilKg, c.volumeAirM3,
      c.pupukKg, c.jamOrang, c.efisiensiAir, c.efisiensiPupuk, c.efisiensiTenagaKerja];
    for (var i = 0; i < positives.length; i++) {
      if (!(positives[i] > 0)) {
        return { status: "INVALID", reason: "nilai numerik harus > 0" };
      }
    }
    if (c.kualitas < 0 || c.kualitas > 100) {
      return { status: "INVALID", reason: "kualitas di luar rentang 0-100" };
    }
    if (c.frekuensiPanen < 0) {
      return { status: "INVALID", reason: "frekuensi panen negatif" };
    }
    return { status: "VALID", reason: "" };
  }

  function deriveFields(c) {
    c.totalHasilKg = c.hasilPanenKgPerHa * c.areaHa;
    c.efisiensiAir = c.volumeAirM3 > 0 ? c.totalHasilKg / c.volumeAirM3 : 0.0;
    c.efisiensiPupuk = c.pupukKg > 0 ? c.totalHasilKg / c.pupukKg : 0.0;
    c.efisiensiTenagaKerja = c.jamOrang > 0 ? c.totalHasilKg / c.jamOrang : 0.0;
  }

  function collectMinMax(list) {
    var mm = {};
    var fields = [
      ["hasil", "hasilPanenKgPerHa"], ["kualitas", "kualitas"],
      ["frekuensi", "frekuensiPanen"], ["air", "efisiensiAir"],
      ["pupuk", "efisiensiPupuk"], ["tenaga", "efisiensiTenagaKerja"]
    ];
    for (var i = 0; i < list.length; i++) {
      var c = list[i];
      if (c.status !== "VALID") continue;
      for (var f = 0; f < fields.length; f++) {
        var key = fields[f][0];
        var v = Number(c[fields[f][1]]);
        if (!mm[key]) mm[key] = { minVal: v, maxVal: v };
        else {
          if (v < mm[key].minVal) mm[key].minVal = v;
          if (v > mm[key].maxVal) mm[key].maxVal = v;
        }
      }
    }
    return mm;
  }

  function scoreAll(list) {
    var mm = collectMinMax(list);
    for (var i = 0; i < list.length; i++) {
      var c = list[i];
      if (c.status === "VALID" && mm.hasil) {
        var sHasil = benefit(c.hasilPanenKgPerHa, mm.hasil.minVal, mm.hasil.maxVal);
        var sKualitas = benefit(c.kualitas, mm.kualitas.minVal, mm.kualitas.maxVal);
        var sFrek = benefit(c.frekuensiPanen, mm.frekuensi.minVal, mm.frekuensi.maxVal);
        c.skorM1 = M1_W.hasil * sHasil + M1_W.kualitas * sKualitas + M1_W.frekuensi * sFrek;

        var sAir = benefit(c.efisiensiAir, mm.air.minVal, mm.air.maxVal);
        var sPupuk = benefit(c.efisiensiPupuk, mm.pupuk.minVal, mm.pupuk.maxVal);
        var sTenaga = benefit(c.efisiensiTenagaKerja, mm.tenaga.minVal, mm.tenaga.maxVal);
        c.skorM2 = M2_W.air * sAir + M2_W.pupuk * sPupuk + M2_W.tenaga * sTenaga;

        c.skorAkhir = 0.50 * c.skorM1 + 0.50 * c.skorM2;
        c.skorTerhitung = true;
      } else {
        c.skorM1 = 0.0; c.skorM2 = 0.0; c.skorAkhir = 0.0; c.skorTerhitung = false;
      }
    }
    return mm;
  }

  function isBetter(a, b) {
    if (a.skorAkhir !== b.skorAkhir) return a.skorAkhir > b.skorAkhir;
    if (a.skorM1 !== b.skorM1) return a.skorM1 > b.skorM1;
    return a.id < b.id;
  }

  // Manual Selection Sort (mirror sorter.cpp); intentionally not Array.prototype.sort.
  function selectionSortByScoreDesc(arr) {
    for (var i = 0; i + 1 < arr.length; i++) {
      var best = i;
      for (var j = i + 1; j < arr.length; j++) {
        if (isBetter(arr[j], arr[best])) best = j;
      }
      if (best !== i) {
        var tmp = arr[i]; arr[i] = arr[best]; arr[best] = tmp;
      }
    }
    return arr;
  }

  function buildRanking(list) {
    scoreAll(list);
    var valid = [];
    for (var i = 0; i < list.length; i++) {
      if (list[i].status === "VALID" && list[i].skorTerhitung) valid.push(list[i]);
    }
    return selectionSortByScoreDesc(valid);
  }

  function linearSearchById(list, id) {
    for (var i = 0; i < list.length; i++) {
      if (list[i].id === id) return list[i];
    }
    return null;
  }

  function linearSearchByNama(list, nama) {
    var key = (nama || "").toLowerCase();
    for (var i = 0; i < list.length; i++) {
      if ((list[i].nama || "").toLowerCase() === key) return list[i];
    }
    return null;
  }

  function fmt2(x) { return Number(x).toFixed(2); }

  // Expose core for parity tests under Node.
  if (typeof module !== "undefined" && module.exports) {
    module.exports = {
      DATASET: DATASET, M1_W: M1_W, M2_W: M2_W,
      benefit: benefit, cloneDataset: cloneDataset, validateRecord: validateRecord,
      deriveFields: deriveFields, collectMinMax: collectMinMax, scoreAll: scoreAll,
      selectionSortByScoreDesc: selectionSortByScoreDesc, buildRanking: buildRanking,
      linearSearchById: linearSearchById, linearSearchByNama: linearSearchByNama
    };
  }

  // ---------------------------------------------------------------
  // Browser UI (skipped when loaded under Node for parity tests)
  // ---------------------------------------------------------------
  if (typeof document === "undefined") return;

  var state = { records: cloneDataset(), editingId: null };

  function $(id) { return document.getElementById(id); }
  function esc(s) {
    return String(s == null ? "" : s)
      .replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;")
      .replace(/"/g, "&quot;");
  }
  function statusBadge(status, reason) {
    var title = reason ? " title=\"" + esc(reason) + "\"" : "";
    return "<span class=\"badge " + status + "\"" + title + ">" + status + "</span>";
  }
  function setMsg(el, text, cls) {
    el.textContent = text || "";
    el.className = "message" + (cls ? " " + cls : "");
  }

  function scoreSummary(list) {
    var v = 0, inc = 0, inv = 0;
    for (var i = 0; i < list.length; i++) {
      if (list[i].status === "VALID") v++;
      else if (list[i].status === "DATA_INCOMPLETE") inc++;
      else inv++;
    }
    return "Total: " + list.length + " | VALID: " + v + " | DATA_INCOMPLETE: " + inc +
      " | INVALID: " + inv;
  }

  function renderData() {
    var body = $("data-body");
    var html = "";
    for (var i = 0; i < state.records.length; i++) {
      var c = state.records[i];
      var scorable = c.status === "VALID" && c.skorTerhitung;
      html += "<tr>" +
        "<td>" + esc(c.id) + "</td>" +
        "<td>" + esc(c.nama) + "</td>" +
        "<td>" + esc(c.periode) + "</td>" +
        "<td class=\"num\">" + fmt2(c.hasilPanenKgPerHa) + "</td>" +
        "<td class=\"num\">" + fmt2(c.kualitas) + "</td>" +
        "<td class=\"num\">" + c.frekuensiPanen + "</td>" +
        "<td class=\"num\">" + fmt2(c.efisiensiAir) + "</td>" +
        "<td class=\"num\">" + fmt2(c.efisiensiPupuk) + "</td>" +
        "<td class=\"num\">" + fmt2(c.efisiensiTenagaKerja) + "</td>" +
        "<td class=\"num\">" + (scorable ? fmt2(c.skorM1) : "-") + "</td>" +
        "<td class=\"num\">" + (scorable ? fmt2(c.skorM2) : "-") + "</td>" +
        "<td class=\"num\">" + (scorable ? fmt2(c.skorAkhir) : "-") + "</td>" +
        "<td>" + statusBadge(c.status, c.statusReason) + "</td>" +
        "<td><div class=\"row-actions\">" +
        "<button class=\"mini\" data-edit=\"" + esc(c.id) + "\">Ubah</button>" +
        "<button class=\"mini danger\" data-del=\"" + esc(c.id) + "\">Hapus</button>" +
        "</div></td>" +
        "</tr>";
    }
    body.innerHTML = html;
    $("data-summary").textContent = scoreSummary(state.records);
  }

  function renderRanking() {
    var ranking = buildRanking(state.records);
    var body = $("rank-body");
    if (ranking.length === 0) {
      body.innerHTML = "<tr><td colspan=\"6\">(tidak ada record VALID untuk diranking)</td></tr>";
    } else {
      var html = "";
      for (var i = 0; i < ranking.length; i++) {
        var c = ranking[i];
        html += "<tr><td>" + (i + 1) + "</td><td>" + esc(c.id) + "</td><td>" + esc(c.nama) +
          "</td><td class=\"num\">" + fmt2(c.skorM1) + "</td><td class=\"num\">" + fmt2(c.skorM2) +
          "</td><td class=\"num\">" + fmt2(c.skorAkhir) + "</td></tr>";
      }
      body.innerHTML = html;
    }
    var nonrank = $("nonrank-list");
    var items = "";
    for (var k = 0; k < state.records.length; k++) {
      var r = state.records[k];
      if (r.status !== "VALID") {
        items += "<li>" + esc(r.id) + " | " + esc(r.nama) + " | " +
          statusBadge(r.status, r.statusReason) +
          (r.statusReason ? " — " + esc(r.statusReason) : "") + "</li>";
      }
    }
    nonrank.innerHTML = items || "<li>(tidak ada)</li>";
    renderData();
  }

  function fillForm(c) {
    $("f-id").value = c.id; $("f-nama").value = c.nama; $("f-periode").value = c.periode;
    $("f-area").value = c.areaHa; $("f-hasil").value = c.hasilPanenKgPerHa;
    $("f-kualitas").value = c.kualitas; $("f-frek").value = c.frekuensiPanen;
    $("f-air").value = c.volumeAirM3; $("f-pupuk").value = c.pupukKg; $("f-jam").value = c.jamOrang;
  }

  function clearForm() {
    state.editingId = null;
    $("f-editing").value = "";
    $("crud-title").textContent = "Tambah record";
    $("f-id").value = ""; $("f-id").disabled = false;
    $("f-nama").value = "Lahan Baru"; $("f-periode").value = "2026-P1";
    $("f-area").value = "1.00"; $("f-hasil").value = "5000"; $("f-kualitas").value = "70";
    $("f-frek").value = "3"; $("f-air").value = "800"; $("f-pupuk").value = "400"; $("f-jam").value = "250";
  }

  function activateTab(name) {
    var tabs = document.querySelectorAll(".tab");
    for (var i = 0; i < tabs.length; i++) {
      tabs[i].classList.toggle("active", tabs[i].getAttribute("data-tab") === name);
    }
    var panels = document.querySelectorAll(".panel");
    for (var j = 0; j < panels.length; j++) {
      panels[j].classList.toggle("active", panels[j].id === "tab-" + name);
    }
  }

  function recordCard(c) {
    var scorable = c.status === "VALID" && c.skorTerhitung;
    return "<div class=\"card\"><dl>" +
      "<dt>ID</dt><dd>" + esc(c.id) + "</dd>" +
      "<dt>Nama</dt><dd>" + esc(c.nama) + "</dd>" +
      "<dt>Status</dt><dd>" + statusBadge(c.status, c.statusReason) +
        (c.statusReason ? " — " + esc(c.statusReason) : "") + "</dd>" +
      "<dt>Hasil/ha</dt><dd>" + fmt2(c.hasilPanenKgPerHa) + "</dd>" +
      "<dt>Kualitas</dt><dd>" + fmt2(c.kualitas) + "</dd>" +
      "<dt>Frekuensi</dt><dd>" + c.frekuensiPanen + "</dd>" +
      "<dt>Ef. air</dt><dd>" + fmt2(c.efisiensiAir) + "</dd>" +
      "<dt>Ef. pupuk</dt><dd>" + fmt2(c.efisiensiPupuk) + "</dd>" +
      "<dt>Ef. tenaga</dt><dd>" + fmt2(c.efisiensiTenagaKerja) + "</dd>" +
      "<dt>M1 / M2 / S</dt><dd>" +
        (scorable ? fmt2(c.skorM1) + " / " + fmt2(c.skorM2) + " / " + fmt2(c.skorAkhir)
          : "(tidak dihitung — bukan VALID)") +
      "</dd></dl></div>";
  }

  function init() {
    clearForm();
    renderData();

    var tabs = document.querySelectorAll(".tab");
    for (var i = 0; i < tabs.length; i++) {
      tabs[i].addEventListener("click", function () { activateTab(this.getAttribute("data-tab")); });
    }

    $("btn-calc-data").addEventListener("click", function () {
      scoreAll(state.records);
      renderData();
    });

    $("btn-reset").addEventListener("click", function () {
      state.records = cloneDataset();
      clearForm();
      setMsg($("crud-msg"), "Dataset direset ke 30 record awal.", "ok");
      renderData();
    });

    $("btn-rank").addEventListener("click", renderRanking);

    $("data-body").addEventListener("click", function (ev) {
      var t = ev.target;
      if (t.hasAttribute("data-edit")) {
        var rec = linearSearchById(state.records, t.getAttribute("data-edit"));
        if (rec) {
          state.editingId = rec.id;
          $("crud-title").textContent = "Ubah record " + rec.id;
          $("f-id").value = rec.id; $("f-id").disabled = true;
          fillForm(rec);
          activateTab("crud");
        }
      } else if (t.hasAttribute("data-del")) {
        var id = t.getAttribute("data-del");
        state.records = state.records.filter(function (r) { return r.id !== id; });
        if (state.editingId === id) clearForm();
        renderData();
      }
    });

    $("crud-form").addEventListener("submit", function (ev) {
      ev.preventDefault();
      var c = cloneRecord({
        id: $("f-id").value, nama: $("f-nama").value, periode: $("f-periode").value,
        areaHa: parseFloat($("f-area").value), hasilPanenKgPerHa: parseFloat($("f-hasil").value),
        kualitas: parseFloat($("f-kualitas").value), frekuensiPanen: parseInt($("f-frek").value, 10),
        volumeAirM3: parseFloat($("f-air").value), pupukKg: parseFloat($("f-pupuk").value),
        jamOrang: parseFloat($("f-jam").value), status: "VALID"
      });
      if (isNaN(c.areaHa)) c.areaHa = 0;
      if (isNaN(c.hasilPanenKgPerHa)) c.hasilPanenKgPerHa = 0;
      if (isNaN(c.kualitas)) c.kualitas = 0;
      if (isNaN(c.frekuensiPanen)) c.frekuensiPanen = 0;
      if (isNaN(c.volumeAirM3)) c.volumeAirM3 = 0;
      if (isNaN(c.pupukKg)) c.pupukKg = 0;
      if (isNaN(c.jamOrang)) c.jamOrang = 0;

      deriveFields(c);
      var vr = validateRecord(c);
      c.status = vr.status; c.statusReason = vr.reason;

      if (state.editingId) {
        var existing = linearSearchById(state.records, state.editingId);
        c.id = state.editingId;
        if (!existing) {
          setMsg($("crud-msg"), "Record lama tidak ditemukan.", "err");
          return;
        }
        var idx = state.records.indexOf(existing);
        state.records[idx] = c;
        setMsg($("crud-msg"), "Record diperbarui. Status: " + c.status +
          (c.statusReason ? " (" + c.statusReason + ")" : ""),
          c.status === "VALID" ? "ok" : "warn");
      } else {
        if (!c.id) {
          setMsg($("crud-msg"), "ID tidak boleh kosong.", "err");
          return;
        }
        if (linearSearchById(state.records, c.id)) {
          setMsg($("crud-msg"), "Gagal: ID duplikat (" + c.id + ").", "err");
          return;
        }
        state.records.push(c);
        setMsg($("crud-msg"), "Record ditambahkan. Status: " + c.status +
          (c.statusReason ? " (" + c.statusReason + ")" : ""),
          c.status === "VALID" ? "ok" : "warn");
      }
      clearForm();
      renderData();
    });

    $("btn-crud-cancel").addEventListener("click", function () {
      clearForm();
      setMsg($("crud-msg"), "Form dibersihkan.", "");
    });

    $("btn-search").addEventListener("click", function () {
      var mode = $("search-mode").value;
      var q = $("search-q").value.trim();
      var resEl = $("search-result");
      if (!q) {
        setMsg($("search-msg"), "Masukkan kata kunci.", "warn");
        resEl.innerHTML = "";
        return;
      }
      var rec = mode === "id" ? linearSearchById(state.records, q)
        : linearSearchByNama(state.records, q);
      if (!rec) {
        setMsg($("search-msg"), "NOT FOUND: " + q, "err");
        resEl.innerHTML = "";
        return;
      }
      scoreAll(state.records);
      var fresh = mode === "id" ? linearSearchById(state.records, q)
        : linearSearchByNama(state.records, q);
      setMsg($("search-msg"), "FOUND: " + fresh.id + " | " + fresh.nama, "ok");
      resEl.innerHTML = recordCard(fresh);
    });
  }

  if (document.readyState === "loading") {
    document.addEventListener("DOMContentLoaded", init);
  } else {
    init();
  }
})();
