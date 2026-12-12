# PROJECT_SPEC.md — K05 Pengelolaan Produktivitas Pertanian

## 1. Identitas
- Kelompok: **K05**
- Studi kasus: **Pengelolaan Produktivitas Pertanian**
- Implementasi utama: **C++17 (console, g++)**, standard library saja.
- Sumber spesifikasi: `00_README.md`, `01_analisis_spesifikasi.md` (workspace). Tidak ditemukan workbook/data dictionary terpisah di repository; definisi indikator/bobot/formula disalin apa adanya dari spesifikasi K05 pada prompt 01.
- Status dokumen: tahap 01 (analisis & spesifikasi). Belum ada coding fitur.

## 2. Masalah
Pengelolaan produktivitas pertanian memerlukan cara sederhana untuk membandingkan kinerja lahan/unit tanam berdasarkan hasil panen dan pemanfaatan sumber daya. Data yang digunakan harus aman untuk latihan akademik, sehingga diperlukan dataset sintetis yang terstruktur dan dapat diproses secara reproducible.

## 3. Tujuan
1. Menyediakan aplikasi console C++17 yang mengelola tepat 30 record data pertanian sintetis.
2. Menghitung skor M1 (Produktivitas), M2 (Sumber Daya), dan skor akhir `S = 0.50*M1 + 0.50*M2` untuk record VALID.
3. Mendemonstrasikan enam materi algoritma/struktur data secara bermakna (sorting, searching, pointer, linked list, stack LIFO, call stack).
4. Menyediakan bukti pengujian, dokumentasi, dan demo web statis yang parity dengan logika C++.

## 4. Aktor
| Aktor | Peran |
|---|---|
| Mahasiswa/pengguna program | Menjalankan menu, memuat/menambah/mengubah/menghapus data, mencari, mengurutkan, melihat ranking, menjalankan uji. |
| Dosen/penilai | Memeriksa source C++17, bukti algoritma, dokumentasi, dan demo web. |

## 5. Ruang lingkup
**Termasuk (in-scope):**
- Dataset sintetis tepat 30 record (seed default 42, reproducible).
- CRUD in-memory berbasis linked list manual.
- Validasi status `VALID` / `DATA_INCOMPLETE` / `INVALID`.
- Perhitungan skor indikator (min-maks), agregasi M1/M2, skor akhir S, kategori (rubrik eksplisit nanti).
- Ranking record VALID (sorting manual), pencarian (searching manual), undo aksi tertentu via stack LIFO manual, simpan/muat file teks.
- Menu console, laporan ringkas, bukti pengujian.

**Tidak termasuk (non-fitur):**
- Data nyata mahasiswa/warga/pasien/pelanggan/petani nyata.
- Database server, cloud berbayar, API eksternal, dependency non-standard.
- Rekomendasi dosis pupuk/irigasi/budidaya nyata; diagnosis/keputusan klinis/agronomi nyata.
- Penggunaan `std::sort`, `std::find`, `std::list`, `std::stack` sebagai pengganti implementasi manual.
- GUI desktop/mobile; backend server untuk demo web.

## 6. Kebutuhan fungsional
- F1. Memuat/generate 30 data sintetis reproducible (seed 42).
- F2. Menampilkan daftar record beserta status validasi.
- F3. Menambah record baru (validasi input).
- F4. Mengubah record berdasarkan ID.
- F5. Menghapus record berdasarkan ID.
- F6. Mencari record berdasarkan ID/nama (linear search manual).
- F7. Menghitung skor M1, M2, S untuk record VALID.
- F8. Mengurutkan/ranking record VALID (selection sort manual, descending S).
- F9. Membatalkan aksi terakhir tertentu (stack LIFO manual).
- F10. Menyimpan/memuat data ke/dari file teks.
- F11. Menampilkan ringkasan/ranking dan pesan error yang jelas.

## 7. Kebutuhan nonfungsional
- Dapat dikompilasi dengan `g++ -std=c++17` di Codespaces.
- Deterministik untuk seed/algoritma yang sama.
- Modular (header/source terpisah), nama jelas, validasi input.
- Tidak menyimpan secret/kredensial.
- Presisi internal disimpan; tampilan skor 2 desimal.
- Semua klaim build/test berdasarkan bukti aktual.

