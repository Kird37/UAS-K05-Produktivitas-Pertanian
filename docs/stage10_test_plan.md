# Tahap 10 — Rencana & Hasil Pengujian (K05)

> Bukti mentah: `tests/stage10_log.txt`. Semua status di bawah diisi dari eksekusi aktual pada 2026-12-13, bukan asumsi.
> Lingkungan: GitHub Codespaces, `g++ (Ubuntu 13.3.0)`, C++17, standard library.

## 1. Perintah build & uji

```bash
# clean build aplikasi
g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp -o /tmp/k05_stage10_build/app

# uji bawaan
/tmp/k05_stage10_build/app --selftest

# checker dataset (link src tanpa main.cpp)
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc tests/stage10_dataset_check.cpp \
    src/linked_list.cpp src/csv_loader.cpp src/scoring.cpp src/sorter.cpp src/m1.cpp src/m2.cpp \
    -o /tmp/k05_stage10_build/dataset_check
/tmp/k05_stage10_build/dataset_check

# smoke test CLI
/tmp/k05_stage10_build/app --load data/dataset_synthetic.csv
/tmp/k05_stage10_build/app --ranking data/dataset_synthetic.csv
/tmp/k05_stage10_build/app --search-id data/dataset_synthetic.csv L001
/tmp/k05_stage10_build/app --search-id data/dataset_synthetic.csv L999
/tmp/k05_stage10_build/app --search-nama data/dataset_synthetic.csv "lahan bravo"

# end-to-end menu (skenario CRUD/validasi/undo/save-load/search) via stdin
/tmp/k05_stage10_build/app --menu < /tmp/k05_stage10_build/menu_input.txt

# reproduksibilitas generator
g++ -std=c++17 -Wall -Wextra -pedantic -O2 tools/generate_data.cpp -o /tmp/k05_stage10_build/generate_data
/tmp/k05_stage10_build/generate_data 42 /tmp/k05_stage10_build/gen_a.csv
/tmp/k05_stage10_build/generate_data 42 /tmp/k05_stage10_build/gen_b.csv
```

Ringkasan eksekusi aktual:

| Artefak | Hasil |
|---|---|
| Clean build aplikasi | **PASS** — exit 0, 0 warning (`-Wall -Wextra -pedantic`) |
| `--selftest` | **PASS** — 145 PASS / 0 FAIL |
| `tests/stage10_dataset_check` | **PASS** — 26 PASS / 0 FAIL |
| CLI smoke test | **PASS** — load 30, ranking 30 VALID, search found/not found sesuai |
| Menu end-to-end | **PASS** — `MENU_EXIT:0`, 33 record sementara (31 VALID + 1 INVALID + 1 DATA_INCOMPLETE), undo penuh, save/load 30 |
| Generator seed 42 | **PASS** — dua run identik dan sama persis dengan `data/dataset_synthetic.csv` |

Catatan: `--selftest` menyatukan 145 assertion yang mencakup pointer/linked list, CRUD, M1, M2, formula, sorting, searching, stack LIFO, dan save/load. Tabel di bawah memetakan kebutuhan tahap 10 ke assertion/eksekusi tersebut.

## 2. Test plan & hasil

### 2.1 Build

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC-B01 | Build bersih C++17 tanpa warning | `src/*.cpp` ada | `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp` | Exit 0, tidak ada warning | Exit 0, log build kosong (0 warning) | **PASS** |
| TC-B02 | Checker dataset terkompilasi | header `src` | compile `tests/stage10_dataset_check.cpp` + modul src | Exit 0 | Exit 0 | **PASS** |

### 2.2 Dataset 30 record, rentang, relasi, reproduksibilitas

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC-D01 | Jumlah record tepat 30 | file dataset | `loadCsvToList` | totalRows=loadedRows=count=30 | 30/30/30 | **PASS** |
| TC-D02 | ID unik | dataset | traversal 30 record | Tidak ada ID duplikat | 30 ID unik | **PASS** |
| TC-D03 | Semua record VALID & periode seragam | dataset | traversal status/periode | 30 VALID, periode `2026-P1` | 30 VALID, seragam | **PASS** |
| TC-D04 | Rentang nilai domain | dataset | traversal numerik | area/hasil/total/air/pupuk/jam > 0; kualitas 0–100; frekuensi 1–4; efisiensi > 0 | Semua sesuai | **PASS** |
| TC-D05 | Relasi `total_hasil = area × hasil` | dataset | bandingkan tiap record | Selisih ≤ toleransi pembulatan 0,011 | Semua dalam toleransi | **PASS** |
| TC-D06 | Relasi efisiensi = total/sumber | dataset | bandingkan tiap record | Selisih relatif ≤ 8% (noise sintetis generator ±7%) | Semua ≤ 8% | **PASS** |
| TC-D07 | Reproduksibilitas seed 42 | generator | 2× `generate_data 42` | File identik dan sama dengan dataset commit | `cmp` exit 0 untuk keduanya | **PASS** |
| TC-D08 | Tie terkontrol L029/L030 | dataset | bandingkan indikator M1 | Hasil/kualitas/frekuensi identik, skor M1 sama | Identik, M1 sama | **PASS** |

