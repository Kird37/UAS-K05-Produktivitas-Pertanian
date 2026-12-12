#ifndef M2_H
#define M2_H

#include "model.h"
#include <string>

namespace M2 {

constexpr double BOBOT_AIR = 0.35;
constexpr double BOBOT_PUPUK = 0.35;
constexpr double BOBOT_TENAGA = 0.30;
constexpr double TOTAL_BOBOT = BOBOT_AIR + BOBOT_PUPUK + BOBOT_TENAGA;

struct DerivedResult {
    bool ok = false;
    double value = 0.0;
    std::string reason;
};

double skorBenefit(double x, double minVal, double maxVal);
double skorCost(double x, double minVal, double maxVal);
double skorUrgency(double x, double minVal, double maxVal);

// Turunan indikator (dari variabel sumber yang tepat)
// Efisiensi air = total_hasil_kg (kg) / volume_air_m3 (m3) => kg/m3
DerivedResult hitungEfisiensiAir(double totalHasilKg, double volumeAirM3);
// Efisiensi pupuk = total_hasil_kg (kg) / pupuk_kg (kg) => kg/kg pupuk
DerivedResult hitungEfisiensiPupuk(double totalHasilKg, double pupukKg);
// Efisiensi tenaga kerja = total_hasil_kg (kg) / jam_orang (jam-orang) => kg/jam-orang
DerivedResult hitungEfisiensiTenagaKerja(double totalHasilKg, double jamOrang);

// Konversi skor indikator M2 (BENEFIT)
double skorEfisiensiAir(double efisiensiAir, double minVal, double maxVal);
double skorEfisiensiPupuk(double efisiensiPupuk, double minVal, double maxVal);
double skorEfisiensiTenagaKerja(double efisiensiTenagaKerja, double minVal, double maxVal);

// Agregasi M2: Σ((bobot/100) * skor_indikator), total bobot 100%
double hitungM2(double sAir, double sPupuk, double sTenaga);

} // namespace M2

#endif
