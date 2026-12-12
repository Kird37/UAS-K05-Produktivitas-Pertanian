#include "scoring.h"
#include "sorter.h"
#include "m1.h"
#include "m2.h"
#include <iostream>
#include <iomanip>
#include <limits>

static void updateMinMax(MinMax& mm, double v) {
    if (!mm.hasData) {
        mm.minVal = v;
        mm.maxVal = v;
        mm.hasData = true;
        return;
    }
    if (v < mm.minVal) mm.minVal = v;
    if (v > mm.maxVal) mm.maxVal = v;
}

double skorBenefit(double x, double minVal, double maxVal) {
    return M1::skorBenefit(x, minVal, maxVal);
}

MinMaxSet collectMinMax(const LinkedList& list) {
    MinMaxSet mm;
    Node* cur = list.head();
    while (cur != nullptr) {
        if (cur->data.status == RecordStatus::VALID) {
            const Candidate& c = cur->data;
            updateMinMax(mm.hasil, c.hasilPanenKgPerHa);
            updateMinMax(mm.kualitas, c.kualitas);
            updateMinMax(mm.frekuensi, static_cast<double>(c.frekuensiPanen));
            updateMinMax(mm.air, c.efisiensiAir);
            updateMinMax(mm.pupuk, c.efisiensiPupuk);
            updateMinMax(mm.tenaga, c.efisiensiTenagaKerja);
        }
        cur = cur->next;
    }
    return mm;
}

void calculateScores(LinkedList& list, const MinMaxSet& mm) {
    Node* cur = list.head();
    while (cur != nullptr) {
        Candidate& c = cur->data;
        if (c.status == RecordStatus::VALID) {
            double sHasil = M1::skorHasilPanenPerHa(c.hasilPanenKgPerHa, mm.hasil.minVal, mm.hasil.maxVal);
            double sKualitas = M1::skorKualitasPanen(c.kualitas, mm.kualitas.minVal, mm.kualitas.maxVal);
            double sFrek = M1::skorFrekuensiPanen(c.frekuensiPanen, mm.frekuensi.minVal, mm.frekuensi.maxVal);
            c.skorM1 = M1::hitungM1(sHasil, sKualitas, sFrek);

            double sAir = M2::skorEfisiensiAir(c.efisiensiAir, mm.air.minVal, mm.air.maxVal);
            double sPupuk = M2::skorEfisiensiPupuk(c.efisiensiPupuk, mm.pupuk.minVal, mm.pupuk.maxVal);
            double sTk = M2::skorEfisiensiTenagaKerja(c.efisiensiTenagaKerja, mm.tenaga.minVal, mm.tenaga.maxVal);
            c.skorM2 = M2::hitungM2(sAir, sPupuk, sTk);

            c.skorAkhir = 0.50 * c.skorM1 + 0.50 * c.skorM2;
            c.skorTerhitung = true;
        } else {
            c.skorM1 = 0.0;
            c.skorM2 = 0.0;
            c.skorAkhir = 0.0;
            c.skorTerhitung = false;
        }
        cur = cur->next;
    }
}

std::vector<Candidate> buildRanking(LinkedList& list) {
    MinMaxSet mm = collectMinMax(list);
    calculateScores(list, mm);

    std::vector<Candidate> valid;
    Node* cur = list.head();
    while (cur != nullptr) {
        if (cur->data.status == RecordStatus::VALID && cur->data.skorTerhitung) {
            valid.push_back(cur->data);
        }
        cur = cur->next;
    }

    selectionSortByScoreDesc(valid);
    return valid;
}

void showRanking(LinkedList& list) {
    std::vector<Candidate> ranking = buildRanking(list);
    if (ranking.empty()) {
        std::cout << "(tidak ada record VALID untuk diranking)\n";
        return;
    }
    std::cout << std::left << std::setw(5) << "Rank"
              << std::setw(6) << "ID"
              << std::setw(16) << "Nama"
              << std::right << std::setw(10) << "M1"
              << std::setw(10) << "M2"
              << std::setw(10) << "S" << "\n";
    std::cout << std::string(57, '-') << "\n";
    for (size_t i = 0; i < ranking.size(); ++i) {
        const Candidate& c = ranking[i];
        std::cout << std::left << std::setw(5) << (i + 1)
                  << std::setw(6) << c.id
                  << std::setw(16) << c.nama
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(10) << c.skorM1
                  << std::setw(10) << c.skorM2
                  << std::setw(10) << c.skorAkhir << "\n";
    }
}
