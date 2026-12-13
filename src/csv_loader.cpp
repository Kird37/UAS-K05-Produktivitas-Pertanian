#include "csv_loader.h"
#include <fstream>
#include <sstream>
#include <vector>
#include <cctype>
#include <cmath>

static std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) {
        ++start;
    }
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) {
        --end;
    }
    return s.substr(start, end - start);
}

static bool parseCsvLine(const std::string& line, std::vector<std::string>& cols) {
    cols.clear();
    std::string cur;
    bool inQuotes = false;
    bool quoted = false;
    for (size_t i = 0; i < line.size(); ++i) {
        char ch = line[i];
        if (inQuotes) {
            if (ch == '"') {
                if (i + 1 < line.size() && line[i + 1] == '"') {
                    cur.push_back('"');
                    ++i;
                } else {
                    inQuotes = false;
                }
            } else {
                cur.push_back(ch);
            }
        } else if (ch == '"') {
            inQuotes = true;
            quoted = true;
        } else if (ch == ',') {
            cols.push_back(quoted ? cur : trim(cur));
            cur.clear();
            quoted = false;
        } else {
            cur.push_back(ch);
        }
    }
    if (inQuotes) return false;
    cols.push_back(quoted ? cur : trim(cur));
    return true;
}

static bool parseDouble(const std::string& s, double& out) {
    if (s.empty()) return false;
    char* end = nullptr;
    std::string tmp = s;
    out = std::strtod(tmp.c_str(), &end);
    if (end == tmp.c_str() || *end != '\0') return false;
    if (!std::isfinite(out)) return false;
    return true;
}

static bool parseInt(const std::string& s, int& out) {
    if (s.empty()) return false;
    char* end = nullptr;
    long v = std::strtol(s.c_str(), &end, 10);
    if (end == s.c_str() || *end != '\0') return false;
    out = static_cast<int>(v);
    return true;
}

static RecordStatus parseStatus(const std::string& s) {
    if (s == "VALID") return RecordStatus::VALID;
    if (s == "DATA_INCOMPLETE") return RecordStatus::DATA_INCOMPLETE;
    if (s == "INVALID") return RecordStatus::INVALID;
    return RecordStatus::INVALID;
}

static bool isKnownStatus(const std::string& s) {
    return s == "VALID" || s == "DATA_INCOMPLETE" || s == "INVALID";
}

LoadResult loadCsvToList(const std::string& path, LinkedList& list) {
    LoadResult res;
    std::ifstream in(path);
    if (!in) {
        res.ok = false;
        res.errorMessage = "gagal membuka file: " + path;
        return res;
    }

    std::string line;
    int lineNo = 0;
    bool headerSeen = false;
    std::vector<Candidate> parsed;

    while (std::getline(in, line)) {
        ++lineNo;
        if (line.empty() || line == "\r") {
            continue;
        }
        // strip trailing CR
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!headerSeen) {
            headerSeen = true;
            // basic header check
            if (line.find("id,") != 0) {
                res.ok = false;
                res.errorRow = lineNo;
                res.errorMessage = "header CSV tidak valid";
                return res;
            }
            continue;
        }

        res.totalRows++;
        std::vector<std::string> cols;
        if (!parseCsvLine(line, cols)) {
            res.ok = false;
            res.errorRow = lineNo;
            res.errorMessage = "format kutip CSV tidak valid";
            return res;
        }
        if (cols.size() != 17) {
            res.ok = false;
            res.errorRow = lineNo;
            res.errorMessage = "jumlah kolom tidak 17";
            return res;
        }

        Candidate c;
        c.id = cols[0];
        c.nama = cols[1];
        c.periode = cols[2];

        if (c.id.empty() || c.nama.empty() || c.periode.empty()) {
            res.ok = false;
            res.errorRow = lineNo;
            res.errorMessage = "field wajib kosong (id/nama/periode)";
            return res;
        }

        if (!parseDouble(cols[3], c.areaHa) ||
            !parseDouble(cols[4], c.hasilPanenKgPerHa) ||
            !parseDouble(cols[5], c.kualitas) ||
            !parseInt(cols[6], c.frekuensiPanen) ||
            !parseDouble(cols[7], c.totalHasilKg) ||
            !parseDouble(cols[8], c.volumeAirM3) ||
            !parseDouble(cols[9], c.pupukKg) ||
            !parseDouble(cols[10], c.jamOrang) ||
            !parseDouble(cols[11], c.efisiensiAir) ||
            !parseDouble(cols[12], c.efisiensiPupuk) ||
            !parseDouble(cols[13], c.efisiensiTenagaKerja)) {
            res.ok = false;
            res.errorRow = lineNo;
            res.errorMessage = "format numerik tidak valid";
            return res;
        }

        if (!isKnownStatus(cols[14])) {
            res.ok = false;
            res.errorRow = lineNo;
            res.errorMessage = "status tidak dikenal";
            return res;
        }
        c.status = parseStatus(cols[14]);
        // cols[15]=data_origin, cols[16]=seed - validated loosely
        if (cols[15] != "SYNTHETIC") {
            res.ok = false;
            res.errorRow = lineNo;
            res.errorMessage = "data_origin bukan SYNTHETIC";
            return res;
        }

        // domain validation: flag but still load as record with status
        // (caller/app may keep status); for this loader we enforce status consistency
        bool domainOk = (c.areaHa > 0.0 && c.hasilPanenKgPerHa > 0.0 &&
                         c.kualitas >= 0.0 && c.kualitas <= 100.0 &&
                         c.frekuensiPanen >= 0 && c.totalHasilKg > 0.0 &&
                         c.volumeAirM3 > 0.0 && c.pupukKg > 0.0 && c.jamOrang > 0.0 &&
                         c.efisiensiAir > 0.0 && c.efisiensiPupuk > 0.0 && c.efisiensiTenagaKerja > 0.0);
        if (!domainOk && c.status == RecordStatus::VALID) {
            res.ok = false;
            res.errorRow = lineNo;
            res.errorMessage = "nilai di luar rentang tetapi status VALID";
            return res;
        }

        // duplicate ID check within parsed set
        for (const auto& p : parsed) {
            if (p.id == c.id) {
                res.ok = false;
                res.errorRow = lineNo;
                res.errorMessage = "ID duplikat: " + c.id;
                return res;
            }
        }

        parsed.push_back(c);
    }

    if (in.bad()) {
        res.ok = false;
        res.errorMessage = "error baca file: " + path;
        return res;
    }

    if (!headerSeen) {
        res.ok = false;
        res.errorMessage = "file kosong / header tidak ditemukan";
        return res;
    }

    // all rows parsed OK -> commit to list (transactional: rollback only newly inserted)
    std::vector<std::string> insertedIds;
    for (const auto& c : parsed) {
        if (!list.insertBack(c)) {
            res.ok = false;
            res.errorMessage = "gagal insert (ID duplikat di list): " + c.id;
            for (const auto& id : insertedIds) {
                list.deleteById(id);
            }
            return res;
        }
        insertedIds.push_back(c.id);
        res.loadedRows++;
    }

    res.ok = true;
    return res;
}
