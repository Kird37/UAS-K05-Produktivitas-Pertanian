#include "csv_loader.h"
#include "linked_list.h"
#include "m1.h"
#include "m2.h"
#include "scoring.h"

#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace {

int gPassed = 0;
int gFailed = 0;

void check(bool cond, const std::string& name) {
    if (cond) {
        std::cout << "[PASS] " << name << "\n";
        ++gPassed;
    } else {
        std::cout << "[FAIL] " << name << "\n";
        ++gFailed;
    }
}

void section(const std::string& title) {
    std::cout << "\n=== " << title << " ===\n";
}

bool approxAbs(double a, double b, double tol = 1e-9) {
    return std::fabs(a - b) <= tol;
}

double relDiff(double a, double b) {
    double denom = std::fabs(a) > std::fabs(b) ? std::fabs(a) : std::fabs(b);
    if (denom < 1e-12) return 0.0;
    return std::fabs(a - b) / denom;
}

std::string makeId(int n) {
    std::string s = std::to_string(n);
    if (s.size() < 3) s = std::string(3 - s.size(), '0') + s;
    return "L" + s;
}

std::vector<std::string> splitSimple(const std::string& line) {
    std::vector<std::string> out;
    std::string cur;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (inQuotes) {
            if (c == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    cur.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                cur.push_back(c);
            }
        } else if (c == '"') {
            inQuotes = true;
        } else if (c == ',') {
            out.push_back(cur);
            cur.clear();
        } else {
            cur.push_back(c);
        }
    }
    out.push_back(cur);
    return out;
}

struct RawMeta {
    bool ok = false;
    std::string error;
    std::string header;
    int headerCols = 0;
    int dataRows = 0;
    bool everyLine17 = true;
    std::map<std::string, int> origins;
    std::map<std::string, int> seeds;
};

RawMeta scanRaw(const std::string& path) {
    RawMeta m;
    std::ifstream in(path);
    if (!in) {
        m.error = "tidak dapat membuka file";
        return m;
    }
    std::string line;
    bool first = true;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.empty()) continue;
        std::vector<std::string> cols = splitSimple(line);
        if (first) {
            m.header = line;
            m.headerCols = static_cast<int>(cols.size());
            first = false;
            continue;
        }
        ++m.dataRows;
        if (cols.size() != 17) m.everyLine17 = false;
        if (cols.size() >= 17) {
            m.origins[cols[15]]++;
            m.seeds[cols[16]]++;
        }
    }
    if (first) {
        m.error = "file kosong";
        return m;
    }
    if (in.bad()) {
        m.error = "error baca file";
        return m;
    }
    m.ok = true;
    return m;
}

void selectionSortAsc(std::vector<double>& v) {
    for (size_t i = 0; i + 1 < v.size(); ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < v.size(); ++j) {
            if (v[j] < v[best]) best = j;
        }
        if (best != i) {
            double tmp = v[i];
            v[i] = v[best];
            v[best] = tmp;
        }
    }
}

double percentile(const std::vector<double>& sorted, double p) {
    if (sorted.empty()) return 0.0;
    if (sorted.size() == 1) return sorted[0];
    double idx = p * static_cast<double>(sorted.size() - 1);
    size_t lo = static_cast<size_t>(std::floor(idx));
    size_t hi = static_cast<size_t>(std::ceil(idx));
    double frac = idx - static_cast<double>(lo);
    return sorted[lo] * (1.0 - frac) + sorted[hi] * frac;
}

struct Stats {
    double minV = 0.0;
    double maxV = 0.0;
    double mean = 0.0;
    double median = 0.0;
    double stddev = 0.0;
};

template <typename F>
Stats statsOf(const std::vector<Candidate>& recs, F getter) {
    Stats s;
    if (recs.empty()) return s;
    std::vector<double> values;
    values.reserve(recs.size());
    for (const Candidate& c : recs) values.push_back(getter(c));
    std::vector<double> sorted = values;
    selectionSortAsc(sorted);
    s.minV = sorted.front();
    s.maxV = sorted.back();
    double sum = 0.0;
    for (double v : values) sum += v;
    s.mean = sum / static_cast<double>(values.size());
    s.median = percentile(sorted, 0.5);
    double sq = 0.0;
    for (double v : values) sq += (v - s.mean) * (v - s.mean);
    s.stddev = std::sqrt(sq / static_cast<double>(values.size()));
    return s;
}

template <typename F>
std::vector<double> collect(const std::vector<Candidate>& recs, F getter) {
    std::vector<double> out;
    out.reserve(recs.size());
    for (const Candidate& c : recs) out.push_back(getter(c));
    return out;
}

double pearson(const std::vector<double>& x, const std::vector<double>& y) {
    if (x.size() != y.size() || x.size() < 2) return 0.0;
    size_t n = x.size();
    double mx = 0.0;
    double my = 0.0;
    for (size_t i = 0; i < n; ++i) {
        mx += x[i];
        my += y[i];
    }
    mx /= static_cast<double>(n);
    my /= static_cast<double>(n);
    double sxy = 0.0;
    double sxx = 0.0;
    double syy = 0.0;
    for (size_t i = 0; i < n; ++i) {
        double dx = x[i] - mx;
        double dy = y[i] - my;
        sxy += dx * dy;
        sxx += dx * dx;
        syy += dy * dy;
    }
    if (sxx <= 0.0 || syy <= 0.0) return 0.0;
    return sxy / std::sqrt(sxx * syy);
}

