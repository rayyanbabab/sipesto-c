#include "sipesto.h"

/* Menampilkan header dan isi tabel barang */
static void cetakHeaderTabelBarang(void) {
    printf("  %s%-8s │ %-25s │ %-12s │ %-8s │ %6s │ %6s │ %s%s\n",
           W_CYAN W_TEBAL, "Kode", "Nama Barang", "Kategori", "Satuan", "Stok", "Min", "Status", W_RESET);
    printf("  %s─────────┼───────────────────────────┼──────────────┼──────────┼────────┼────────┼──────────%s\n",
           W_CYAN, W_RESET);
}

static void cetakBarisBarang(Barang b) {
    const char *status = statusStokBarang(b);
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
    while (1) {
        bacaTeks("  Kode Barang (cth: BRG004, kosong=batal): ", baru.kode, sizeof(baru.kode));
        if (baru.kode[0] == '\0') return;
        if (cariIndexBarang(baru.kode) != -1) {
            printf("  [!] Kode barang sudah ada. Gunakan kode lain.\n");
        } else {
            break;
        }
    }
    bacaTeks("  Nama Barang               : ", baru.nama, sizeof(baru.nama));
    if (baru.nama[0] == '\0') strcpy(baru.nama, "Barang Tanpa Nama");

    if (jumlahKategori > 0) {
        printf("  Pilih Kategori (0 = Batal):\n");
        for (int i = 0; i < jumlahKategori; i++) {
            printf("    %d. %s\n", i + 1, daftarKategori[i].nama);
        }
        int pKat = bacaAngka("  Kategori (0-N)            : ", 0, jumlahKategori);
        if (pKat == 0) return;
        strcpy(baru.kategori, daftarKategori[pKat - 1].nama);
    } else {
        strcpy(baru.kategori, "Umum");
    }

    bacaTeks("  Satuan (Pcs/Rim/Box)      : ", baru.satuan, sizeof(baru.satuan));
    if (baru.satuan[0] == '\0') strcpy(baru.satuan, "Pcs");
    baru.stok = bacaAngka("  Stok Awal (-1=batal)      : ", -1, 1000000);
    if (baru.stok == -1) return;
    baru.stok_minimum = bacaAngka("  Batas Stok Min (-1=batal) : ", -1, 1000000);
    if (baru.stok_minimum == -1) return;

    daftarBarang[jumlahBarang] = baru;
    jumlahBarang++;
    simpanBarang();
    printf("  [OK] Barang '%s - %s' berhasil ditambahkan.\n", baru.kode, baru.nama);
}

static void ubahBarang(void) {
    char kode[16];
    tampilkanTabelBarang();
    if (jumlahBarang == 0) return;
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan Kode Barang yang akan diubah (kosongkan untuk batal): ", kode, sizeof(kode));
        if (kode[0] == '\0') return;
        idx = cariIndexBarang(kode);
        if (idx != -1) break;
        printf("  [!] Barang tidak ditemukan. Silakan coba lagi.\n");
    }
    char temp[64];
    printf("  (Kosongkan/tekan Enter jika tidak ingin mengubah)\n");
    bacaTeks("  Nama Baru     : ", temp, sizeof(temp));
    if (temp[0] != '\0') strcpy(daftarBarang[idx].nama, temp);

    if (jumlahKategori > 0) {
        printf("  Kategori Saat Ini: %s\n", daftarBarang[idx].kategori);
        printf("  Pilih Kategori Baru (0 = Tetap):\n");
        for (int i = 0; i < jumlahKategori; i++) {
            printf("    %d. %s\n", i + 1, daftarKategori[i].nama);
        }
        int pKat = bacaAngka("  Kategori (0-N): ", 0, jumlahKategori);
        if (pKat != 0) strcpy(daftarBarang[idx].kategori, daftarKategori[pKat - 1].nama);
    }

    bacaTeks("  Satuan Baru   : ", temp, 16);
    if (temp[0] != '\0') strcpy(daftarBarang[idx].satuan, temp);

    daftarBarang[idx].stok_minimum = bacaAngka("  Batas Stok Minimum Baru: ", 0, 1000000);
    simpanBarang();
    printf("  [OK] Data barang berhasil diubah.\n");
}

