#include "m1.h"
#include <cctype>

namespace M1 {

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
    // URGENCY diperlakukan seperti BENEFIT
    return skorBenefit(x, minVal, maxVal);
}

double skorHasilPanenPerHa(double hasilKgPerHa, double minVal, double maxVal) {
    return skorBenefit(hasilKgPerHa, minVal, maxVal);
}

double skorKualitasPanen(double kualitas, double minVal, double maxVal) {
    return skorBenefit(kualitas, minVal, maxVal);
}

double skorFrekuensiPanen(int frekuensi, double minVal, double maxVal) {
    return skorBenefit(static_cast<double>(frekuensi), minVal, maxVal);
}

double hitungM1(double sHasil, double sKualitas, double sFrekuensi) {
    // M1 = Σ((bobot/100) * skor_indikator), total bobot = 50+30+20 = 100%
    return (50.0 / 100.0) * sHasil + (30.0 / 100.0) * sKualitas + (20.0 / 100.0) * sFrekuensi;
}

CategoryResult mapOrdinalUrgency(int level) {
    CategoryResult r;
    switch (level) {
        case 0: r.ok = true; r.score = 0.0;   r.status = RecordStatus::VALID; break;
        case 1: r.ok = true; r.score = 25.0;  r.status = RecordStatus::VALID; break;
        case 2: r.ok = true; r.score = 50.0;  r.status = RecordStatus::VALID; break;
        case 3: r.ok = true; r.score = 75.0;  r.status = RecordStatus::VALID; break;
        case 4: r.ok = true; r.score = 100.0; r.status = RecordStatus::VALID; break;
        default:
            r.ok = false;
            r.score = 0.0;
            r.status = RecordStatus::INVALID;
            r.reason = "level urgency di luar rentang 0-4";
            break;
    }
    return r;
}

CategoryResult mapOrdinalCost(int level) {
    CategoryResult r;
    switch (level) {
        case 0: r.ok = true; r.score = 100.0; r.status = RecordStatus::VALID; break;
        case 1: r.ok = true; r.score = 75.0;  r.status = RecordStatus::VALID; break;
        case 2: r.ok = true; r.score = 50.0;  r.status = RecordStatus::VALID; break;
        case 3: r.ok = true; r.score = 25.0;  r.status = RecordStatus::VALID; break;
        case 4: r.ok = true; r.score = 0.0;   r.status = RecordStatus::VALID; break;
        default:
            r.ok = false;
            r.score = 0.0;
            r.status = RecordStatus::INVALID;
            r.reason = "level cost di luar rentang 0-4";
            break;
    }
    return r;
}

static std::string normalizeLabel(const std::string& s) {
    // trim and lower
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    std::string out;
    for (size_t i = start; i < end; ++i) {
        out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(s[i]))));
    }
    return out;
}

CategoryResult mapKategoriLabel(const std::string& label) {
    CategoryResult r;
    std::string n = normalizeLabel(label);
    if (n.empty()) {
        r.ok = false;
        r.score = 0.0;
        r.status = RecordStatus::DATA_INCOMPLETE;
        r.reason = "kategori kosong/tidak diketahui";
        return r;
    }
    // Mapping eksplisit (contoh umum; proyek K05 saat ini tidak memakai indikator kategori,
    // tetapi fungsi disediakan agar kategori tak dikenal tidak jadi angka default).
    if (n == "rendah" || n == "low") {
        r.ok = true; r.score = 25.0; r.status = RecordStatus::VALID; return r;
    }
    if (n == "sedang" || n == "medium") {
        r.ok = true; r.score = 50.0; r.status = RecordStatus::VALID; return r;
    }
    if (n == "tinggi" || n == "high") {
        r.ok = true; r.score = 75.0; r.status = RecordStatus::VALID; return r;
    }
    if (n == "sangat tinggi" || n == "very high") {
        r.ok = true; r.score = 100.0; r.status = RecordStatus::VALID; return r;
    }
    r.ok = false;
    r.score = 0.0;
    r.status = RecordStatus::INVALID;
    r.reason = "kategori tak dikenal: " + label;
    return r;
}

} // namespace M1