### 2.3 Pointer, linked list, CRUD

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC-L01 | List kosong | — | `isEmpty/count/find/delete` | true/0/nullptr/false | Sesuai | **PASS** |
| TC-L02 | Insert/find/update/delete satu node | — | 1 `Candidate` | Semua operasi berhasil, kembali kosong | Sesuai | **PASS** |
| TC-L03 | Delete head/tengah/tail & node tersisa | 4 node | hapus A01, C03, D04 | List konsisten, node B02 tersisa | Sesuai | **PASS** |
| TC-L04 | Duplikat ID ditolak | 4 node | insert ID sama | Reject, count tetap | Sesuai | **PASS** |
| TC-L05 | Update menjadi ID duplikat ditolak | 2 node | rename B02→A01 | Reject, data lama utuh | Sesuai | **PASS** |
| TC-L06 | Clear aman (termasuk dobel) | 5 node | `clear()` 2× | Kosong, tidak crash | Sesuai | **PASS** |
| TC-L07 | Menu tambah record valid | dataset termuat | L031 valid | Status VALID, masuk list | "Record ditambahkan. Status: VALID" | **PASS** |
| TC-L08 | Menu tambah ID duplikat | L031 ada | L031 kedua | Ditolak | "Gagal: ID duplikat." | **PASS** |
| TC-L09 | Menu ubah record | L031 ada | data baru | Terupdate, status VALID | "Record diperbarui. Status: VALID" | **PASS** |
| TC-L10 | Menu hapus record | L031 ada | ID L031 | Terhapus | "Record L031 dihapus." | **PASS** |

### 2.4 Validasi status & input

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC-V01 | Out-of-range → INVALID | menu tambah | area `0` | Status INVALID + alasan, tidak diskor | "Status: INVALID (nilai numerik harus > 0)" | **PASS** |
| TC-V02 | Field wajib kosong → DATA_INCOMPLETE | menu tambah | nama kosong | Status DATA_INCOMPLETE + alasan | "Status: DATA_INCOMPLETE (field wajib kosong ...)" | **PASS** |
| TC-V03 | INVALID/INCOMPLETE tidak masuk ranking | 31 VALID + 1 invalid + 1 incomplete | menu skor & ranking | Total 33, VALID 31; ranking 31 baris; non-ranking menampilkan alasan L032/L033 | Sesuai | **PASS** |
| TC-V04 | Input angka tidak valid ditolak | menu tambah | area `abc` | Pesan error, input dibatalkan | "Input tidak valid: masukkan angka." + "Input dibatalkan/EOF." | **PASS** |
| TC-V05 | Menu bukan angka / di luar menu / kosong | menu | `abc`, `99`, baris kosong | Pesan jelas, menu lanjut | "Input menu tidak valid", "Pilihan di luar menu", "Input kosong" | **PASS** |

### 2.5 M1, M2, formula akhir

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC-M1-01 | Normalisasi BENEFIT min/tengah/maks | — | contoh hasil/kualitas/frekuensi | 0 / 50 (atau 33.33) / 100 | Sesuai | **PASS** |
| TC-M1-02 | Aturan max==min | — | x=min=max | Skor 50 | 50 untuk benefit/cost/urgency | **PASS** |
| TC-M1-03 | Agregasi bobot 50/30/20 | — | contoh manual | 46,666…; total bobot 100% | 46,666…; bobot = 1 | **PASS** |
| TC-M1-04 | Ordinal & kategori eksplisit | — | level 0–4, label kosong/tak dikenal | 0/100 mapping; kosong→DATA_INCOMPLETE; asing→INVALID | Sesuai (bukan angka diam-diam) | **PASS** |
| TC-M2-01 | Turunan efisiensi dari sumber | — | total/volume, total/pupuk, total/jam | 12,5 / 40 / 50 | Sesuai | **PASS** |
| TC-M2-02 | Pembagian nol/nilai tidak sah | — | pembagi 0/negatif | Ditolak, tidak valid | Ditolak | **PASS** |
| TC-M2-03 | Normalisasi & agregasi bobot 35/35/30 | — | contoh manual | 50,0; total bobot 100% | 50,0; bobot = 1 | **PASS** |
| TC-F01 | Formula akhir `S = 0.50M1 + 0.50M2` | ranking 30 | hitung ulang pipeline | Sama dengan presisi penuh (selisih ≤1e-9) | Semua sama | **PASS** |
| TC-F02 | Skor M1, M2, S dalam 0–100 | ranking 30 | traversal | Semua dalam rentang | Semua dalam rentang | **PASS** |
| TC-F03 | Normalisasi pada data aktual | dataset | min/maks 6 indikator | min→0, maks→100 | Terbukti untuk M1 & M2 | **PASS** |

