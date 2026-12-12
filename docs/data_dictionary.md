# Data Dictionary — Dataset Sintetis K05

## Metadata
- File: `data/dataset_synthetic.csv`
- Jumlah record: **30** (tepat)
- `data_origin`: `SYNTHETIC` (semua baris)
- `seed`: `42` (default; dapat di-override via argumen CLI generator)
- Periode skenario: `2026-P1` (seragam untuk semua record)
- Generator: `tools/generate_data.cpp` (C++17, `<random>`)
- Reproduksi: seed sama + algoritma sama + compiler/runtime standar sama => hasil deterministik.
- Semua nilai adalah **fiktif** untuk latihan algoritma. Bukan data nyata, bukan rekomendasi pupuk/irigasi/budidaya.

## Definisi kolom
| Kolom | Tipe | Satuan/Format | Wajib | Rentang/aturan | Keterangan |
|---|---|---|---|---|---|
| `id` | string | `L001`-`L030` | ya | unik, non-empty | ID lahan/unit sintetis |
| `nama` | string | teks | ya | non-empty, unik skenario | Nama lahan fiktif |
| `periode` | string | `YYYY-Pn` | ya | `2026-P1` seragam | Periode panen seragam |
| `area_ha` | double (2 desimal) | ha | ya | 0.80–2.50 | Luas lahan (konsisten per record) |
| `hasil_panen_kg_per_ha` | double (2 desimal) | kg/ha/periode | ya | 2000.00–9500.00 | Indikator M1 (BENEFIT, bobot 50%) |
| `kualitas_0_100` | double (2 desimal) | skor 0–100 | ya | 40.00–100.00 | Indikator M1 (BENEFIT, bobot 30%), indeks mutu sintetis |
| `frekuensi_panen` | int | kali/periode | ya | 1–4 | Indikator M1 (BENEFIT, bobot 20%) |
| `total_hasil_kg` | double (2 desimal) | kg/periode | ya | > 0 | `hasil_panen_kg_per_ha * area_ha` (konsistensi) |
| `volume_air_m3` | double (2 desimal) | m³/periode | ya | > 0 | Pemakaian air sintetis |
| `pupuk_kg` | double (2 desimal) | kg/periode | ya | > 0 | Pemakaian pupuk sintetis |
| `jam_orang` | double (2 desimal) | jam-orang/periode | ya | > 0 | Total jam kerja sintetis |
| `efisiensi_air` | double (2 desimal) | kg hasil/m³ | ya | > 0 | Indikator M2 (BENEFIT, bobot 35%) = total_hasil/volume_air (+noise kecil) |
| `efisiensi_pupuk` | double (2 desimal) | kg hasil/kg pupuk | ya | > 0 | Indikator M2 (BENEFIT, bobot 35%) = total_hasil/pupuk (+noise kecil) |
| `efisiensi_tenaga_kerja` | double (2 desimal) | kg hasil/jam-orang | ya | > 0 | Indikator M2 (BENEFIT, bobot 30%) = total_hasil/jam_orang (+noise kecil) |
| `status` | string | enum | ya | `VALID` | Status record (30 record utama = VALID) |
| `data_origin` | string | konstanta | ya | `SYNTHETIC` | Penanda data sintetis |
| `seed` | int | angka | ya | `42` default | Seed RNG yang dipakai |

## Distribusi & hubungan yang dibangun (skenario, bukan kausalitas empiris)
- `area_ha` ~ Uniform(0.8, 2.5).
- `mgmt` (faktor manajemen internal, tidak disimpan) ~ Uniform(0.70, 1.30) mempengaruhi yield/kualitas/frekuensi/pemakaian sumber daya secara probabilistik.
- `hasil_panen_kg_per_ha` = basis Uniform(2500,7500) * fungsi(mgmt) * noise(±8%), diclamp ke 2000–9500.
- `kualitas_0_100` berkorelasi moderat dengan `mgmt` dan yield (plus noise ±8), diclamp ke 40–100.
- `frekuensi_panen` integer 1–4, sedikit dipengaruhi `mgmt` (batas 1–4).
- `total_hasil_kg` diturunkan konsisten: `hasil_panen_kg_per_ha * area_ha`.
- `volume_air_m3`, `pupuk_kg`, `jam_orang` berhubungan dengan area dan `mgmt` (manajemen lebih baik cenderung memakai sumber daya per ha sedikit lebih efisien) + noise.
- `efisiensi_*` diturunkan dari `total_hasil_kg / sumber_daya` dengan noise kecil (0.93–1.07) untuk mensimulasikan variasi pengukuran; dijaga > 0.
- Tidak ada pembagian nol: semua pembagi (area, air, pupuk, jam) dijaga > 0.

## Kasus uji yang disisipkan (terkendali)
- **Tie indikator M1**: L029 dan L030 diset equi pada `hasil_panen_kg_per_ha`, `kualitas_0_100`, `frekuensi_panen` (setelah generasi acak) untuk menguji tie-break ranking; indikator M2 tetap berbeda karena sumber daya berbeda. Penyesuaian ini sintetis dan didokumentasikan.
- Variasi nilai cukup lebar untuk menguji min-maks, ranking, dan batas.

## Status data & penanganan incomplete/invalid
- 30 record utama pada CSV ini berstatus `VALID` (lengkap, dalam rentang).
- Status yang didukung aplikasi: `VALID`, `DATA_INCOMPLETE` (field wajib kosong/tidak diketahui; bukan skor 0), `INVALID` (di luar rentang/domain).
- Record `DATA_INCOMPLETE`/`INVALID` **tidak masuk ranking**. Jika diperlukan untuk pengujian, akan dibuat sebagai fixture terpisah atau baris berstatus eksplisit (bukan disamarkan sebagai 0) pada tahap pengujian.

## Asumsi & keterbatasan
- Periode seragam (`2026-P1`); tidak membandingkan antar periode.
- Satuan konsisten sesuai tabel; tidak ada konversi satuan runtime.
- Distribusi/relasi adalah skenario fiktif untuk variasi data uji, **bukan** model agronomi/kausalitas empiris.
- Nilai tidak boleh dipakai sebagai rekomendasi dosis pupuk, irigasi, atau keputusan budidaya.
- Normalisasi skor dilakukan antar 30 record dalam dataset/skenario yang sama (lihat `PROJECT_SPEC.md`).
- Pembulatan 2 desimal pada CSV untuk keterbacaan; perhitungan skor di aplikasi menyimpan presisi internal.
