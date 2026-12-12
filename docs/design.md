# Desain — K05 Pengelolaan Produktivitas Pertanian

## 1. Acuan
- Sumber: `PROJECT_SPEC.md`, `00_README.md`, `01_analisis_spesifikasi.md`.
- Tahap: 02 (desain). Belum ada source code aplikasi.
- Semua angka agronomi fiktif (latihan algoritma), bukan rekomendasi budidaya.

## 2. IPO keseluruhan
| Komponen | Isi |
|---|---|
| Input | Pilihan menu; data 30 record sintetis (seed 42) atau input manual; kunci cari (ID/nama); ID target ubah/hapus; path file teks. |
| Proses | Validasi record (`VALID`/`DATA_INCOMPLETE`/`INVALID`); simpan di singly linked list manual; hitung skor indikator (min-maks BENEFIT), agregasi M1/M2, skor akhir `S`; selection sort manual desc `S` untuk ranking (hanya VALID); linear search manual; push/pop stack LIFO untuk undo; simpan/muat file. |
| Output | Daftar record + status; detail skor (2 desimal); ranking VALID; hasil cari; pesan sukses/gagal; file teks data. |

## 3. IPO per modul

### M1 — Produktivitas (bobot 50% skor akhir)
| Indikator | Bobot M1 | Satuan | Arah | Input | Proses | Output |
|---|---:|---|---|---|---|---|
| Hasil panen per hektare | 50% | kg/ha/periode | BENEFIT | hasil_panen_kg_per_ha | `score = 100*(x-min)/(max-min)`; jika max==min -> 50 | skor indikator 0-100 (internal presisi penuh) |
| Kualitas hasil panen | 30% | skor 0-100 | BENEFIT | kualitas_0_100 | normalisasi BENEFIT terhadap min-maks dataset VALID | skor indikator 0-100 |
| Frekuensi panen | 20% | kali/periode | BENEFIT | frekuensi_panen | normalisasi BENEFIT; max==min -> 50 | skor indikator 0-100 |

Agregasi M1: `M1 = 0.50*skor_hasil + 0.30*skor_kualitas + 0.20*skor_frekuensi`.

### M2 — Sumber Daya (bobot 50% skor akhir)
| Indikator | Bobot M2 | Satuan | Arah | Input | Proses | Output |
|---|---:|---|---|---|---|---|
| Efisiensi air | 35% | kg hasil/m³ | BENEFIT | efisiensi_air (hasil/air) | normalisasi BENEFIT | skor indikator 0-100 |
| Efisiensi pupuk | 35% | kg hasil/kg pupuk | BENEFIT | efisiensi_pupuk | normalisasi BENEFIT | skor indikator 0-100 |
| Efisiensi tenaga kerja | 30% | kg hasil/jam-orang | BENEFIT | efisiensi_tenaga_kerja | normalisasi BENEFIT | skor indikator 0-100 |

Agregasi M2: `M2 = 0.35*skor_air + 0.35*skor_pupuk + 0.30*skor_tenaga`.

### Skor akhir
- `S = 0.50*M1 + 0.50*M2` (hanya untuk record `VALID`).
- Tampilkan M1/M2/S dengan 2 desimal; simpan presisi internal (double) untuk perhitungan/sort.

## 4. Struktur data (rencana C++17)

### 4.1 Enum & record
```
enum RecordStatus { VALID, DATA_INCOMPLETE, INVALID };

struct Candidate {
    string id;                 // ID sintetis, mis. "L001" (unik)
    string nama;               // nama lahan/unit fiktif
    string periode;            // seragam, mis. "2026-P1" (skenario)

    // Indikator mentah (M1)
    double hasil_panen_kg_per_ha;   // BENEFIT, > 0
    double kualitas_0_100;          // BENEFIT, 0..100
    int    frekuensi_panen;         // BENEFIT, >= 0 (integer count)

    // Indikator mentah (M2)
    double efisiensi_air;           // BENEFIT, > 0
    double efisiensi_pupuk;         // BENEFIT, > 0
    double efisiensi_tenaga_kerja;  // BENEFIT, > 0

    // Status & hasil hitung
    RecordStatus status;
    string statusReason;       // alasan DATA_INCOMPLETE/INVALID
    double skorM1;
    double skorM2;
    double skorAkhir;          // S
    bool skorTerhitung;        // true jika VALID dan sudah dihitung
};
```

