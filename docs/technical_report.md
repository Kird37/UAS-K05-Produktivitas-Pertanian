# Laporan Teknis — K05 Pengelolaan Produktivitas Pertanian

Dokumen ini merangkum pekerjaan UAS Kelompok K05: masalah, kebutuhan, desain, struktur
data, formula, generator data, keterkaitan enam materi RPS, implementasi, pengujian,
validasi, dan keterbatasan. Rincian lebih dalam ada di dokumen pendukung yang ditautkan.

> Semua angka agronomi adalah **skenario fiktif untuk latihan algoritma**, bukan data nyata,
> bukan rekomendasi dosis pupuk/irigasi/budidaya, dan bukan bukti empiris/kausal.

## 1. Masalah

Pengelolaan produktivitas pertanian membutuhkan cara membandingkan lahan/unit produksi
berdasarkan dua kelompok indikator: **produktivitas (M1)** dan **efisiensi sumber daya (M2)**.
Tantangannya: menormalisasi indikator bersatuan berbeda, menangani data tidak lengkap/tidak
sah tanpa mengubahnya menjadi skor 0, lalu meranking hanya record yang sah. Sebagai tugas
UAS, masalah ini dipakai sebagai wahana latihan **enam materi algoritma** (sorting/searching
manual, pointer, linked list, stack LIFO, call stack) dalam aplikasi C++17 kecil.

## 2. Kebutuhan

**Fungsional**
- Dataset sintetis tepat **30 record** (fiktif, seed `42`, reproducible).
- Muat/simpan CSV; CRUD record; validasi status `VALID`/`DATA_INCOMPLETE`/`INVALID`.
- Hitung skor indikator (normalisasi min–maks BENEFIT), agregasi M1 & M2, skor akhir
  `S = 0,50·M1 + 0,50·M2`.
- Ranking hanya `VALID` (Selection Sort manual, tie-break), pencarian (Linear Search manual).
- Riwayat aksi + undo (Stack LIFO manual); call stack nyata untuk perhitungan bertingkat.
- Demo web statis sebagai antarmuka uji (bukan backend C++).

**Non-fungsional**
- C++17, `g++`, standard library saja; tanpa dependency berbayar/layanan berbayar.
- Modular (header/source terpisah), input tervalidasi, pesan error jelas, build tanpa warning
  dengan `-Wall -Wextra -pedantic`.
- Tidak memakai `std::sort`/`std::find`/`std::list`/`std::stack` sebagai pengganti algoritma manual.
- Presisi internal dipertahankan; skor ditampilkan 2 desimal; tidak membulatkan sebelum agregasi.

## 3. Desain IPO & flowchart

Desain lengkap (IPO keseluruhan dan per modul, pseudocode, **6 flowchart Mermaid**, analisis
kompleksitas) ada di **`docs/design.md`**. Ringkasannya:

- **Input:** CSV 30 record / input menu (record baru) / kueri pencarian.
- **Process:** validasi → (simpan di linked list) → normalisasi min–maks antar `VALID` →
  hitung M1, M2, S → urutkan (`VALID`) → cari / undo / simpan.
- **Output:** tabel skor & ranking, detail record + status, file CSV hasil simpan.

Alur call stack saat ranking:
`main() → showRanking() → buildRanking() → calculateScores() → M1/M2::skorBenefit() → hitungM1/M2()`.

## 4. Struktur data

- `RecordStatus` : `VALID`, `DATA_INCOMPLETE`, `INVALID`.
- `Candidate` : record lahan (id, nama, periode, luas, hasil/ha, kualitas, frekuensi, total,
  air, pupuk, jam-orang, tiga efisiensi, status + alasan, skor M1/M2/S + flag terhitung).
- `Node { Candidate data; Node* next; }` : simpul **singly linked list manual** (pointer).
- `LinkedList` : `head_`, `count_`; operasi insert/find/update/delete/clear/count/display.
- `UndoStack` : simpul dinamis `StackNode`; `Action { type, before, after }`; operasi
  push/pop/peek/isEmpty/size/clear (LIFO).
- `MinMax`/`MinMaxSet` : batas min–maks per indikator untuk normalisasi.

## 5. Formula M1, M2, dan skor akhir

**Normalisasi (BENEFIT):** `score = 100·(x − min)/(max − min)`; bila `max == min` → `50`.
Normalisasi dilakukan antar record `VALID` dalam dataset/skenario yang sama.

**M1 — Produktivitas** (total bobot 100%):

| Indikator | Bobot | Arah |
|---|---:|---|
| Hasil panen per hektare | 50% | BENEFIT |
| Kualitas hasil panen (0–100) | 30% | BENEFIT |
| Frekuensi panen | 20% | BENEFIT |

`M1 = 0,50·sHasil + 0,30·sKualitas + 0,20·sFrekuensi`

**M2 — Sumber Daya** (total bobot 100%):

| Indikator | Bobot | Turunan | Arah |
|---|---:|---|---|
| Efisiensi air | 35% | total_hasil / volume_air | BENEFIT |
| Efisiensi pupuk | 35% | total_hasil / pupuk | BENEFIT |
| Efisiensi tenaga kerja | 30% | total_hasil / jam_orang | BENEFIT |

`M2 = 0,35·sAir + 0,35·sPupuk + 0,30·sTenaga`

**Skor akhir:** `S = 0,50·M1 + 0,50·M2`.