struct OutlierInfo {
    int mild = 0;
    int extreme = 0;
    std::vector<std::string> extremeIds;
};

template <typename F>
OutlierInfo outliersOf(const std::vector<Candidate>& recs, F getter) {
    OutlierInfo info;
    if (recs.size() < 4) return info;
    std::vector<double> sorted;
    sorted.reserve(recs.size());
    for (const Candidate& c : recs) sorted.push_back(getter(c));
    selectionSortAsc(sorted);
    double q1 = percentile(sorted, 0.25);
    double q3 = percentile(sorted, 0.75);
    double iqr = q3 - q1;
    double loMild = q1 - 1.5 * iqr;
    double hiMild = q3 + 1.5 * iqr;
    double loExt = q1 - 3.0 * iqr;
    double hiExt = q3 + 3.0 * iqr;
    for (const Candidate& c : recs) {
        double v = getter(c);
        bool outsideMild = v < loMild || v > hiMild;
        bool outsideExt = v < loExt || v > hiExt;
        if (outsideMild) ++info.mild;
        if (outsideExt) {
            ++info.extreme;
            info.extremeIds.push_back(c.id);
        }
    }
    return info;
}

struct IndicatorScores {
    double sHasil = 0.0;
    double sKualitas = 0.0;
    double sFrek = 0.0;
    double sAir = 0.0;
    double sPupuk = 0.0;
    double sTenaga = 0.0;
};

IndicatorScores indicatorsOf(const Candidate& c, const MinMaxSet& mm) {
    IndicatorScores s;
    s.sHasil = M1::skorHasilPanenPerHa(c.hasilPanenKgPerHa, mm.hasil.minVal, mm.hasil.maxVal);
    s.sKualitas = M1::skorKualitasPanen(c.kualitas, mm.kualitas.minVal, mm.kualitas.maxVal);
    s.sFrek = M1::skorFrekuensiPanen(c.frekuensiPanen, mm.frekuensi.minVal, mm.frekuensi.maxVal);
    s.sAir = M2::skorEfisiensiAir(c.efisiensiAir, mm.air.minVal, mm.air.maxVal);
    s.sPupuk = M2::skorEfisiensiPupuk(c.efisiensiPupuk, mm.pupuk.minVal, mm.pupuk.maxVal);
    s.sTenaga = M2::skorEfisiensiTenagaKerja(c.efisiensiTenagaKerja, mm.tenaga.minVal, mm.tenaga.maxVal);
    return s;
}

struct Scenario {
    std::string name;
    double wM1 = 0.5;
    double wM2 = 0.5;
    double iHasil = 0.50;
    double iKualitas = 0.30;
    double iFrek = 0.20;
    double iAir = 0.35;
    double iPupuk = 0.35;
    double iTenaga = 0.30;
};

struct ScenarioScore {
    double m1 = 0.0;
    double m2 = 0.0;
    double s = 0.0;
};

ScenarioScore scoreScenario(const IndicatorScores& ind, const Scenario& sc) {
    ScenarioScore out;
    out.m1 = sc.iHasil * ind.sHasil + sc.iKualitas * ind.sKualitas + sc.iFrek * ind.sFrek;
    out.m2 = sc.iAir * ind.sAir + sc.iPupuk * ind.sPupuk + sc.iTenaga * ind.sTenaga;
    out.s = sc.wM1 * out.m1 + sc.wM2 * out.m2;
    return out;
}

struct Scored {
    std::string id;
    double s = 0.0;
    double m1 = 0.0;
    double m2 = 0.0;
};

bool betterScored(const Scored& a, const Scored& b) {
    if (a.s != b.s) return a.s > b.s;
    if (a.m1 != b.m1) return a.m1 > b.m1;
    return a.id < b.id;
}

void selectionSortScored(std::vector<Scored>& arr) {
    for (size_t i = 0; i + 1 < arr.size(); ++i) {
        size_t best = i;
        for (size_t j = i + 1; j < arr.size(); ++j) {
            if (betterScored(arr[j], arr[best])) best = j;
        }
        if (best != i) {
            Scored tmp = arr[i];
            arr[i] = arr[best];
            arr[best] = tmp;
        }
    }
}

struct EvalResult {
    std::vector<Scored> sorted;
    std::map<std::string, int> rank;
    std::map<std::string, double> score;
    std::map<std::string, double> m1;
};

EvalResult evaluate(const std::vector<Candidate>& records,
                    const std::vector<IndicatorScores>& inds,
                    const Scenario& sc) {
    EvalResult out;
    for (size_t i = 0; i < records.size(); ++i) {
        ScenarioScore ss = scoreScenario(inds[i], sc);
        Scored x;
        x.id = records[i].id;
        x.s = ss.s;
        x.m1 = ss.m1;
        x.m2 = ss.m2;
        out.sorted.push_back(x);
    }
    selectionSortScored(out.sorted);
    for (size_t i = 0; i < out.sorted.size(); ++i) {
        const Scored& x = out.sorted[i];
        out.rank[x.id] = static_cast<int>(i + 1);
        out.score[x.id] = x.s;
        out.m1[x.id] = x.m1;
    }
    return out;
}

double rankCorrelation(const EvalResult& a, const EvalResult& b, const std::vector<std::string>& ids) {
    std::vector<double> x;
    std::vector<double> y;
    x.reserve(ids.size());
    y.reserve(ids.size());
    for (const std::string& id : ids) {
        x.push_back(static_cast<double>(a.rank.at(id)));
        y.push_back(static_cast<double>(b.rank.at(id)));
    }
    return pearson(x, y);
}

