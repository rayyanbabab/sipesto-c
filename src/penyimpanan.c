#include "sipesto.h"
#include <direct.h>

/* Penyimpanan data di memori saat aplikasi berjalan */
User daftarUser[MAX_DATA];
int jumlahUser = 0;

Barang daftarBarang[MAX_DATA];
int jumlahBarang = 0;

Supplier daftarSupplier[MAX_DATA];
int jumlahSupplier = 0;

TransaksiMasuk daftarMasuk[MAX_DATA];
int jumlahMasuk = 0;

TransaksiKeluar daftarKeluar[MAX_DATA];
int jumlahKeluar = 0;

StockOpname daftarOpname[MAX_DATA];
int jumlahOpname = 0;

PermintaanBarang daftarPermintaan[MAX_DATA];
int jumlahPermintaan = 0;

PengadaanBarang daftarPengadaan[MAX_DATA];
int jumlahPengadaan = 0;

DoPart daftarDoPart[MAX_DATA];
int jumlahDoPart = 0;

Kategori daftarKategori[MAX_DATA];
int jumlahKategori = 0;

User userAktif;

/* Mengisi akun bawaan jika file pengguna.txt belum ada */
static void buatDataAwalUser(void) {
    jumlahUser = 2;

    strcpy(daftarUser[0].username, "kepala");
    strcpy(daftarUser[0].password, "kepala123");
    daftarUser[0].role = ROLE_KEPALA;
    strcpy(daftarUser[0].nama, "Addin Fathan (Kepala Gudang)");

    strcpy(daftarUser[1].username, "staf");
    strcpy(daftarUser[1].password, "staf123");
    daftarUser[1].role = ROLE_STAF;
    strcpy(daftarUser[1].nama, "Kevin Mariola (Staf Gudang)");

    simpanUser();
}

/* Mengisi barang contoh jika file barang.txt belum ada */
static void buatDataAwalBarang(void) {
    jumlahBarang = 3;

    strcpy(daftarBarang[0].kode, "BRG001");
    strcpy(daftarBarang[0].nama, "Kertas HVS A4 80gr");
    strcpy(daftarBarang[0].kategori, "ATK");
    strcpy(daftarBarang[0].satuan, "Rim");
    daftarBarang[0].stok = 50;
    daftarBarang[0].stok_minimum = 10;

    strcpy(daftarBarang[1].kode, "BRG002");
    strcpy(daftarBarang[1].nama, "Tinta Printer Hitam");
    strcpy(daftarBarang[1].kategori, "Elektronik");
    strcpy(daftarBarang[1].satuan, "Botol");
    daftarBarang[1].stok = 15;
    daftarBarang[1].stok_minimum = 5;

    strcpy(daftarBarang[2].kode, "BRG003");
    strcpy(daftarBarang[2].nama, "Kardus Packing Sedang");
    strcpy(daftarBarang[2].kategori, "Logistik");
    strcpy(daftarBarang[2].satuan, "Pcs");
    daftarBarang[2].stok = 100;
    daftarBarang[2].stok_minimum = 20;

    simpanBarang();
}

/* Mengisi supplier contoh jika file supplier.txt belum ada */
static void buatDataAwalSupplier(void) {
    jumlahSupplier = 2;

    strcpy(daftarSupplier[0].kode, "SUP01");
    strcpy(daftarSupplier[0].nama, "PT Mitra Logistik Nusantara");
    strcpy(daftarSupplier[0].kontak, "021-5550101");
    strcpy(daftarSupplier[0].alamat, "Jl. Industri Raya No. 12, Cikarang");

    strcpy(daftarSupplier[1].kode, "SUP02");
    strcpy(daftarSupplier[1].nama, "CV Sumber Makmur ATK");
    strcpy(daftarSupplier[1].kontak, "021-5550202");
    strcpy(daftarSupplier[1].alamat, "Jl. Ahmad Yani No. 45, Bekasi");

    simpanSupplier();
}