## 8. Input — Proses — Output
| Input | Proses | Output |
|---|---|---|
| Perintah menu user | Routing menu (call stack) | Tampilan hasil/ pesan |
| Data sintetis (30 record) / input record | Validasi status, simpan di linked list manual | Daftar record + status |
| Record VALID | Normalisasi min-maks per indikator, agregasi M1/M2/S | Skor indikator, M1, M2, S (2 desimal) |
| Kumpulan record VALID + skor | Selection sort manual desc S | Tabel ranking |
| Kunci pencarian (ID/nama) | Linear search manual | Record ditemukan / tidak ditemukan |
| Aksi CRUD tertentu | Push snapshot/aksi ke stack LIFO manual | Kemampuan undo |
| Path/file teks | Simpan/muat format terdefinisi | File data / data termuat |

## 9. Status data & aturan validasi
| Status | Definisi | Perlakuan |
|---|---|---|
| `VALID` | Semua field wajib ada, dalam rentang/satuan konsisten, dapat dihitung. | Boleh dihitung, diranking, disimpan sebagai data valid. |
| `DATA_INCOMPLETE` | Ada field wajib kosong/tidak diketahui. | **Bukan skor 0**. Tidak dihitung, tidak masuk ranking. Ditampilkan sebagai incomplete. |
| `INVALID` | Nilai di luar rentang/domain/satuan tidak konsisten. | Tidak dihitung, tidak masuk ranking. Ditampilkan dengan alasan. |

Aturan tambahan:
- Record `DATA_INCOMPLETE`/`INVALID` tidak masuk ranking akhir.
- Normalisasi min-maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama.
- Jangan membulatkan skor indikator sebelum agregasi; tampilkan 2 desimal.

## 10. Spesifikasi kasus K05 (disalin apa adanya)
**Modul:** M1-Produktivitas dan M2-Sumber Daya  
**Formula skor akhir:** `S = 0.50M1 + 0.50M2`

| Modul | Indikator | Bobot | Satuan | Arah | Rubrik/metode |
|---|---|---:|---|---|---|
| M1 | Hasil panen per hektare | 50% | kg/ha/periode | BENEFIT | Hasil per hektare lebih tinggi mendapat skor lebih tinggi; periode dan luas harus konsisten |
| M1 | Kualitas hasil panen | 30% | skor 0–100 | BENEFIT | Indeks kualitas sintetis; bukan sertifikasi mutu |
| M1 | Frekuensi panen | 20% | kali/periode | BENEFIT | Frekuensi lebih tinggi dalam periode seragam |
| M2 | Efisiensi air | 35% | kg hasil/m³ | BENEFIT | Hasil panen dibagi volume air |
| M2 | Efisiensi pupuk | 35% | kg hasil/kg pupuk | BENEFIT | Hasil panen dibagi massa pupuk |
| M2 | Efisiensi tenaga kerja | 30% | kg hasil/jam-orang | BENEFIT | Hasil panen dibagi total jam-orang |

**Catatan domain khusus:** Seluruh angka agronomi adalah skenario fiktif untuk latihan algoritma, bukan rekomendasi dosis pupuk, irigasi, atau keputusan budidaya.

**Agregasi:** untuk setiap modul, `M = Σ((bobot indikator/100) × skor indikator 0–100)`. Jumlah bobot indikator per modul harus tepat 100%. Formula akhir kelompok diterapkan setelah modul valid.

## 11. Aturan konversi skor numerik
- BENEFIT: `score = 100 * (x - min) / (max - min)`.
- COST: `score = 100 * (max - x) / (max - min)`.
- URGENCY: perlakukan seperti BENEFIT untuk tingkat urgensi (nilai lebih besar = prioritas lebih tinggi).
- Jika `max == min`, tetapkan skor 50 untuk seluruh record indikator tersebut dan jelaskan.
- Ordinal urgency level 0–4: 0, 25, 50, 75, 100. Ordinal cost level 0–4: 100, 75, 50, 25, 0.
- Normalisasi min–maks dilakukan di antara 30 record dalam satu dataset dan satu skenario yang sama. Jangan bandingkan skor lintas kelompok seolah-olah skala mentahnya identik.
- Kategori gunakan rubrik eksplisit per kelompok. Kategori yang belum didefinisikan harus dilaporkan sebagai asumsi yang disetujui sebelum simulasi, bukan diberi angka diam-diam.

