#include "sipesto.h"

/* Menampilkan header dan isi tabel barang */
static void cetakHeaderTabelBarang(void) {
    printf("  %s%-8s │ %-25s │ %-12s │ %-8s │ %6s │ %6s │ %s%s\n",
           W_CYAN W_TEBAL, "Kode", "Nama Barang", "Kategori", "Satuan", "Stok", "Min", "Status", W_RESET);
    printf("  %s─────────┼───────────────────────────┼──────────────┼──────────┼────────┼────────┼──────────%s\n",
           W_CYAN, W_RESET);
}

static void cetakBarisBarang(Barang b) {
    const char *status = (b.stok < b.stok_minimum) ? "MENIPIS!" : "Aman";
    printf("  %-8s %s│%s %-25.25s %s│%s %-12.12s %s│%s %-8.8s %s│%s %6d %s│%s %6d %s│%s ",
           b.kode, W_CYAN, W_RESET, b.nama, W_CYAN, W_RESET, b.kategori, W_CYAN, W_RESET,
           b.satuan, W_CYAN, W_RESET, b.stok, W_CYAN, W_RESET, b.stok_minimum, W_CYAN, W_RESET);
    cetakStatusBerwarna(status, 8);
    printf("\n");
}

void tampilkanTabelBarang(void) {
    if (jumlahBarang == 0) {
        pesanInfo("(Belum ada data barang)");
        return;
    }
    cetakHeaderTabelBarang();
    for (int i = 0; i < jumlahBarang; i++) {
        cetakBarisBarang(daftarBarang[i]);
    }
}

void tampilkanTabelSupplier(void) {
    if (jumlahSupplier == 0) {
        pesanInfo("(Belum ada data supplier)");
        return;
    }
    printf("  %s%-8s │ %-28s │ %-15s │ %s%s\n",
           W_CYAN W_TEBAL, "Kode", "Nama Supplier", "Kontak", "Alamat", W_RESET);
    printf("  %s─────────┼──────────────────────────────┼─────────────────┼────────────────────────%s\n",
           W_CYAN, W_RESET);
    for (int i = 0; i < jumlahSupplier; i++) {
        printf("  %-8s %s│%s %-28.28s %s│%s %-15.15s %s│%s %s\n",
               daftarSupplier[i].kode, W_CYAN, W_RESET, daftarSupplier[i].nama,
               W_CYAN, W_RESET, daftarSupplier[i].kontak, W_CYAN, W_RESET, daftarSupplier[i].alamat);
    }
}

/* --- KELOLA MASTER BARANG (KEPALA GUDANG) --- */

static void tambahBarang(void) {
    if (jumlahBarang >= MAX_DATA) {
        printf("  [!] Kapasitas data barang penuh.\n");
        return;
    }
    Barang baru;
    judulMenu("REGISTRASI BARANG BARU");
    bacaTeks("  Kode Barang (cth: BRG004) : ", baru.kode, sizeof(baru.kode));
    if (baru.kode[0] == '\0' || cariIndexBarang(baru.kode) != -1) {
        printf("  [!] Kode barang kosong atau sudah ada.\n");
        return;
    }
    bacaTeks("  Nama Barang               : ", baru.nama, sizeof(baru.nama));
    bacaTeks("  Kategori                  : ", baru.kategori, sizeof(baru.kategori));
    bacaTeks("  Satuan (Pcs/Rim/Box)      : ", baru.satuan, sizeof(baru.satuan));
    baru.stok = bacaAngka("  Stok Awal                 : ", 0, 1000000);
    baru.stok_minimum = bacaAngka("  Batas Stok Minimum        : ", 0, 1000000);

    daftarBarang[jumlahBarang] = baru;
    jumlahBarang++;
    simpanBarang();
    printf("  [OK] Barang '%s - %s' berhasil ditambahkan.\n", baru.kode, baru.nama);
}

