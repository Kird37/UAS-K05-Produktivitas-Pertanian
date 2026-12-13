# Laporan Validasi Data & Analisis Sensitivitas — K05

**Kelompok:** K05 — Pengelolaan Produktivitas Pertanian  
**Tahap:** 11 — Validasi data, statistik, dan sensitivitas  
**Dataset:** `data/dataset_synthetic.csv` (30 record sintetis, seed `42`, `data_origin=SYNTHETIC`)  
**Validator:** `tools/validate_sensitivity.cpp` (C++17)  
**Bukti log aktual:** `tests/stage11_log.txt`  
**Status ringkas:** `PASS` — 37 pemeriksaan lulus, 0 gagal.

> Seluruh angka, korelasi, dan skenario di laporan ini adalah karakteristik **data sintetis untuk latihan algoritma**. Laporan ini **bukan** bukti validitas empiris, kausalitas, keadilan (fairness), diagnosis, standar keselamatan, maupun rekomendasi agronomi.

## 1. Cara reproduksi

```bash
g++ -std=c++17 -Wall -Wextra -pedantic -O2 -Isrc \
    tools/validate_sensitivity.cpp \
    src/csv_loader.cpp src/linked_list.cpp src/scoring.cpp \
    src/sorter.cpp src/m1.cpp src/m2.cpp \
    -o /tmp/validate_sensitivity

/tmp/validate_sensitivity data/dataset_synthetic.csv
```

Hasil aktual: build `EXIT 0` tanpa warning; run `EXIT 0` dengan `PASSED: 37`, `FAILED: 0` (lihat `tests/stage11_log.txt`).

## 2. Validasi struktur, header, tipe, kategori, dan status

| Pemeriksaan | Hasil aktual |
|---|---|
| File dapat dibaca, tidak kosong | PASS |
| Header CSV persis 17 kolom sesuai data dictionary | PASS |
| Tepat 30 baris data, setiap baris 17 kolom | PASS |
| `data_origin=SYNTHETIC` untuk 30 record | PASS |
| `seed=42` untuk 30 record | PASS |
| Loader CSV dan linked list memuat 30 record | PASS |
| ID berurutan `L001`–`L030`, seluruhnya unik | PASS |
| Nama tidak kosong dan unik | PASS |
| Periode seragam `2026-P1` | PASS |
| Status hanya `VALID`/`DATA_INCOMPLETE`/`INVALID`; 30 record `VALID` | PASS |
| Semua field numerik finite (tipe `double`/`int` valid) | PASS |
| Rentang domain: area/hasil/total/air/pupuk/jam/efisiensi > 0, kualitas 0–100, frekuensi 1–4 | PASS |
| Nilai dalam envelope generator sintetis (area 0,8–2,5 ha; yield 2000–9500 kg/ha; kualitas 40–100) | PASS |

**Temuan:** tidak ada record duplikat, tidak ada field kosong, tidak ada pelanggaran header/tipe/rentang/status pada dataset ini.

## 3. Statistik deskriptif (30 record)

| Field | Min | Max | Mean | Median | Std. dev. |
|---|---:|---:|---:|---:|---:|
| `area_ha` | 0,83 | 2,46 | 1,57 | 1,40 | 0,51 |
| `hasil_panen_kg_per_ha` | 3705,49 | 7870,83 | 5942,49 | 5531,76 | 1290,14 |
| `kualitas_0_100` | 40,00 | 83,46 | 60,59 | 61,83 | 13,09 |
| `frekuensi_panen` | 1,00 | 4,00 | 2,73 | 3,00 | 1,09 |
| `total_hasil_kg` | 4483,64 | 19114,47 | 9473,72 | 8422,50 | 4198,23 |
| `volume_air_m3` | 279,28 | 1760,43 | 899,22 | 776,68 | 388,25 |
| `pupuk_kg` | 85,52 | 669,91 | 357,76 | 326,38 | 150,73 |
| `jam_orang` | 110,46 | 584,73 | 252,63 | 221,97 | 114,93 |
| `efisiensi_air` (kg/m³) | 4,94 | 24,04 | 11,58 | 10,55 | 4,78 |
| `efisiensi_pupuk` (kg/kg) | 13,18 | 59,39 | 28,66 | 25,05 | 11,21 |
| `efisiensi_tenaga_kerja` (kg/jam-orang) | 16,65 | 79,20 | 40,69 | 37,20 | 15,41 |
| `skorM1` | 10,44 | 100,00 | 52,62 | 53,36 | 23,72 |
| `skorM2` | 3,34 | 76,15 | 35,41 | 32,15 | 17,40 |
| `skorAkhir_S` | 9,75 | 77,94 | 44,02 | 43,71 | 18,50 |

