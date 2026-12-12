# AGENTS.md — Aturan Kerja OpenCode (K05)

## Identitas proyek
- Kelompok: **K05 — Pengelolaan Produktivitas Pertanian**
- Implementasi utama: **C++17 (console, g++)**, standard library saja.
- Workspace: repository ini di GitHub Codespaces (full online, full gratis).

## Aturan provider/model AI (WAJIB)
- **Satu-satunya model/provider:** Big Pickle melalui OpenCode.
- Dilarang memakai/menawarkan/mengonfigurasi/berpindah ke provider/model AI lain, termasuk fallback/auto-switch.
- Gunakan Big Pickle hanya saat akses benar-benar gratis dan tersedia.
- **FULL STOP** jika Big Pickle limit/rate limit/tidak tersedia/meminta upgrade/pembayaran/API key berbayar/akses gratis tidak dapat dipastikan.
- Saat FULL STOP: jangan retry berulang, jangan auto-switch, jangan pilih model lain, jangan buat akun/layanan baru, jangan aktifkan billing, jangan masukkan kartu, jangan lakukan tindakan berbiaya.
- Setelah FULL STOP: simpan pekerjaan lokal, catat tahap terakhir & alasan di `PROGRESS.md`, laporkan ke pengguna; jangan lanjut inferensi AI sampai diminta eksplisit dan Big Pickle gratis tersedia kembali.
- Codespaces hanya pada kuota gratis; jika ada indikasi biaya/kuota habis, hentikan sesi.
- Jika Big Pickle tidak muncul di OpenCode: laporkan dan berhenti (jangan ganti provider).

## Aturan teknis wajib
- Bahasa utama C++17; compiler `g++`; standard library. Python bukan implementasi/generator/validator utama.
- Dataset sintetis: **tepat 30 record**, seluruhnya fiktif, bukan data nyata. Default random seed `42`; seed sama + algoritma sama = hasil reproducible.
- Enam materi wajib terintegrasi bermakna: Sorting manual (mis. Selection Sort), Searching manual (mis. Linear Search), Pointer, Linked List manual, Stack LIFO manual, Call Stack (pemanggilan fungsi bertingkat).
- Aplikasi console/menu teks kecil, modular, dapat dikompilasi/dijalankan/diuji/didemonstrasikan.
- Dilarang mengganti algoritma manual dengan `std::sort`, `std::find`, `std::list`, `std::stack`.
- Simpan presisi internal; tampilkan skor 2 desimal. Jangan membulatkan skor indikator sebelum agregasi.
- Data kosong/tidak diketahui = `DATA_INCOMPLETE` (bukan skor 0). Nilai di luar rentang = `INVALID`. Record invalid/incomplete tidak masuk ranking akhir.
- Formula/bobot/rubrik adalah rancangan simulasi UAS dari data dictionary; bukan kebijakan resmi/standar keselamatan/diagnosis/rekomendasi klinis-agronomi/bukti empiris.
- Jangan mengklaim build/test berhasil jika belum dijalankan. Catat `PASS`, `FAIL`, atau `NOT RUN` berdasarkan bukti.

## Aturan kerja per tahap
- Satu prompt per tahap; baca file proyek sebelum mengubah. Jangan timpa pekerjaan tanpa memeriksa.
- Baca hanya dokumen/source relevan; jangan cetak seluruh dataset/source di percakapan.
- Ubah hanya file yang diperlukan untuk tahap ini.
- Jangan mengarang hasil build/test. Simpan log ringkas dalam file bila perlu.
- Setelah tiap tahap: laporkan file dibuat/diubah, perintah dijalankan, hasil aktual, masalah belum selesai; perbarui `PROGRESS.md` berdasarkan bukti aktual.

## Keamanan & publikasi
- Jangan menaruh token/password/API key/secret/kredensial di source, config, README, commit, atau repo.
- Jangan mengubah repo ke public / aktifkan Pages tanpa persetujuan eksplisit seluruh anggota kelompok sesuai arahan dosen.
- `git add/commit/push` atau publikasi hanya setelah persetujuan eksplisit dan pemeriksaan tidak ada secret/data pribadi.
- Jika autentikasi gagal/minta scope tidak dipahami/minta pembayaran: FULL STOP dan laporkan.
- Jangan mengubah visibility/permission/billing/pengaturan organisasi tanpa kewenangan.

## Konvensi kode
- C++17, modular (pisah header/source bila sesuai), nama jelas, tanpa komentar berlebihan (hanya bila diminta).
- Validasi input; tangani error dengan pesan jelas.
- Semua angka agronomi adalah skenario fiktif untuk latihan algoritma.
