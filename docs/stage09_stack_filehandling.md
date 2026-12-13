# Tahap 09 — Stack Manual, Riwayat Undo, dan File Handling CSV

Status: **DONE**

## 1. Stack LIFO manual
Implementasi: `src/stack.h/.cpp` (`StackNode`, `UndoStack`).

- Struktur node dinamis dengan pointer `next` (pointer + linked structure manual, bukan `std::stack`).
- Operasi: `push`, `pop`, `peek`, `isEmpty`, `size`, `top`, `clear`.
- Sifat LIFO: `push` menaruh node baru di `top_`; `pop`/`peek` selalu mengambil `top_`.
- Kapasitas: tidak fixed (node dinamis), sehingga pemeriksaan overflow kapasitas tetap tidak berlaku. Jika alokasi memori gagal, `new` melempar `std::bad_alloc` (tidak ditangani khusus pada simulasi ini).

## 2. Riwayat aksi dan undo
`Action` menyimpan `type` (`ADD`, `UPDATE`, `DELETE_REC`) serta snapshot `before`/`after`.

| Aksi menu | Isi stack | Efek undo |
|---|---|---|
| Tambah record | `ADD` + `after` | Hapus kembali record yang ditambahkan |
| Ubah record | `UPDATE` + `before` + `after` | Kembalikan snapshot `before` |
| Hapus record | `DELETE_REC` + `before` | Sisipkan kembali snapshot `before` |

Menu 9 menampilkan riwayat dari top (aksi terakhir lebih dulu). Menu 10 melakukan `pop` lalu membalik aksi terakhir. Muat CSV baru mengosongkan stack agar riwayat tidak menunjuk data lama.

## 3. Save/load CSV dan escaping
- Writer: `src/csv_writer.h/.cpp` (`saveListToCsv`, `escapeCsvField`).
- Reader: `src/csv_loader.h/.cpp` (`loadCsvToList`) dengan parser field berkutip.
- Format: 17 kolom tetap, header sama dengan dataset: `id,nama,...,status,data_origin,seed`.
- Escaping: field yang mengandung koma, kutip ganda, newline/CR, atau spasi di awal/akhir dibungkus tanda kutip; kutip ganda di dalam field digandakan (`"` → `""`). Field tanpa karakter khusus ditulis apa adanya.
- Pembacaan: mendukung field berkutip, kutip ganda berpasangan, dan `trim` hanya untuk field tidak berkutip. Kutip tidak tertutup dilaporkan sebagai error.
- Presisi: angka ditulis dengan `std::to_chars` (representasi terpendek yang round-trip). Presisi internal tidak dibulatkan ke 2 desimal; 2 desimal hanya untuk tampilan. Contoh: `24.10` ditulis `24.1` (nilai sama), `14438.1315` tetap round-trip.

## 4. Load transaksional
1. Seluruh baris divalidasi dan dikumpulkan ke `std::vector<Candidate>` sementara.
2. Commit ke linked list hanya dilakukan bila seluruh baris valid.
3. Jika commit gagal (mis. ID sudah ada di list tujuan), hanya ID yang baru berhasil disisipkan yang di-rollback; data lama tidak ikut terhapus.
4. Menu muat membaca ke linked list sementara; data aktif (`ctx.list`) baru diganti setelah load sukses, lalu undo stack dibersihkan.

## 5. Penanganan error
| Kondisi | Perilaku |
|---|---|
| File tidak ditemukan / gagal dibuka | `ok=false`, pesan `gagal membuka file` |
| File kosong (tanpa header) | `ok=false`, pesan `file kosong / header tidak ditemukan` |
| Header tidak valid | `ok=false` + nomor baris |
| Jumlah kolom ≠ 17 | `ok=false` + nomor baris (`jumlah kolom tidak 17`) |
| Format numerik salah / non-finite | `ok=false` + nomor baris |
| Kutip CSV tidak tertutup | `ok=false` + nomor baris |
| Status tidak dikenal | `ok=false` + nomor baris |
| `data_origin` bukan `SYNTHETIC` | `ok=false` + nomor baris |
| Nilai di luar rentang tetapi status `VALID` | `ok=false` + nomor baris |
| ID duplikat dalam file | `ok=false`, pesan `ID duplikat`; tidak ada partial insert |
| Error baca | `ok=false`, pesan `error baca file` |
| Error tulis (buka/flush/tutup) | `SaveResult.ok=false` + pesan error |

## 6. Bukti pengujian
Log lengkap: `tests/stage09_log.txt`.

- Build: `g++ -std=c++17 -Wall -Wextra -pedantic src/*.cpp -o /tmp/app_stage09` → `COMPILE_EXIT:0`, tanpa warning.
- Selftest: `PASSED: 145`, `FAILED: 0`, `SELFTEST_EXIT:0`.
  - Stack: push/pop/peek LIFO, size, clear, pop/peek pada stack kosong.
  - Round-trip: dataset 30 record disimpan lalu dimuat; jumlah sama dan seluruh field inti (id, nama, periode, 11 numerik, status) identik dengan presisi penuh.
  - Escaping: nama berisi koma/kutip/spasi tepi dan periode berisi koma tetap utuh setelah round-trip.
  - Error: file kosong, file tidak ditemukan, kolom kurang (baris 2, tanpa partial insert), ID duplikat (tanpa partial insert), load gagal tidak mengubah data lama, dan error tulis ke path direktori.
- Menu end-to-end: simpan 30 record ke `/tmp/k05_menu_saved.csv` (31 baris = header + 30), muat kembali → `Berhasil muat 30 record`, riwayat undo kosong setelah muat, keluar normal. `MENU_EXIT:0`.

## 7. Stack aplikasi vs Call Stack runtime
| Aspek | Stack aplikasi (`UndoStack`) | Call Stack runtime |
|---|---|---|
| Dikelola oleh | Kode aplikasi (pointer `top_`, node heap) | Runtime/CPU per thread |
| Isi | Data `Action` (riwayat CRUD) | Frame fungsi: return address, parameter, variabel lokal |
| Operasi | `push`/`pop`/`peek` eksplisit dari program | `call`/`ret` implisit saat fungsi dipanggil/kembali |
| Sifat urutan | LIFO data | LIFO frame pemanggilan |
| Masa hidup | Sampai di-`pop`/`clear`/program selesai | Selama fungsi aktif; frame hilang saat fungsi return |
| Overflow | Tidak berlaku (node dinamis) | Bisa terjadi bila pemanggilan terlalu dalam (stack overflow) |
| Contoh di proyek | Menu 9/10: riwayat tambah/ubah/hapus | `main() → mainMenu() → actionRanking() → showRanking() → buildRanking() → calculateScores() → M1::skorBenefit()` |

Keduanya LIFO, tetapi berbeda peran: `UndoStack` adalah struktur data persisten milik aplikasi, sedangkan Call Stack adalah mekanisme runtime yang mengatur eksekusi fungsi bertingkat. Kedalaman pemanggilan pada ranking adalah bukti Call Stack nyata; urutan undo adalah bukti Stack aplikasi.

## 8. Catatan / batasan
- `statusReason` tidak termasuk 17 kolom CSV. Setelah reload, record `INVALID` tetap berstatus `INVALID` (tidak masuk ranking), tetapi teks alasannya kosong sampai divalidasi ulang.
- Tidak ada penggunaan `std::stack`, `std::sort`, `std::find`, atau `std::list`.
