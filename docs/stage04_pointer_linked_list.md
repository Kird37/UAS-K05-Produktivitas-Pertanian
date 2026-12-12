# Tahap 04 — Pointer, Linked List Manual, CRUD (K05)

## 1. Struktur data
- `Candidate` (`src/model.h`): menyimpan field K05 (id, nama, periode, area, indikator M1/M2 mentah, efisiensi, status, skor).
- `Node` (`src/model.h`): `Candidate data; Node* next;` (singly linked list manual).
- `LinkedList` (`src/linked_list.h/.cpp`): menyimpan `Node* head_` dan `count_`.

## 2. Pointer & alamat (konseptual)
- `head_` adalah pointer ke node pertama; `head_ == nullptr` berarti list kosong.
- Setiap node menyimpan `next` (pointer) ke node berikutnya; node terakhir memiliki `next == nullptr`.
- Insert membuat node baru di heap (`new Node(...)`), lalu menghubungkan pointer:
  - insert depan: `node->next = head_; head_ = node;`
  - insert belakang: traversal sampai `cur->next == nullptr`, lalu `cur->next = node;`
- Delete: cari node target sambil menyimpan `prev`; sambungkan `prev->next = cur->next` (atau pindah `head_` bila hapus head), lalu `delete cur`.
- Keamanan pointer: cek `nullptr` sebelum dereference; setelah delete pointer tidak dipakai lagi; `clear()` menghapus semua node dan set `head_=nullptr, count_=0` (mencegah dangling pointer/double free/leak). Copy constructor/assignment di-disable untuk menghindari shallow copy.

## 3. Traversal
- Pola: `Node* cur = head_; while (cur != nullptr) { ...; cur = cur->next; }`
- Digunakan pada `findById`, `insertBack` (cari tail/cek duplikat), `display`, `count` (dipelihara inkremental), `clear`.

## 4. CRUD & operasi
- Create: `insertBack` / `insertFront` (tolak ID duplikat).
- Read: `findById` (linear traversal), `display()` (traverse + tampilkan).
- Update: `updateById` (cari node, tolak jika ID baru bentrok).
- Delete: `deleteById` (menangani head/tengah/tail).
- Util: `count()`, `isEmpty()`, `clear()`, destructor memanggil `clear()`.

## 5. Load CSV
- `loadCsvToList` (`src/csv_loader.cpp`): baca header, parse 17 kolom, validasi tipe/rentang/status/data_origin, cek duplikat ID.
- Jika ada baris gagal parse/validasi: kembalikan `ok=false`, isi `errorRow` (nomor baris file) dan pesan; **tidak commit/insert parsial** (parse ke buffer dulu, commit setelah semua baris valid).
- Dataset utama: `data/dataset_synthetic.csv` (30 record, SYNTHETIC, seed 42).

## 6. Kompleksitas
| Operasi | Waktu | Ruang tambahan |
|---|---:|---:|
| insertFront | O(n) karena cek duplikat (O(1) untuk link saja) | O(1) |
| insertBack | O(n) | O(1) |
| findById / update / deleteById | O(n) | O(1) |
| traverse/display | O(n) | O(1) |
| count() | O(1) (field disimpan) | O(1) |
| clear/destructor | O(n) | O(1) |

## 7. Bukti uji (aktual)
- Compile: `g++ -std=c++17 -Wall -Wextra -pedantic -I./src src/main.cpp src/linked_list.cpp src/csv_loader.cpp -o /tmp/k05_app` → **PASS**.
- Selftest: `/tmp/k05_app --selftest` → **PASS** (54 passed, 0 failed). Mencakup: list kosong, 1 node, banyak node, ID duplikat, ID tidak ditemukan, delete head/tengah/tail/delete-all, clear, load CSV 30 record, file hilang, CSV malformed (lapor line 3, no partial insert), update ID duplikat ditolak.
- Load dataset: `/tmp/k05_app --load data/dataset_synthetic.csv` → **PASS** (30/30 loaded, count 30, preview L001-L005 VALID).
- Log: `tests/stage04_log.txt`.
