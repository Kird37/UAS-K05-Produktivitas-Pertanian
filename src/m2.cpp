#include "m2.h"
#include <cmath>

namespace M2 {

double skorBenefit(double x, double minVal, double maxVal) {
    if (maxVal == minVal) {
        return 50.0;
    }
    return 100.0 * (x - minVal) / (maxVal - minVal);
}

double skorCost(double x, double minVal, double maxVal) {
    if (maxVal == minVal) {
        return 50.0;
    }
    return 100.0 * (maxVal - x) / (maxVal - minVal);
}

double skorUrgency(double x, double minVal, double maxVal) {
    return skorBenefit(x, minVal, maxVal);
}

DerivedResult hitungEfisiensiAir(double totalHasilKg, double volumeAirM3) {
    DerivedResult r;
    if (!std::isfinite(totalHasilKg) || !std::isfinite(volumeAirM3)) {
        r.reason = "nilai tidak finite";
        return r;
    }
    if (totalHasilKg <= 0.0) {
        r.reason = "total hasil <= 0";
        return r;
    }
    if (volumeAirM3 <= 0.0) {
        r.reason = "volume air <= 0 (pembagian nol/tidak sah)";
        return r;
    }
    r.ok = true;
    r.value = totalHasilKg / volumeAirM3;
    return r;
}

DerivedResult hitungEfisiensiPupuk(double totalHasilKg, double pupukKg) {
    DerivedResult r;
    if (!std::isfinite(totalHasilKg) || !std::isfinite(pupukKg)) {
        r.reason = "nilai tidak finite";
        return r;
    }
    if (totalHasilKg <= 0.0) {
        r.reason = "total hasil <= 0";
        return r;
    }
    if (pupukKg <= 0.0) {
        r.reason = "pupuk <= 0 (pembagian nol/tidak sah)";
        return r;
    }
    r.ok = true;
    r.value = totalHasilKg / pupukKg;
    return r;
}

DerivedResult hitungEfisiensiTenagaKerja(double totalHasilKg, double jamOrang) {
    DerivedResult r;
    if (!std::isfinite(totalHasilKg) || !std::isfinite(jamOrang)) {
        r.reason = "nilai tidak finite";
        return r;
    }
    if (totalHasilKg <= 0.0) {
        r.reason = "total hasil <= 0";
        return r;
    }
    if (jamOrang <= 0.0) {
        r.reason = "jam orang <= 0 (pembagian nol/tidak sah)";
        return r;
    }
    r.ok = true;
    r.value = totalHasilKg / jamOrang;
    return r;
}

double skorEfisiensiAir(double efisiensiAir, double minVal, double maxVal) {
    return skorBenefit(efisiensiAir, minVal, maxVal);
}

double skorEfisiensiPupuk(double efisiensiPupuk, double minVal, double maxVal) {
    return skorBenefit(efisiensiPupuk, minVal, maxVal);
}

double skorEfisiensiTenagaKerja(double efisiensiTenagaKerja, double minVal, double maxVal) {
    return skorBenefit(efisiensiTenagaKerja, minVal, maxVal);
}

double hitungM2(double sAir, double sPupuk, double sTenaga) {
    // M2 = Σ((bobot/100) * skor_indikator), total 35+35+30 = 100%
    return (35.0 / 100.0) * sAir + (35.0 / 100.0) * sPupuk + (30.0 / 100.0) * sTenaga;
}

} // namespace M2