/* Mengisi kategori contoh jika file kategori.txt belum ada */
static void buatDataAwalKategori(void) {
    jumlahKategori = 3;

    strcpy(daftarKategori[0].kode, "KAT01");
    strcpy(daftarKategori[0].nama, "ATK");

    strcpy(daftarKategori[1].kode, "KAT02");
    strcpy(daftarKategori[1].nama, "Elektronik");

    strcpy(daftarKategori[2].kode, "KAT03");
    strcpy(daftarKategori[2].nama, "Logistik");

    simpanKategori();
}

/* --- FUNGSI MEMUAT SEMUA FILE SAAT PROGRAM DIBUKA --- */

void muatSemuaData(void) {
    _mkdir("data");
    _mkdir("exports");

    /* 1. Muat Pengguna */
    FILE *fp = fopen("data/pengguna.txt", "r");
    if (fp == NULL) {
        buatDataAwalUser();
    } else {
        jumlahUser = 0;
        while (jumlahUser < MAX_DATA &&
               fscanf(fp, " %31[^|]|%31[^|]|%d|%63[^\n]",
                      daftarUser[jumlahUser].username,
                      daftarUser[jumlahUser].password,
                      &daftarUser[jumlahUser].role,
                      daftarUser[jumlahUser].nama) == 4) {
            jumlahUser++;
        }
        fclose(fp);
    }

    /* 2. Muat Barang */
    fp = fopen("data/barang.txt", "r");
    if (fp == NULL) {
        buatDataAwalBarang();
    } else {
        jumlahBarang = 0;
        while (jumlahBarang < MAX_DATA &&
               fscanf(fp, " %15[^|]|%63[^|]|%31[^|]|%15[^|]|%d|%d",
                      daftarBarang[jumlahBarang].kode,
                      daftarBarang[jumlahBarang].nama,
                      daftarBarang[jumlahBarang].kategori,
                      daftarBarang[jumlahBarang].satuan,
                      &daftarBarang[jumlahBarang].stok,
                      &daftarBarang[jumlahBarang].stok_minimum) == 6) {
            jumlahBarang++;
        }
        fclose(fp);
    }

    /* 3. Muat Supplier */
    fp = fopen("data/supplier.txt", "r");
    if (fp == NULL) {
        buatDataAwalSupplier();
    } else {
        jumlahSupplier = 0;
        while (jumlahSupplier < MAX_DATA &&
               fscanf(fp, " %15[^|]|%63[^|]|%31[^|]|%127[^\n]",
                      daftarSupplier[jumlahSupplier].kode,
                      daftarSupplier[jumlahSupplier].nama,
                      daftarSupplier[jumlahSupplier].kontak,
                      daftarSupplier[jumlahSupplier].alamat) == 4) {
            jumlahSupplier++;
        }
        fclose(fp);
    }

    /* 4. Muat Barang Masuk */
    fp = fopen("data/barang_masuk.txt", "r");
    if (fp != NULL) {
        jumlahMasuk = 0;
        while (jumlahMasuk < MAX_DATA &&
               fscanf(fp, " %19[^|]|%19[^|]|%15[^|]|%d|%15[^|]|%31[^\n]",
                      daftarMasuk[jumlahMasuk].id,
                      daftarMasuk[jumlahMasuk].kode_supplier,
                      daftarMasuk[jumlahMasuk].kode_barang,
                      &daftarMasuk[jumlahMasuk].jumlah,
                      daftarMasuk[jumlahMasuk].tanggal,
                      daftarMasuk[jumlahMasuk].petugas) == 6) {
            jumlahMasuk++;
        }
        fclose(fp);
    }

    /* 5. Muat Barang Keluar */
    fp = fopen("data/barang_keluar.txt", "r");
    if (fp != NULL) {
        jumlahKeluar = 0;
        while (jumlahKeluar < MAX_DATA &&
               fscanf(fp, " %19[^|]|%15[^|]|%63[^|]|%d|%15[^|]|%31[^\n]",
                      daftarKeluar[jumlahKeluar].id,
                      daftarKeluar[jumlahKeluar].kode_barang,
                      daftarKeluar[jumlahKeluar].penerima,
                      &daftarKeluar[jumlahKeluar].jumlah,
                      daftarKeluar[jumlahKeluar].tanggal,
                      daftarKeluar[jumlahKeluar].petugas) == 6) {
            jumlahKeluar++;
        }
        fclose(fp);
    }

    /* 6. Muat Stock Opname */
    fp = fopen("data/stock_opname.txt", "r");
    if (fp != NULL) {
        jumlahOpname = 0;
        while (jumlahOpname < MAX_DATA &&
               fscanf(fp, " %19[^|]|%15[^|]|%d|%d|%d|%127[^|]|%19[^|]|%31[^|]|%15[^|]|%127[^\n]",
                      daftarOpname[jumlahOpname].id,
                      daftarOpname[jumlahOpname].kode_barang,
                      &daftarOpname[jumlahOpname].stok_sistem,
                      &daftarOpname[jumlahOpname].stok_fisik,
                      &daftarOpname[jumlahOpname].selisih,
                      daftarOpname[jumlahOpname].keterangan,
                      daftarOpname[jumlahOpname].status,
                      daftarOpname[jumlahOpname].petugas,
                      daftarOpname[jumlahOpname].tanggal,
                      daftarOpname[jumlahOpname].catatan_kepala) == 10) {
            jumlahOpname++;
        }
        fclose(fp);
    }

    /* 7. Muat Permintaan Barang */
    fp = fopen("data/permintaan_barang.txt", "r");
    if (fp != NULL) {
        jumlahPermintaan = 0;
        while (jumlahPermintaan < MAX_DATA &&
               fscanf(fp, " %19[^|]|%31[^|]|%15[^|]|%d|%127[^|]|%19[^|]|%15[^|]|%127[^\n]",
                      daftarPermintaan[jumlahPermintaan].id,
                      daftarPermintaan[jumlahPermintaan].pemohon,
                      daftarPermintaan[jumlahPermintaan].kode_barang,
                      &daftarPermintaan[jumlahPermintaan].jumlah,
                      daftarPermintaan[jumlahPermintaan].alasan,
                      daftarPermintaan[jumlahPermintaan].status,
                      daftarPermintaan[jumlahPermintaan].tanggal,
                      daftarPermintaan[jumlahPermintaan].catatan_kepala) == 8) {
            jumlahPermintaan++;
        }
        fclose(fp);
    }

    /* 8. Muat Pengadaan Barang */
    fp = fopen("data/pengadaan_barang.txt", "r");
    if (fp != NULL) {
        jumlahPengadaan = 0;
        char baris[512];
        while (jumlahPengadaan < MAX_DATA && fgets(baris, sizeof(baris), fp) != NULL) {
            strcpy(daftarPengadaan[jumlahPengadaan].catatan_kepala, "-");
            int terbaca = sscanf(baris,
                                 " %19[^|]|%31[^|]|%23[^|]|%15[^|]|%63[^|]|%d|%127[^|]|%31[^|]|%15[^|]|%15[^|]|%31[^|\n]|%127[^\n]",
                                 daftarPengadaan[jumlahPengadaan].id,
                                 daftarPengadaan[jumlahPengadaan].pemohon,
                                 daftarPengadaan[jumlahPengadaan].role_pemohon,
                                 daftarPengadaan[jumlahPengadaan].kode_barang,
                                 daftarPengadaan[jumlahPengadaan].nama_barang,
                                 &daftarPengadaan[jumlahPengadaan].jumlah,
                                 daftarPengadaan[jumlahPengadaan].keterangan,
                                 daftarPengadaan[jumlahPengadaan].status,
                                 daftarPengadaan[jumlahPengadaan].tanggal,
                                 daftarPengadaan[jumlahPengadaan].kode_supplier,
                                 daftarPengadaan[jumlahPengadaan].no_surat_jalan,
                                 daftarPengadaan[jumlahPengadaan].catatan_kepala);
            if (terbaca >= 11) {
                jumlahPengadaan++;
            }
        }
        fclose(fp);
    }

    /* 9. Muat DO Part (Barang Daur Ulang) */
    fp = fopen("data/do_part.txt", "r");
    if (fp != NULL) {
        jumlahDoPart = 0;
        while (jumlahDoPart < MAX_DATA &&
               fscanf(fp, " %19[^|]|%15[^|]|%63[^|]|%d|%31[^|]|%127[^|]|%23[^|]|%15[^|]|%31[^\n]",
                      daftarDoPart[jumlahDoPart].id,
                      daftarDoPart[jumlahDoPart].kode_barang,
                      daftarDoPart[jumlahDoPart].nama_barang,
                      &daftarDoPart[jumlahDoPart].jumlah,
                      daftarDoPart[jumlahDoPart].kondisi,
                      daftarDoPart[jumlahDoPart].keterangan,
                      daftarDoPart[jumlahDoPart].status,
                      daftarDoPart[jumlahDoPart].tanggal,
                      daftarDoPart[jumlahDoPart].petugas) == 9) {
            jumlahDoPart++;
        }
        fclose(fp);
    }

    /* 10. Muat Kategori Barang */
    fp = fopen("data/kategori.txt", "r");
    if (fp == NULL) {
        buatDataAwalKategori();
    } else {
        jumlahKategori = 0;
        while (jumlahKategori < MAX_DATA &&
               fscanf(fp, " %15[^|]|%31[^\n]",
                      daftarKategori[jumlahKategori].kode,
                      daftarKategori[jumlahKategori].nama) == 2) {
            jumlahKategori++;
        }
        fclose(fp);
    }
}

