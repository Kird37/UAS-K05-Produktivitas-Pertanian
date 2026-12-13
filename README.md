# K05 — Pengelolaan Produktivitas Pertanian (UAS)

Program utama **C++17 (console)** untuk simulasi pengelolaan produktivitas pertanian.
Menghitung skor **M1 (Produktivitas)**, **M2 (Sumber Daya)**, dan **skor akhir**
`S = 0,50·M1 + 0,50·M2` dari **30 record data sintetis** (fiktif, seed `42`), lalu
meranking record `VALID` dengan **Selection Sort manual**, mencari dengan **Linear Search
manual**, dan mengelola data lewat **linked list manual**, **pointer**, serta **stack LIFO
manual** untuk undo. Tersedia juga **demo web statis** untuk dicoba dosen lewat browser.

> Semua angka agronomi adalah **skenario fiktif untuk latihan algoritma**, bukan data
> nyata, bukan rekomendasi dosis pupuk/irigasi, dan bukan bukti empiris.

---

## 1. Tujuan

- Mengimplementasikan enam materi RPS secara bermakna: Sorting manual, Searching manual,
  Pointer, Linked List manual, Stack LIFO manual, dan Call Stack (pemanggilan bertingkat).
- Menyediakan aplikasi console kecil, modular, dapat dibangun/dijalankan/diuji/didemonstrasikan.
- Menyediakan demo web statis yang jujur sebagai antarmuka uji (bukan backend C++).

## 2. Fitur

| # | Fitur | Ringkasan |
|---:|---|---|
| 1 | Muat CSV | Baca dataset sintetis 30 record; validasi transaksional (tidak ada insert parsial). |
| 2 | Tampilkan data | Tabel record + status `VALID`/`DATA_INCOMPLETE`/`INVALID` + alasan. |
| 3 | Tambah record | Validasi field domain; hitung turunan (`total`, efisiensi). |
| 4 | Ubah / Hapus record | CRUD pada singly linked list manual. |
| 5 | Hitung skor | M1, M2, dan S hanya untuk record `VALID` (min–maks antar VALID). |
| 6 | Ranking | Selection Sort manual: S desc → M1 desc → ID asc. |
| 7 | Cari | Linear Search manual by ID (persis) dan Nama (case-insensitive). |
| 8 | Riwayat & Undo | Stack LIFO manual untuk ADD/UPDATE/DELETE. |
| 9 | Simpan CSV | Escaping field CSV, presisi penuh; round-trip save/load. |
| 10 | Selftest | Uji bawaan: linked list, sort, search, M1/M2, stack, file I/O. |
| 11 | Demo web | `web/index.html` (+ salinan di `docs/`) — lihat 30 data, hitung skor, ranking, cari, status. |

## 3. Kebutuhan

- **Compiler:** `g++` dengan dukungan **C++17** (diuji: g++ 13.3.0 di Ubuntu 24.04/Codespaces).
- **Standard library** saja (tanpa dependency eksternal, tanpa database, tanpa layanan berbayar).
- Untuk demo web: browser modern (tanpa build tool, tanpa CDN). Opsional `node` hanya
  untuk menjalankan `tests/parity_web_check.cjs`.

## 4. Build & jalankan di GitHub Codespaces

```bash
# Build aplikasi utama
g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp -o k05_app

# Uji bawaan
./k05_app --selftest

# Jalankan menu interaktif (memuat dataset default)
./k05_app --menu

# Perintah non-interaktif
./k05_app --load data/dataset_synthetic.csv
./k05_app --ranking data/dataset_synthetic.csv
./k05_app --search-id data/dataset_synthetic.csv L005
./k05_app --search-nama data/dataset_synthetic.csv "Lahan Echo"
```

Build bersih diharapkan: **exit 0, tanpa warning** dengan flag `-Wall -Wextra -pedantic`.

### Menu console

```
1. Muat CSV dataset        7. Ranking (VALID saja)
2. Tampilkan semua data    8. Cari (ID/Nama)
3. Tambah record           9. Riwayat aksi (undo stack)
4. Ubah record            10. Undo aksi terakhir
5. Hapus record           11. Simpan data ke CSV
6. Hitung skor (M1/M2/S)   0. Keluar
```

## 5. Struktur folder

