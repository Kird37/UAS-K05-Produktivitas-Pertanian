# Catatan Algoritma — Tahap 05 (K05)

## 1. Cakupan
- Selection Sort manual: urutkan record VALID berdasarkan skor akhir (descending).
- Linear Search manual: cari berdasarkan `id` dan atribut domain `nama`.
- Call stack runtime nyata: `main() -> showRanking() -> buildRanking() -> calculateScores() -> skorBenefit()`.
- Tidak menggunakan `std::sort`, `std::find`, `std::list`, `std::stack`.

## 2. Selection Sort (manual)
**Lokasi:** `src/sorter.h`, `src/sorter.cpp` (`selectionSortByScoreDesc`, `isBetter`)

**Kriteria/tie-break (sesuai tahap 05):**
1. `skorAkhir` menurun
2. jika sama: `skorM1` menurun
3. jika masih sama: `id` menaik

**Pseudocode:**
```text
procedure selectionSortByScoreDesc(arr):
  n = length(arr)
  for i from 0 to n-2:
    bestIdx = i
    for j from i+1 to n-1:
      if isBetter(arr[j], arr[bestIdx]):
        bestIdx = j
    if bestIdx != i:
      temp = arr[i]          // swap seluruh record Candidate
      arr[i] = arr[bestIdx]
      arr[bestIdx] = temp
```

**Trace singkat (contoh tie-break):**
Input: `[B02(S=80,M1=70,id=B02), A01(S=80,M1=70,id=A01), C03(S=80,M1=90,id=C03), D04(S=90,M1=10,id=D04)]`
- i=0: best=D04 (S tertinggi) -> swap index0<->D04 => `[D04, A01, C03, B02]`
- i=1: best=C03 (S sama 80, M1 90 tertinggi) => `[D04, C03, A01, B02]`
- i=2: best=A01 (S/M1 sama, ID asc A01<B02) => `[D04, C03, A01, B02]`
Output: urutan final sesuai tie-break.

**Kompleksitas:** waktu O(n^2) (dua loop bersarang), ruang tambahan O(1). Swap menukar seluruh struct `Candidate`.

## 3. Linear Search (manual)
**Lokasi:** `src/search.h`, `src/search.cpp`

### By ID
```text
function linearSearchById(head, key):
  cur = head
  while cur != nullptr:
    if cur.data.id == key: return cur
    cur = cur.next
  return nullptr
```

### By Nama (atribut domain)
```text
function linearSearchByNama(head, key):
  keyLower = toLower(key)
  cur = head
  while cur != nullptr:
    if toLower(cur.data.nama) == keyLower: return cur
    cur = cur.next
  return nullptr
```

**Kompleksitas:** waktu O(n) worst-case (target di akhir/tidak ada), O(1) best-case saat di awal; ruang O(1).

## 4. Call Stack (runtime, nyata)
**Lokasi:** `src/main.cpp` (`--ranking` memanggil `showRanking`), `src/scoring.cpp`.

Rantai pemanggilan nyata:
`main()` -> `showRanking(list)` -> `buildRanking(list)` -> `calculateScores(list, mm)` -> `skorBenefit(x,min,max)`

**Ilustrasi masuk/keluar (konseptual, runtime stack):**
```text
masuk main
  masuk showRanking
    masuk buildRanking
      masuk collectMinMax
      keluar collectMinMax
      masuk calculateScores
        masuk skorBenefit (per indikator/per record)
        keluar skorBenefit
        ... (berulang)
      keluar calculateScores
      masuk selectionSortByScoreDesc
      keluar selectionSortByScoreDesc
    keluar buildRanking
    (cetak tabel ranking)
  keluar showRanking
keluar main
```
Ini adalah call stack fungsi program (runtime), bukan struktur data stack buatan.

## 5. Integrasi skor minimal (pendukung tahap 05)
**Lokasi:** `src/scoring.h/.cpp`
- Min-max dihitung dari record `VALID` saja.
- `skorBenefit`: `100*(x-min)/(max-min)`, jika `max==min` -> 50.
- `M1 = 0.50*hasil + 0.30*kualitas + 0.20*frekuensi` (bobot sesuai spek K05).
- `M2 = 0.35*air + 0.35*pupuk + 0.30*tenaga`.
- `S = 0.50*M1 + 0.50*M2`.
- Record `DATA_INCOMPLETE/INVALID` tidak dihitung dan tidak masuk ranking.

## 6. Bukti uji (aktual)
Log: `tests/stage05_log.txt`
- Compile: PASS (`g++ -std=c++17 -Wall -Wextra -pedantic -I./src src/main.cpp src/linked_list.cpp src/csv_loader.cpp src/sorter.cpp src/search.cpp src/scoring.cpp -o /tmp/k05_app`).
- Selftest: PASS (75 passed, 0 failed). Mencakup:
  - sort kosong, 1 elemen, urutan terbalik (seluruh record tertukar), tie-break (S desc, M1 desc, ID asc).
  - search ID ditemukan/tidak ditemukan/list kosong.
  - search nama (case-insensitive) ditemukan/tidak ditemukan.
  - ranking hanya VALID; INVALID/DATA_INCOMPLETE tidak diskor.
  - edge case `max==min` -> skor 50.
- CLI bukti:
  - `--search-id ... L010` -> FOUND (Lahan Juliet, VALID)
  - `--search-id ... L999` -> NOT FOUND (exit 2)
  - `--search-nama ... "Lahan Sierra"` -> FOUND (L019)
  - `--ranking data/dataset_synthetic.csv` menampilkan ranking 30 record VALID (S desc, tampil 2 desimal).