### Frekuensi kategori

| Kategori | Distribusi |
|---|---|
| `status` | `VALID=30` |
| `periode` | `2026-P1=30` |
| `frekuensi_panen` | `1=5`, `2=8`, `3=7`, `4=10` |
| `data_origin` | `SYNTHETIC=30` |
| `seed` | `42=30` |

### Top 5 ranking baseline (`S = 0,50·M1 + 0,50·M2`)

| Rank | ID | M1 | M2 | S |
|---:|---|---:|---:|---:|
| 1 | L005 | 79,74 | 76,15 | 77,94 |
| 2 | L020 | 82,08 | 71,30 | 76,69 |
| 3 | L029 | 100,00 | 47,32 | 73,66 |
| 4 | L018 | 79,98 | 51,18 | 65,58 |
| 5 | L030 | 100,00 | 27,86 | 63,93 |

L029 dan L030 memakai indikator M1 yang identik (tie terkontrol pada generator), tetapi M2 berbeda sehingga skor akhirnya berbeda. Tie-break aplikasi tetap `S desc, M1 desc, ID asc`.

## 4. Konsistensi turunan, unit, dan skor

| Pemeriksaan | Hasil aktual | Status |
|---|---|---|
| `total_hasil_kg = area_ha × hasil_panen_kg_per_ha` | deviasi absolut maksimum **0,0048 kg** (toleransi pembulatan 0,011) | PASS |
| `efisiensi_air = total_hasil_kg / volume_air_m3` | deviasi relatif maksimum **6,9068 %** | PASS |
| `efisiensi_pupuk = total_hasil_kg / pupuk_kg` | deviasi relatif maksimum **6,8052 %** | PASS |
| `efisiensi_tenaga_kerja = total_hasil_kg / jam_orang` | deviasi relatif maksimum **6,9263 %** | PASS |
| Unit air per hektare | rentang **316,24–876,04 m³/ha** (envelope sintetis 250–1060) | PASS |
| Unit pupuk per hektare | rentang **103,04–345,31 kg/ha** (envelope sintetis 80–420) | PASS |
| Unit tenaga kerja per hektare | rentang **92,05–252,78 jam-orang/ha** (envelope sintetis 65–310) | PASS |
| Bobot baseline | M1 50/30/20 = 100%; M2 35/35/30 = 100%; modul 50/50 = 100% | PASS |
| Formula akhir baseline | `S = 0,50·M1 + 0,50·M2` (presisi penuh, toleransi 1e-9) | PASS |
| Rentang skor | M1, M2, S seluruhnya 0–100 | PASS |

Deviasi efisiensi ≤ 6,93% konsisten dengan noise sintetis generator yang dibatasi ±7% (toleransi pemeriksaan 8%). Tidak ditemukan indikasi ketidaksesuaian unit.

## 5. Normalisasi, kasus `max == min`, dan pembagian nol

| Pemeriksaan | Hasil |
|---|---|
| Normalisasi enam indikator pada data aktual | `min → 0`, `max → 100` untuk hasil/ha, kualitas, frekuensi, efisiensi air, pupuk, dan tenaga kerja (PASS) |
| BENEFIT titik tengah | `(min+max)/2 → 50` untuk keenam indikator (PASS) |
| `max == min` | BENEFIT/COST/URGENCY M1 dan M2 menghasilkan **50** (PASS) |
| Pembagian nol/negatif | efisiensi air/pupuk/tenaga menolak penyebut 0 dan negatif; total hasil ≤ 0 juga ditolak (PASS) |
| Turunan valid | `hitungEfisiensiAir(1000,10)` menghasilkan **100** (PASS) |

Catatan: normalisasi min–maks bersifat **sample-dependent**. Skor hanya berlaku untuk dataset dan skenario yang sama; tidak boleh dibandingkan lintas kelompok atau lintas dataset dengan skala mentah berbeda.

## 6. Outlier (IQR 1,5× dan 3×)

| Field | Mild | Extreme | ID extreme |
|---|---:|---:|---|
| `hasil_panen_kg_per_ha` | 0 | 0 | — |
| `kualitas_0_100` | 0 | 0 | — |
| `frekuensi_panen` | 0 | 0 | — |
| `efisiensi_air` | 0 | 0 | — |
| `efisiensi_pupuk` | 1 | 0 | — |
| `efisiensi_tenaga_kerja` | 1 | 0 | — |
| `skorM1` | 0 | 0 | — |
| `skorM2` | 0 | 0 | — |
| `skorAkhir` | 0 | 0 | — |