### 4.2 Node linked list manual (pointer)
```
struct Node {
    Candidate data;
    Node* next;        // pointer ke node berikutnya (materi Pointer)
};
```
- Penyimpanan utama: singly linked list dengan `Node* head` (dan opsional `tail/count`).
- Operasi: insert tail/head, delete by ID, find by ID, traverse, clear.
- Semua traversal O(n) dengan pointer `cur = cur->next`.

### 4.3 Stack LIFO manual (undo)
```
enum ActionType { ACT_ADD, ACT_UPDATE, ACT_DELETE };

struct Action {
    ActionType type;
    Candidate before;  // snapshot sebelum aksi (untuk UPDATE/DELETE)
    Candidate after;   // snapshot sesudah aksi (untuk ADD/UPDATE)
};

struct StackNode {
    Action data;
    StackNode* next;   // pointer
};

struct UndoStack {
    StackNode* top;    // pointer ke puncak
};
```
- `push`: buat `StackNode` baru, `newNode->next = top; top = newNode;` (O(1)).
- `pop`: ambil `top->data`, `tmp = top; top = top->next; delete tmp;` (O(1)).
- `isEmpty`: `top == nullptr` (O(1)).
- Undo: pop aksi terakhir lalu balikkan efeknya (ADD -> hapus; DELETE -> insert kembali; UPDATE -> restore before).

### 4.4 Konteks normalisasi
```
struct MinMax {
    double minVal;
    double maxVal;
    bool valid; // ada minimal 1 nilai VALID
};
```
Min-maks dihitung dari record `VALID` saja (per indikator, satu dataset/skenario).

## 5. Menu aplikasi (rencana)
1. Muat/generate dataset sintetis (30 record, seed 42)
2. Tampilkan semua record (dengan status)
3. Tambah record
4. Ubah record (berdasarkan ID)
5. Hapus record (berdasarkan ID)
6. Cari record (ID/nama, linear search)
7. Hitung skor & tampilkan ranking (VALID saja)
8. Undo aksi terakhir
9. Simpan data ke file teks
10. Muat data dari file teks
0. Keluar

Setiap aksi CRUD yang mengubah data (3/4/5) melakukan push ke stack undo sebelum/sesudah perubahan sesuai jenis aksi.

## 6. Validasi & error handling

### 6.1 Aturan validasi field
| Field | Wajib | Aturan VALID | Jika kosong/tidak diketahui | Jika di luar rentang |
|---|---|---|---|---|
| id | ya | non-empty, unik | DATA_INCOMPLETE | - |
| nama | ya | non-empty | DATA_INCOMPLETE | - |
| periode | ya | non-empty, konsisten | DATA_INCOMPLETE | - |
| hasil_panen_kg_per_ha | ya | > 0 (numerik) | DATA_INCOMPLETE | INVALID (<=0 atau non-numeric) |
| kualitas_0_100 | ya | 0 <= x <= 100 | DATA_INCOMPLETE | INVALID |
| frekuensi_panen | ya | integer >= 0 | DATA_INCOMPLETE | INVALID (<0 atau non-integer) |
| efisiensi_air | ya | > 0 | DATA_INCOMPLETE | INVALID |
| efisiensi_pupuk | ya | > 0 | DATA_INCOMPLETE | INVALID |
| efisiensi_tenaga_kerja | ya | > 0 | DATA_INCOMPLETE | INVALID |

Prioritas penentuan status: jika ada field wajib kosong/tidak diketahui -> `DATA_INCOMPLETE`; jika semua terisi tapi ada nilai di luar domain -> `INVALID`; selain itu -> `VALID`. `statusReason` diisi penjelasan singkat.

### 6.2 Error handling
- Input menu non-numerik/out-of-range: tampilkan pesan, minta ulang (tidak crash).
- ID duplikat saat tambah: tolak.
- ID tidak ditemukan saat ubah/hapus/cari: pesan "tidak ditemukan".
- Undo saat stack kosong: pesan "tidak ada aksi yang bisa dibatalkan".
- File tidak bisa dibuka: pesan error jelas, state data tidak rusak.
- Dataset kosong saat hitung ranking: pesan informatif.
- Tidak ada record VALID: ranking kosong, tampilkan pesan (bukan crash).
- Pembagian nol normalisasi (`max==min`): skor 50 untuk semua record pada indikator itu, catat catatan.

