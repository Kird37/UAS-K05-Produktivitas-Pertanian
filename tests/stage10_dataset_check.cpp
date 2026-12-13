#include "linked_list.h"
#include "csv_loader.h"
#include "scoring.h"
#include "sorter.h"
#include "m1.h"
#include "m2.h"
#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

namespace {

int passed = 0;
int failed = 0;

void check(bool cond, const std::string& name) {
    if (cond) {
        std::cout << "[PASS] " << name << "\n";
        ++passed;
    } else {
        std::cout << "[FAIL] " << name << "\n";
        ++failed;
    }
}

double relDiff(double a, double b) {
    double denom = std::fabs(a) > std::fabs(b) ? std::fabs(a) : std::fabs(b);
    if (denom < 1e-12) return 0.0;
    return std::fabs(a - b) / denom;
}

bool approx(double a, double b, double tol) {
    return std::fabs(a - b) <= tol;
}

} // namespace

int main() {
    LinkedList list;
    LoadResult lr = loadCsvToList("data/dataset_synthetic.csv", list);

    check(lr.ok, "dataset: load berhasil");
    check(lr.totalRows == 30, "dataset: totalRows == 30");
    check(lr.loadedRows == 30, "dataset: loadedRows == 30");
    check(list.count() == 30, "dataset: list count == 30");

    std::vector<std::string> ids;
    bool allValid = true;
    bool allPeriod = true;
    bool allPositive = true;
    bool allQuality = true;
    bool allFrequency = true;
    bool allEffPositive = true;
    bool allTotalRelation = true;
    bool allEffRelation = true;
    bool idPrefix = true;
    Node* cur = list.head();
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        ids.push_back(c.id);
        if (c.status != RecordStatus::VALID) allValid = false;
        if (c.periode != "2026-P1") allPeriod = false;
        if (!(c.areaHa > 0.0) || !(c.hasilPanenKgPerHa > 0.0) ||
            !(c.totalHasilKg > 0.0) || !(c.volumeAirM3 > 0.0) ||
            !(c.pupukKg > 0.0) || !(c.jamOrang > 0.0)) {
            allPositive = false;
        }
        if (c.kualitas < 0.0 || c.kualitas > 100.0) allQuality = false;
        if (c.frekuensiPanen < 1 || c.frekuensiPanen > 4) allFrequency = false;
        if (!(c.efisiensiAir > 0.0) || !(c.efisiensiPupuk > 0.0) ||
            !(c.efisiensiTenagaKerja > 0.0)) {
            allEffPositive = false;
        }
        // total = area * yield (generator rounds both inputs first, so |diff| <= 0.005)
        if (std::fabs(c.totalHasilKg - c.areaHa * c.hasilPanenKgPerHa) > 0.011) {
            allTotalRelation = false;
        }
        // efficiencies carry documented synthetic measurement noise of +/-7%
        if (relDiff(c.efisiensiAir, c.totalHasilKg / c.volumeAirM3) > 0.08 ||
            relDiff(c.efisiensiPupuk, c.totalHasilKg / c.pupukKg) > 0.08 ||
            relDiff(c.efisiensiTenagaKerja, c.totalHasilKg / c.jamOrang) > 0.08) {
            allEffRelation = false;
        }
        if (c.id.size() < 2 || c.id[0] != 'L') idPrefix = false;
        cur = cur->next;
    }

    bool uniqueIds = true;
    for (size_t i = 0; i < ids.size(); ++i) {
        for (size_t j = i + 1; j < ids.size(); ++j) {
            if (ids[i] == ids[j]) uniqueIds = false;
        }
    }

    check(allValid, "dataset: seluruh 30 record VALID");
    check(uniqueIds, "dataset: seluruh ID unik");
    check(idPrefix, "dataset: seluruh ID berprefiks L");
    check(allPeriod, "dataset: periode seragam 2026-P1");
    check(allPositive, "dataset: area/hasil/total/air/pupuk/jam > 0 untuk semua record");
    check(allQuality, "dataset: kualitas dalam rentang 0-100 untuk semua record");
    check(allFrequency, "dataset: frekuensi panen dalam rentang 1-4 untuk semua record");
    check(allEffPositive, "dataset: seluruh efisiensi > 0");
    check(allTotalRelation, "dataset: total_hasil == area * hasil (toleransi pembulatan)");
    check(allEffRelation, "dataset: efisiensi == total/sumber (toleransi noise sintetis 8%)");

    // Formula akhir dan ranking: hitung lewat pipeline produksi, lalu verifikasi ulang.
    std::vector<Candidate> ranking = buildRanking(list);
    check(ranking.size() == 30, "formula: 30 record VALID diranking");

    bool formulaOk = true;
    bool rangeOk = true;
    for (const Candidate& c : ranking) {
        if (!approx(c.skorAkhir, 0.50 * c.skorM1 + 0.50 * c.skorM2, 1e-9)) formulaOk = false;
        if (c.skorM1 < 0.0 || c.skorM1 > 100.0 || c.skorM2 < 0.0 || c.skorM2 > 100.0 ||
            c.skorAkhir < 0.0 || c.skorAkhir > 100.0) {
            rangeOk = false;
        }
    }
    check(formulaOk, "formula: S == 0.50*M1 + 0.50*M2 (presisi penuh)");
    check(rangeOk, "formula: M1, M2, S berada pada 0-100");

    bool descending = true;
    bool tieBreakOk = true;
    for (size_t i = 0; i + 1 < ranking.size(); ++i) {
        const Candidate& a = ranking[i];
        const Candidate& b = ranking[i + 1];
        if (a.skorAkhir < b.skorAkhir) descending = false;
        if (a.skorAkhir == b.skorAkhir) {
            if (a.skorM1 < b.skorM1) tieBreakOk = false;
            if (a.skorM1 == b.skorM1 && a.id > b.id) tieBreakOk = false;
        }
    }
    check(descending, "ranking: urutan skor akhir non-increasing");
    check(tieBreakOk, "ranking: tie-break S desc, M1 desc, ID asc konsisten");

    // Normalisasi min-maks: batas indikator pada dataset harus memetakan min->0, max->100.
    bool m1Has100 = false;
    for (const Candidate& c : ranking) {
        if (approx(c.skorM1, 100.0, 1e-9)) m1Has100 = true;
    }
    check(m1Has100, "normalisasi: ada record dengan skor M1 == 100");

    MinMaxSet mm = collectMinMax(list);
    bool mmOk = mm.hasil.hasData && mm.kualitas.hasData && mm.frekuensi.hasData &&
                mm.air.hasData && mm.pupuk.hasData && mm.tenaga.hasData;
    check(mmOk, "normalisasi: min/max keenam indikator terkumpul dari data VALID");
    if (mmOk) {
        bool m1Bounds = approx(M1::skorHasilPanenPerHa(mm.hasil.minVal, mm.hasil.minVal, mm.hasil.maxVal), 0.0, 1e-9) &&
                        approx(M1::skorHasilPanenPerHa(mm.hasil.maxVal, mm.hasil.minVal, mm.hasil.maxVal), 100.0, 1e-9) &&
                        approx(M1::skorKualitasPanen(mm.kualitas.maxVal, mm.kualitas.minVal, mm.kualitas.maxVal), 100.0, 1e-9) &&
                        approx(M1::skorFrekuensiPanen(static_cast<int>(mm.frekuensi.maxVal), mm.frekuensi.minVal, mm.frekuensi.maxVal), 100.0, 1e-9);
        check(m1Bounds, "normalisasi M1: min->0, max->100 pada data aktual");
        bool m2Bounds = approx(M2::skorEfisiensiAir(mm.air.minVal, mm.air.minVal, mm.air.maxVal), 0.0, 1e-9) &&
                        approx(M2::skorEfisiensiAir(mm.air.maxVal, mm.air.minVal, mm.air.maxVal), 100.0, 1e-9) &&
                        approx(M2::skorEfisiensiPupuk(mm.pupuk.maxVal, mm.pupuk.minVal, mm.pupuk.maxVal), 100.0, 1e-9) &&
                        approx(M2::skorEfisiensiTenagaKerja(mm.tenaga.maxVal, mm.tenaga.minVal, mm.tenaga.maxVal), 100.0, 1e-9);
        check(m2Bounds, "normalisasi M2: min->0, max->100 pada data aktual");
    }

    // Tie terkontrol L029/L030 pada indikator M1 (input identik).
    Node* n29 = list.findById("L029");
    Node* n30 = list.findById("L030");
    check(n29 != nullptr && n30 != nullptr, "tie: L029 dan L030 ada");
    if (n29 != nullptr && n30 != nullptr) {
        check(n29->data.hasilPanenKgPerHa == n30->data.hasilPanenKgPerHa &&
              n29->data.kualitas == n30->data.kualitas &&
              n29->data.frekuensiPanen == n30->data.frekuensiPanen,
              "tie: L029/L030 indikator M1 identik");
        check(approx(n29->data.skorM1, n30->data.skorM1, 1e-9),
              "tie: skor M1 L029 == L030");
    }

    std::cout << "=== DATASET CHECK SUMMARY ===\n";
    std::cout << "PASSED: " << passed << "\n";
    std::cout << "FAILED: " << failed << "\n";
    return failed == 0 ? 0 : 1;
}