/* --- FUNGSI MENYIMPAN DATA KE FILE --- */

void simpanUser(void) {
    FILE *fp = fopen("data/pengguna.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahUser; i++) {
        fprintf(fp, "%s|%s|%d|%s\n",
                daftarUser[i].username, daftarUser[i].password,
                daftarUser[i].role, daftarUser[i].nama);
    }
    fclose(fp);
}

void simpanBarang(void) {
    FILE *fp = fopen("data/barang.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahBarang; i++) {
        fprintf(fp, "%s|%s|%s|%s|%d|%d\n",
                daftarBarang[i].kode, daftarBarang[i].nama,
                daftarBarang[i].kategori, daftarBarang[i].satuan,
                daftarBarang[i].stok, daftarBarang[i].stok_minimum);
    }
    fclose(fp);
}

void simpanSupplier(void) {
    FILE *fp = fopen("data/supplier.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahSupplier; i++) {
        fprintf(fp, "%s|%s|%s|%s\n",
                daftarSupplier[i].kode, daftarSupplier[i].nama,
                daftarSupplier[i].kontak, daftarSupplier[i].alamat);
    }
    fclose(fp);
}

void simpanMasuk(void) {
    FILE *fp = fopen("data/barang_masuk.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahMasuk; i++) {
        fprintf(fp, "%s|%s|%s|%d|%s|%s\n",
                daftarMasuk[i].id, daftarMasuk[i].kode_supplier,
                daftarMasuk[i].kode_barang, daftarMasuk[i].jumlah,
                daftarMasuk[i].tanggal, daftarMasuk[i].petugas);
    }
    fclose(fp);
}