int topKOverlap(const EvalResult& a, const EvalResult& b, int k) {
    int hits = 0;
    int n = static_cast<int>(a.sorted.size());
    if (k > n) k = n;
    for (int i = 0; i < k; ++i) {
        const std::string& id = a.sorted[static_cast<size_t>(i)].id;
        if (b.rank.at(id) <= k) ++hits;
    }
    return hits;
}

struct SensitivityResult {
    std::string name;
    double rho = 0.0;
    int top5 = 0;
    int maxDisp = 0;
    std::string maxDispId;
    double meanAbsDeltaS = 0.0;
};

SensitivityResult compareScenario(const EvalResult& base,
                                  const EvalResult& scen,
                                  const std::vector<std::string>& ids,
                                  const std::string& name) {
    SensitivityResult r;
    r.name = name;
    r.rho = rankCorrelation(base, scen, ids);
    r.top5 = topKOverlap(base, scen, 5);
    double sum = 0.0;
    for (const std::string& id : ids) {
        int d = scen.rank.at(id) - base.rank.at(id);
        if (d < 0) d = -d;
        if (d > r.maxDisp) {
            r.maxDisp = d;
            r.maxDispId = id;
        }
        sum += std::fabs(scen.score.at(id) - base.score.at(id));
    }
    r.meanAbsDeltaS = ids.empty() ? 0.0 : sum / static_cast<double>(ids.size());
    return r;
}

} // namespace