static void ubahBarang(void) {
    char kode[16];
    tampilkanTabelBarang();
    bacaTeks("\n  Masukkan Kode Barang yang akan diubah: ", kode, sizeof(kode));
    int idx = cariIndexBarang(kode);
    if (idx == -1) {
        printf("  [!] Barang tidak ditemukan.\n");
        return;
    }
    char temp[64];
    printf("  (Kosongkan/tekan Enter jika tidak ingin mengubah)\n");
    bacaTeks("  Nama Baru     : ", temp, sizeof(temp));
    if (temp[0] != '\0') strcpy(daftarBarang[idx].nama, temp);

    bacaTeks("  Kategori Baru : ", temp, 32);
    if (temp[0] != '\0') strcpy(daftarBarang[idx].kategori, temp);

    bacaTeks("  Satuan Baru   : ", temp, 16);
    if (temp[0] != '\0') strcpy(daftarBarang[idx].satuan, temp);

    daftarBarang[idx].stok_minimum = bacaAngka("  Batas Stok Minimum Baru: ", 0, 1000000);
    simpanBarang();
    printf("  [OK] Data barang berhasil diubah.\n");
}

static void hapusBarang(void) {
    char kode[16], konfirm[8];
    tampilkanTabelBarang();
    bacaTeks("\n  Masukkan Kode Barang yang akan dihapus: ", kode, sizeof(kode));
    int idx = cariIndexBarang(kode);
    if (idx == -1) {
        printf("  [!] Barang tidak ditemukan.\n");
        return;
    }
    bacaTeks("  Yakin ingin menghapus? (y/n): ", konfirm, sizeof(konfirm));
    if (!samaTeks(konfirm, "y")) {
        printf("  [i] Dibatalkan.\n");
        return;
    }
    /* Geser elemen array ke kiri untuk menghapus data */
    for (int i = idx; i < jumlahBarang - 1; i++) {
        daftarBarang[i] = daftarBarang[i + 1];
    }
    jumlahBarang--;
    simpanBarang();
    printf("  [OK] Barang berhasil dihapus.\n");
}

void menuMasterBarang(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("PENGELOLAAN DATA MASTER BARANG");
        printf("  %s1.%s Lihat Daftar Barang\n", W_CYAN, W_RESET);
        printf("  %s2.%s Registrasi Barang Baru\n", W_CYAN, W_RESET);
        printf("  %s3.%s Ubah Data Barang\n", W_CYAN, W_RESET);
        printf("  %s4.%s Hapus Barang\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 4);

        if (pilih == 1) { bersihkanLayar(); judulMenu("DAFTAR BARANG"); tampilkanTabelBarang(); jeda(); }
        else if (pilih == 2) { bersihkanLayar(); tambahBarang(); jeda(); }
        else if (pilih == 3) { bersihkanLayar(); ubahBarang(); jeda(); }
        else if (pilih == 4) { bersihkanLayar(); hapusBarang(); jeda(); }
    } while (pilih != 0);
}

/* --- KELOLA MASTER SUPPLIER (KEPALA GUDANG) --- */

static void tambahSupplier(void) {
    if (jumlahSupplier >= MAX_DATA) {
        printf("  [!] Kapasitas data supplier penuh.\n");
        return;
    }
    Supplier baru;
    judulMenu("REGISTRASI SUPPLIER BARU");
    bacaTeks("  Kode Supplier (cth: SUP03) : ", baru.kode, sizeof(baru.kode));
    if (baru.kode[0] == '\0' || cariIndexSupplier(baru.kode) != -1) {
        printf("  [!] Kode supplier kosong atau sudah ada.\n");
        return;
    }
    bacaTeks("  Nama Supplier              : ", baru.nama, sizeof(baru.nama));
    bacaTeks("  Kontak (Telp/Email)        : ", baru.kontak, sizeof(baru.kontak));
    bacaTeks("  Alamat                     : ", baru.alamat, sizeof(baru.alamat));

    daftarSupplier[jumlahSupplier] = baru;
    jumlahSupplier++;
    simpanSupplier();
    printf("  [OK] Supplier '%s - %s' berhasil ditambahkan.\n", baru.kode, baru.nama);
}

static void ubahSupplier(void) {
    char kode[16], temp[128];
    tampilkanTabelSupplier();
    bacaTeks("\n  Masukkan Kode Supplier yang akan diubah: ", kode, sizeof(kode));
    int idx = cariIndexSupplier(kode);
    if (idx == -1) {
        printf("  [!] Supplier tidak ditemukan.\n");
        return;
    }
    printf("  (Kosongkan/tekan Enter jika tidak ingin mengubah)\n");
    bacaTeks("  Nama Baru   : ", temp, 64);
    if (temp[0] != '\0') strcpy(daftarSupplier[idx].nama, temp);

    bacaTeks("  Kontak Baru : ", temp, 32);
    if (temp[0] != '\0') strcpy(daftarSupplier[idx].kontak, temp);

    bacaTeks("  Alamat Baru : ", temp, 128);
    if (temp[0] != '\0') strcpy(daftarSupplier[idx].alamat, temp);

    simpanSupplier();
    printf("  [OK] Data supplier diperbarui.\n");
}

