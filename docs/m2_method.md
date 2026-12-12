# Metode M2 — Sumber Daya (K05)

## 1. Ruang lingkup
Modul M2 menghitung skor efisiensi sumber daya lahan/unit tanam sintetis. Semua angka adalah skenario fiktif untuk latihan algoritma (bukan rekomendasi pupuk/irigasi/budidaya).

## 2. Indikator, bobot, satuan, arah
| Indikator | Bobot | Satuan | Arah | Sumber/rumus |
|---|---:|---|---|---|
| Efisiensi air | 35% | kg hasil/m³ | BENEFIT | `total_hasil_kg / volume_air_m3` |
| Efisiensi pupuk | 35% | kg hasil/kg pupuk | BENEFIT | `total_hasil_kg / pupuk_kg` |
| Efisiensi tenaga kerja | 30% | kg hasil/jam-orang | BENEFIT | `total_hasil_kg / jam_orang` |

Total bobot M2 = 35% + 35% + 30% = **100%**.

## 3. Turunan indikator (variabel sumber & unit)
- `total_hasil_kg` (kg/periode) = `hasil_panen_kg_per_ha * area_ha` (konsisten periode/luas).
- `efisiensi_air` = `total_hasil_kg / volume_air_m3` (kg/m³). Syarat: `total_hasil_kg > 0`, `volume_air_m3 > 0`.
- `efisiensi_pupuk` = `total_hasil_kg / pupuk_kg` (kg/kg pupuk). Syarat: `total_hasil_kg > 0`, `pupuk_kg > 0`.
- `efisiensi_tenaga_kerja` = `total_hasil_kg / jam_orang` (kg/jam-orang). Syarat: `total_hasil_kg > 0`, `jam_orang > 0`.

Jika pembagi <= 0 / nilai tidak finite / indikator wajib tidak sah: record tidak boleh dihitung skornya (status `INVALID`; data kosong -> `DATA_INCOMPLETE`). Tidak ada pembagian nol.

## 4. Konversi skor indikator (normalisasi min-maks)
Normalisasi antar record **VALID** dalam satu dataset/skenario yang sama.

- BENEFIT: `score = 100 * (x - min) / (max - min)`
- COST: `score = 100 * (max - x) / (max - min)`
- URGENCY: diperlakukan seperti BENEFIT.
- Jika `max == min`: skor = **50** untuk seluruh record pada indikator tersebut.

Ordinal (aturan umum proyek): urgency 0-4 -> 0,25,50,75,100; cost 0-4 -> 100,75,50,25,0. Kategori kosong -> `DATA_INCOMPLETE`; kategori tak dikenal/di luar rentang -> `INVALID` (bukan angka default).

## 5. Agregasi M2
`M2 = Σ((bobot_indikator/100) * skor_indikator)`

`M2 = (35/100)*S_air + (35/100)*S_pupuk + (30/100)*S_tenaga`

Presisi internal `double`; tampil 2 desimal.

## 6. Contoh perhitungan manual
Misal min/max dataset VALID:
- Efisiensi air min=5, max=15 (kg/m³)
- Efisiensi pupuk min=20, max=60 (kg/kg pupuk)
- Efisiensi tenaga kerja min=10, max=50 (kg/jam-orang)

Record contoh: total hasil 10.000 kg, air 800 m³, pupuk 250 kg, jam orang 200 jam-orang.
- `E_air = 10000/800 = 12.5` -> `S_air = 100*(12.5-5)/(15-5)=75`
- `E_pupuk = 10000/250 = 40` -> `S_pupuk = 100*(40-20)/(60-20)=50`
- `E_tk = 10000/200 = 50` -> `S_tk = 100*(50-10)/(50-10)=100`

`M2 = 0.35*75 + 0.35*50 + 0.30*100 = 26.25 + 17.5 + 30 = 73.75`

Tampil: **73.75**.

## 7. Penanganan data tidak valid
- `DATA_INCOMPLETE` (field wajib kosong/tidak diketahui): bukan skor 0; tidak dihitung M2; tidak masuk ranking.
- `INVALID` (di luar rentang/domain, pembagi nol): tidak dihitung M2; tidak masuk ranking.

## 8. Implementasi (lokasi kode)
- `src/m2.h` / `src/m2.cpp`:
  - `hitungEfisiensiAir/Pupuk/TenagaKerja` (turunan + guard pembagian nol/non-finite)
  - `skorBenefit/Cost/Urgency` + `skorEfisiensiAir/Pupuk/TenagaKerja`
  - `hitungM2` (bobot 35/35/30 = 100%)
- `src/scoring.cpp`: memanggil M2 saat `calculateScores()` (hanya record VALID).

## 9. Bukti uji
- Compile+run: `tests/stage07_log.txt` (PASS, selftest PASSED 117 / FAILED 0).
- Cakupan M2: turunan benar, pembagian nol/invalid ditolak, min/max/tengah, max==min=50, contoh manual agregasi, bobot 100%, nilai ekstrem sah, record INVALID tidak dihitung/ranking.

## 10. Asumsi & keterbatasan
- Angka sintetis/fiktif; bukan rekomendasi pupuk/irigasi/tenaga kerja nyata.
- Min-maks bergantung dataset/skenario yang sama.
- Efisiensi dihitung dari nilai sumber yang tersedia pada record; record dengan sumber daya tidak sah ditandai INVALID.
