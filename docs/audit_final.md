# Audit Final — K05 (Tahap 12)

Audit ini berdasarkan **pemeriksaan yang benar-benar dijalankan** pada tahap 12.
Status hanya ditulis `PASS` bila dibuktikan; yang belum diverifikasi ditandai `NOT VERIFIED`.

## 1. Audit rahasia (token / API key / password / secret)

Perintah (pola sensitif, merangkum hasil):

```bash
rg -n -i --hidden -g '!.git' \
  'password|passwd|secret|api[_-]?key|access[_-]?token|BEGIN [A-Z ]*PRIVATE KEY|AKIA[0-9A-Z]{16}|ghp_[0-9A-Za-z]{20,}|client[_-]?secret' .
```

Hasil aktual: **NO_SECRET_PATTERNS_FOUND** → **PASS**.

- Tidak ada token/password/API key/secret di source, config, README, atau repo.
- Kredensial sesi GitHub (Codespaces) **tidak** ditulis ke file mana pun dan tidak dicetak
  ke dokumen. Nilai token tidak pernah ditampilkan (disamarkan oleh `gh`).

## 2. Audit full-online / gratis (tanpa layanan atau dependency berbayar)

- Implementasi utama: **C++17 + standard library**; tidak ada dependency eksternal.
- Demo web: **HTML/CSS/JS statis murni**, **tanpa CDN**, tanpa framework, tanpa backend,
  tanpa database. Perintah pemindaian referensi eksternal:

  ```bash
  rg -n -i 'https?://|cdn|googleapis|unpkg|jsdelivr|bootstrap|jquery|font-awesome' web docs/index.html docs/app.js docs/style.css
  ```

  Hasil aktual: **NO_EXTERNAL_REFERENCES_FOUND** → **PASS**.

- Tidak ada layanan berbayar, database berbayar, domain berbayar, atau hosting pihak ketiga
  yang dipakai/dikonfigurasi.
- GitHub Pages/Codespaces hanya pada **kuota gratis**. Bila suatu saat meminta upgrade,
  billing, kartu, atau kuota habis → **FULL STOP**: jangan aktifkan pembayaran.

Status: **PASS** (tidak ada dependency/layanan berbayar ditambahkan).

## 3. Audit algoritma manual (tidak memakai pengganti std)

```bash
rg -n 'std::sort|std::find\b|std::list|std::stack' src tools tests
```

Hasil aktual: **NONE_FOUND** → **PASS**.

Sorting = Selection Sort manual; Searching = Linear Search manual; Linked List = simpul
manual `Node`; Stack = `UndoStack` simpul manual; Call Stack = rantai fungsi nyata.

## 4. Build & test final (bukti aktual)

Log: `tests/stage12_log.txt`. Ringkasan:

| Pemeriksaan | Perintah | Hasil |
|---|---|---|
| Clean build | `g++ -std=c++17 -Wall -Wextra -pedantic -O2 src/*.cpp` | **PASS** (exit 0, 0 warning) |
| Selftest | `./k05_app --selftest` | **PASS 145 / FAIL 0** |
| Load dataset | `--load data/dataset_synthetic.csv` | **PASS** (30 record) |
| Ranking | `--ranking data/dataset_synthetic.csv` | **PASS** (30 baris VALID) |
| Search ID | `--search-id ... L005` | **FOUND** |
| Search nama | `--search-nama ... "Lahan Echo"` | **FOUND** |
| Search not found | `--search-id ... L999` | **NOT FOUND** (exit 2, sesuai) |
| Validasi & sensitivitas | `validate_sensitivity` | **PASSED 37 / FAILED 0** |
| Parity web vs C++ | `node tests/parity_web_check.cjs /tmp/rank12.txt` | **PASSED 34 / FAILED 0** |

Tidak ada pemeriksaan yang diklaim PASS tanpa dijalankan.

## 5. Dataset & kepatuhan

- `data/dataset_synthetic.csv`: **31 baris = 1 header + 30 data** → tepat 30 record.
- Semua record `SYNTHETIC`, seed `42`, status utama `VALID`.
- Tidak ada identitas/data pribadi nyata; seluruh angka fiktif.

## 6. Publikasi (GitHub remote, Pages, URL)

- Remote: `origin → https://github.com/Kird37/UAS-K05-Produktivitas-Pertanian` (benar).
- Autentikasi `gh`: sesi Codespaces aktif (akun `Kird37`, via `GITHUB_TOKEN`).
- **Persetujuan publikasi eksplisit: DIBERIKAN** oleh pemilik pada sesi tahap ini.
- Repository terverifikasi **PUBLIC** (tidak perlu ubah visibility).
- `git commit` (commit `8aa496f`) + `git push origin main`: **BERHASIL**.
- Aktivasi GitHub Pages via API (`POST /repos/.../pages`, source `main:/docs`):
  **DITOLAK 403** `Resource not accessible by integration` — token sesi Codespaces tidak
  memiliki izin administrasi Pages. Sesuai aturan, tidak dilakukan jalan pintas token,
  tidak ganti hosting, dan URL **tidak dikarang**.
- File statis untuk Pages sudah disiapkan di `docs/` (`index.html`, `style.css`, `app.js`).
- `WEB_DEMO_URL.txt` = **DEPLOY_BLOCKED**; berisi langkah aktivasi manual via
  Settings → Pages (branch `main`, folder `/docs`) dan kewajiban verifikasi URL tanpa login
  sebelum mengisi URL asli.

Status publikasi: **DEPLOY_BLOCKED (push sukses; aktivasi Pages perlu tindakan manual pemilik
via UI karena keterbatasan izin API)** — bukan kegagalan teknis aplikasi, dan sesuai aturan
tidak diganti dengan hosting lain atau URL palsu.

## 7. Acceptance criteria tahap 12

| Kriteria | Status |
|---|---|
| README lengkap (tujuan, fitur, kebutuhan, build/run, struktur, dataset, troubleshooting) | PASS (`README.md`) |
| Laporan teknis lengkap | PASS (`docs/technical_report.md`) |
| Panduan demo 8–12 menit | PASS (`docs/demo_guide.md`) |
| Tabel pemetaan enam materi RPS | PASS (`docs/rps_mapping.md`) |
| Audit tanpa token/API key/password/secret | PASS |
| Audit full-online/free-tier (tanpa layanan berbayar) | PASS |
| Build/test final dijalankan & dilaporkan | PASS (`tests/stage12_log.txt`) |
| `PROGRESS.md` diperbarui | PASS |
| Demo web `web/` + salinan `docs/` | PASS |
| `TEST_PARITY.md` ≥ 5 vektor, hasil aktual | PASS (8 numerik + 4 status) |
| `WEB_DEMO_URL.txt` URL aktif terverifikasi tanpa login | **DEPLOY_BLOCKED** (push sukses; aktivasi Pages perlu tindakan manual via UI) |
