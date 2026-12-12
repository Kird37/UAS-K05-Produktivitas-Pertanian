#include "menu.h"
#include "csv_loader.h"
#include "search.h"
#include "scoring.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <limits>

static bool readLineSafe(std::string& out) {
    if (!std::getline(std::cin, out)) {
        return false;
    }
    // strip CR
    if (!out.empty() && out.back() == '\r') out.pop_back();
    return true;
}

static bool promptLine(const std::string& label, std::string& out) {
    std::cout << label;
    std::cout.flush();
    return readLineSafe(out);
}

static bool promptInt(const std::string& label, int& out) {
    std::string s;
    if (!promptLine(label, s)) return false;
    s = trimStr(s);
    if (!parseIntStrict(s, out)) {
        std::cout << "Input tidak valid: masukkan angka bulat.\n";
        return false;
    }
    return true;
}

static bool promptDouble(const std::string& label, double& out) {
    std::string s;
    if (!promptLine(label, s)) return false;
    s = trimStr(s);
    if (!parseDoubleStrict(s, out)) {
        std::cout << "Input tidak valid: masukkan angka.\n";
        return false;
    }
    return true;
}

static void printRecordDetail(const Candidate& c) {
    std::cout << "ID: " << c.id << "\n";
    std::cout << "Nama: " << c.nama << "\n";
    std::cout << "Periode: " << c.periode << "\n";
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Area (ha): " << c.areaHa << "\n";
    std::cout << "Hasil panen (kg/ha/periode): " << c.hasilPanenKgPerHa << "\n";
    std::cout << "Kualitas (0-100): " << c.kualitas << "\n";
    std::cout << "Frekuensi panen (kali/periode): " << c.frekuensiPanen << "\n";
    std::cout << "Total hasil (kg): " << c.totalHasilKg << "\n";
    std::cout << "Volume air (m3): " << c.volumeAirM3 << "\n";
    std::cout << "Pupuk (kg): " << c.pupukKg << "\n";
    std::cout << "Jam orang: " << c.jamOrang << "\n";
    std::cout << "Efisiensi air (kg/m3): " << c.efisiensiAir << "\n";
    std::cout << "Efisiensi pupuk (kg/kg): " << c.efisiensiPupuk << "\n";
    std::cout << "Efisiensi tenaga kerja (kg/jam-orang): " << c.efisiensiTenagaKerja << "\n";
    std::cout << "Status: " << statusCStr(c.status);
    if (!c.statusReason.empty()) std::cout << " (" << c.statusReason << ")";
    std::cout << "\n";
    if (c.skorTerhitung && c.status == RecordStatus::VALID) {
        std::cout << "Skor M1: " << c.skorM1 << " | Skor M2: " << c.skorM2 << " | Skor Akhir S: " << c.skorAkhir << "\n";
    } else {
        std::cout << "Skor: (tidak dihitung - hanya record VALID yang masuk perhitungan/ranking)\n";
    }
}

static RecordStatus validateCandidate(const Candidate& c, std::string& reason) {
    reason.clear();
    // completeness
    if (trimStr(c.id).empty() || trimStr(c.nama).empty() || trimStr(c.periode).empty()) {
        reason = "field wajib kosong (id/nama/periode)";
        return RecordStatus::DATA_INCOMPLETE;
    }
    // numeric/domain checks: treat non-finite or negative sentinel as invalid here
    if (!(c.areaHa > 0.0) || !(c.hasilPanenKgPerHa > 0.0) || !(c.totalHasilKg > 0.0) ||
        !(c.volumeAirM3 > 0.0) || !(c.pupukKg > 0.0) || !(c.jamOrang > 0.0) ||
        !(c.efisiensiAir > 0.0) || !(c.efisiensiPupuk > 0.0) || !(c.efisiensiTenagaKerja > 0.0)) {
        reason = "nilai numerik harus > 0";
        return RecordStatus::INVALID;
    }
    if (c.kualitas < 0.0 || c.kualitas > 100.0) {
        reason = "kualitas di luar rentang 0-100";
        return RecordStatus::INVALID;
    }
    if (c.frekuensiPanen < 0) {
        reason = "frekuensi panen negatif";
        return RecordStatus::INVALID;
    }
    return RecordStatus::VALID;
}