## 7. Aturan ranking
- Hanya record `VALID` yang dihitung skornya dan masuk ranking.
- Urutan: `skorAkhir (S)` descending (tertinggi = peringkat 1).
- Tie-breaker (deterministik): `S` sama -> `M1` desc -> `M2` desc -> `id` asc.
- Record `DATA_INCOMPLETE`/`INVALID` ditampilkan terpisah (bukan di tabel ranking final).
- Kategori skor akhir: **belum didefinisikan eksplisit** di spesifikasi; akan diusulkan dan harus disetujui sebelum simulasi/rilis (tidak diberi angka diam-diam). Default sementara untuk tampilan internal hanya menampilkan angka S.

## 8. Pseudocode

### 8.1 Alur utama
```
FUNCTION main():
    init empty linked list, empty undo stack
    LOOP
        tampilkan menu
        pilihan = bacaInputInt()
        SWITCH pilihan
            CASE 1: generateDataset(head, 42)
            CASE 2: tampilkanSemua(head)
            CASE 3: tambahRecord(head, undoStack)
            CASE 4: ubahRecord(head, undoStack)
            CASE 5: hapusRecord(head, undoStack)
            CASE 6: cariRecord(head)
            CASE 7: hitungDanRanking(head)
            CASE 8: undo(head, undoStack)
            CASE 9: simpanFile(head)
            CASE 10: muatFile(head, undoStack)
            CASE 0: bersihkan memori; keluar
            DEFAULT: tampilkan "pilihan tidak valid"
    END LOOP
```

### 8.2 Validasi record
```
FUNCTION validasiRecord(c):
    IF any required field is empty/unknown:
        c.status = DATA_INCOMPLETE; c.statusReason = "field ... kosong"; RETURN
    IF hasil_panen_kg_per_ha <= 0 OR kualitas < 0 OR kualitas > 100
       OR frekuensi_panen < 0 OR efisiensi_air <= 0
       OR efisiensi_pupuk <= 0 OR efisiensi_tenaga_kerja <= 0:
        c.status = INVALID; c.statusReason = "nilai di luar rentang"; RETURN
    c.status = VALID; c.statusReason = ""
```

### 8.3 Normalisasi & skor (call stack bertingkat)
```
FUNCTION hitungDanRanking(head):                 // level 1
    kumpulkan min/max per indikator dari record VALID (traversal)
    FOR each node in list:
        IF node.data.status == VALID:
            hitungSkorRecord(node.data, minmax)  // level 2
    selectionSortByScoreDesc(head/list VALID)    // level 2
    tampilkan ranking

FUNCTION hitungSkorRecord(c, mm):                // level 2
    s_hasil = skorBenefit(c.hasil_panen, mm.hasil)      // level 3
    s_kualitas = skorBenefit(c.kualitas, mm.kualitas)
    s_frek = skorBenefit(c.frekuensi, mm.frek)
    c.skorM1 = 0.50*s_hasil + 0.30*s_kualitas + 0.20*s_frek
    s_air = skorBenefit(c.efisiensi_air, mm.air)
    s_pupuk = skorBenefit(c.efisiensi_pupuk, mm.pupuk)
    s_tk = skorBenefit(c.efisiensi_tenaga_kerja, mm.tk)
    c.skorM2 = 0.35*s_air + 0.35*s_pupuk + 0.30*s_tk
    c.skorAkhir = 0.50*c.skorM1 + 0.50*c.skorM2
    c.skorTerhitung = true

FUNCTION skorBenefit(x, min, max):               // level 3
    IF max == min: RETURN 50.0
    RETURN 100.0 * (x - min) / (max - min)
```

### 8.4 Selection sort manual (descending S)
```
FUNCTION selectionSortByScoreDesc(arr, n):   // arr = array pointer ke Candidate VALID
    FOR i = 0 TO n-2:
        maxIdx = i
        FOR j = i+1 TO n-1:
            IF lebihBaik(arr[j], arr[maxIdx]):  // S desc, tie-breaker
                maxIdx = j
        IF maxIdx != i: swap(arr[i], arr[maxIdx])
```
Catatan: sorting dilakukan pada array pointer ke record VALID (hasil traversal), bukan memanggil `std::sort`. Pointer dipakai untuk swap referensi.

### 8.5 Linear search manual
```
FUNCTION linearSearchById(head, key):
    cur = head
    WHILE cur != nullptr:
        IF cur.data.id == key: RETURN cur
        cur = cur.next
    RETURN nullptr
```