void simpanKeluar(void) {
    FILE *fp = fopen("data/barang_keluar.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahKeluar; i++) {
        fprintf(fp, "%s|%s|%s|%d|%s|%s\n",
                daftarKeluar[i].id, daftarKeluar[i].kode_barang,
                daftarKeluar[i].penerima, daftarKeluar[i].jumlah,
                daftarKeluar[i].tanggal, daftarKeluar[i].petugas);
    }
    fclose(fp);
}

void simpanOpname(void) {
    FILE *fp = fopen("data/stock_opname.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahOpname; i++) {
        fprintf(fp, "%s|%s|%d|%d|%d|%s|%s|%s|%s|%s\n",
                daftarOpname[i].id, daftarOpname[i].kode_barang,
                daftarOpname[i].stok_sistem, daftarOpname[i].stok_fisik,
                daftarOpname[i].selisih, daftarOpname[i].keterangan,
                daftarOpname[i].status, daftarOpname[i].petugas,
                daftarOpname[i].tanggal, daftarOpname[i].catatan_kepala);
    }
    fclose(fp);
}

void simpanPermintaan(void) {
    FILE *fp = fopen("data/permintaan_barang.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahPermintaan; i++) {
        fprintf(fp, "%s|%s|%s|%d|%s|%s|%s|%s\n",
                daftarPermintaan[i].id, daftarPermintaan[i].pemohon,
                daftarPermintaan[i].kode_barang, daftarPermintaan[i].jumlah,
                daftarPermintaan[i].alasan, daftarPermintaan[i].status,
                daftarPermintaan[i].tanggal, daftarPermintaan[i].catatan_kepala);
    }
    fclose(fp);
}