static void hapusBarang(void) {
    char kode[16], konfirm[8];
    tampilkanTabelBarang();
    if (jumlahBarang == 0) return;
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan Kode Barang yang akan dihapus (kosongkan untuk batal): ", kode, sizeof(kode));
        if (kode[0] == '\0') return;
        idx = cariIndexBarang(kode);
        if (idx != -1) break;
        printf("  [!] Barang tidak ditemukan. Silakan coba lagi.\n");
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
    while (1) {
        bacaTeks("  Kode Supplier (cth: SUP03, kosong=batal): ", baru.kode, sizeof(baru.kode));
        if (baru.kode[0] == '\0') return;
        if (cariIndexSupplier(baru.kode) != -1) {
            printf("  [!] Kode supplier sudah ada. Gunakan kode lain.\n");
        } else {
            break;
        }
    }
    bacaTeks("  Nama Supplier              : ", baru.nama, sizeof(baru.nama));
    if (baru.nama[0] == '\0') strcpy(baru.nama, "Supplier Baru");
    bacaTeks("  Kontak (Telp/Email)        : ", baru.kontak, sizeof(baru.kontak));
    if (baru.kontak[0] == '\0') strcpy(baru.kontak, "-");
    bacaTeks("  Alamat                     : ", baru.alamat, sizeof(baru.alamat));
    if (baru.alamat[0] == '\0') strcpy(baru.alamat, "-");

    daftarSupplier[jumlahSupplier] = baru;
    jumlahSupplier++;
    simpanSupplier();
    printf("  [OK] Supplier '%s - %s' berhasil ditambahkan.\n", baru.kode, baru.nama);
}

static void ubahSupplier(void) {
    char kode[16], temp[128];
    tampilkanTabelSupplier();
    if (jumlahSupplier == 0) return;
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan Kode Supplier yang akan diubah (kosongkan untuk batal): ", kode, sizeof(kode));
        if (kode[0] == '\0') return;
        idx = cariIndexSupplier(kode);
        if (idx != -1) break;
        printf("  [!] Supplier tidak ditemukan. Silakan coba lagi.\n");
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
    if (jumlahSupplier == 0) return;
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan Kode Supplier yang akan dihapus (kosongkan untuk batal): ", kode, sizeof(kode));
        if (kode[0] == '\0') return;
        idx = cariIndexSupplier(kode);
        if (idx != -1) break;
        printf("  [!] Supplier tidak ditemukan. Silakan coba lagi.\n");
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

/* --- KELOLA MASTER KATEGORI (KEPALA GUDANG) --- */

static void tampilkanTabelKategori(void) {
    if (jumlahKategori == 0) {
        pesanInfo("(Belum ada data kategori)");
        return;
    }
    printf("  %s%-4s │ %-10s │ %-30s%s\n",
           W_CYAN W_TEBAL, "No", "Kode", "Nama Kategori", W_RESET);
    printf("  %s─────┼────────────┼───────────────────────────────%s\n",
           W_CYAN, W_RESET);
    for (int i = 0; i < jumlahKategori; i++) {
        printf("  %-4d %s│%s %-10.10s %s│%s %s\n",
               i + 1, W_CYAN, W_RESET, daftarKategori[i].kode,
               W_CYAN, W_RESET, daftarKategori[i].nama);
    }
}

static void tambahKategori(void) {
    if (jumlahKategori >= MAX_DATA) {
        printf("  [!] Kapasitas data kategori penuh.\n");
        return;
    }
    Kategori baru;
    judulMenu("TAMBAH KATEGORI BARANG");
    while (1) {
        bacaTeks("  Kode Kategori (cth: KAT04, kosong=batal): ", baru.kode, sizeof(baru.kode));
        if (baru.kode[0] == '\0') return;
        if (cariIndexKategori(baru.kode) != -1) {
            printf("  [!] Kode kategori sudah ada. Gunakan kode lain.\n");
        } else {
            break;
        }
    }
    bacaTeks("  Nama Kategori (kosong=batal)            : ", baru.nama, sizeof(baru.nama));
    if (baru.nama[0] == '\0') return;
    daftarKategori[jumlahKategori] = baru;
    jumlahKategori++;
    simpanKategori();
    printf("  [OK] Kategori '%s - %s' berhasil ditambahkan.\n", baru.kode, baru.nama);
}

static void ubahKategori(void) {
    char kode[16], temp[32];
    tampilkanTabelKategori();
    if (jumlahKategori == 0) return;
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan Kode Kategori yang akan diubah (kosongkan untuk batal): ", kode, sizeof(kode));
        if (kode[0] == '\0') return;
        idx = cariIndexKategori(kode);
        if (idx != -1) break;
        printf("  [!] Kategori tidak ditemukan. Silakan coba lagi.\n");
    }
    bacaTeks("  Nama Kategori Baru (Enter = tetap): ", temp, sizeof(temp));
    if (temp[0] != '\0') strcpy(daftarKategori[idx].nama, temp);
    simpanKategori();
    printf("  [OK] Kategori diperbarui.\n");
}

