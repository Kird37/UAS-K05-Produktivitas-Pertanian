# Tahap 08 — Integrasi M1/M2, Skor Akhir, dan Menu Console

Status: **DONE**

## Tujuan
Mengintegrasikan linked list manual, CRUD, modul M1, modul M2, Selection Sort,
Linear Search, Stack undo, dan menu console menjadi satu aplikasi C++17 yang
dapat dijalankan end-to-end dengan dataset sintetis 30 record.

## Komponen yang diintegrasikan
| Komponen | File | Peran pada menu |
|---|---|---|
| Linked list manual | `src/linked_list.*` | Penyimpanan record aktif (tambah/ubah/hapus/tampil) |
| CSV loader | `src/csv_loader.*` | Menu 1 (muat) dan pemuatan awal `--menu` |
| M1 | `src/m1.*` | Skor produktivitas (hasil/ha 50%, kualitas 30%, frekuensi 20%) |
| M2 | `src/m2.*` | Skor sumber daya (air 35%, pupuk 35%, tenaga kerja 30%) |
| Selection Sort manual | `src/sorter.*` | Urutan ranking (S desc, M1 desc, ID asc) |
| Linear Search manual | `src/search.*` | Menu 8 (cari ID / nama) |
| Stack undo manual | `src/stack.*` | Menu 9 (riwayat) dan menu 10 (undo) |
| Menu console | `src/menu.*` | Alur interaktif dan validasi input |

## Formula
`S = 0.50 * M1 + 0.50 * M2`, hanya untuk record berstatus `VALID`.
Record `DATA_INCOMPLETE` dan `INVALID` tidak diberi skor dan tidak masuk ranking;
alasannya ditampilkan pada daftar non-ranking.

## Menu yang tersedia
1. Muat CSV dataset
2. Tampilkan semua data
3. Tambah record
4. Ubah record
5. Hapus record
6. Hitung skor (M1/M2/S)
7. Ranking (VALID saja)
8. Cari (ID/Nama)
9. Riwayat aksi (undo stack)
10. Undo aksi terakhir
11. Simpan data ke CSV
0. Keluar

## Validasi dan ketahanan input
- Input nonangka ditolak tanpa crash (`parseIntStrict` / `parseDoubleStrict`).
- Pilihan di luar menu dan input kosong diberi pesan lalu kembali ke menu.
- EOF (`Ctrl-D`) mengakhiri program dengan pesan, tidak terjadi infinite loop.
- List kosong ditangani pada tampil/skor/ranking/cari.
- Tambah dengan ID duplikat ditolak; ubah/hapus ID tak ditemukan diberi pesan.

## Bukti pengujian
- Build: `g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/app_stage08` → exit 0, tanpa warning.
- Selftest bawaan: `PASSED: 117`, `FAILED: 0` (termasuk sorting, searching, M1, M2, ranking, max==min, data kosong/invalid).
- Uji end-to-end menu dengan dataset 30 record: `tests/stage08_e2e_main.txt` (458 baris). Mencakup muat 30 record, hitung skor, ranking 30 VALID, cari ditemukan/tidak, tambah record INVALID (L031), ranking menampilkan alasan non-ranking, hapus L031, riwayat undo (ADD/DELETE), undo pemulihan, simpan CSV 31 record, input nonangka, pilihan di luar menu, input kosong, dan keluar.

## Catatan
- Uji end-to-end dijalankan dengan input terarah ke menu `--menu`; bukti lengkap ada di `tests/stage08_e2e_main.txt`.
- Tahap 09 akan menambahkan escaping CSV, round-trip save/load teruji, dan penjelasan Stack aplikasi vs Call Stack runtime.
