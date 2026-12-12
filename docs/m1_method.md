# Metode M1 — Produktivitas (K05)

## 1. Ruang lingkup
Modul M1 menghitung skor produktivitas lahan/unit tanam sintetis. Semua angka adalah skenario fiktif untuk latihan algoritma (bukan rekomendasi budidaya).

## 2. Indikator, bobot, satuan, arah
| Indikator | Bobot | Satuan | Arah | Sumber field |
|---|---:|---|---|---|
| Hasil panen per hektare | 50% | kg/ha/periode | BENEFIT | `hasil_panen_kg_per_ha` |
| Kualitas hasil panen | 30% | skor 0-100 | BENEFIT | `kualitas_0_100` |
| Frekuensi panen | 20% | kali/periode | BENEFIT | `frekuensi_panen` |

Total bobot M1 = 50% + 30% + 20% = **100%**.

## 3. Konversi skor indikator (normalisasi min-maks)
Normalisasi dilakukan antar record **VALID** dalam satu dataset/skenario yang sama.

- BENEFIT: `score = 100 * (x - min) / (max - min)`
- COST: `score = 100 * (max - x) / (max - min)`
- URGENCY: diperlakukan seperti BENEFIT.
- Jika `max == min`: skor = **50** untuk seluruh record pada indikator tersebut (dijelaskan sebagai kasus rentang nol).

Ordinal (aturan umum proyek):
- Urgency level 0-4 -> 0, 25, 50, 75, 100
- Cost level 0-4 -> 100, 75, 50, 25, 0
- Kategori kosong/tidak diketahui -> `DATA_INCOMPLETE`; kategori tak dikenal/di luar rentang -> `INVALID` (bukan angka default).

## 4. Agregasi M1
`M1 = Σ((bobot_indikator/100) * skor_indikator)`

Dengan bobot K05:
`M1 = (50/100)*S_hasil + (30/100)*S_kualitas + (20/100)*S_frekuensi`

Presisi internal disimpan sebagai `double`; pembulatan hanya saat tampil (2 desimal).

## 5. Contoh perhitungan manual
Misal satu dataset VALID memiliki min/max:
- Hasil panen min=2000, max=8000 (kg/ha/periode)
- Kualitas min=40, max=100
- Frekuensi min=1, max=4

Record contoh: hasil=5000, kualitas=70, frekuensi=2.

1. `S_hasil = 100*(5000-2000)/(8000-2000) = 100*3000/6000 = 50`
2. `S_kualitas = 100*(70-40)/(100-40) = 100*30/60 = 50`
3. `S_frekuensi = 100*(2-1)/(4-1) = 100*1/3 = 33.333...`
4. `M1 = 0.50*50 + 0.30*50 + 0.20*33.333... = 25 + 15 + 6.666... = 46.666...`

Tampil: **46.67** (2 desimal), nilai internal tetap 46.666...

## 6. Penanganan data tidak valid
- `DATA_INCOMPLETE` (field wajib kosong/tidak diketahui): bukan skor 0; tidak dihitung M1; tidak masuk ranking.
- `INVALID` (di luar rentang/domain): tidak dihitung M1; tidak masuk ranking.
- Status/kategori tak dikenal: tidak dipetakan ke angka default.

## 7. Implementasi (lokasi kode)
- `src/m1.h` / `src/m1.cpp`:
  - `skorBenefit`, `skorCost`, `skorUrgency`
  - `skorHasilPanenPerHa`, `skorKualitasPanen`, `skorFrekuensiPanen` (konversi per indikator)
  - `hitungM1` (agregasi bobot 50/30/20)
  - `mapOrdinalUrgency`, `mapOrdinalCost`, `mapKategoriLabel` (mapping eksplisit; kosong/tak dikenal tidak default)
- `src/scoring.cpp`: memanggil fungsi M1 saat `calculateScores()` (call stack: `showRanking -> buildRanking -> calculateScores -> M1::skor* / hitungM1`).

## 8. Bukti uji
- Compile+run: `tests/stage06_log.txt` (PASS, selftest PASSED 98 / FAILED 0).
- Cakupan uji M1: min/max/tengah per indikator, max==min=50 (benefit/cost/urgency), contoh hitung manual (46.67), total bobot 100%, ordinal urgency/cost batas, kategori kosong->DATA_INCOMPLETE, kategori tak dikenal->INVALID, record DATA_INCOMPLETE tidak dihitung/tidak ranking.

## 9. Asumsi & keterbatasan
- Semua nilai agronomi sintetis/fiktif; bukan standar mutu/keputusan budidaya.
- Min-maks bergantung pada dataset/skenario yang sama (30 record K05); tidak dibandingkan lintas kelompok.
- K05 saat ini memakai indikator numerik (bukan kategori label) pada dataset utama; fungsi mapping kategori disediakan sebagai guardrail aturan proyek.
- Pembulatan tampilan 2 desimal dapat menimbulkan selisih kecil tampil vs internal (internal dipakai untuk hitung).