static void hapusSupplier(void) {
    char kode[16], konfirm[8];
    tampilkanTabelSupplier();
    bacaTeks("\n  Masukkan Kode Supplier yang akan dihapus: ", kode, sizeof(kode));
    int idx = cariIndexSupplier(kode);
    if (idx == -1) {
        printf("  [!] Supplier tidak ditemukan.\n");
        return;
    }
    bacaTeks("  Yakin ingin menghapus? (y/n): ", konfirm, sizeof(konfirm));
    if (!samaTeks(konfirm, "y")) {
        printf("  [i] Dibatalkan.\n");
        return;
    }
    for (int i = idx; i < jumlahSupplier - 1; i++) {
        daftarSupplier[i] = daftarSupplier[i + 1];
    }
    jumlahSupplier--;
    simpanSupplier();
    printf("  [OK] Supplier berhasil dihapus.\n");
}

void menuMasterSupplier(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("PENGELOLAAN DATA MASTER SUPPLIER");
        printf("  %s1.%s Lihat Daftar Supplier\n", W_CYAN, W_RESET);
        printf("  %s2.%s Registrasi Supplier Baru\n", W_CYAN, W_RESET);
        printf("  %s3.%s Ubah Data Supplier\n", W_CYAN, W_RESET);
        printf("  %s4.%s Hapus Supplier\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 4);

        if (pilih == 1) { bersihkanLayar(); judulMenu("DAFTAR SUPPLIER"); tampilkanTabelSupplier(); jeda(); }
        else if (pilih == 2) { bersihkanLayar(); tambahSupplier(); jeda(); }
        else if (pilih == 3) { bersihkanLayar(); ubahSupplier(); jeda(); }
        else if (pilih == 4) { bersihkanLayar(); hapusSupplier(); jeda(); }
    } while (pilih != 0);
}

/* --- LAPORAN & PEMANTAUAN STOK (CARI, FILTER, URUT BUBBLE SORT) --- */

void menuLaporanStok(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("LAPORAN & PEMANTAUAN STOK");
        printf("  %s1.%s Tampilkan Semua Stok\n", W_CYAN, W_RESET);
        printf("  %s2.%s Pencarian Barang (Kode / Nama)\n", W_CYAN, W_RESET);
        printf("  %s3.%s Filter Berdasarkan Kategori\n", W_CYAN, W_RESET);
        printf("  %s4.%s Filter Stok Menipis (< Minimum)\n", W_CYAN, W_RESET);
        printf("  %s5.%s Urutkan Data Stok (Bubble Sort)\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 5);

        if (pilih == 1) {
            judulMenu("SEMUA STOK BARANG");
            tampilkanTabelBarang();
            jeda();
        } else if (pilih == 2) {
            char kata[64];
            bacaTeks("  Masukkan kata kunci: ", kata, sizeof(kata));
            judulMenu("HASIL PENCARIAN");
            cetakHeaderTabelBarang();
            int ketemu = 0;
            for (int i = 0; i < jumlahBarang; i++) {
                if (mengandungTeks(daftarBarang[i].kode, kata) ||
                    mengandungTeks(daftarBarang[i].nama, kata)) {
                    cetakBarisBarang(daftarBarang[i]);
                    ketemu++;
                }
            }
            if (ketemu == 0) printf("  (Data tidak ditemukan)\n");
            jeda();
        } else if (pilih == 3) {
            char kat[32];
            bacaTeks("  Masukkan kategori: ", kat, sizeof(kat));
            judulMenu("FILTER KATEGORI");
            cetakHeaderTabelBarang();
            int ketemu = 0;
            for (int i = 0; i < jumlahBarang; i++) {
                if (mengandungTeks(daftarBarang[i].kategori, kat)) {
                    cetakBarisBarang(daftarBarang[i]);
                    ketemu++;
                }
            }
            if (ketemu == 0) printf("  (Tidak ada barang di kategori ini)\n");
            jeda();
        } else if (pilih == 4) {
            judulMenu("BARANG DENGAN STOK MENIPIS");
            cetakHeaderTabelBarang();
            int ketemu = 0;
            for (int i = 0; i < jumlahBarang; i++) {
                if (daftarBarang[i].stok < daftarBarang[i].stok_minimum) {
                    cetakBarisBarang(daftarBarang[i]);
                    ketemu++;
                }
            }
            if (ketemu == 0) printf("  (Semua stok barang aman)\n");
            jeda();
        } else if (pilih == 5) {
            printf("  Urutkan berdasarkan:\n");
            printf("   1. Nama Barang (A-Z)\n");
            printf("   2. Stok Terkecil ke Terbesar\n");
            printf("   3. Stok Terbesar ke Terkecil\n");
            int jenis = bacaAngka("  Pilih urutan: ", 1, 3);

            /* Salin data ke array sementara lalu urutkan dengan Bubble Sort */
            Barang salinan[MAX_DATA];
            for (int i = 0; i < jumlahBarang; i++) {
                salinan[i] = daftarBarang[i];
            }
            for (int i = 0; i < jumlahBarang - 1; i++) {
                for (int j = 0; j < jumlahBarang - i - 1; j++) {
                    int tukar = 0;
                    if (jenis == 1 && strcmp(salinan[j].nama, salinan[j + 1].nama) > 0) tukar = 1;
                    if (jenis == 2 && salinan[j].stok > salinan[j + 1].stok) tukar = 1;
                    if (jenis == 3 && salinan[j].stok < salinan[j + 1].stok) tukar = 1;

                    if (tukar == 1) {
                        Barang sementara = salinan[j];
                        salinan[j] = salinan[j + 1];
                        salinan[j + 1] = sementara;
                    }
                }
            }

            judulMenu("HASIL PENGURUTAN STOK");
            cetakHeaderTabelBarang();
            for (int i = 0; i < jumlahBarang; i++) {
                cetakBarisBarang(salinan[i]);
            }
            jeda();
        }
    } while (pilih != 0);
}

