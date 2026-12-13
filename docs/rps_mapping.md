# Pemetaan Enam Materi RPS — K05

Tabel ini memetakan enam materi wajib ke **file**, **fungsi/struktur**, **bukti source**,
dan **bukti demonstrasi/pengujian**. Semuanya diimplementasikan **manual** (tanpa
`std::sort`, `std::find`, `std::list`, `std::stack`).

| # | Materi RPS | File utama | Fungsi / struktur kunci | Bukti source | Bukti uji / demo |
|---:|---|---|---|---|---|
| 1 | **Sorting manual** (Selection Sort) | `src/sorter.cpp`, `src/sorter.h` | `selectionSortByScoreDesc()`, `isBetter()` | Loop bersarang memilih indeks terbaik lalu menukar seluruh `Candidate`; tie-break `S desc → M1 desc → ID asc` | Selftest sort (empty/single/reverse/tie) PASS; `--ranking` mengurutkan 30 VALID; ranking web `buildRanking()` + parity |
| 2 | **Searching manual** (Linear Search) | `src/search.cpp`, `src/search.h` | `linearSearchById()`, `linearSearchByNama()` | Traversal `head → next` membandingkan field; tanpa `std::find` | `--search-id L005` FOUND; `--search-nama "Lahan Echo"` FOUND; `L999` NOT FOUND (exit 2); menu 8; tab Cari di web |
| 3 | **Pointer** | `src/model.h`, `src/linked_list.cpp`, `src/stack.cpp` | `Node* next`, `StackNode* next`, `Node* head_`, `StackNode* top_` | Alokasi `new Node/StackNode`, traversal via pointer, mutasi `next`/`head_`/`top_`, pembebasan `delete` | Selftest linked list & stack (insert/delete head-mid-tail, clear); undo memutar pointer stack |
| 4 | **Linked List manual** (singly) | `src/linked_list.cpp`, `src/linked_list.h` | `insertBack/insertFront/findById/updateById/deleteById/clear/count/display` | Implementasi simpul manual (`Node`), bukan `std::list`; `head_` + `count_` | Selftest 54/0 (empty/single/multi/duplikat/delete head-mid-tail/clear); loader mengisi 30 record |
| 5 | **Stack LIFO manual** | `src/stack.cpp`, `src/stack.h` | `UndoStack::push/pop/peek/isEmpty/size/clear/top` | Stack berbasis simpul dinamis `StackNode* top_` (bukan `std::stack`); operasi LIFO untuk riwayat ADD/UPDATE/DELETE | Selftest stack LIFO PASS; menu 9 (riwayat) & 10 (undo delete/update/add) e2e PASS |
| 6 | **Call Stack** (pemanggilan bertingkat) | `src/main.cpp`, `src/scoring.cpp` | `main → showRanking → buildRanking → calculateScores → M1/M2::skorBenefit/hitungM1/hitungM2` | Rantai pemanggilan fungsi nyata saat skor/ranking; `--ranking` mencetak jejak konseptual call stack | Output `--ranking` menampilkan `=== CALL STACK (konseptual) ===`; `docs/algorithm_notes.md` §4 |

## Catatan bukti tambahan

- **Build bersih:** `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp` → exit 0, tanpa warning
  (`tests/stage12_log.txt`).
- **Selftest:** `--selftest` → PASS 145 / FAIL 0.
- **Tidak ada algoritma pengganti std:** tidak ditemukan pemakaian `std::sort`, `std::find`,
  `std::list`, atau `std::stack` pada implementasi algoritma inti (hanya `std::vector` sebagai
  buffer ranking dan `std::string`).
- **Bukti mentah:** `tests/stage04_log.txt` (pointer/linked list), `tests/stage05_log.txt`
  (sort/search/call stack), `tests/stage09_log.txt` (stack LIFO/file), `tests/stage12_log.txt`
  (final), `docs/algorithm_notes.md`, `docs/design.md`.