void simpanPengadaan(void) {
    FILE *fp = fopen("data/pengadaan_barang.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahPengadaan; i++) {
        fprintf(fp, "%s|%s|%s|%s|%s|%d|%s|%s|%s|%s|%s|%s\n",
                daftarPengadaan[i].id, daftarPengadaan[i].pemohon,
                daftarPengadaan[i].role_pemohon, daftarPengadaan[i].kode_barang,
                daftarPengadaan[i].nama_barang, daftarPengadaan[i].jumlah,
                daftarPengadaan[i].keterangan, daftarPengadaan[i].status,
                daftarPengadaan[i].tanggal, daftarPengadaan[i].kode_supplier,
                daftarPengadaan[i].no_surat_jalan, daftarPengadaan[i].catatan_kepala);
    }
    fclose(fp);
}

void simpanDoPart(void) {
    FILE *fp = fopen("data/do_part.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahDoPart; i++) {
        fprintf(fp, "%s|%s|%s|%d|%s|%s|%s|%s|%s\n",
                daftarDoPart[i].id, daftarDoPart[i].kode_barang,
                daftarDoPart[i].nama_barang, daftarDoPart[i].jumlah,
                daftarDoPart[i].kondisi, daftarDoPart[i].keterangan,
                daftarDoPart[i].status, daftarDoPart[i].tanggal,
                daftarDoPart[i].petugas);
    }
    fclose(fp);
}

void simpanKategori(void) {
    FILE *fp = fopen("data/kategori.txt", "w");
    if (fp == NULL) return;
    for (int i = 0; i < jumlahKategori; i++) {
        fprintf(fp, "%s|%s\n", daftarKategori[i].kode, daftarKategori[i].nama);
    }
    fclose(fp);
}

/* --- FUNGSI PENCARIAN SEDERHANA --- */

int cariIndexBarang(const char *kode) {
    for (int i = 0; i < jumlahBarang; i++) {
        if (samaTeks(daftarBarang[i].kode, kode)) {
            return i;
        }
    }
    return -1;
}

int cariIndexSupplier(const char *kode) {
    for (int i = 0; i < jumlahSupplier; i++) {
        if (samaTeks(daftarSupplier[i].kode, kode)) {
            return i;
        }
    }
    return -1;
}

int cariIndexKategori(const char *kode) {
    for (int i = 0; i < jumlahKategori; i++) {
        if (samaTeks(daftarKategori[i].kode, kode)) {
            return i;
        }
    }
    return -1;
}
