# SIPESTO-C (Sistem Pengelolaan Stok Gudang Berbasis C)

Implementasi aplikasi konsol berbasis bahasa C sesuai proposal proyek Kelompok 3 (TRPL Politeknik Astra, 2026).

## Struktur Proyek
- `include/sipesto.h` : Definisi struct, konstanta, variabel global, dan prototipe fungsi
- `src/utama.c` : Program utama (`main`) dan menu 2 hak akses (`Kepala Gudang` & `Staf Gudang`)
- `src/login.c` : Proses login dan validasi akun
- `src/penyimpanan.c` : Membaca dan menyimpan data ke file (`data/*.txt`)
- `src/data_master.c` : Pengelolaan master barang, supplier, akun, laporan stok (Bubble Sort), dan ekspor `.txt` & `.csv`
- `src/transaksi.c` : Transaksi barang masuk, barang keluar (*Low Stock Alert*), DO Part (daur ulang), stock opname, dan riwayat aktivitas
- `src/permintaan.c` : Pencatatan permintaan barang dan alur pengadaan barang (`Staf <-> Kepala -> Supplier`)
- `src/tampilan.c` : Tampilan layar penuh (*fullscreen*) dengan sidebar kiri dan dashboard kanan
- `src/bantuan.c` : Fungsi bantu input teks, angka, status stok, tanggal real-time, dan jeda layar

## Cara Kompilasi & Menjalankan
```powershell
.\build.bat
.\sipesto.exe
```

## Akun Bawaan (2 Hak Akses)
- **Kepala Gudang**: `kepala` / `kepala123`
- **Staf Gudang**: `staf` / `staf123`
