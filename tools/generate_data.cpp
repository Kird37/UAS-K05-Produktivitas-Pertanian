#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

struct Record {
    std::string id;
    std::string nama;
    std::string periode;
    double area_ha;
    double hasil_panen_kg_per_ha;
    double kualitas_0_100;
    int frekuensi_panen;
    double total_hasil_kg;
    double volume_air_m3;
    double pupuk_kg;
    double jam_orang;
    double efisiensi_air;
    double efisiensi_pupuk;
    double efisiensi_tenaga_kerja;
    std::string status;
    std::string data_origin;
    int seed;
};

static std::string makeId(int n) {
    std::string s = std::to_string(n);
    if (s.size() < 3) s = std::string(3 - s.size(), '0') + s;
    return "L" + s;
}

static double round2(double v) {
    return std::round(v * 100.0) / 100.0;
}

static double clamp(double v, double lo, double hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

int main(int argc, char* argv[]) {
    int seed = 42;
    std::string outPath = "data/dataset_synthetic.csv";
    if (argc > 1) {
        seed = std::stoi(argv[1]);
    }
    if (argc > 2) {
        outPath = argv[2];
    }

    std::mt19937 rng(static_cast<unsigned int>(seed));
    std::uniform_real_distribution<double> distArea(0.8, 2.5);          // ha, varied but consistent per record
    std::uniform_real_distribution<double> distYieldBase(2500.0, 7500.0); // kg/ha/periode
    std::uniform_real_distribution<double> distMgmt(0.70, 1.30);        // management factor
    std::uniform_real_distribution<double> distNoise( -0.08, 0.08);
    std::uniform_real_distribution<double> distWaterPerHa(300.0, 900.0); // m3/ha
    std::uniform_real_distribution<double> distPupukPerHa(100.0, 350.0); // kg/ha
    std::uniform_real_distribution<double> distJamPerHa(80.0, 260.0);    // jam-orang/ha
    std::uniform_int_distribution<int> distFreq(1, 4);
    std::uniform_real_distribution<double> distQualityNoise(-8.0, 8.0);
    std::uniform_real_distribution<double> distEffNoise(0.93, 1.07);

    std::vector<std::string> names = {
        "Lahan Alfa", "Lahan Bravo", "Lahan Charlie", "Lahan Delta", "Lahan Echo",
        "Lahan Foxtrot", "Lahan Golf", "Lahan Hotel", "Lahan India", "Lahan Juliet",
        "Lahan Kilo", "Lahan Lima", "Lahan Mike", "Lahan November", "Lahan Oscar",
        "Lahan Papa", "Lahan Quebec", "Lahan Romeo", "Lahan Sierra", "Lahan Tango",
        "Lahan Uniform", "Lahan Victor", "Lahan Whiskey", "Lahan Xray", "Lahan Yankee",
        "Lahan Zulu", "Lahan Arjuna", "Lahan Bima", "Lahan Cakra", "Lahan Darma"
    };

    const int N = 30;
    std::vector<Record> records;
    records.reserve(N);

    for (int i = 0; i < N; ++i) {
        Record r;
        r.id = makeId(i + 1);
        r.nama = names[i];
        r.periode = "2026-P1";
        r.data_origin = "SYNTHETIC";
        r.seed = seed;
        r.status = "VALID";

        double area = distArea(rng);
        // keep area consistent as a recorded attribute (per record) and period uniform;
        // all per-ha indicators use the same period basis.
        r.area_ha = round2(area);

        double mgmt = distMgmt(rng);
        double yieldBase = distYieldBase(rng);
        // yield influenced by management and small noise (plausible scenario relation)
        double yieldPerHa = yieldBase * (0.75 + 0.35 * mgmt) * (1.0 + distNoise(rng));
        yieldPerHa = clamp(yieldPerHa, 2000.0, 9500.0);
        r.hasil_panen_kg_per_ha = round2(yieldPerHa);

        // quality related to management with noise, bounded 0-100
        double quality = 55.0 + 28.0 * (mgmt - 1.0) * 2.0 + distQualityNoise(rng) + (yieldPerHa - 5000.0) / 500.0;
        quality = clamp(quality, 40.0, 100.0);
        r.kualitas_0_100 = round2(quality);

        // frequency: influenced mildly by management (better managed plots can harvest a bit more often)
        int freq = distFreq(rng);
        if (mgmt > 1.15 && freq < 4) freq += 1;
        if (mgmt < 0.82 && freq > 1) freq -= 1;
        if (freq < 1) freq = 1;
        if (freq > 4) freq = 4;
        r.frekuensi_panen = freq;

        double total = r.hasil_panen_kg_per_ha * r.area_ha;
        r.total_hasil_kg = round2(total);

        // resource use: related to area and management (better mgmt -> slightly less water/pupuk per ha, some noise)
        double water = r.area_ha * distWaterPerHa(rng) * (1.15 - 0.15 * mgmt) * (1.0 + distNoise(rng));
        double pupuk = r.area_ha * distPupukPerHa(rng) * (1.18 - 0.18 * mgmt) * (1.0 + distNoise(rng));
        double jam = r.area_ha * distJamPerHa(rng) * (1.12 - 0.12 * mgmt) * (1.0 + distNoise(rng));

        // guard against non-positive (should not happen given ranges, but explicit)
        if (water <= 0.0) water = 1.0;
        if (pupuk <= 0.0) pupuk = 1.0;
        if (jam <= 0.0) jam = 1.0;

        r.volume_air_m3 = round2(water);
        r.pupuk_kg = round2(pupuk);
        r.jam_orang = round2(jam);

        // efficiencies derived from total yield and resource use, with tiny measurement noise
        double effAir = (r.total_hasil_kg / r.volume_air_m3) * distEffNoise(rng);
        double effPupuk = (r.total_hasil_kg / r.pupuk_kg) * distEffNoise(rng);
        double effTk = (r.total_hasil_kg / r.jam_orang) * distEffNoise(rng);

        // ensure positive
        if (effAir <= 0.0) effAir = 0.01;
        if (effPupuk <= 0.0) effPupuk = 0.01;
        if (effTk <= 0.0) effTk = 0.01;

        r.efisiensi_air = round2(effAir);
        r.efisiensi_pupuk = round2(effPupuk);
        r.efisiensi_tenaga_kerja = round2(effTk);

        records.push_back(r);
    }

    // Inject a controlled tie on key indicators for two records to support tie-break testing.
    // Keep values realistic and within range; only adjust record 30 to match record 29's yield/quality/frequency.
    // This is a synthetic scenario adjustment (documented), not empirical data.
    if (records.size() >= 30) {
        records[29].hasil_panen_kg_per_ha = records[28].hasil_panen_kg_per_ha;
        records[29].kualitas_0_100 = records[28].kualitas_0_100;
        records[29].frekuensi_panen = records[28].frekuensi_panen;
        // recompute total and efficiencies to remain consistent
        records[29].total_hasil_kg = round2(records[29].hasil_panen_kg_per_ha * records[29].area_ha);
        records[29].efisiensi_air = round2(records[29].total_hasil_kg / records[29].volume_air_m3);
        records[29].efisiensi_pupuk = round2(records[29].total_hasil_kg / records[29].pupuk_kg);
        records[29].efisiensi_tenaga_kerja = round2(records[29].total_hasil_kg / records[29].jam_orang);
    }

    // Ensure unique IDs (defensive check)
    for (size_t i = 0; i < records.size(); ++i) {
        for (size_t j = i + 1; j < records.size(); ++j) {
            if (records[i].id == records[j].id) {
                std::cerr << "ERROR: duplicate ID detected: " << records[i].id << std::endl;
                return 1;
            }
        }
    }

    std::ofstream out(outPath);
    if (!out) {
        std::cerr << "ERROR: cannot open output file: " << outPath << std::endl;
        return 1;
    }

    out << "id,nama,periode,area_ha,hasil_panen_kg_per_ha,kualitas_0_100,frekuensi_panen,"
           "total_hasil_kg,volume_air_m3,pupuk_kg,jam_orang,"
           "efisiensi_air,efisiensi_pupuk,efisiensi_tenaga_kerja,"
           "status,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    for (const auto& r : records) {
        out << r.id << ','
            << r.nama << ','
            << r.periode << ','
            << r.area_ha << ','
            << r.hasil_panen_kg_per_ha << ','
            << r.kualitas_0_100 << ','
            << r.frekuensi_panen << ','
            << r.total_hasil_kg << ','
            << r.volume_air_m3 << ','
            << r.pupuk_kg << ','
            << r.jam_orang << ','
            << r.efisiensi_air << ','
            << r.efisiensi_pupuk << ','
            << r.efisiensi_tenaga_kerja << ','
            << r.status << ','
            << r.data_origin << ','
            << r.seed << '\n';
    }
    out.close();

    std::cout << "Generated " << records.size() << " records to " << outPath
              << " (seed=" << seed << ", data_origin=SYNTHETIC)" << std::endl;
    return 0;
}