**Temuan:** tidak ada outlier ekstrem. Hanya ada satu nilai *mild outlier* pada masing-masing efisiensi pupuk dan tenaga kerja; ini masih dalam envelope generator dan bukan kesalahan data. Deteksi IQR pada n=30 (dan frekuensi diskret) bersifat indikatif, bukan uji statistik formal.

## 7. Hubungan variabel yang sengaja dibangun (Pearson r)

| Pasangan variabel | r | Interpretasi sintetis |
|---|---:|---|
| `area_ha` vs `total_hasil_kg` | 0,8693 | Kuat positif karena `total = area × hasil` (relasi struktural) |
| `hasil/ha` vs `total_hasil_kg` | 0,6381 | Positif; total menggunakan hasil/ha sebagai faktor |
| `hasil/ha` vs `kualitas` | 0,3678 | Positif lemah–sedang; dibangun lewat faktor manajemen + komponen yield |
| `kualitas` vs `frekuensi_panen` | 0,3081 | Positif lemah; keduanya dipengaruhi faktor manajemen |
| `hasil/ha` vs `air/ha` | −0,1750 | Negatif lemah; manajemen lebih baik cenderung menaikkan hasil dan menurunkan air/ha |
| `hasil/ha` vs `pupuk/ha` | 0,0961 | Sangat lemah; arah tidak konsisten dengan asumsi manajemen |
| `hasil/ha` vs `jam-orang/ha` | 0,0958 | Sangat lemah; arah tidak konsisten dengan asumsi manajemen |
| `total_hasil` vs `efisiensi_air` | 0,4506 | Positif; **artefak rasio** karena total menjadi pembilang |
| `total_hasil` vs `efisiensi_pupuk` | 0,2944 | Positif; artefak rasio yang sama |
| `total_hasil` vs `efisiensi_tenaga` | 0,4372 | Positif; artefak rasio yang sama |

**Penting:** korelasi di atas adalah **karakteristik data sintetis**, bukan bukti empiris atau kausal. Korelasi positif antara `total_hasil` dan efisiensi sebagian merupakan *spurious correlation* karena total hasil dipakai sebagai pembilang rasio efisiensi. Arah hubungan `hasil/ha` vs `pupuk/ha` dan `jam-orang/ha` yang lemah/positif menunjukkan bahwa noise sintetis dan konstruksi tidak langsung melemahkan pola yang diasumsikan generator; ini tidak boleh ditafsirkan sebagai hubungan agronomi nyata.

## 8. Analisis sensitivitas bobot (WHAT-IF)

Bobot baseline **tidak diubah** di source (`src/m1.cpp`, `src/m2.cpp`, `src/scoring.cpp`). Semua skenario di bawah dihitung terpisah di validator menggunakan skor indikator yang sama (normalisasi min–maks dataset yang sama), lalu dibandingkan dengan ranking baseline.

| Skenario WHAT-IF | Spearman ρ vs baseline | Top-5 overlap | Max pergeseran rank | ID paling bergeser | Rata-rata \|ΔS\| |
|---|---:|---:|---:|---|---:|
| M1=0,60 / M2=0,40 | 0,9960 | 5/5 | 2 | L029 | 2,06 |
| M1=0,40 / M2=0,60 | 0,9933 | 4/5 | 3 | L030 | 2,06 |
| M1=0,70 / M2=0,30 | 0,9858 | 5/5 | 4 | L001 | 4,12 |
| M1=0,30 / M2=0,70 | 0,9782 | 4/5 | 5 | L030 | 4,12 |
| M1=1,00 / M2=0,00 | 0,9546 | 5/5 | 8 | L001 | 10,31 |
| M1=0,00 / M2=1,00 | 0,8456 | 3/5 | 16 | L030 | 10,31 |
| Indikator dalam modul sama rata (1/3) | 0,9769 | 4/5 | 4 | L014 | 2,60 |
| Kualitas & tenaga kerja lebih berat | 0,9915 | 4/5 | 3 | L024 | 1,64 |
| Efisiensi air lebih berat | 0,9831 | 5/5 | 4 | L004 | 2,09 |

**Temuan:**
- Pergeseran bobot modul moderat (±0,10–0,20) masih menghasilkan ranking yang sangat mirip (`ρ ≥ 0,978`, Top-5 overlap 4–5, pergeseran maksimum ≤ 5 peringkat).
- Sensitivitas meningkat pada skenario ekstrem: M2-only menurunkan `ρ` ke 0,8456, Top-5 overlap 3/5, dan memindahkan L030 hingga 16 peringkat; M1-only memindahkan L001 hingga 8 peringkat.
- L030 paling sensitif karena M1-nya tinggi (indikator hasil/kualitas/frekuensi kuat) tetapi M2-nya rendah (efisiensi tenaga kerja rendah). L001 dan L014 juga relatif sensitif.
- Verifikasi konsistensi: engine skenario baseline mereproduksi skor M1/S dan urutan ranking produksi secara persis (PASS).

