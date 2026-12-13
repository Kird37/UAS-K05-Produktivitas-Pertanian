# TEST_PARITY.md — Parity Demo Web vs Program C++17 (K05)

Dokumen ini mencatat **test vector yang benar-benar dijalankan** untuk membandingkan
program utama **C++17** (`src/`) dengan **demo web statis** (`web/app.js`).

> Demo web adalah HTML/CSS/JavaScript statis; ia **bukan** eksekusi binary C++17.
> C++17 tetap implementasi algoritma utama. Parity di sini berarti: untuk dataset yang
> sama, formula M1/M2/S dan aturan status menghasilkan angka/status yang sama.

## Cara reproduksi (aktual dijalankan)

```bash
# 1) Build & ranking C++17
g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp -o /tmp/k05_app
/tmp/k05_app --ranking data/dataset_synthetic.csv > /tmp/rank12.txt

# 2) Bandingkan core JS (web/app.js) terhadap output C++ di atas
node tests/parity_web_check.cjs /tmp/rank12.txt
```

Hasil aktual terakhir (lihat `tests/stage12_log.txt`):

```
PARITY: PASSED 34 / FAILED 0 (ranking rows 30, status cases 4)
```

Artinya **30 baris ranking** (seluruh record VALID) + **4 kasus status** cocok,
tidak ada perbedaan. Nilai dibandingkan pada tampilan 2 desimal sesuai spesifikasi.

## Test vector numerik (M1 / M2 / S) — C++ vs Web

Nilai C++ diambil dari `/tmp/k05_app --ranking data/dataset_synthetic.csv`; nilai Web
dihitung oleh `web/app.js` (`buildRanking`). Semua **identik**.

| # | ID | Nama | M1 (C++) | M2 (C++) | S (C++) | M1 (Web) | M2 (Web) | S (Web) | Status |
|---:|---|---|---:|---:|---:|---:|---:|---:|---|
| 1 | L005 | Lahan Echo | 79.74 | 76.15 | 77.94 | 79.74 | 76.15 | 77.94 | Sama |
| 2 | L020 | Lahan Tango | 82.08 | 71.30 | 76.69 | 82.08 | 71.30 | 76.69 | Sama |
| 3 | L029 | Lahan Cakra | 100.00 | 47.32 | 73.66 | 100.00 | 47.32 | 73.66 | Sama |
| 4 | L018 | Lahan Romeo | 79.98 | 51.18 | 65.58 | 79.98 | 51.18 | 65.58 | Sama |
| 5 | L030 | Lahan Darma | 100.00 | 27.86 | 63.93 | 100.00 | 27.86 | 63.93 | Sama |
| 6 | L006 | Lahan Foxtrot | 77.19 | 48.73 | 62.96 | 77.19 | 48.73 | 62.96 | Sama |
| 7 | L025 | Lahan Yankee | 58.01 | 61.82 | 59.92 | 58.01 | 61.82 | 59.92 | Sama |
| 8 | L009 | Lahan India | 70.25 | 49.27 | 59.76 | 70.25 | 49.27 | 59.76 | Sama |

Urutan ke-1 s.d. ke-8 juga sama (tie-break S desc → M1 desc → ID asc). L029 dan L030
adalah pasangan tie M1 yang disisipkan pada generator (lihat `docs/data_dictionary.md`).

## Test vector status (VALID / DATA_INCOMPLETE / INVALID)

Aturan status di JS (`validateRecord`) disalin dari `src/menu.cpp` (`validateCandidate`).
Kasus dijalankan oleh `tests/parity_web_check.cjs`.

| # | Kasus | Input ringkas | Status C++ | Status Web | Hasil |
|---:|---|---|---|---|---|
| 1 | Data lengkap & domain sah | hasil>0, kualitas 70, dll. | VALID | VALID | Sama |
| 2 | Field wajib kosong | `nama=""` | DATA_INCOMPLETE | DATA_INCOMPLETE | Sama |
| 3 | Nilai numerik tidak sah | `hasil=-5` | INVALID | INVALID | Sama |
| 4 | Di luar rentang | `kualitas=150` | INVALID | INVALID | Sama |

Record `DATA_INCOMPLETE`/`INVALID` **tidak** diskor dan **tidak** masuk ranking pada
kedua implementasi; keduanya menampilkan alasan pada UI/console.

## Batasan parity

- Demo web memakai dataset 30 record yang sama (tertanam dari `data/dataset_synthetic.csv`),
  bukan backend C++. Tidak ada pemanggilan binary C++ dari browser.
- Normalisasi min–maks dihitung antar record VALID dalam dataset ini; menambah/menghapus
  record di web mengubah min/maks, persis seperti perilaku C++ untuk himpunan record yang sama.
- Pembulatan tampilan 2 desimal; presisi internal dipertahankan sampai agregasi.
- Parity ini **bukan** klaim kesetaraan lingkungan runtime, hanya kesetaraan formula/status
  pada test vector di atas.

Status keseluruhan: **PASS** untuk 8 vektor numerik + 4 vektor status (34/34 pemeriksaan),
berdasarkan `tests/parity_web_check.cjs` dan `tests/stage12_log.txt`.
