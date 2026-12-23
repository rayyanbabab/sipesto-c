#include "sipesto.h"
#include <windows.h>

/* Mengaktifkan UTF-8, warna terminal ANSI, dan mode jendela penuh (fullscreen) */
void mulaiModeFullscreen(void) {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE) {
        DWORD mode = 0;
        if (GetConsoleMode(hOut, &mode)) {
            SetConsoleMode(hOut, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
        }
    }

    HWND jendela = GetConsoleWindow();
    if (jendela != NULL) {
        ShowWindow(jendela, SW_MAXIMIZE);
    }
}

/* Membersihkan layar terminal */
void bersihkanLayar(void) {
    printf("\033[2J\033[H");
    fflush(stdout);
}

/* Mengambil ukuran lebar dan tinggi console saat ini */
static void ambilUkuranLayar(int *lebar, int *tinggi) {
    *lebar = 120;
    *tinggi = 30;
    CONSOLE_SCREEN_BUFFER_INFO info;
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    if (hOut != INVALID_HANDLE_VALUE && GetConsoleScreenBufferInfo(hOut, &info)) {
        int l = info.srWindow.Right - info.srWindow.Left + 1;
        int t = info.srWindow.Bottom - info.srWindow.Top + 1;
        if (l >= 96) *lebar = l;
        if (t >= 20) *tinggi = t;
    }
}

/* Mencetak karakter berulang kali untuk garis atau spasi */
static void cetakGaris(const char *simbol, int jumlah) {
    for (int i = 0; i < jumlah; i++) {
        printf("%s", simbol);
    }
}

