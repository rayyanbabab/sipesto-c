#include "sipesto.h"

/* --- MENU BERDASARKAN PERAN PENGGUNA --- */

static void menuKepalaGudang(void) {
    const char *sidebar[] = {
        "1. Master Barang",
        "2. Persetujuan Opname",
        "3. Persetujuan Permintaan",
        "4. Laporan & Pantau Stok",
        "5. Riwayat Aktivitas",
        "6. Pengadaan Barang",
        "7. Ekspor (.TXT / .CSV)",
        "8. Master Supplier",
        "0. Logout"
    };
    int aktif = 0;
    int pilih;
    do {
        tampilkanSidebarDashboard(sidebar, 9, aktif);
        pilih = bacaAngka("  Pilih menu sidebar [0-8]: ", 0, 8);
        if (pilih >= 1 && pilih <= 8) aktif = pilih - 1;
        bersihkanLayar();

        if (pilih == 1) menuMasterBarang();
        else if (pilih == 2) { menuOpnamePersetujuan(); jeda(); }
        else if (pilih == 3) { menuPersetujuanPermintaan(); jeda(); }
        else if (pilih == 4) menuLaporanStok();
        else if (pilih == 5) menuRiwayatAktivitas();
        else if (pilih == 6) menuPengadaanBarang();
        else if (pilih == 7) { menuEksporLaporan(); jeda(); }
        else if (pilih == 8) menuMasterSupplier();
    } while (pilih != 0);
}

static void menuStafGudang(void) {
    const char *sidebar[] = {
        "1. Barang Masuk (Inbound)",
        "2. Barang Keluar (Outbound)",
        "3. Stock Opname (Hitung)",
        "4. Pengadaan Barang",
        "5. Daftar Stok Barang",
        "6. Daftar Supplier",
        "0. Logout"
    };
    int aktif = 0;
    int pilih;
    do {
        tampilkanSidebarDashboard(sidebar, 7, aktif);
        pilih = bacaAngka("  Pilih menu sidebar [0-6]: ", 0, 6);
        if (pilih >= 1 && pilih <= 6) aktif = pilih - 1;
        bersihkanLayar();

        if (pilih == 1) { menuBarangMasuk(); jeda(); }
        else if (pilih == 2) { menuBarangKeluar(); jeda(); }
        else if (pilih == 3) { menuOpnameInput(); jeda(); }
        else if (pilih == 4) menuPengadaanBarang();
        else if (pilih == 5) { judulMenu("DAFTAR STOK BARANG"); tampilkanTabelBarang(); jeda(); }
        else if (pilih == 6) { judulMenu("DAFTAR SUPPLIER"); tampilkanTabelSupplier(); jeda(); }
    } while (pilih != 0);
}

static void menuKaryawan(void) {
    const char *sidebar[] = {
        "1. Permintaan Barang",
        "2. Pengadaan Barang",
        "3. Daftar Stok Barang",
        "0. Logout"
    };
    int aktif = 0;
    int pilih;
    do {
        tampilkanSidebarDashboard(sidebar, 4, aktif);
        pilih = bacaAngka("  Pilih menu sidebar [0-3]: ", 0, 3);
        if (pilih >= 1 && pilih <= 3) aktif = pilih - 1;
        bersihkanLayar();

        if (pilih == 1) menuPermintaanKaryawan();
        else if (pilih == 2) menuPengadaanBarang();
        else if (pilih == 3) { judulMenu("DAFTAR STOK BARANG"); tampilkanTabelBarang(); jeda(); }
    } while (pilih != 0);
}

static void menuSupplier(void) {
    const char *sidebar[] = {
        "1. Pengadaan Masuk",
        "0. Logout"
    };
    int pilih;
    do {
        tampilkanSidebarDashboard(sidebar, 2, 0);
        pilih = bacaAngka("  Pilih menu sidebar [0-1]: ", 0, 1);
        bersihkanLayar();

        if (pilih == 1) menuPengadaanSupplier();
    } while (pilih != 0);
}

/* --- PROGRAM UTAMA --- */

int main(void) {
    mulaiModeFullscreen();
    muatSemuaData();

    while (1) {
        bersihkanLayar();
        printf("  %s  SIPESTO-C  %s %s SISTEM PENGELOLAAN STOK GUDANG BERBASIS C%s\n",
               W_BIRU_BG W_TEBAL, W_RESET, W_CYAN W_TEBAL, W_RESET);
        printf("  %sKelompok 3 - TRPL Politeknik Astra (2026)%s\n", W_REDUP, W_RESET);

        int statusLogin = prosesLogin();
        if (statusLogin == -1) {
            printf("\nTerima kasih telah menggunakan SIPESTO-C. Sampai jumpa!\n");
            break;
        }
        if (statusLogin == 0) {
            jeda();
            continue;
        }

        /* Arahkan ke menu sesuai peran user yang login */
        if (userAktif.role == ROLE_KEPALA) menuKepalaGudang();
        else if (userAktif.role == ROLE_STAF) menuStafGudang();
        else if (userAktif.role == ROLE_KARYAWAN) menuKaryawan();
        else if (userAktif.role == ROLE_SUPPLIER) menuSupplier();
    }

    return 0;
}