static void hapusKategori(void) {
    char kode[16], konfirm[8];
    tampilkanTabelKategori();
    if (jumlahKategori == 0) return;
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan Kode Kategori yang akan dihapus (kosongkan untuk batal): ", kode, sizeof(kode));
        if (kode[0] == '\0') return;
        idx = cariIndexKategori(kode);
        if (idx != -1) break;
        printf("  [!] Kategori tidak ditemukan. Silakan coba lagi.\n");
    }
    bacaTeks("  Yakin ingin menghapus? (y/n): ", konfirm, sizeof(konfirm));
    if (!samaTeks(konfirm, "y")) {
        printf("  [i] Dibatalkan.\n");
        return;
    }
    for (int i = idx; i < jumlahKategori - 1; i++) {
        daftarKategori[i] = daftarKategori[i + 1];
    }
    jumlahKategori--;
    simpanKategori();
    printf("  [OK] Kategori berhasil dihapus.\n");
}

void menuMasterKategori(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("PENGELOLAAN DATA MASTER KATEGORI");
        printf("  %s1.%s Lihat Daftar Kategori\n", W_CYAN, W_RESET);
        printf("  %s2.%s Tambah Kategori Baru\n", W_CYAN, W_RESET);
        printf("  %s3.%s Ubah Data Kategori\n", W_CYAN, W_RESET);
        printf("  %s4.%s Hapus Kategori\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 4);

        if (pilih == 1) { bersihkanLayar(); judulMenu("DAFTAR KATEGORI BARANG"); tampilkanTabelKategori(); jeda(); }
        else if (pilih == 2) { bersihkanLayar(); tambahKategori(); jeda(); }
        else if (pilih == 3) { bersihkanLayar(); ubahKategori(); jeda(); }
        else if (pilih == 4) { bersihkanLayar(); hapusKategori(); jeda(); }
    } while (pilih != 0);
}

/* --- KELOLA MASTER AKUN (KEPALA GUDANG) --- */

static int cariIndexUser(const char *username) {
    for (int i = 0; i < jumlahUser; i++) {
        if (samaTeks(daftarUser[i].username, username)) return i;
    }
    return -1;
}

static void tampilkanTabelAkun(void) {
    if (jumlahUser == 0) {
        pesanInfo("(Belum ada data akun)");
        return;
    }
    printf("  %s%-4s │ %-16s │ %-30s │ %-15s%s\n",
           W_CYAN W_TEBAL, "No", "Username", "Nama Lengkap", "Role", W_RESET);
    printf("  %s─────┼──────────────────┼────────────────────────────────┼────────────────%s\n",
           W_CYAN, W_RESET);
    for (int i = 0; i < jumlahUser; i++) {
        printf("  %-4d %s│%s %-16.16s %s│%s %-30.30s %s│%s %-15s\n",
               i + 1, W_CYAN, W_RESET, daftarUser[i].username,
               W_CYAN, W_RESET, daftarUser[i].nama,
               W_CYAN, W_RESET, namaPeran(daftarUser[i].role));
    }
}

static void tambahAkun(void) {
    if (jumlahUser >= MAX_DATA) {
        printf("  [!] Kapasitas data akun penuh.\n");
        return;
    }
    User baru;
    judulMenu("TAMBAH AKUN PENGGUNA BARU");
    while (1) {
        bacaTeks("  Username (kosong=batal): ", baru.username, sizeof(baru.username));
        if (baru.username[0] == '\0') return;
        if (cariIndexUser(baru.username) != -1) {
            printf("  [!] Username sudah terdaftar. Gunakan username lain.\n");
        } else {
            break;
        }
    }
    bacaTeks("  Password (kosong=batal): ", baru.password, sizeof(baru.password));
    if (baru.password[0] == '\0') return;
    bacaTeks("  Nama Lengkap          : ", baru.nama, sizeof(baru.nama));
    if (baru.nama[0] == '\0') strcpy(baru.nama, baru.username);

    printf("  Pilih Role (0 = Batal):\n");
    printf("    1. Kepala Gudang\n");
    printf("    2. Staf Gudang\n");
    baru.role = bacaAngka("  Role (0-2)            : ", 0, 2);
    if (baru.role == 0) return;

    daftarUser[jumlahUser] = baru;
    jumlahUser++;
    simpanUser();
    printf("  [OK] Akun '%s' (%s) berhasil ditambahkan.\n", baru.username, namaPeran(baru.role));
}

static void ubahAkun(void) {
    char username[32], temp[64];
    tampilkanTabelAkun();
    if (jumlahUser == 0) return;
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan Username yang akan diubah (kosongkan untuk batal): ", username, sizeof(username));
        if (username[0] == '\0') return;
        idx = cariIndexUser(username);
        if (idx != -1) break;
        printf("  [!] Akun tidak ditemukan. Silakan coba lagi.\n");
    }
    printf("  (Kosongkan/tekan Enter jika tidak ingin mengubah)\n");
    bacaTeks("  Password Baru : ", temp, 32);
    if (temp[0] != '\0') strcpy(daftarUser[idx].password, temp);

    bacaTeks("  Nama Baru     : ", temp, 64);
    if (temp[0] != '\0') strcpy(daftarUser[idx].nama, temp);

    printf("  Role Saat Ini : %s\n", namaPeran(daftarUser[idx].role));
    printf("  Role Baru (1=Kepala Gudang, 2=Staf Gudang, 0=Tetap): ");
    int roleBaru = bacaAngka("", 0, 2);
    if (roleBaru != 0) daftarUser[idx].role = roleBaru;

    if (strcmp(daftarUser[idx].username, userAktif.username) == 0) {
        userAktif = daftarUser[idx];
    }
    simpanUser();
    printf("  [OK] Data akun '%s' berhasil diperbarui.\n", daftarUser[idx].username);
}