static bool inputCandidate(Candidate& c, bool isNew) {
    std::string s;
    if (isNew) {
        if (!promptLine("ID (mis. L031): ", s)) return false;
        c.id = trimStr(s);
    }
    if (!promptLine("Nama lahan: ", s)) return false;
    c.nama = trimStr(s);
    if (!promptLine("Periode (mis. 2026-P1): ", s)) return false;
    c.periode = trimStr(s);

    double d; int iv;
    if (!promptDouble("Luas area (ha) > 0: ", d)) return false;
    c.areaHa = d;
    if (!promptDouble("Hasil panen (kg/ha/periode) > 0: ", d)) return false;
    c.hasilPanenKgPerHa = d;
    if (!promptDouble("Kualitas (0-100): ", d)) return false;
    c.kualitas = d;
    if (!promptInt("Frekuensi panen (kali/periode, integer >=0): ", iv)) return false;
    c.frekuensiPanen = iv;
    if (!promptDouble("Volume air (m3) > 0: ", d)) return false;
    c.volumeAirM3 = d;
    if (!promptDouble("Pupuk (kg) > 0: ", d)) return false;
    c.pupukKg = d;
    if (!promptDouble("Jam orang (jam-orang) > 0: ", d)) return false;
    c.jamOrang = d;

    c.totalHasilKg = c.hasilPanenKgPerHa * c.areaHa;
    // derived efficiencies from source (konsisten)
    if (c.volumeAirM3 > 0.0) c.efisiensiAir = c.totalHasilKg / c.volumeAirM3; else c.efisiensiAir = 0.0;
    if (c.pupukKg > 0.0) c.efisiensiPupuk = c.totalHasilKg / c.pupukKg; else c.efisiensiPupuk = 0.0;
    if (c.jamOrang > 0.0) c.efisiensiTenagaKerja = c.totalHasilKg / c.jamOrang; else c.efisiensiTenagaKerja = 0.0;

    std::string reason;
    c.status = validateCandidate(c, reason);
    c.statusReason = reason;
    c.skorM1 = c.skorM2 = c.skorAkhir = 0.0;
    c.skorTerhitung = false;
    return true;
}

static void showSummary(const LinkedList& list) {
    int valid=0, incomplete=0, invalid=0, total=0;
    Node* cur = list.head();
    while (cur != nullptr) {
        ++total;
        if (cur->data.status == RecordStatus::VALID) ++valid;
        else if (cur->data.status == RecordStatus::DATA_INCOMPLETE) ++incomplete;
        else ++invalid;
        cur = cur->next;
    }
    std::cout << "Total: " << total << " | VALID: " << valid
              << " | DATA_INCOMPLETE: " << incomplete
              << " | INVALID: " << invalid << "\n";
}

static void actionLoad(AppContext& ctx) {
    std::string path;
    if (!promptLine("Path CSV (enter untuk default data/dataset_synthetic.csv): ", path)) return;
    path = trimStr(path);
    if (path.empty()) path = ctx.dataPath;
    LinkedList temp;
    LoadResult lr = loadCsvToList(path, temp);
    if (!lr.ok) {
        std::cerr << "Gagal muat CSV";
        if (lr.errorRow > 0) std::cerr << " (baris " << lr.errorRow << ")";
        std::cerr << ": " << lr.errorMessage << "\n";
        return;
    }
    ctx.list.clear();
    // move by copying nodes (simple approach: reload into ctx.list)
    Node* cur = temp.head();
    while (cur != nullptr) {
        ctx.list.insertBack(cur->data);
        cur = cur->next;
    }
    ctx.undo.clear();
    ctx.hasData = true;
    ctx.dataPath = path;
    std::cout << "Berhasil muat " << lr.loadedRows << " record dari " << path << "\n";
    showSummary(ctx.list);
}