/* --- EKSPOR LAPORAN (.TXT ATAU .CSV) --- */

void menuEksporLaporan(void) {
    judulMenu("EKSPOR LAPORAN STOK");
    printf("  1. Ekspor ke .TXT (exports/laporan_stok.txt)\n");
    printf("  2. Ekspor ke .CSV (exports/laporan_stok.csv)\n");
    printf("  0. Kembali\n");
    int pilih = bacaAngka("  Pilih format: ", 0, 2);

    if (pilih == 1) {
        FILE *fp = fopen("exports/laporan_stok.txt", "w");
        if (fp == NULL) {
            printf("  [!] Gagal membuat file.\n");
            return;
        }
        fprintf(fp, "LAPORAN STOK GUDANG (SIPESTO-C)\n");
        fprintf(fp, "========================================================================\n");
        fprintf(fp, "%-8s | %-25s | %-12s | %-8s | %6s | %6s | %s\n",
                "Kode", "Nama Barang", "Kategori", "Satuan", "Stok", "Min", "Status");
        for (int i = 0; i < jumlahBarang; i++) {
            Barang b = daftarBarang[i];
            const char *st = (b.stok < b.stok_minimum) ? "MENIPIS" : "Aman";
            fprintf(fp, "%-8s | %-25.25s | %-12.12s | %-8.8s | %6d | %6d | %s\n",
                    b.kode, b.nama, b.kategori, b.satuan, b.stok, b.stok_minimum, st);
        }
        fclose(fp);
        printf("  [OK] Berhasil diekspor ke exports/laporan_stok.txt\n");
    } else if (pilih == 2) {
        FILE *fp = fopen("exports/laporan_stok.csv", "w");
        if (fp == NULL) {
            printf("  [!] Gagal membuat file.\n");
            return;
        }
        fprintf(fp, "Kode,Nama Barang,Kategori,Satuan,Stok,Stok Minimum,Status\n");
        for (int i = 0; i < jumlahBarang; i++) {
            Barang b = daftarBarang[i];
            const char *st = (b.stok < b.stok_minimum) ? "MENIPIS" : "Aman";
            fprintf(fp, "%s,\"%s\",\"%s\",%s,%d,%d,%s\n",
                    b.kode, b.nama, b.kategori, b.satuan, b.stok, b.stok_minimum, st);
        }
        fclose(fp);
        printf("  [OK] Berhasil diekspor ke exports/laporan_stok.csv\n");
    }
}