static void hapusAkun(void) {
    char username[32], konfirm[8];
    tampilkanTabelAkun();
    if (jumlahUser == 0) return;
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan Username yang akan dihapus (kosongkan untuk batal): ", username, sizeof(username));
        if (username[0] == '\0') return;
        idx = cariIndexUser(username);
        if (idx == -1) {
            printf("  [!] Akun tidak ditemukan. Silakan coba lagi.\n");
        } else if (strcmp(daftarUser[idx].username, userAktif.username) == 0) {
            printf("  [!] Tidak dapat menghapus akun yang sedang login.\n");
        } else {
            break;
        }
    }
    bacaTeks("  Yakin ingin menghapus akun ini? (y/n): ", konfirm, sizeof(konfirm));
    if (!samaTeks(konfirm, "y")) {
        printf("  [i] Dibatalkan.\n");
        return;
    }
    for (int i = idx; i < jumlahUser - 1; i++) {
        daftarUser[i] = daftarUser[i + 1];
    }
    jumlahUser--;
    simpanUser();
    printf("  [OK] Akun berhasil dihapus.\n");
}

void menuMasterAkun(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("PENGELOLAAN DATA MASTER AKUN");
        printf("  %s1.%s Lihat Daftar Akun\n", W_CYAN, W_RESET);
        printf("  %s2.%s Tambah Akun Baru\n", W_CYAN, W_RESET);
        printf("  %s3.%s Ubah Data Akun\n", W_CYAN, W_RESET);
        printf("  %s4.%s Hapus Akun\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 4);

        if (pilih == 1) { bersihkanLayar(); judulMenu("DAFTAR AKUN PENGGUNA"); tampilkanTabelAkun(); jeda(); }
        else if (pilih == 2) { bersihkanLayar(); tambahAkun(); jeda(); }
        else if (pilih == 3) { bersihkanLayar(); ubahAkun(); jeda(); }
        else if (pilih == 4) { bersihkanLayar(); hapusAkun(); jeda(); }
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
        printf("  %s4.%s Filter Stok Menipis / Habis (<= Minimum)\n", W_CYAN, W_RESET);
        printf("  %s5.%s Urutkan Data Stok (Bubble Sort)\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 5);

        if (pilih == 1) {
            judulMenu("SEMUA STOK BARANG");
            tampilkanTabelBarang();
            jeda();
        } else if (pilih == 2) {
            char kat[64];
            bacaTeks("  Masukkan kata kunci (kosong=batal): ", kat, sizeof(kat));
            if (kat[0] == '\0') continue;
            judulMenu("HASIL PENCARIAN");
            cetakHeaderTabelBarang();
            int ketemu = 0;
            for (int i = 0; i < jumlahBarang; i++) {
                if (mengandungTeks(daftarBarang[i].kode, kat) ||
                    mengandungTeks(daftarBarang[i].nama, kat)) {
                    cetakBarisBarang(daftarBarang[i]);
                    ketemu++;
                }
            }
            if (ketemu == 0) printf("  (Data tidak ditemukan)\n");
            jeda();
        } else if (pilih == 3) {
            char kat[32];
            bacaTeks("  Masukkan kategori (kosong=batal): ", kat, sizeof(kat));
            if (kat[0] == '\0') continue;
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
            judulMenu("BARANG DENGAN STOK MENIPIS / HABIS");
            cetakHeaderTabelBarang();
            int ketemu = 0;
            for (int i = 0; i < jumlahBarang; i++) {
                if (daftarBarang[i].stok <= daftarBarang[i].stok_minimum) {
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
            printf("   0. Batal\n");
            int jenis = bacaAngka("  Pilih urutan: ", 0, 3);
            if (jenis == 0) continue;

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
            const char *st = statusStokBarang(b);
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
            const char *st = statusStokBarang(b);
            fprintf(fp, "%s,\"%s\",\"%s\",%s,%d,%d,%s\n",
                    b.kode, b.nama, b.kategori, b.satuan, b.stok, b.stok_minimum, st);
        }
        fclose(fp);
        printf("  [OK] Berhasil diekspor ke exports/laporan_stok.csv\n");
    }
}