static void actionShowAll(AppContext& ctx) {
    if (ctx.list.isEmpty()) { std::cout << "(list kosong)\n"; return; }
    ctx.list.display();
    showSummary(ctx.list);
}

static void actionAdd(AppContext& ctx) {
    Candidate c;
    if (!inputCandidate(c, true)) { std::cout << "Input dibatalkan/EOF.\n"; return; }
    if (trimStr(c.id).empty()) { std::cout << "ID tidak boleh kosong.\n"; return; }
    if (ctx.list.findById(c.id) != nullptr) { std::cout << "Gagal: ID duplikat.\n"; return; }
    if (!ctx.list.insertBack(c)) { std::cout << "Gagal menambah record.\n"; return; }
    Action a; a.type = ActionType::ADD; a.hasAfter = true; a.after = c;
    ctx.undo.push(a);
    std::cout << "Record ditambahkan. Status: " << statusCStr(c.status);
    if (!c.statusReason.empty()) std::cout << " (" << c.statusReason << ")";
    std::cout << "\n";
}

static void actionUpdate(AppContext& ctx) {
    std::string id;
    if (!promptLine("ID yang akan diubah: ", id)) return;
    id = trimStr(id);
    Node* node = ctx.list.findById(id);
    if (node == nullptr) { std::cout << "ID tidak ditemukan.\n"; return; }
    std::cout << "Data lama:\n";
    printRecordDetail(node->data);
    Candidate updated = node->data;
    std::cout << "Masukkan data baru (ID tetap " << id << ")\n";
    if (!inputCandidate(updated, false)) { std::cout << "Input dibatalkan/EOF.\n"; return; }
    updated.id = id;
    std::string reason; updated.status = validateCandidate(updated, reason); updated.statusReason = reason;
    updated.skorM1 = updated.skorM2 = updated.skorAkhir = 0.0; updated.skorTerhitung = false;
    Action a; a.type = ActionType::UPDATE; a.hasBefore = true; a.before = node->data; a.hasAfter = true; a.after = updated;
    node->data = updated;
    ctx.undo.push(a);
    std::cout << "Record diperbarui. Status: " << statusCStr(updated.status);
    if (!updated.statusReason.empty()) std::cout << " (" << updated.statusReason << ")";
    std::cout << "\n";
}

static void actionDelete(AppContext& ctx) {
    std::string id;
    if (!promptLine("ID yang akan dihapus: ", id)) return;
    id = trimStr(id);
    Node* node = ctx.list.findById(id);
    if (node == nullptr) { std::cout << "ID tidak ditemukan.\n"; return; }
    Action a; a.type = ActionType::DELETE_REC; a.hasBefore = true; a.before = node->data;
    if (!ctx.list.deleteById(id)) { std::cout << "Gagal menghapus.\n"; return; }
    ctx.undo.push(a);
    std::cout << "Record " << id << " dihapus.\n";
}

static void actionSearch(AppContext& ctx) {
    std::string mode;
    if (!promptLine("Cari berdasarkan (1=ID, 2=Nama): ", mode)) return;
    mode = trimStr(mode);
    std::string key;
    if (mode == "1") {
        if (!promptLine("Masukkan ID: ", key)) return;
        Node* found = linearSearchById(ctx.list, trimStr(key));
        if (!found) { std::cout << "NOT FOUND.\n"; return; }
        printRecordDetail(found->data);
    } else if (mode == "2") {
        if (!promptLine("Masukkan nama: ", key)) return;
        Node* found = linearSearchByNama(ctx.list, trimStr(key));
        if (!found) { std::cout << "NOT FOUND.\n"; return; }
        printRecordDetail(found->data);
    } else {
        std::cout << "Pilihan cari tidak valid.\n";
    }
}

