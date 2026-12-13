# Panduan Demo — K05 (8–12 menit)

Panduan langkah demi langkah untuk demonstrasi UAS. Fokus: **build**, **load 30 data**,
**CRUD**, **skor**, **ranking**, **search**, dan bukti **enam materi RPS** (sorting manual,
searching manual, pointer, linked list, stack LIFO, call stack), plus **save/load**.

> Semua angka agronomi fiktif untuk latihan algoritma. Data sintetis, bukan data nyata.

## Persiapan (sekali, ±1 menit)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp -o k05_app
./k05_app --selftest | tail -3
```

Tunjukkan: build **exit 0 tanpa warning**, selftest **PASS 145 / FAIL 0**.

## Alur demo (target ±10 menit)

### 1) Build & bukti selftest — 1 menit
- Jelaskan singkat bahwa aplikasi C++17 modular, tanpa dependency eksternal.
- Tunjukkan ringkasan selftest PASS.

### 2) Load 30 data sintetis — 1 menit
```bash
./k05_app --load data/dataset_synthetic.csv
```
- Tunjukkan `LOAD OK: 30 record`, `Count list: 30`, preview 5 record.
- Sebutkan: dataset tepat 30 record, seed 42, semua `VALID`.

### 3) Menu interaktif & tampilkan semua (Linked List + Pointer) — 1,5 menit
```bash
./k05_app --menu
```
Pilih **2** (tampilkan semua data).
- Tunjukkan record dibaca dari **singly linked list manual** (pointer `head`/`next`),
  bukan `std::list`.

### 4) CRUD + validasi status + Undo (Stack LIFO) — 2 menit
Di menu:
- Pilih **3** (tambah record). Masukkan record baru, mis. `L031`.
  - Coba satu field kosong → tunjukkan status `DATA_INCOMPLETE` (bukan skor 0).
  - Coba nilai negatif (mis. hasil `-5`) → tunjukkan `INVALID`.
  - Tambahkan satu record sah → status `VALID`.
- Pilih **10** (undo) → record terakhir dikembalikan.
- Pilih **9** (riwayat) → tunjukkan tumpukan aksi (ADD/UPDATE/DELETE) = **Stack LIFO manual**.
- Pilih **5** (hapus) lalu **10** (undo) → tunjukkan pemulihan via stack.

### 5) Hitung skor & call stack — 1,5 menit
- Pilih **6** (hitung skor). Tunjukkan M1, M2, S hanya untuk `VALID`.
- Jelaskan **call stack** nyata: `main → showRanking → buildRanking → calculateScores → skorBenefit`.
  (Alternatif non-interaktif di bawah menampilkan jejak call stack.)

### 6) Ranking + Sorting manual — 1,5 menit
```bash
./k05_app --ranking data/dataset_synthetic.csv
```
- Tunjukkan **CALL STACK** tercetak, tabel ranking 30 VALID, format 2 desimal.
- Sebutkan: **Selection Sort manual**, tie-break `S desc → M1 desc → ID asc`.
- Tunjukkan L029/L030 sebagai pasangan tie M1 yang dipisah tie-break.

### 7) Searching manual — 1 menit
```bash
./k05_app --search-id data/dataset_synthetic.csv L005
./k05_app --search-nama data/dataset_synthetic.csv "Lahan Echo"
./k05_app --search-id data/dataset_synthetic.csv L999    # NOT FOUND
```
- Sebutkan: **Linear Search manual** (tanpa `std::find`), ID persis, nama case-insensitive.

### 8) Save/Load (file handling) — 1 menit
Di menu:
- Pilih **11** (simpan ke CSV, mis. `output/demo_save.csv`).
- Pilih **1** (muat kembali file hasil simpan) → jumlah record sama (round-trip).
- Sebutkan: escaping field CSV & presisi penuh; load transaksional.

### 9) Demo web + parity — 1 menit
- Buka `web/index.html` (atau URL GitHub Pages di `WEB_DEMO_URL.txt` bila aktif).
- Tunjukkan: tabel 30 data, tambah record (status `INVALID`/`DATA_INCOMPLETE` tampil benar),
  tombol hitung skor, ranking, dan cari.
- Sebutkan `TEST_PARITY.md`: parity C++ vs web **PASS 34/34** (30 ranking + 4 status).
- Tegaskan batas: web statis (HTML/CSS/JS), **bukan** eksekusi C++; C++ tetap implementasi utama.

## Checklist bukti materi RPS saat demo

- [ ] Sorting manual — pilih menu 7 / `--ranking`.
- [ ] Searching manual — `--search-id`, `--search-nama`, menu 8.
- [ ] Pointer — jelaskan `Node* next`, `head`, `top` saat tampil/undo.
- [ ] Linked List manual — menu 2/3/4/5.
- [ ] Stack LIFO manual — menu 9 (riwayat), menu 10 (undo).
- [ ] Call Stack — `--ranking` mencetak jejak call stack; menu 6.

## Jika ada kendala saat demo

- Build gagal → cek `g++ --version` dan pastikan `-std=c++17`.
- File CSV tidak ketemu → jalankan dari root repo.
- Web tidak tampil dari `file://` → pakai server statis lokal atau URL Pages.
- Jika kuota gratis/Pages bermasalah → **berhenti**, jangan aktifkan pembayaran; catat status jujur.