/* Menampilkan tampilan utama 2 kolom berwarna: Sidebar Kiri + Dashboard Kanan */
void tampilkanSidebarDashboard(const char *menu[], int totalMenu, int menuAktif) {
    bersihkanLayar();

    int lebarLayar, tinggiLayar;
    ambilUkuranLayar(&lebarLayar, &tinggiLayar);

    int lebarSidebar = 30;
    int lebarKanan = lebarLayar - lebarSidebar - 8;
    if (lebarKanan < 62) lebarKanan = 62;
    int isiKananLebar = lebarKanan - 2;

    int tinggiPanel = tinggiLayar - 10;
    if (tinggiPanel < 13) tinggiPanel = 13;
    if (tinggiPanel > 26) tinggiPanel = 26;

    /* Hitung ringkasan data gudang */
    int stokMenipis = 0;
    for (int i = 0; i < jumlahBarang; i++) {
        if (daftarBarang[i].stok <= daftarBarang[i].stok_minimum) stokMenipis++;
    }
    int opnamePending = 0;
    for (int i = 0; i < jumlahOpname; i++) {
        if (strcmp(daftarOpname[i].status, "Pending") == 0) opnamePending++;
    }
    int mintaPending = 0;
    for (int i = 0; i < jumlahPermintaan; i++) {
        if (strcmp(daftarPermintaan[i].status, "Menunggu Staf") == 0 ||
            strcmp(daftarPermintaan[i].status, "Pending") == 0 ||
            strcmp(daftarPermintaan[i].status, "Disetujui") == 0) mintaPending++;
    }
    int pengadaanAktif = 0;
    for (int i = 0; i < jumlahPengadaan; i++) {
        if (strcmp(daftarPengadaan[i].status, "Selesai") != 0 &&
            strcmp(daftarPengadaan[i].status, "Ditolak") != 0) pengadaanAktif++;
    }
    int doPartAktif = 0;
    for (int i = 0; i < jumlahDoPart; i++) {
        if (strcmp(daftarDoPart[i].status, "Siap Daur Ulang") == 0) doPartAktif++;
    }

    /* 1. Top Bar Berwarna */
    char tglHariIni[16];
    tanggalSekarang(tglHariIni, sizeof(tglHariIni));
    printf("%s  SIPESTO-C  %s %s Sistem Pengelolaan Stok Gudang%s",
           W_BIRU_BG W_TEBAL, W_RESET, W_CYAN W_TEBAL, W_RESET);
    printf("   |   User: %s%s%s (%s%s%s)   |   %s%s%s\n\n",
           W_HIJAU W_TEBAL, userAktif.nama, W_RESET,
           W_KUNING, namaPeran(userAktif.role), W_RESET,
           W_PUTIH, tglHariIni, W_RESET);

    /* 2. Garis Atas Kedua Kotak */
    printf("%s┌", W_CYAN); cetakGaris("─", lebarSidebar); printf("┐  ┌");
    cetakGaris("─", lebarKanan); printf("┐%s\n", W_RESET);

    /* 3. Judul Kolom Sidebar & Dashboard */
    printf("%s│%s %s%-*s%s %s│  │%s %s%-*s%s %s│%s\n",
           W_CYAN, W_RESET, W_KUNING W_TEBAL, lebarSidebar - 2, "MENU NAVIGASI", W_RESET, W_CYAN,
           W_RESET, W_KUNING W_TEBAL, isiKananLebar, "DASHBOARD & RINGKASAN GUDANG", W_RESET, W_CYAN, W_RESET);

    /* 4. Garis Pemisah Header */
    printf("%s├", W_CYAN); cetakGaris("─", lebarSidebar); printf("┤  ├");
    cetakGaris("─", lebarKanan); printf("┤%s\n", W_RESET);

    /* 5. Isi Baris per Baris */
    for (int baris = 0; baris < tinggiPanel; baris++) {
        /* --- Kolom Kiri: Sidebar --- */
        if (baris < totalMenu) {
            if (baris == menuAktif) {
                printf("%s│%s%s %-*s %s%s│  ",
                       W_CYAN, W_RESET, W_BIRU_BG W_TEBAL,
                       lebarSidebar - 2, menu[baris],
                       W_RESET, W_CYAN);
            } else if (menu[baris][0] == '0' && menu[baris][1] == '.') {
                printf("%s│%s %s%-*s%s %s│  ",
                       W_CYAN, W_RESET, W_MERAH,
                       lebarSidebar - 2, menu[baris],
                       W_RESET, W_CYAN);
            } else {
                printf("%s│%s %-*s %s│  ",
                       W_CYAN, W_RESET,
                       lebarSidebar - 2, menu[baris],
                       W_CYAN);
            }
        } else {
            printf("%s│%s %-*s %s│  ", W_CYAN, W_RESET, lebarSidebar - 2, "", W_CYAN);
        }

        /* --- Kolom Kanan: Dashboard Berwarna (Lebar Terjaga Rapi) --- */
        if (baris == 0) {
            char kpiPolos[128];
            sprintf(kpiPolos, "Barang:%-2d | Menipis:%-2d | Opname:%-2d | Minta:%-2d | Pengadaan:%-2d | DO:%-2d",
                    jumlahBarang, stokMenipis, opnamePending, mintaPending, pengadaanAktif, doPartAktif);
            int sisa = isiKananLebar - (int)strlen(kpiPolos);
            if (sisa < 0) sisa = 0;

            const char *warnaStok = W_HIJAU W_TEBAL;
            if (stokMenipis > 0) warnaStok = W_MERAH W_TEBAL;

            const char *warnaOpname = W_HIJAU;
            if (opnamePending > 0) warnaOpname = W_KUNING W_TEBAL;

            const char *warnaMinta = W_HIJAU;
            if (mintaPending > 0) warnaMinta = W_KUNING W_TEBAL;

            const char *warnaDo = W_HIJAU;
            if (doPartAktif > 0) warnaDo = W_KUNING W_TEBAL;

            printf("%s│%s Barang:%s%-2d%s | Menipis:%s%-2d%s | Opname:%s%-2d%s | Minta:%s%-2d%s | Pengadaan:%s%-2d%s | DO:%s%-2d%s",
                   W_CYAN, W_RESET,
                   W_PUTIH W_TEBAL, jumlahBarang, W_RESET,
                   warnaStok, stokMenipis, W_RESET,
                   warnaOpname, opnamePending, W_RESET,
                   warnaMinta, mintaPending, W_RESET,
                   W_CYAN W_TEBAL, pengadaanAktif, W_RESET,
                   warnaDo, doPartAktif, W_RESET);
            cetakGaris(" ", sisa);
            printf(" %s│%s\n", W_CYAN, W_RESET);
        } else if (baris == 1) {
            printf("%s├", W_CYAN); cetakGaris("─", lebarKanan); printf("┤%s\n", W_RESET);
        } else if (baris == 2) {
            int wNama = isiKananLebar - 42;
            printf("%s│%s %s%-8s %-*s %-11s %5s %5s %-8s%s %s│%s\n",
                   W_CYAN, W_RESET, W_CYAN W_TEBAL,
                   "Kode", wNama, "Nama Barang", "Kategori", "Stok", "Min", "Status",
                   W_RESET, W_CYAN, W_RESET);
        } else if (baris == tinggiPanel - 1) {
            printf("%s│%s %s%-*s%s %s│%s\n",
                   W_CYAN, W_RESET, W_REDUP,
                   isiKananLebar,
                   "Pilih nomor menu pada sidebar di kiri untuk membuka fitur.",
                   W_RESET, W_CYAN, W_RESET);
        } else {
            int idxData = baris - 3;
            int wNama = isiKananLebar - 42;
            if (idxData < jumlahBarang) {
                Barang b = daftarBarang[idxData];
                const char *st = statusStokBarang(b);
                printf("%s│%s %-8.8s %-*.*s %-11.11s %5d %5d ",
                       W_CYAN, W_RESET, b.kode, wNama, wNama, b.nama, b.kategori,
                       b.stok, b.stok_minimum);
                cetakStatusBerwarna(st, 8);
                printf(" %s│%s\n", W_CYAN, W_RESET);
            } else {
                printf("%s│%s %-*s %s│%s\n", W_CYAN, W_RESET, isiKananLebar, "", W_CYAN, W_RESET);
            }
        }
    }

    /* 6. Garis Penutup Bawah Kedua Kotak */
    printf("%s└", W_CYAN); cetakGaris("─", lebarSidebar); printf("┘  └");
    cetakGaris("─", lebarKanan); printf("┘%s\n\n", W_RESET);
}