static void actionScore(AppContext& ctx) {
    if (ctx.list.isEmpty()) { std::cout << "(list kosong)\n"; return; }
    MinMaxSet mm = collectMinMax(ctx.list);
    calculateScores(ctx.list, mm);
    std::cout << "Skor dihitung untuk record VALID. (DATA_INCOMPLETE/INVALID tidak dihitung)\n";
    showSummary(ctx.list);
    // show per-record brief
    Node* cur = ctx.list.head();
    std::cout << std::left << std::setw(6) << "ID" << std::setw(16) << "Status" << std::right
              << std::setw(10) << "M1" << std::setw(10) << "M2" << std::setw(10) << "S" << "\n";
    std::cout << std::string(52,'-') << "\n";
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        std::cout << std::left << std::setw(6) << c.id << std::setw(16) << statusCStr(c.status);
        if (c.status == RecordStatus::VALID && c.skorTerhitung) {
            std::cout << std::right << std::fixed << std::setprecision(2)
                      << std::setw(10) << c.skorM1 << std::setw(10) << c.skorM2 << std::setw(10) << c.skorAkhir;
        } else {
            std::cout << std::right << std::setw(10) << "-" << std::setw(10) << "-" << std::setw(10) << "-";
            if (!c.statusReason.empty()) std::cout << "  alasan: " << c.statusReason;
        }
        std::cout << "\n";
        cur = cur->next;
    }
}

static void actionRanking(AppContext& ctx) {
    if (ctx.list.isEmpty()) { std::cout << "(list kosong)\n"; return; }
    std::cout << "=== Ranking (hanya VALID) ===\n";
    std::cout << "Formula: S = 0.50*M1 + 0.50*M2 | Tie-break: S desc, M1 desc, ID asc\n";
    showRanking(ctx.list);
    std::cout << "-- Record non-ranking (DATA_INCOMPLETE/INVALID) --\n";
    Node* cur = ctx.list.head();
    bool any = false;
    while (cur != nullptr) {
        if (cur->data.status != RecordStatus::VALID) {
            any = true;
            std::cout << cur->data.id << " | " << cur->data.nama << " | " << statusCStr(cur->data.status);
            if (!cur->data.statusReason.empty()) std::cout << " | alasan: " << cur->data.statusReason;
            std::cout << "\n";
        }
        cur = cur->next;
    }
    if (!any) std::cout << "(tidak ada)\n";
}

static void actionHistory(AppContext& ctx) {
    std::cout << "Ukuran undo stack: " << ctx.undo.size() << "\n";
    const StackNode* cur = ctx.undo.top();
    int i = 0;
    while (cur != nullptr && i < 10) {
        std::cout << i+1 << ". ";
        switch (cur->data.type) {
            case ActionType::ADD: std::cout << "ADD "; if (cur->data.hasAfter) std::cout << cur->data.after.id; break;
            case ActionType::UPDATE: std::cout << "UPDATE "; if (cur->data.hasAfter) std::cout << cur->data.after.id; break;
            case ActionType::DELETE_REC: std::cout << "DELETE "; if (cur->data.hasBefore) std::cout << cur->data.before.id; break;
        }
        std::cout << "\n";
        cur = cur->next;
        ++i;
    }
    if (ctx.undo.size() > 10) std::cout << "... (menampilkan 10 teratas)\n";
}

static void actionUndo(AppContext& ctx) {
    Action a;
    if (!ctx.undo.pop(a)) { std::cout << "Tidak ada aksi untuk di-undo.\n"; return; }
    if (a.type == ActionType::ADD) {
        if (a.hasAfter) {
            ctx.list.deleteById(a.after.id);
            std::cout << "Undo ADD: record " << a.after.id << " dihapus kembali.\n";
        }
    } else if (a.type == ActionType::DELETE_REC) {
        if (a.hasBefore) {
            ctx.list.insertBack(a.before);
            std::cout << "Undo DELETE: record " << a.before.id << " dipulihkan.\n";
        }
    } else if (a.type == ActionType::UPDATE) {
        if (a.hasBefore) {
            ctx.list.updateById(a.before.id, a.before);
            std::cout << "Undo UPDATE: record " << a.before.id << " dikembalikan.\n";
        }
    }
}