### 2.6 Sorting & searching manual

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC-S01 | Selection sort list kosong/satu elemen | — | vektor kosong / 1 | Tetap valid | Sesuai | **PASS** |
| TC-S02 | Urutan menurun & swap seluruh record | — | 3 record terbalik | Descending, field ikut tertukar | Sesuai | **PASS** |
| TC-S03 | Tie-break S desc, M1 desc, ID asc | — | 4 record dengan S/M1 sama | Urutan sesuai aturan | Sesuai | **PASS** |
| TC-S04 | Ranking dataset menurun & tie-break konsisten | 30 VALID | `--ranking` / checker | 30 baris non-increasing | 30 baris, aturan konsisten | **PASS** |
| TC-Q01 | Linear search ID ditemukan/tidak/empty | — | L002, L999, list kosong | found/nullptr/nullptr | Sesuai | **PASS** |
| TC-Q02 | Linear search nama case-insensitive | — | "lahan bravo" | Menemukan L002 | "FOUND: L002 | Lahan Bravo" | **PASS** |
| TC-Q03 | Menu search ditemukan | dataset | L001 | Detail record tampil | Detail L001 tampil | **PASS** |
| TC-Q04 | Menu search tidak ditemukan | dataset | L999 | NOT FOUND | "NOT FOUND." | **PASS** |

### 2.7 Stack LIFO, undo, file handling

| ID | Tujuan | Prasyarat | Input | Expected | Actual | Status |
|---|---|---|---|---|---|---|
| TC-K01 | LIFO push/pop/peek/clear | — | 2 aksi | Pop mengembalikan aksi terakhir lebih dulu | Sesuai | **PASS** |
| TC-K02 | Pop/peek stack kosong | — | stack kosong | false, tidak crash | Sesuai | **PASS** |
| TC-K03 | Undo DELETE memulihkan record | L031 terhapus | menu 10 | L031 kembali | "Undo DELETE: record L031 dipulihkan." | **PASS** |
| TC-K04 | Undo UPDATE mengembalikan data lama | L031 terupdate | menu 10 | Data sebelum update | "Undo UPDATE: record L031 dikembalikan." | **PASS** |
| TC-K05 | Undo ADD berurutan & stack kosong | 3 add | menu 10 ×3 | L033→L032→L031 dihapus, stack 0 | Sesuai; "Ukuran undo stack: 0" | **PASS** |
| TC-K06 | Round-trip save/load 30 record | dataset | save lalu load | 30 record, field inti identik presisi penuh | Sesuai | **PASS** |
| TC-K07 | Escaping koma/kutip/spasi | — | nama/periode khusus | Utuh setelah reload | Sesuai | **PASS** |
| TC-K08 | Error file: kosong/tidak ada/kolom kurang/duplikat/error tulis | — | file uji | Gagal dengan pesan jelas, tanpa partial insert | Semua tertangani | **PASS** |
| TC-K09 | Menu save lalu load | dataset 30 | menu 11 → menu 1 | File 31 baris, muat 30 | 31 baris; "Berhasil muat 30 record" | **PASS** |

## 3. Defect & catatan

- **Tidak ada defect aplikasi** yang ditemukan pada tahap ini. Formula, bobot, dan aturan validasi tidak diubah.
- Satu kegagalan awal berasal dari **ekspektasi test checker** (menganggap harus ada satu record dengan skor M2 agregat = 100). Pada M2, nilai maksimum tiap indikator berada di record berbeda sehingga agregat M2 tidak harus mencapai 100. Checker diperbaiki menjadi pengujian batas **per indikator** (min→0, maks→100); setelah itu 26/26 PASS. Ini bukan perubahan formula.
- Ambiguitas spesifikasi yang dicatat: efisiensi pada dataset mengandung *noise* sintetis ±7% dari generator (`distEffNoise`), sehingga relasi efisiensi diuji dengan toleransi 8%, bukan kesamaan eksak.
- Demo web: folder `web/` **belum ada** pada tahap ini, sehingga pengujian parity web-vs-C++ (`TEST_PARITY.md`) **NOT RUN / belum berlaku** dan akan dikerjakan pada tahap 12 bila `web/` dibuat.

## 4. Kesimpulan

Seluruh kebutuhan pengujian tahap 10 yang dapat dijalankan sudah **PASS** dengan bukti di `tests/stage10_log.txt`: build bersih tanpa warning, 145/145 selftest, 26/26 checker dataset, smoke test CLI, menu end-to-end, dan reproduksibilitas seed 42. Tidak ada item yang diklaim PASS tanpa eksekusi.