**Status:** field wajib kosong → `DATA_INCOMPLETE`; nilai di luar domain → `INVALID`.
Keduanya **tidak diskor** dan **tidak masuk ranking** (bukan skor 0). Pembagian nol/non-finite
pada turunan efisiensi ditolak (guard `total>0`, pembagi `>0`, `std::isfinite`).

Contoh manual: record hasil/kualitas/frekuensi pada batas tertentu menghasilkan
`M1 = 46,666…` (lihat `docs/m1_method.md`); M2 analog di `docs/m2_method.md`.

## 6. Generator data

`tools/generate_data.cpp` (C++17 `<random>`, seed default `42`) membangkitkan 30 record:
`area`, `hasil/ha`, `kualitas`, `frekuensi`, lalu menurunkan `total = hasil/ha · area`,
pemakaian air/pupuk/jam-orang, dan `efisiensi_*` (dengan noise kecil) sehingga tidak ada
pembagian nol. Satu pasangan tie M1 (L029/L030) disisipkan untuk menguji tie-break.
Seed sama + algoritma sama → dataset identik (dibuktikan pada tahap 10). Detail kolom:
`docs/data_dictionary.md`.

## 7. Enam materi RPS

- **Sorting manual** — Selection Sort (`src/sorter.cpp`) untuk ranking (S desc, M1 desc, ID asc).
- **Searching manual** — Linear Search (`src/search.cpp`) by ID dan nama.
- **Pointer** — `Node*`/`StackNode*`, traversal `head`/`next`, mutasi linked list & stack.
- **Linked List manual** — `src/linked_list.cpp` (singly linked list, CRUD).
- **Stack LIFO manual** — `src/stack.cpp` (`UndoStack`, push/pop/peek).
- **Call Stack** — pemanggilan bertingkat nyata saat skor/ranking.

Pemetaan detail (file/fungsi/bukti) ada di **`docs/rps_mapping.md`**.

## 8. Implementasi

- `src/main.cpp` : CLI (`--selftest`, `--load`, `--ranking`, `--search-id`, `--search-nama`, `--menu`) + selftest.
- `src/menu.cpp` : menu 1–11, validasi input (non-angka/EOF/kosong), integrasi semua modul.
- `src/m1.cpp`, `src/m2.cpp` : konversi per indikator + agregasi + guard.
- `src/scoring.cpp` : `collectMinMax`, `calculateScores`, `buildRanking`, `showRanking`.
- `src/csv_loader.cpp` : parser CSV (field berkutip), validasi header/kolom/domain/duplikat,
  load transaksional (rollback hanya ID baru).
- `src/csv_writer.cpp` : escaping koma/kutip/newline/spasi, presisi penuh (`std::to_chars`),
  deteksi error buka/tulis/flush/tutup.
- `web/` : demo statis (`index.html`, `style.css`, `app.js`) meniru formula & status untuk parity.

## 9. Pengujian

Rencana & hasil rinci: **`docs/stage10_test_plan.md`**. Ringkasan bukti aktual:
- Clean build `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp` → **exit 0, 0 warning**.
- `--selftest` → **PASS 145 / FAIL 0**.
- Checker dataset `tests/stage10_dataset_check.cpp` → **PASS 26 / 0**.
- CLI smoke: `--load` 30, `--ranking` 30 VALID, search found/not found → sesuai.
- Menu e2e (add/duplikat/update/delete/undo/invalid/incomplete/save-load/input invalid) → `MENU_EXIT:0`.
- Generator seed 42 reproducible → dua run identik & sama dengan dataset commit.

Bukti mentah: `tests/stage04_log.txt` … `tests/stage11_log.txt`, `tests/stage12_log.txt`.

## 10. Validasi & sensitivitas

Laporan: **`docs/validation_report.md`**; log `tests/stage11_log.txt`; validator
`tools/validate_sensitivity.cpp`. Hasil aktual: **PASSED 37 / FAILED 0** — struktur (30 record,
header 17 kolom, ID unik), rentang/status, konsistensi turunan (deviasi total ≤ 0,0048 kg;
deviasi efisiensi ≤ 6,93% dalam toleransi 8%), normalisasi min→0/max→100, `max==min→50`,
guard pembagian nol, outlier, korelasi sintetis, dan 9 skenario WHAT-IF bobot (baseline tidak
diubah; ρ 0,8456–0,9960). Korelasi/sensitivitas adalah **karakteristik data sintetis**, bukan
bukti empiris/kausal.

## 11. Demo web & parity

- Demo statis di `web/` (salinan `docs/` untuk Pages): lihat 30 data, tambah/ubah (validasi
  status), hitung M1/M2/S, ranking manual, cari, reset.
- Parity: `TEST_PARITY.md` + `tests/parity_web_check.cjs`. Hasil aktual
  **PARITY: PASSED 34 / FAILED 0** (30 baris ranking + 4 kasus status) dibanding
  `--ranking` C++.
- Batasan: web statis **bukan** eksekusi C++17; C++ tetap implementasi utama.

## 12. Keterbatasan

- Formula/bobot/rubrik adalah rancangan simulasi UAS, bukan standar resmi atau bukti empiris.
- Normalisasi min–maks hanya dalam satu dataset/skenario (tidak lintas kelompok).
- Data 100% sintetis; tidak merepresentasikan lahan/individu nyata.
- Demo web memakai dataset tertanam; perubahan data tidak persisten (tanpa backend).
- Publikasi GitHub Pages bergantung pada izin publikasi dan kuota gratis; status dicatat jujur
  di `WEB_DEMO_URL.txt` dan `PROGRESS.md`.
