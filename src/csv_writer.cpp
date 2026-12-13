#include "csv_writer.h"
#include <charconv>
#include <fstream>
#include <system_error>

static std::string doubleToString(double v) {
    char buf[64];
    auto res = std::to_chars(buf, buf + sizeof(buf), v);
    if (res.ec != std::errc()) return "0";
    return std::string(buf, res.ptr);
}

std::string escapeCsvField(const std::string& s) {
    bool need = false;
    if (!s.empty() && (s.front() == ' ' || s.back() == ' ')) need = true;
    for (char c : s) {
        if (c == ',' || c == '"' || c == '\n' || c == '\r') {
            need = true;
            break;
        }
    }
    if (!need) return s;

    std::string out;
    out.reserve(s.size() + 2);
    out.push_back('"');
    for (char c : s) {
        if (c == '"') out.push_back('"');
        out.push_back(c);
    }
    out.push_back('"');
    return out;
}

SaveResult saveListToCsv(const std::string& path, const LinkedList& list) {
    SaveResult res;
    std::ofstream out(path, std::ios::out | std::ios::trunc | std::ios::binary);
    if (!out) {
        res.errorMessage = "gagal membuka file untuk ditulis: " + path;
        return res;
    }

    out << "id,nama,periode,area_ha,hasil_panen_kg_per_ha,kualitas_0_100,frekuensi_panen,"
           "total_hasil_kg,volume_air_m3,pupuk_kg,jam_orang,"
           "efisiensi_air,efisiensi_pupuk,efisiensi_tenaga_kerja,status,data_origin,seed\n";

    Node* cur = list.head();
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        out << escapeCsvField(c.id) << ','
            << escapeCsvField(c.nama) << ','
            << escapeCsvField(c.periode) << ','
            << doubleToString(c.areaHa) << ','
            << doubleToString(c.hasilPanenKgPerHa) << ','
            << doubleToString(c.kualitas) << ','
            << c.frekuensiPanen << ','
            << doubleToString(c.totalHasilKg) << ','
            << doubleToString(c.volumeAirM3) << ','
            << doubleToString(c.pupukKg) << ','
            << doubleToString(c.jamOrang) << ','
            << doubleToString(c.efisiensiAir) << ','
            << doubleToString(c.efisiensiPupuk) << ','
            << doubleToString(c.efisiensiTenagaKerja) << ','
            << statusToString(c.status) << ",SYNTHETIC,42\n";
        if (!out) {
            res.errorMessage = "error tulis file: " + path;
            return res;
        }
        ++res.writtenRows;
        cur = cur->next;
    }

    out.flush();
    if (!out) {
        res.errorMessage = "error flush file: " + path;
        return res;
    }
    out.close();
    if (!out) {
        res.errorMessage = "error tutup file: " + path;
        return res;
    }
    res.ok = true;
    return res;
}
