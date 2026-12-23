#include "sipesto.h"

/* --- MENU BERDASARKAN PERAN PENGGUNA (2 HAK AKSES) --- */

static void menuKepalaGudang(void) {
    const char *sidebar[] = {
        "1. Master Barang",
        "2. Master Supplier",
        "3. Master Kategori",
        "4. Master Akun",
        "5. Persetujuan Opname",
        "6. Pengadaan Barang",
        "7. Laporan & Pantau Stok",
        "8. Riwayat Aktivitas",
        "9. Ekspor (.TXT / .CSV)",
        "0. Logout"
    };
    int aktif = 0;
    int pilih;
    do {
        tampilkanSidebarDashboard(sidebar, 10, aktif);
        pilih = bacaAngka("  Pilih menu sidebar [0-9]: ", 0, 9);
        if (pilih >= 1 && pilih <= 9) aktif = pilih - 1;
        bersihkanLayar();

        if (pilih == 1) menuMasterBarang();
        else if (pilih == 2) menuMasterSupplier();
        else if (pilih == 3) menuMasterKategori();
        else if (pilih == 4) menuMasterAkun();
        else if (pilih == 5) { menuOpnamePersetujuan(); jeda(); }
        else if (pilih == 6) menuPengadaanBarang();
        else if (pilih == 7) menuLaporanStok();
        else if (pilih == 8) menuRiwayatAktivitas();
        else if (pilih == 9) { menuEksporLaporan(); jeda(); }
    } while (pilih != 0);
}

static void menuStafGudang(void) {
    const char *sidebar[] = {
        "1. Barang Masuk (Inbound)",
        "2. Barang Keluar (Outbound)",
        "3. DO Part (Daur Ulang)",
        "4. Permintaan Barang",
        "5. Stock Opname (Hitung)",
        "6. Pengadaan Barang",
        "7. Daftar Stok Barang",
        "8. Daftar Supplier",
        "0. Logout"
    };
    int aktif = 0;
    int pilih;
    do {
        tampilkanSidebarDashboard(sidebar, 9, aktif);
        pilih = bacaAngka("  Pilih menu sidebar [0-8]: ", 0, 8);
        if (pilih >= 1 && pilih <= 8) aktif = pilih - 1;
        bersihkanLayar();

        if (pilih == 1) { menuBarangMasuk(); jeda(); }
        else if (pilih == 2) { menuBarangKeluar(); jeda(); }
        else if (pilih == 3) menuDoPart();
        else if (pilih == 4) menuPermintaanBarang();
        else if (pilih == 5) { menuOpnameInput(); jeda(); }
        else if (pilih == 6) menuPengadaanBarang();
        else if (pilih == 7) { judulMenu("DAFTAR STOK BARANG"); tampilkanTabelBarang(); jeda(); }
        else if (pilih == 8) { judulMenu("DAFTAR SUPPLIER"); tampilkanTabelSupplier(); jeda(); }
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
    }

    return 0;
}
