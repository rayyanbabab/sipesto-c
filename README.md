# SIPESTO-C (Sistem Pengelolaan Stok Gudang Berbasis C)

Implementasi aplikasi konsol berbasis bahasa C sesuai proposal proyek Kelompok 3 (TRPL Politeknik Astra, 2026).

## Struktur Proyek
- `include/sipesto.h` : Definisi struct, konstanta, variabel global, dan prototipe fungsi
- `src/utama.c` : Program utama (`main`) dan menu per peran pengguna
- `src/login.c` : Proses login dan validasi akun
- `src/penyimpanan.c` : Membaca dan menyimpan data ke file (`data/*.txt`)
- `src/data_master.c` : Pengelolaan master barang & supplier, laporan stok (Bubble Sort), dan ekspor `.txt` & `.csv`
- `src/transaksi.c` : Transaksi barang masuk, barang keluar (*Low Stock Alert*), stock opname, dan riwayat aktivitas
- `src/permintaan.c` : Permintaan barang karyawan dan pengadaan barang 4 tahap hingga Supplier
- `src/tampilan.c` : Tampilan layar penuh (*fullscreen*) dengan sidebar kiri dan dashboard kanan
- `src/bantuan.c` : Fungsi bantu input teks, angka, pencarian teks, dan jeda layar

## Cara Kompilasi & Menjalankan
```powershell
cd "C:\Users\Rayyan af\.gemini\antigravity\scratch\sipesto-c"
.\build.bat
.\sipesto.exe
```

## Akun Bawaan
- **Kepala Gudang**: `kepala` / `kepala123`
- **Staf Gudang**: `staf` / `staf123`
- **Karyawan**: `karyawan` / `karyawan123`
- **Supplier**: `supplier` / `supplier123`