### 8.6 Stack undo
```
FUNCTION pushUndo(stack, action):
    node = new StackNode{action, stack.top}
    stack.top = node

FUNCTION undo(head, stack):
    IF stack.top == nullptr: print "tidak ada aksi"; RETURN
    action = pop(stack)
    IF action.type == ACT_ADD: hapusNodeById(head, action.after.id) (tanpa push)
    IF action.type == ACT_DELETE: insertNode(head, action.before) (tanpa push)
    IF action.type == ACT_UPDATE: replaceNodeData(head, action.before.id, action.before) (tanpa push)
```

### 8.7 Simpan/muat file teks
```
FUNCTION simpanFile(head, path):
    buka file output
    tulis header/metadata (seed, jumlah)
    FOR each node: tulis field terdelimitasi (CSV/TSV aman)
    tutup file

FUNCTION muatFile(headRef, path):
    buka file input; jika gagal -> pesan error
    baca & parse baris; validasi tiap record
    jika sukses penuh: clear list lama; isi list baru; reset undo stack
    jika gagal parse: batalkan muat, pertahankan data lama
```

## 9. Flowchart Mermaid

### 9.1 Alur utama
```mermaid
flowchart TD
    A([Mulai]) --> B[Init linked list kosong + undo stack kosong]
    B --> C[Tampilkan menu]
    C --> D[/Baca pilihan/]
    D --> E{Pilihan}
    E -->|1| F[Generate 30 data sintetis seed 42]
    E -->|2| G[Tampilkan semua record + status]
    E -->|3| H[Tambah record]
    E -->|4| I[Ubah record by ID]
    E -->|5| J[Hapus record by ID]
    E -->|6| K[Cari record ID/nama]
    E -->|7| L[Hitung skor & ranking]
    E -->|8| M[Undo aksi terakhir]
    E -->|9| N[Simpan ke file]
    E -->|10| O[Muat dari file]
    E -->|0| P[Bersihkan memori]
    P --> Q([Selesai])
    E -->|lainnya| R[Pesan pilihan tidak valid]
    F --> C
    G --> C
    H --> C
    I --> C
    J --> C
    K --> C
    L --> C
    M --> C
    N --> C
    O --> C
    R --> C
```

### 9.2 Input / validasi record
```mermaid
flowchart TD
    A([Mulai validasi]) --> B[/Terima field record/]
    B --> C{Ada field wajib kosong/tidak diketahui?}
    C -->|Ya| D[Set status = DATA_INCOMPLETE\nisi statusReason]
    D --> Z([Kembali])
    C -->|Tidak| E{Ada nilai di luar rentang/domain?}
    E -->|Ya| F[Set status = INVALID\nisi statusReason]
    F --> Z
    E -->|Tidak| G[Set status = VALID\nstatusReason kosong]
    G --> Z
```

### 9.3 Hitung skor (call stack)
```mermaid
flowchart TD
    A([hitungDanRanking]) --> B[Traversal list: kumpulkan min/max\nindikator dari record VALID]
    B --> C{Ada record VALID?}
    C -->|Tidak| D[Tampilkan pesan ranking kosong]
    D --> Z([Kembali])
    C -->|Ya| E[Untuk tiap node VALID:\npanggil hitungSkorRecord]
    E --> F[hitungSkorRecord:\npanggil skorBenefit per indikator]
    F --> G[Hitung M1 = 0.50*hasil + 0.30*kualitas + 0.20*frek]
    G --> H[Hitung M2 = 0.35*air + 0.35*pupuk + 0.30*tk]
    H --> I[Hitung S = 0.50*M1 + 0.50*M2]
    I --> J[Kumpulkan pointer record VALID]
    J --> K[selectionSortByScoreDesc]
    K --> L[Tampilkan tabel ranking + tampilkan 2 desimal]
    L --> Z
```

### 9.4 Sorting / ranking (Selection Sort manual)
```mermaid
flowchart TD
    A([Mulai selection sort]) --> B[i = 0]
    B --> C{i < n-1?}
    C -->|Tidak| Z([Selesai])
    C -->|Ya| D[maxIdx = i; j = i+1]
    D --> E{j < n?}
    E -->|Ya| F{arr[j] lebih baik\ndari arr[maxIdx]?}
    F -->|Ya| G[maxIdx = j]
    F -->|Tidak| H[j++]
    G --> H
    H --> E
    E -->|Tidak| I{maxIdx != i?}
    I -->|Ya| J[swap arr[i], arr[maxIdx]]
    I -->|Tidak| K[i++]
    J --> K
    K --> C
```