int main(int argc, char* argv[]) {
    std::string path = "data/dataset_synthetic.csv";
    if (argc > 1) path = argv[1];

    const std::string expectedHeader =
        "id,nama,periode,area_ha,hasil_panen_kg_per_ha,kualitas_0_100,frekuensi_panen,"
        "total_hasil_kg,volume_air_m3,pupuk_kg,jam_orang,efisiensi_air,efisiensi_pupuk,"
        "efisiensi_tenaga_kerja,status,data_origin,seed";

    section("VALIDASI STRUKTUR, HEADER, TIPE, STATUS");
    std::cout << "dataset: " << path << "\n";

    RawMeta raw = scanRaw(path);
    check(raw.ok, "file dapat dibaca dan tidak kosong");
    check(raw.header == expectedHeader, "header CSV persis sesuai data dictionary (17 kolom)");
    check(raw.headerCols == 17, "header tepat 17 kolom");
    check(raw.dataRows == 30, "file memuat tepat 30 baris data");
    check(raw.everyLine17, "setiap baris data memiliki 17 kolom");

    bool originAll = raw.origins.size() == 1 && raw.origins.count("SYNTHETIC") == 1 &&
                     raw.origins.at("SYNTHETIC") == 30;
    check(originAll, "data_origin SYNTHETIC untuk seluruh 30 record");
    bool seedAll = raw.seeds.size() == 1 && raw.seeds.count("42") == 1 &&
                   raw.seeds.at("42") == 30;
    check(seedAll, "seed=42 untuk seluruh 30 record (reproducible)");

    LinkedList list;
    LoadResult lr = loadCsvToList(path, list);
    check(lr.ok, "loader CSV berhasil tanpa error");
    check(lr.totalRows == 30, "loader membaca 30 baris data");
    check(lr.loadedRows == 30, "loader memuat 30 record");
    check(list.count() == 30, "linked list berisi 30 record");

    std::vector<Candidate> ranking = buildRanking(list);
    check(ranking.size() == 30, "pipeline produksi meranking 30 record VALID");

    std::vector<Candidate> records;
    records.reserve(30);
    for (Node* cur = list.head(); cur != nullptr; cur = cur->next) {
        records.push_back(cur->data);
    }

    bool idSequential = records.size() == 30;
    for (size_t i = 0; i < records.size(); ++i) {
        if (records[i].id != makeId(static_cast<int>(i + 1))) idSequential = false;
    }
    check(idSequential, "ID berurutan L001..L030 sesuai urutan file");
    bool idUnique = true;
    for (size_t i = 0; i < records.size(); ++i) {
        for (size_t j = i + 1; j < records.size(); ++j) {
            if (records[i].id == records[j].id) idUnique = false;
        }
    }
    check(idUnique, "seluruh ID unik");
    std::set<std::string> names;
    bool nameUnique = true;
    bool nameNonEmpty = true;
    for (const Candidate& c : records) {
        if (c.nama.empty()) nameNonEmpty = false;
        if (!names.insert(c.nama).second) nameUnique = false;
    }
    check(nameNonEmpty, "nama tidak kosong untuk seluruh record");
    check(nameUnique, "nama unik untuk seluruh record");
    bool periodUniform = true;
    for (const Candidate& c : records) {
        if (c.periode != "2026-P1") periodUniform = false;
    }
    check(periodUniform, "periode seragam 2026-P1");
    bool statusEnum = true;
    bool statusAllValid = true;
    for (const Candidate& c : records) {
        if (c.status != RecordStatus::VALID &&
            c.status != RecordStatus::DATA_INCOMPLETE &&
            c.status != RecordStatus::INVALID) {
            statusEnum = false;
        }
        if (c.status != RecordStatus::VALID) statusAllValid = false;
    }
    check(statusEnum, "status hanya bernilai VALID/DATA_INCOMPLETE/INVALID");
    check(statusAllValid, "seluruh 30 record berstatus VALID (tidak ada non-ranking)");

    bool typesFinite = true;
    bool rangesOk = true;
    bool generatorEnvelope = true;
    for (const Candidate& c : records) {
        if (!std::isfinite(c.areaHa) || !std::isfinite(c.hasilPanenKgPerHa) ||
            !std::isfinite(c.kualitas) || !std::isfinite(c.totalHasilKg) ||
            !std::isfinite(c.volumeAirM3) || !std::isfinite(c.pupukKg) ||
            !std::isfinite(c.jamOrang) || !std::isfinite(c.efisiensiAir) ||
            !std::isfinite(c.efisiensiPupuk) || !std::isfinite(c.efisiensiTenagaKerja)) {
            typesFinite = false;
        }
        if (!(c.areaHa > 0.0) || !(c.hasilPanenKgPerHa > 0.0) ||
            c.kualitas < 0.0 || c.kualitas > 100.0 ||
            c.frekuensiPanen < 1 || c.frekuensiPanen > 4 ||
            !(c.totalHasilKg > 0.0) || !(c.volumeAirM3 > 0.0) ||
            !(c.pupukKg > 0.0) || !(c.jamOrang > 0.0) ||
            !(c.efisiensiAir > 0.0) || !(c.efisiensiPupuk > 0.0) ||
            !(c.efisiensiTenagaKerja > 0.0)) {
            rangesOk = false;
        }
        if (c.areaHa < 0.8 || c.areaHa > 2.5 || c.hasilPanenKgPerHa < 2000.0 ||
            c.hasilPanenKgPerHa > 9500.0 || c.kualitas < 40.0 || c.kualitas > 100.0) {
            generatorEnvelope = false;
        }
    }
    check(typesFinite, "semua field numerik finite (tipe double/int valid)");
    check(rangesOk, "rentang domain: area/hasil/total/air/pupuk/jam/efisiensi > 0, kualitas 0-100, frekuensi 1-4");
    check(generatorEnvelope, "nilai berada dalam envelope generator sintetis (area/yield/kualitas)");

    section("KONSISTENSI TURUNAN, UNIT, DAN SKOR");
    double maxTotalDiff = 0.0;
    double maxRelAir = 0.0;
    double maxRelPupuk = 0.0;
    double maxRelTenaga = 0.0;
    double waterPerHaMin = 1e300;
    double waterPerHaMax = -1e300;
    double pupukPerHaMin = 1e300;
    double pupukPerHaMax = -1e300;
    double jamPerHaMin = 1e300;
    double jamPerHaMax = -1e300;
    for (const Candidate& c : records) {
        double totalDiff = std::fabs(c.totalHasilKg - c.areaHa * c.hasilPanenKgPerHa);
        if (totalDiff > maxTotalDiff) maxTotalDiff = totalDiff;
        double ra = relDiff(c.efisiensiAir, c.totalHasilKg / c.volumeAirM3);
        double rp = relDiff(c.efisiensiPupuk, c.totalHasilKg / c.pupukKg);
        double rt = relDiff(c.efisiensiTenagaKerja, c.totalHasilKg / c.jamOrang);
        if (ra > maxRelAir) maxRelAir = ra;
        if (rp > maxRelPupuk) maxRelPupuk = rp;
        if (rt > maxRelTenaga) maxRelTenaga = rt;
        double wph = c.volumeAirM3 / c.areaHa;
        double pph = c.pupukKg / c.areaHa;
        double jph = c.jamOrang / c.areaHa;
        if (wph < waterPerHaMin) waterPerHaMin = wph;
        if (wph > waterPerHaMax) waterPerHaMax = wph;
        if (pph < pupukPerHaMin) pupukPerHaMin = pph;
        if (pph > pupukPerHaMax) pupukPerHaMax = pph;
        if (jph < jamPerHaMin) jamPerHaMin = jph;
        if (jph > jamPerHaMax) jamPerHaMax = jph;
    }
    std::cout << std::fixed << std::setprecision(4);
    std::cout << "maks |total_hasil - area*hasil| = " << maxTotalDiff << " kg\n";
    std::cout << "maks deviasi relatif efisiensi air = " << (maxRelAir * 100.0) << " %\n";
    std::cout << "maks deviasi relatif efisiensi pupuk = " << (maxRelPupuk * 100.0) << " %\n";
    std::cout << "maks deviasi relatif efisiensi tenaga = " << (maxRelTenaga * 100.0) << " %\n";
    std::cout << "air/ha range = [" << waterPerHaMin << ", " << waterPerHaMax << "] m3/ha\n";
    std::cout << "pupuk/ha range = [" << pupukPerHaMin << ", " << pupukPerHaMax << "] kg/ha\n";
    std::cout << "jam/ha range = [" << jamPerHaMin << ", " << jamPerHaMax << "] jam-orang/ha\n";

    check(maxTotalDiff <= 0.011, "total_hasil_kg == area_ha * hasil_panen_kg_per_ha (toleransi pembulatan)");
    check(maxRelAir <= 0.08 && maxRelPupuk <= 0.08 && maxRelTenaga <= 0.08,
          "efisiensi == total/sumber (toleransi noise sintetis 8%)");
    check(waterPerHaMin >= 250.0 && waterPerHaMax <= 1060.0,
          "air/ha dalam envelope sintetis (deteksi ketidaksesuaian unit)");
    check(pupukPerHaMin >= 80.0 && pupukPerHaMax <= 420.0,
          "pupuk/ha dalam envelope sintetis (deteksi ketidaksesuaian unit)");
    check(jamPerHaMin >= 65.0 && jamPerHaMax <= 310.0,
          "jam-orang/ha dalam envelope sintetis (deteksi ketidaksesuaian unit)");

    bool formulaOk = true;
    bool scoreRangeOk = true;
    bool weightsOk = approxAbs(M1::TOTAL_BOBOT, 1.0) &&
                     approxAbs(M2::TOTAL_BOBOT, 1.0) &&
                     approxAbs(0.50 + 0.50, 1.0);
    for (const Candidate& c : records) {
        if (!approxAbs(c.skorAkhir, 0.50 * c.skorM1 + 0.50 * c.skorM2, 1e-9)) formulaOk = false;
        if (c.skorM1 < 0.0 || c.skorM1 > 100.0 || c.skorM2 < 0.0 || c.skorM2 > 100.0 ||
            c.skorAkhir < 0.0 || c.skorAkhir > 100.0) {
            scoreRangeOk = false;
        }
    }
    check(weightsOk, "bobot baseline: M1 50/30/20=100%, M2 35/35/30=100%, modul 50/50=100%");
    check(formulaOk, "formula baseline S == 0.50*M1 + 0.50*M2 (presisi penuh)");
    check(scoreRangeOk, "skor M1, M2, S berada pada 0-100");

    MinMaxSet mm = collectMinMax(list);
    section("NORMALISASI, MAX==MIN, PEMBAGIAN NOL");
    bool endpointsOk = false;
    bool midpointOk = false;
    if (mm.hasil.hasData && mm.kualitas.hasData && mm.frekuensi.hasData &&
        mm.air.hasData && mm.pupuk.hasData && mm.tenaga.hasData) {
        endpointsOk =
            approxAbs(M1::skorHasilPanenPerHa(mm.hasil.minVal, mm.hasil.minVal, mm.hasil.maxVal), 0.0, 1e-9) &&
            approxAbs(M1::skorHasilPanenPerHa(mm.hasil.maxVal, mm.hasil.minVal, mm.hasil.maxVal), 100.0, 1e-9) &&
            approxAbs(M1::skorKualitasPanen(mm.kualitas.minVal, mm.kualitas.minVal, mm.kualitas.maxVal), 0.0, 1e-9) &&
            approxAbs(M1::skorKualitasPanen(mm.kualitas.maxVal, mm.kualitas.minVal, mm.kualitas.maxVal), 100.0, 1e-9) &&
            approxAbs(M1::skorFrekuensiPanen(static_cast<int>(mm.frekuensi.minVal), mm.frekuensi.minVal, mm.frekuensi.maxVal), 0.0, 1e-9) &&
            approxAbs(M1::skorFrekuensiPanen(static_cast<int>(mm.frekuensi.maxVal), mm.frekuensi.minVal, mm.frekuensi.maxVal), 100.0, 1e-9) &&
            approxAbs(M2::skorEfisiensiAir(mm.air.minVal, mm.air.minVal, mm.air.maxVal), 0.0, 1e-9) &&
            approxAbs(M2::skorEfisiensiAir(mm.air.maxVal, mm.air.minVal, mm.air.maxVal), 100.0, 1e-9) &&
            approxAbs(M2::skorEfisiensiPupuk(mm.pupuk.minVal, mm.pupuk.minVal, mm.pupuk.maxVal), 0.0, 1e-9) &&
            approxAbs(M2::skorEfisiensiPupuk(mm.pupuk.maxVal, mm.pupuk.minVal, mm.pupuk.maxVal), 100.0, 1e-9) &&
            approxAbs(M2::skorEfisiensiTenagaKerja(mm.tenaga.minVal, mm.tenaga.minVal, mm.tenaga.maxVal), 0.0, 1e-9) &&
            approxAbs(M2::skorEfisiensiTenagaKerja(mm.tenaga.maxVal, mm.tenaga.minVal, mm.tenaga.maxVal), 100.0, 1e-9);
        midpointOk =
            approxAbs(M1::skorBenefit((mm.hasil.minVal + mm.hasil.maxVal) / 2.0, mm.hasil.minVal, mm.hasil.maxVal), 50.0, 1e-9) &&
            approxAbs(M1::skorBenefit((mm.kualitas.minVal + mm.kualitas.maxVal) / 2.0, mm.kualitas.minVal, mm.kualitas.maxVal), 50.0, 1e-9) &&
            approxAbs(M1::skorBenefit((mm.frekuensi.minVal + mm.frekuensi.maxVal) / 2.0, mm.frekuensi.minVal, mm.frekuensi.maxVal), 50.0, 1e-9) &&
            approxAbs(M2::skorBenefit((mm.air.minVal + mm.air.maxVal) / 2.0, mm.air.minVal, mm.air.maxVal), 50.0, 1e-9) &&
            approxAbs(M2::skorBenefit((mm.pupuk.minVal + mm.pupuk.maxVal) / 2.0, mm.pupuk.minVal, mm.pupuk.maxVal), 50.0, 1e-9) &&
            approxAbs(M2::skorBenefit((mm.tenaga.minVal + mm.tenaga.maxVal) / 2.0, mm.tenaga.minVal, mm.tenaga.maxVal), 50.0, 1e-9);
    }
    check(endpointsOk, "normalisasi enam indikator: min->0 dan max->100 pada dataset aktual");
    check(midpointOk, "normalisasi BENEFIT: nilai tengah (min+max)/2 -> 50");

    bool maxEqMin =
        approxAbs(M1::skorBenefit(10.0, 5.0, 5.0), 50.0) &&
        approxAbs(M1::skorCost(10.0, 5.0, 5.0), 50.0) &&
        approxAbs(M1::skorUrgency(10.0, 5.0, 5.0), 50.0) &&
        approxAbs(M2::skorBenefit(10.0, 5.0, 5.0), 50.0) &&
        approxAbs(M2::skorCost(10.0, 5.0, 5.0), 50.0) &&
        approxAbs(M2::skorUrgency(10.0, 5.0, 5.0), 50.0);
    check(maxEqMin, "max==min: skor BENEFIT/COST/URGENCY = 50 (M1 dan M2)");

    bool divZeroRejected =
        !M2::hitungEfisiensiAir(1000.0, 0.0).ok &&
        !M2::hitungEfisiensiAir(1000.0, -5.0).ok &&
        !M2::hitungEfisiensiPupuk(1000.0, 0.0).ok &&
        !M2::hitungEfisiensiPupuk(1000.0, -5.0).ok &&
        !M2::hitungEfisiensiTenagaKerja(1000.0, 0.0).ok &&
        !M2::hitungEfisiensiTenagaKerja(1000.0, -5.0).ok &&
        !M2::hitungEfisiensiAir(0.0, 10.0).ok;
    check(divZeroRejected, "pembagian nol/negatif dan total<=0 ditolak untuk efisiensi air/pupuk/tenaga");

    M2::DerivedResult dv = M2::hitungEfisiensiAir(1000.0, 10.0);
    check(dv.ok && approxAbs(dv.value, 100.0, 1e-9), "turunan valid: efisiensi air 1000/10 = 100");

    section("STATISTIK DESKRIPTIF (30 RECORD)");
    struct FieldStat {
        std::string name;
        Stats stats;
    };
    std::vector<FieldStat> fieldStats;
    fieldStats.push_back({"area_ha", statsOf(records, [](const Candidate& c) { return c.areaHa; })});
    fieldStats.push_back({"hasil_panen_kg_per_ha", statsOf(records, [](const Candidate& c) { return c.hasilPanenKgPerHa; })});
    fieldStats.push_back({"kualitas_0_100", statsOf(records, [](const Candidate& c) { return c.kualitas; })});
    fieldStats.push_back({"frekuensi_panen", statsOf(records, [](const Candidate& c) { return static_cast<double>(c.frekuensiPanen); })});
    fieldStats.push_back({"total_hasil_kg", statsOf(records, [](const Candidate& c) { return c.totalHasilKg; })});
    fieldStats.push_back({"volume_air_m3", statsOf(records, [](const Candidate& c) { return c.volumeAirM3; })});
    fieldStats.push_back({"pupuk_kg", statsOf(records, [](const Candidate& c) { return c.pupukKg; })});
    fieldStats.push_back({"jam_orang", statsOf(records, [](const Candidate& c) { return c.jamOrang; })});
    fieldStats.push_back({"efisiensi_air", statsOf(records, [](const Candidate& c) { return c.efisiensiAir; })});
    fieldStats.push_back({"efisiensi_pupuk", statsOf(records, [](const Candidate& c) { return c.efisiensiPupuk; })});
    fieldStats.push_back({"efisiensi_tenaga_kerja", statsOf(records, [](const Candidate& c) { return c.efisiensiTenagaKerja; })});
    fieldStats.push_back({"skorM1", statsOf(records, [](const Candidate& c) { return c.skorM1; })});
    fieldStats.push_back({"skorM2", statsOf(records, [](const Candidate& c) { return c.skorM2; })});
    fieldStats.push_back({"skorAkhir_S", statsOf(records, [](const Candidate& c) { return c.skorAkhir; })});

    std::cout << std::fixed << std::setprecision(2);
    std::cout << std::left << std::setw(28) << "field"
              << std::right << std::setw(12) << "min"
              << std::setw(12) << "max"
              << std::setw(12) << "mean"
              << std::setw(12) << "median"
              << std::setw(12) << "stddev" << "\n";
    for (const FieldStat& fs : fieldStats) {
        std::cout << std::left << std::setw(28) << fs.name
                  << std::right << std::setw(12) << fs.stats.minV
                  << std::setw(12) << fs.stats.maxV
                  << std::setw(12) << fs.stats.mean
                  << std::setw(12) << fs.stats.median
                  << std::setw(12) << fs.stats.stddev << "\n";
    }

    section("DISTRIBUSI KATEGORI");
    std::map<std::string, int> statusCount;
    std::map<std::string, int> periodCount;
    std::map<int, int> freqCount;
    for (const Candidate& c : records) {
        statusCount[statusToString(c.status)]++;
        periodCount[c.periode]++;
        freqCount[c.frekuensiPanen]++;
    }
    std::cout << "status:";
    for (const auto& kv : statusCount) std::cout << " " << kv.first << "=" << kv.second;
    std::cout << "\nperiode:";
    for (const auto& kv : periodCount) std::cout << " " << kv.first << "=" << kv.second;
    std::cout << "\nfrekuensi_panen:";
    for (const auto& kv : freqCount) std::cout << " " << kv.first << "=" << kv.second;
    std::cout << "\ndata_origin: SYNTHETIC=" << (originAll ? 30 : 0)
              << "\nseed: 42=" << (seedAll ? 30 : 0) << "\n";

    section("RINGKASAN RANKING BASELINE (TOP 5)");
    std::cout << std::left << std::setw(5) << "Rank" << std::setw(7) << "ID"
              << std::right << std::setw(10) << "M1" << std::setw(10) << "M2"
              << std::setw(10) << "S" << "\n";
    for (size_t i = 0; i < ranking.size() && i < 5; ++i) {
        const Candidate& c = ranking[i];
        std::cout << std::left << std::setw(5) << (i + 1) << std::setw(7) << c.id
                  << std::right << std::fixed << std::setprecision(2)
                  << std::setw(10) << c.skorM1 << std::setw(10) << c.skorM2
                  << std::setw(10) << c.skorAkhir << "\n";
    }

    section("OUTLIER (IQR 1.5x / 3x)");
    struct OutlierField {
        std::string name;
        OutlierInfo info;
    };
    std::vector<OutlierField> outlierFields;
    outlierFields.push_back({"hasil_panen_kg_per_ha", outliersOf(records, [](const Candidate& c) { return c.hasilPanenKgPerHa; })});
    outlierFields.push_back({"kualitas_0_100", outliersOf(records, [](const Candidate& c) { return c.kualitas; })});
    outlierFields.push_back({"frekuensi_panen", outliersOf(records, [](const Candidate& c) { return static_cast<double>(c.frekuensiPanen); })});
    outlierFields.push_back({"efisiensi_air", outliersOf(records, [](const Candidate& c) { return c.efisiensiAir; })});
    outlierFields.push_back({"efisiensi_pupuk", outliersOf(records, [](const Candidate& c) { return c.efisiensiPupuk; })});
    outlierFields.push_back({"efisiensi_tenaga_kerja", outliersOf(records, [](const Candidate& c) { return c.efisiensiTenagaKerja; })});
    outlierFields.push_back({"skorM1", outliersOf(records, [](const Candidate& c) { return c.skorM1; })});
    outlierFields.push_back({"skorM2", outliersOf(records, [](const Candidate& c) { return c.skorM2; })});
    outlierFields.push_back({"skorAkhir", outliersOf(records, [](const Candidate& c) { return c.skorAkhir; })});
    std::cout << std::left << std::setw(26) << "field"
              << std::right << std::setw(10) << "mild"
              << std::setw(10) << "extreme" << "  extreme_ids\n";
    for (const OutlierField& of : outlierFields) {
        std::cout << std::left << std::setw(26) << of.name
                  << std::right << std::setw(10) << of.info.mild
                  << std::setw(10) << of.info.extreme << "  ";
        for (size_t i = 0; i < of.info.extremeIds.size(); ++i) {
            if (i) std::cout << ",";
            std::cout << of.info.extremeIds[i];
        }
        std::cout << "\n";
    }

    section("HUBUNGAN VARIABEL SINTETIS (PEARSON r)");
    std::vector<double> vArea = collect(records, [](const Candidate& c) { return c.areaHa; });
    std::vector<double> vYield = collect(records, [](const Candidate& c) { return c.hasilPanenKgPerHa; });
    std::vector<double> vQuality = collect(records, [](const Candidate& c) { return c.kualitas; });
    std::vector<double> vFreq = collect(records, [](const Candidate& c) { return static_cast<double>(c.frekuensiPanen); });
    std::vector<double> vTotal = collect(records, [](const Candidate& c) { return c.totalHasilKg; });
    std::vector<double> vWaterPerHa = collect(records, [](const Candidate& c) { return c.volumeAirM3 / c.areaHa; });
    std::vector<double> vPupukPerHa = collect(records, [](const Candidate& c) { return c.pupukKg / c.areaHa; });
    std::vector<double> vJamPerHa = collect(records, [](const Candidate& c) { return c.jamOrang / c.areaHa; });
    std::vector<double> vEffAir = collect(records, [](const Candidate& c) { return c.efisiensiAir; });
    std::vector<double> vEffPupuk = collect(records, [](const Candidate& c) { return c.efisiensiPupuk; });
    std::vector<double> vEffTenaga = collect(records, [](const Candidate& c) { return c.efisiensiTenagaKerja; });

    struct CorrPair {
        std::string name;
        double r;
    };
    std::vector<CorrPair> corrs;
    corrs.push_back({"area_ha vs total_hasil_kg", pearson(vArea, vTotal)});
    corrs.push_back({"hasil/ha vs total_hasil_kg", pearson(vYield, vTotal)});
    corrs.push_back({"hasil/ha vs kualitas", pearson(vYield, vQuality)});
    corrs.push_back({"kualitas vs frekuensi", pearson(vQuality, vFreq)});
    corrs.push_back({"hasil/ha vs air/ha", pearson(vYield, vWaterPerHa)});
    corrs.push_back({"hasil/ha vs pupuk/ha", pearson(vYield, vPupukPerHa)});
    corrs.push_back({"hasil/ha vs jam-orang/ha", pearson(vYield, vJamPerHa)});
    corrs.push_back({"total_hasil vs efisiensi_air", pearson(vTotal, vEffAir)});
    corrs.push_back({"total_hasil vs efisiensi_pupuk", pearson(vTotal, vEffPupuk)});
    corrs.push_back({"total_hasil vs efisiensi_tenaga", pearson(vTotal, vEffTenaga)});
    for (const CorrPair& cp : corrs) {
        std::cout << std::left << std::setw(38) << cp.name
                  << std::right << std::setw(10) << std::fixed << std::setprecision(4) << cp.r << "\n";
    }

    section("ANALISIS SENSITIVITAS BOBOT (WHAT-IF, BASELINE TIDAK DIUBAH)");
    std::vector<IndicatorScores> inds;
    inds.reserve(records.size());
    for (const Candidate& c : records) inds.push_back(indicatorsOf(c, mm));

    std::vector<std::string> ids;
    ids.reserve(records.size());
    {
        std::set<std::string> seen;
        for (const Candidate& c : records) {
            if (seen.insert(c.id).second) ids.push_back(c.id);
        }
    }

    Scenario baseline;
    baseline.name = "BASELINE M1=0.50/M2=0.50";
    baseline.wM1 = 0.50;
    baseline.wM2 = 0.50;
    baseline.iHasil = 0.50;
    baseline.iKualitas = 0.30;
    baseline.iFrek = 0.20;
    baseline.iAir = 0.35;
    baseline.iPupuk = 0.35;
    baseline.iTenaga = 0.30;

    EvalResult base = evaluate(records, inds, baseline);

    bool baselineScoreMatch = true;
    bool baselineOrderMatch = true;
    for (const Candidate& c : records) {
        if (!approxAbs(base.score.at(c.id), c.skorAkhir, 1e-9)) baselineScoreMatch = false;
        if (!approxAbs(base.m1.at(c.id), c.skorM1, 1e-9)) baselineScoreMatch = false;
    }
    for (size_t i = 0; i < ranking.size(); ++i) {
        if (base.sorted[i].id != ranking[i].id) baselineOrderMatch = false;
    }
    check(baselineScoreMatch, "engine skenario baseline mereproduksi skor M1/S produksi");
    check(baselineOrderMatch, "engine skenario baseline mereproduksi urutan ranking produksi");

    std::vector<Scenario> scenarios;
    {
        Scenario s;
        s.name = "M1=0.60/M2=0.40"; s.wM1 = 0.60; s.wM2 = 0.40; scenarios.push_back(s);
    }
    {
        Scenario s;
        s.name = "M1=0.40/M2=0.60"; s.wM1 = 0.40; s.wM2 = 0.60; scenarios.push_back(s);
    }
    {
        Scenario s;
        s.name = "M1=0.70/M2=0.30"; s.wM1 = 0.70; s.wM2 = 0.30; scenarios.push_back(s);
    }
    {
        Scenario s;
        s.name = "M1=0.30/M2=0.70"; s.wM1 = 0.30; s.wM2 = 0.70; scenarios.push_back(s);
    }
    {
        Scenario s;
        s.name = "M1=1.00/M2=0.00"; s.wM1 = 1.00; s.wM2 = 0.00; scenarios.push_back(s);
    }
    {
        Scenario s;
        s.name = "M1=0.00/M2=1.00"; s.wM1 = 0.00; s.wM2 = 1.00; scenarios.push_back(s);
    }
    {
        Scenario s;
        s.name = "Indikator M1/M2 sama rata (1/3)";
        s.iHasil = 1.0 / 3.0; s.iKualitas = 1.0 / 3.0; s.iFrek = 1.0 / 3.0;
        s.iAir = 1.0 / 3.0; s.iPupuk = 1.0 / 3.0; s.iTenaga = 1.0 / 3.0;
        scenarios.push_back(s);
    }
    {
        Scenario s;
        s.name = "Kualitas & tenaga lebih berat";
        s.iHasil = 0.40; s.iKualitas = 0.40; s.iFrek = 0.20;
        s.iAir = 0.30; s.iPupuk = 0.30; s.iTenaga = 0.40;
        scenarios.push_back(s);
    }
    {
        Scenario s;
        s.name = "Efisiensi air lebih berat";
        s.iHasil = 0.40; s.iKualitas = 0.30; s.iFrek = 0.30;
        s.iAir = 0.50; s.iPupuk = 0.30; s.iTenaga = 0.20;
        scenarios.push_back(s);
    }

    std::vector<SensitivityResult> results;
    for (const Scenario& sc : scenarios) {
        EvalResult ev = evaluate(records, inds, sc);
        results.push_back(compareScenario(base, ev, ids, sc.name));
    }

    std::cout << std::left << std::setw(34) << "skenario"
              << std::right << std::setw(9) << "rho"
              << std::setw(8) << "top5"
              << std::setw(10) << "maxDisp"
              << std::setw(10) << "|dS|avg"
              << "  maxDispID\n";
    for (const SensitivityResult& r : results) {
        std::cout << std::left << std::setw(34) << r.name
                  << std::right << std::fixed << std::setprecision(4) << std::setw(9) << r.rho
                  << std::setw(8) << r.top5
                  << std::setw(10) << r.maxDisp
                  << std::setw(10) << std::setprecision(2) << r.meanAbsDeltaS
                  << "  " << r.maxDispId << "\n";
    }

    std::cout << "\n";
    section("RINGKASAN");
    std::cout << "PASSED: " << gPassed << "\n";
    std::cout << "FAILED: " << gFailed << "\n";
    std::cout << "CATATAN: seluruh hubungan/korelasi di atas adalah karakteristik data sintetis, "
                 "bukan bukti empiris atau kausal.\n";

    return gFailed == 0 ? 0 : 1;
}