**Kesimpulan sensitivitas:** ranking baseline cukup stabil terhadap variasi bobot kecil, tetapi **tidak** robust terhadap perubahan ekstrem yang mematikan salah satu modul. Baseline tetap dipertahankan sesuai data dictionary; skenario hanya untuk transparansi WHAT-IF, bukan dasar untuk menyetel bobot agar menghasilkan ranking yang diinginkan.

## 9. Temuan utama

1. Struktur dataset valid: tepat 30 record, ID unik/berurutan, header 17 kolom, tipe numerik valid, status konsisten, dan rentang domain terpenuhi.
2. Konsistensi turunan tinggi: `total = area × hasil` (deviasi ≤ 0,0048 kg) dan efisiensi = total/sumber dengan deviasi ≤ 6,93% (sesuai noise sintetis ±7%).
3. Tidak ada outlier ekstrem; dua *mild outlier* pada efisiensi pupuk/tenaga masih wajar dan bukan error.
4. Normalisasi min–maks, `max == min → 50`, dan guard pembagian nol bekerja sesuai spesifikasi.
5. Korelasi yang teramati sesuai konstruksi sintetis sebagian, tetapi beberapa hubungan melemah karena noise dan efek rasio; semua harus dibaca sebagai artefak sintetis, bukan kausalitas.
6. Ranking baseline stabil pada variasi bobot moderat, tetapi sensitif pada skenario ekstrem; L030/L001/L014 adalah record paling sensitif.

## 10. Keterbatasan

- **Sintetis, bukan empiris:** 30 record dibuat generator seed 42; tidak ada klaim validitas eksternal, generalisasi, fairness, diagnosis, keselamatan, atau standar profesional.
- **Sample-dependent:** normalisasi min–maks dan statistik berubah jika record ditambah/dihapus; sensitivitas dihitung dalam dataset yang sama.
- **Ukuran sampel kecil:** n=30 membuat korelasi dan deteksi IQR tidak stabil; laporan ini tidak menyertakan uji signifikansi/p-value.
- **Noise efisiensi** adalah artefak generator (±7%); pemeriksaan konsistensi memverifikasi konstruksi data, bukan validitas pengukuran lapangan.
- **Skenario bobot bersifat arbitrer:** tidak merepresentasikan preferensi pemangku kepentingan atau kebijakan resmi.
- **Ketergantungan kode:** validator memakai loader/scoring produksi; kesalahan bersama pada pipeline produksi dapat ikut tereproduksi, meskipun ada pemeriksaan formula independen.
- **Rasio dan kausalitas:** korelasi total vs efisiensi mengandung *spurious correlation* karena pembilang bersama; dilarang menafsirkan sebagai sebab-akibat.

## 11. Rekomendasi

1. Pertahankan bobot baseline `M1 50/30/20`, `M2 35/35/30`, dan `S = 0,50·M1 + 0,50·M2`; gunakan tabel sensitivitas hanya sebagai transparansi what-if.
2. Jika ingin mengkaji bobot alternatif, tetapkan skenario dan bobotnya **sebelum** melihat hasil, lalu laporkan perubahan ranking beserta keterbatasannya; jangan menyetel bobot untuk menargetkan pemenang tertentu.
3. Tampilkan ranking bersama catatan bahwa L029/L030 memiliki tie terkontrol pada indikator M1 dan bahwa selisih skor kecil dapat berubah akibat pembulatan tampilan 2 desimal.
4. Untuk analisis di luar simulasi UAS, tambahkan data nyata dengan protokol pengumpulan yang sah, ukuran sampel memadai, dan uji statistik formal; jangan menggunakan laporan ini sebagai dasar keputusan agronomi.
5. Simpan `tools/validate_sensitivity.cpp` dan `tests/stage11_log.txt` sebagai bukti reproduksibilitas; jalankan ulang dengan seed 42 dan dataset yang sama.

## 12. Pernyataan non-klaim

Laporan ini **tidak** mengklaim validitas empiris, kausalitas, keadilan/fairness, diagnosis, keamanan, keselamatan, atau kesesuaian dengan standar profesional/agronomi apa pun. Semua angka adalah skenario fiktif untuk latihan algoritma dan simulasi UAS.