```
.
├── src/                     # Implementasi C++17 utama
│   ├── model.h              # RecordStatus, Candidate, Node (pointer)
│   ├── linked_list.*        # Singly linked list manual + CRUD
│   ├── stack.*              # Stack LIFO manual (UndoStack)
│   ├── sorter.*             # Selection Sort manual (ranking)
│   ├── search.*             # Linear Search manual (ID/nama)
│   ├── m1.*                 # Modul M1-Produktivitas
│   ├── m2.*                 # Modul M2-Sumber Daya
│   ├── scoring.*            # Min-maks, agregasi, skor akhir, call stack
│   ├── csv_loader.*         # Parser CSV (kutip, validasi, transaksional)
│   ├── csv_writer.*         # Simpan CSV (escaping, presisi penuh)
│   ├── menu.*               # Menu console 1–11
│   ├── utils.*              # Helper input/parsing
│   └── main.cpp             # CLI + selftest
├── tools/
│   ├── generate_data.cpp    # Generator 30 data sintetis (seed 42)
│   └── validate_sensitivity.cpp  # Validator + analisis sensitivitas
├── data/dataset_synthetic.csv    # 30 record (1 header + 30 baris)
├── docs/                    # Dokumentasi + salinan demo web (GitHub Pages /docs)
├── web/                     # Demo web statis: index.html, style.css, app.js
├── tests/                   # Log & checker bukti pengujian
├── README.md                # Dokumen ini
├── TEST_PARITY.md           # Parity C++17 vs demo web
├── WEB_DEMO_URL.txt         # Status/URL demo web (hanya jika sudah terverifikasi)
├── PROGRESS.md              # Progres per tahap
└── AGENTS.md                # Aturan kerja
```

## 6. Dataset

- File: `data/dataset_synthetic.csv` — **tepat 30 record**, semua `SYNTHETIC`, seed `42`.
- Lengkap: 17 kolom; status utama `VALID`; satu pasangan tie M1 (L029/L030) untuk uji tie-break.
- Regenerasi deterministik:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic tools/generate_data.cpp -o /tmp/generate_data
/tmp/generate_data            # default seed 42 -> tulis data/dataset_synthetic.csv
```

Detail kolom, tipe, satuan, dan rentang: `docs/data_dictionary.md`.

## 7. Demo web

- Buka `web/index.html` langsung di browser (statis, tanpa server/backend).
- Untuk GitHub Pages, salinan tersedia di `docs/` (`docs/index.html`, `docs/style.css`,
  `docs/app.js`). URL demo hanya ditulis di `WEB_DEMO_URL.txt` **setelah** benar-benar aktif
  dan diuji tanpa login. Bila belum, statusnya `NOT VERIFIED`/`DEPLOY_BLOCKED` beserta alasan.
- **Batasan jujur:** GitHub Pages hanya meng-host file statis. Demo web memakai HTML/CSS/JS,
  **bukan** eksekusi binary C++17 dan bukan backend C++. C++17 tetap implementasi algoritma utama.
- Kesesuaian formula/status dicatat di `TEST_PARITY.md` (8 vektor numerik + 4 vektor status, PASS).

### Fitur yang bisa dicoba di web
Lihat tabel 30 data; tambah/ubah record (validasi `DATA_INCOMPLETE`/`INVALID`); hitung skor
M1/M2/S; ranking (Selection Sort manual); cari berdasarkan ID/nama; reset ke dataset awal.

## 8. Troubleshooting

| Gejala | Penyebab umum | Solusi |
|---|---|---|
| `g++: command not found` | Compiler belum ada | Di Codespaces biasanya sudah ada; pasang `build-essential` bila diizinkan (gratis). |
| Warning saat build | Flag ketat + tipe | Pastikan memakai `-std=c++17`; jangan campur standar lama. |
| `gagal membuka file` | Path CSV salah | Jalankan dari root repo; cek `data/dataset_synthetic.csv`. |
| `NOT FOUND` untuk ID/nama | Input tidak cocok | ID peka huruf besar/kecil (persis); nama case-insensitive. |
| Record tidak muncul di ranking | Status bukan `VALID` | `DATA_INCOMPLETE`/`INVALID` sengaja tidak diranking; cek alasan di menu 2/7. |
| `--ranking` menghasilkan urutan beda | Normalisasi berubah karena menambah/menghapus record | Min–maks dihitung antar `VALID` pada himpunan aktif. |
| Demo web tidak tampil dari `file://` | Kebijakan browser tertentu | Jalankan server statis lokal atau akses via GitHub Pages. |

## 9. Batasan & non-klaim

- Formula/bobot/rubrik adalah rancangan simulasi UAS; **bukan** kebijakan resmi/standar
  keselamatan/diagnosis/rekomendasi agronomi/bukti empiris.
- Normalisasi min–maks hanya berlaku dalam satu dataset/skenario (30 record), tidak lintas kelompok.
- Data sepenuhnya sintetis dan tidak merepresentasikan lahan/individu nyata.

## 10. Tautan penyerahan

- Repository: `https://github.com/Kird37/UAS-K05-Produktivitas-Pertanian`
- Demo web: lihat `WEB_DEMO_URL.txt` (hanya URL aktif yang sudah diverifikasi tanpa login;
  jika belum dipublikasikan, status dicatat apa adanya).
