#ifndef M1_H
#define M1_H

#include "model.h"
#include <string>

namespace M1 {

constexpr double BOBOT_HASIL = 0.50;
constexpr double BOBOT_KUALITAS = 0.30;
constexpr double BOBOT_FREKUENSI = 0.20;
constexpr double TOTAL_BOBOT = BOBOT_HASIL + BOBOT_KUALITAS + BOBOT_FREKUENSI;

double skorBenefit(double x, double minVal, double maxVal);
double skorCost(double x, double minVal, double maxVal);
double skorUrgency(double x, double minVal, double maxVal);

// Konversi per indikator M1 (BENEFIT). Input: nilai mentah + min/max dataset VALID.
double skorHasilPanenPerHa(double hasilKgPerHa, double minVal, double maxVal);
double skorKualitasPanen(double kualitas, double minVal, double maxVal);
double skorFrekuensiPanen(int frekuensi, double minVal, double maxVal);

// Agregasi M1: jumlah (bobot/100 * skor_indikator) => bobot disimpan sebagai proporsi (0.50 dst), total 100%.
double hitungM1(double sHasil, double sKualitas, double sFrekuensi);

// Mapping kategori eksplisit (aturan umum proyek). Kategori tak dikenal/kosong -> status bukan angka default.
struct CategoryResult {
    bool ok = false;
    double score = 0.0;
    RecordStatus status = RecordStatus::INVALID;
    std::string reason;
};

CategoryResult mapOrdinalUrgency(int level); // 0-4 -> 0,25,50,75,100; lain -> INVALID
CategoryResult mapOrdinalCost(int level);    // 0-4 -> 100,75,50,25,0; lain -> INVALID
CategoryResult mapKategoriLabel(const std::string& label); // eksplisit; kosong->DATA_INCOMPLETE, tak dikenal->INVALID

} // namespace M1

#endif