## 12. Pemetaan 6 materi RPS ke fungsi aplikasi
| Materi RPS | Wujud di aplikasi K05 | Lokasi fungsi (rencana) | Bukti yang akan ditunjukkan |
|---|---|---|---|
| Sorting manual (Selection Sort) | Urutkan record VALID berdasarkan skor akhir `S` desc untuk ranking | `sorter.cpp::selectionSortByScoreDesc` | Tabel sebelum/sesudah; test vector ranking |
| Searching manual (Linear Search) | Cari record berdasarkan ID (dan/atau nama) | `search.cpp::linearSearchById` | Kasus ditemukan/tidak ditemukan |
| Pointer | Node linked list memakai pointer `next`; akses/update data via pointer/referensi; swap pointer/data saat sort | `linked_list.*`, `sorter.*` | Source code + demo CRUD/sort |
| Linked List manual | Penyimpanan utama 30 record sebagai singly linked list manual | `linked_list.*` (Node, insert, delete, traverse) | Traversal, CRUD, tidak pakai `std::list` |
| Stack LIFO manual | Undo aksi CRUD (push state/aksi, pop saat undo) | `stack.*::push/pop` | Demo undo mengembalikan state sebelumnya |
| Call Stack (fungsi bertingkat) | `main -> menu -> hitungRanking -> hitungSkorRecord -> normalisasiBenefit` (bertingkat) | `main.cpp`, `menu.cpp`, `scoring.cpp` | Stack trace/log pemanggilan saat pengujian/debug |

## 13. Risiko
| Risiko | Dampak | Mitigasi |
|---|---|---|
| Big Pickle limit/tidak tersedia | Pekerjaan AI berhenti | FULL STOP, simpan progres, catat di PROGRESS.md |
| Kuota Codespaces habis | Tidak bisa build/test online | FULL STOP, jangan upgrade berbayar |
| Data dictionary eksternal tidak ada di repo | Ambiguitas definisi | Gunakan spesifikasi K05 dari prompt 01; catat asumsi; minta konfirmasi bila perlu |
| Kesalahan normalisasi (bagi nol, rounding awal) | Skor salah | Tangani `max==min`; simpan presisi internal; tampilkan 2 desimal |
| Record incomplete/invalid masuk ranking | Hasil tidak valid | Filter status sebelum hitung/ranking |
| Kebocoran secret saat publikasi | Risiko keamanan | Cek sebelum commit/push; jangan publikasi tanpa izin |

## 14. Batasan
- C++17 + g++ + standard library saja.
- Tepat 30 record sintetis fiktif; seed default 42.
- Semua angka agronomi fiktif (latihan algoritma).
- Tanpa rekomendasi dosis pupuk/irigasi/keputusan budidaya nyata.
- Tanpa klaim build/test sukses tanpa bukti.
- Full online & full gratis.

## 15. Acceptance criteria (tahap 01)
- [x] `PROJECT_SPEC.md` ada dan memuat masalah, tujuan, aktor, ruang lingkup, fitur/non-fitur, kebutuhan fungsional/nonfungsional, IPO, status data, risiko, batasan, acceptance criteria.
- [x] Definisi indikator/satuan/bobot/arah/formula/catatan K05 disalin tanpa mengubah bobot.
- [x] Tabel pemetaan 6 materi RPS ke fungsi aplikasi nyata ada.
- [x] Status `VALID`, `DATA_INCOMPLETE`, `INVALID` didefinisikan; hanya VALID dihitung/diranking.
- [x] `AGENTS.md` berisi aturan kerja OpenCode.
- [x] `PROGRESS.md` berisi 12 tahap.
- [x] Tidak ada coding fitur pada tahap ini.
- [x] Sumber yang dibaca dicatat; ketidakhadiran data dictionary dicatat jujur.

## 16. Asumsi yang perlu dikonfirmasi sebelum simulasi/kategori
- Rubrik kategori skor akhir (mis. Baik/Cukup/Kurang) belum didefinisikan eksplisit di spesifikasi K05; akan diusulkan dan harus disetujui sebelum simulasi/rilis (tidak diberi angka diam-diam).
- Field identitas record akan berupa ID sintetis (mis. `L001`) dan nama lahan/unit fiktif; tidak ada identitas nyata.
- Periode diasumsikan seragam untuk seluruh 30 record (satu skenario). Detail periode akan ditetapkan saat desain data (tahap 02/03).