static void actionSave(AppContext& ctx) {
    std::string path;
    if (!promptLine("Path simpan CSV (enter untuk output/data_saved.csv): ", path)) return;
    path = trimStr(path);
    if (path.empty()) path = "output/data_saved.csv";
    // ensure output dir
    std::ofstream out(path);
    if (!out) { std::cout << "Gagal membuka file untuk simpan: " << path << "\n"; return; }
    out << "id,nama,periode,area_ha,hasil_panen_kg_per_ha,kualitas_0_100,frekuensi_panen,"
           "total_hasil_kg,volume_air_m3,pupuk_kg,jam_orang,"
           "efisiensi_air,efisiensi_pupuk,efisiensi_tenaga_kerja,status,data_origin,seed\n";
    out << std::fixed << std::setprecision(2);
    Node* cur = ctx.list.head();
    while (cur != nullptr) {
        const Candidate& c = cur->data;
        out << c.id << ',' << c.nama << ',' << c.periode << ','
            << c.areaHa << ',' << c.hasilPanenKgPerHa << ',' << c.kualitas << ',' << c.frekuensiPanen << ','
            << c.totalHasilKg << ',' << c.volumeAirM3 << ',' << c.pupukKg << ',' << c.jamOrang << ','
            << c.efisiensiAir << ',' << c.efisiensiPupuk << ',' << c.efisiensiTenagaKerja << ','
            << statusCStr(c.status) << ",SYNTHETIC,42\n";
        cur = cur->next;
    }
    out.close();
    std::cout << "Data disimpan ke " << path << " (total " << ctx.list.count() << " record).\n";
}

void mainMenu(AppContext& ctx) {
    std::string line;
    while (true) {
        std::cout << "\n=== K05 - Pengelolaan Produktivitas Pertanian ===\n";
        std::cout << "1. Muat CSV dataset\n";
        std::cout << "2. Tampilkan semua data\n";
        std::cout << "3. Tambah record\n";
        std::cout << "4. Ubah record\n";
        std::cout << "5. Hapus record\n";
        std::cout << "6. Hitung skor (M1/M2/S)\n";
        std::cout << "7. Ranking (VALID saja)\n";
        std::cout << "8. Cari (ID/Nama)\n";
        std::cout << "9. Riwayat aksi (undo stack)\n";
        std::cout << "10. Undo aksi terakhir\n";
        std::cout << "11. Simpan data ke CSV\n";
        std::cout << "0. Keluar\n";
        std::cout << "Pilih menu: ";
        std::cout.flush();
        if (!readLineSafe(line)) {
            std::cout << "\nEOF terdeteksi. Keluar.\n";
            return;
        }
        line = trimStr(line);
        if (line.empty()) {
            std::cout << "Input kosong. Silakan pilih menu.\n";
            continue;
        }
        int choice = -1;
        if (!parseIntStrict(line, choice)) {
            std::cout << "Input menu tidak valid (bukan angka).\n";
            continue;
        }
        switch (choice) {
            case 1: actionLoad(ctx); break;
            case 2: actionShowAll(ctx); break;
            case 3: actionAdd(ctx); break;
            case 4: actionUpdate(ctx); break;
            case 5: actionDelete(ctx); break;
            case 6: actionScore(ctx); break;
            case 7: actionRanking(ctx); break;
            case 8: actionSearch(ctx); break;
            case 9: actionHistory(ctx); break;
            case 10: actionUndo(ctx); break;
            case 11: actionSave(ctx); break;
            case 0: std::cout << "Keluar.\n"; return;
            default: std::cout << "Pilihan di luar menu.\n"; break;
        }
    }
}