### 9.5 Searching (Linear Search manual)
```mermaid
flowchart TD
    A([Mulai linear search]) --> B[/Input kunci: ID atau nama/]
    B --> C[cur = head]
    C --> D{cur != nullptr?}
    D -->|Tidak| E[Tampilkan: tidak ditemukan]
    E --> Z([Kembali])
    D -->|Ya| F{cur.data cocok kunci?}
    F -->|Ya| G[Tampilkan data record]
    G --> Z
    F -->|Tidak| H[cur = cur.next]
    H --> D
```

### 9.6 Penyimpanan (simpan/muat file)
```mermaid
flowchart TD
    A([Mulai simpan/muat]) --> B{Mode}
    B -->|Simpan| C[Buka file output]
    C --> D{Berhasil buka?}
    D -->|Tidak| E[Pesan error file]
    D -->|Ya| F[Tulis metadata + header]
    F --> G[Traversal list: tulis tiap record]
    G --> H[Tutup file\nPesan sukses]
    B -->|Muat| I[Buka file input]
    I --> J{Berhasil buka?}
    J -->|Tidak| E
    J -->|Ya| K[Baca & parse tiap baris]
    K --> L{Semua baris valid format?}
    L -->|Tidak| M[Batalkan muat\npertahankan data lama\nPesan error]
    L -->|Ya| N[Clear list lama\nisi list baru\nreset undo stack]
    N --> O[Pesan sukses muat]
    E --> Z([Kembali])
    H --> Z
    M --> Z
    O --> Z
```

## 10. Analisis kompleksitas
Notasi: `n` = jumlah record dalam list (target 30), `k` = jumlah record VALID, `m` = jumlah indikator (konstanta 6).

| Operasi | Struktur/Algoritma | Waktu | Ruang tambahan | Keterangan |
|---|---|---:|---:|---|
| Tampilkan semua | Traversal linked list | O(n) | O(1) | Kunjungi tiap node sekali |
| Tambah record (insert tail) | Linked list + pointer tail | O(1) jika pakai tail, O(n) jika tanpa | O(1) | Alokasi 1 node |
| Ubah record by ID | Linear search + update | O(n) | O(1) | Cari dulu lalu ubah |
| Hapus record by ID | Linear search + unlink pointer | O(n) | O(1) | Perbaiki pointer prev->next |
| Cari by ID/nama | Linear Search manual | O(n) | O(1) | Cek satu per satu; worst case di akhir/tidak ada |
| Hitung min/max indikator | Traversal | O(n*m) = O(n) | O(1) | m konstan |
| Hitung skor semua VALID | Traversal + formula | O(n*m) = O(n) | O(1) | Per record konstanta |
| Ranking | Selection Sort manual | O(k^2) | O(k) | Array pointer VALID; swap O(1) |
| Push undo | Stack LIFO (linked) | O(1) | O(1) per aksi | Sisip di top |
| Pop/undo | Stack LIFO (linked) | O(1) | O(1) | Lepas top |
| Peek/isEmpty | Stack LIFO | O(1) | O(1) | Cek top |
| Simpan file | Traversal + I/O | O(n) | O(1) | Linear terhadap jumlah record |
| Muat file | Baca + parse + insert | O(n) | O(n) | Bangun list baru |

Catatan: untuk n=30, semua operasi sangat ringan; kompleksitas tetap dicantumkan secara akademis yang benar.

## 11. Keputusan desain penting
- Min-maks dihitung dari record `VALID` saja agar `DATA_INCOMPLETE/INVALID` tidak mencemari skala.
- Sorting tidak mengubah linked list asli secara destruktif pada tahap awal; ranking memakai array pointer ke node VALID (aman dan sederhana untuk selection sort).
- Stack menyimpan snapshot `Candidate` (sebelum/sesudah) agar undo deterministik dan mudah diverifikasi.
- File teks memakai delimiter yang aman (mis. `;` atau CSV dengan escape sederhana) dan memuat metadata seed/jumlah.
- Tidak ada pembulatan sebelum agregasi; format 2 desimal hanya saat tampil/simpan laporan.
- Rubrik kategori skor akhir belum eksplisit di spesifikasi K05 -> ditunda sampai disepakati (lihat `PROJECT_SPEC.md` asumsi).

## 12. Bukti tahap 02
- File desain: `docs/design.md` (dokumen ini).
- Belum ada source code aplikasi (`src/` belum dibuat).
- Build/test: **NOT RUN** (tahap desain).
