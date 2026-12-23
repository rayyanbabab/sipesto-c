#ifndef SIPESTO_H
#define SIPESTO_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_DATA 200

/* Kode Warna Console (ANSI) */
#define W_RESET   "\033[0m"
#define W_TEBAL   "\033[1m"
#define W_REDUP   "\033[2m"
#define W_CYAN    "\033[96m"
#define W_BIRU_BG "\033[44;97m"
#define W_CYAN_BG "\033[46;30m"
#define W_HIJAU   "\033[92m"
#define W_MERAH   "\033[91m"
#define W_KUNING  "\033[93m"
#define W_PUTIH   "\033[97m"

/* Kode Peran Pengguna (2 Hak Akses: Kepala Gudang & Staf Gudang) */
#define ROLE_KEPALA   1
#define ROLE_STAF     2

/* --- STRUKTUR DATA --- */

typedef struct {
    char username[32];
    char password[32];
    int role;
    char nama[64];
} User;

typedef struct {
    char kode[16];
    char nama[32];
} Kategori;

typedef struct {
    char kode[16];
    char nama[64];
    char kategori[32];
    char satuan[16];
    int stok;
    int stok_minimum;
} Barang;

typedef struct {
    char kode[16];
    char nama[64];
    char kontak[32];
    char alamat[128];
} Supplier;

typedef struct {
    char id[20];
    char kode_supplier[20];
    char kode_barang[16];
    int jumlah;
    char tanggal[16];
    char petugas[32];
} TransaksiMasuk;

typedef struct {
    char id[20];
    char kode_barang[16];
    char penerima[64];
    int jumlah;
    char tanggal[16];
    char petugas[32];
} TransaksiKeluar;

typedef struct {
    char id[20];
    char kode_barang[16];
    int stok_sistem;
    int stok_fisik;
    int selisih;
    char keterangan[128];
    char status[20];
    char petugas[32];
    char tanggal[16];
    char catatan_kepala[128];
} StockOpname;

typedef struct {
    char id[20];
    char pemohon[32];
    char kode_barang[16];
    int jumlah;
    char alasan[128];
    char status[20];
    char tanggal[16];
    char catatan_kepala[128];
} PermintaanBarang;

typedef struct {
    char id[20];
    char pemohon[32];
    char role_pemohon[24];
    char kode_barang[16];
    char nama_barang[64];
    int jumlah;
    char keterangan[128];
    char status[32];
    char tanggal[16];
    char kode_supplier[16];
    char no_surat_jalan[32];
    char catatan_kepala[128];
} PengadaanBarang;

typedef struct {
    char id[20];
    char kode_barang[16];
    char nama_barang[64];
    int jumlah;
    char kondisi[32];
    char keterangan[128];
    char status[24];
    char tanggal[16];
    char petugas[32];
} DoPart;

/* --- VARIABEL GLOBAL (MENYIMPAN DATA SELAMA PROGRAM BERJALAN) --- */
extern User daftarUser[MAX_DATA];
extern int jumlahUser;

extern Barang daftarBarang[MAX_DATA];
extern int jumlahBarang;

extern Supplier daftarSupplier[MAX_DATA];
extern int jumlahSupplier;

extern TransaksiMasuk daftarMasuk[MAX_DATA];
extern int jumlahMasuk;

extern TransaksiKeluar daftarKeluar[MAX_DATA];
extern int jumlahKeluar;

extern StockOpname daftarOpname[MAX_DATA];
extern int jumlahOpname;

extern PermintaanBarang daftarPermintaan[MAX_DATA];
extern int jumlahPermintaan;

extern PengadaanBarang daftarPengadaan[MAX_DATA];
extern int jumlahPengadaan;

extern DoPart daftarDoPart[MAX_DATA];
extern int jumlahDoPart;

extern Kategori daftarKategori[MAX_DATA];
extern int jumlahKategori;

extern User userAktif;

/* --- FUNGSI BANTU (bantuan.c) --- */
void bacaTeks(const char *pesan, char *hasil, int ukuran);
int bacaAngka(const char *pesan, int min, int max);
void jeda(void);
void judulMenu(const char *judul);
void pesanSukses(const char *teks);
void pesanError(const char *teks);
void pesanInfo(const char *teks);
void cetakStatusBerwarna(const char *status, int lebar);
const char *namaPeran(int role);
void tanggalSekarang(char *hasil, int ukuran);
const char *statusStokBarang(Barang b);
int samaTeks(const char *a, const char *b);
int mengandungTeks(const char *teks, const char *cari);

/* --- PENYIMPANAN FILE (penyimpanan.c) --- */
void muatSemuaData(void);
void simpanUser(void);
void simpanBarang(void);
void simpanSupplier(void);
void simpanMasuk(void);
void simpanKeluar(void);
void simpanOpname(void);
void simpanPermintaan(void);
void simpanPengadaan(void);
void simpanDoPart(void);
void simpanKategori(void);
int cariIndexBarang(const char *kode);
int cariIndexSupplier(const char *kode);
int cariIndexKategori(const char *kode);

/* --- LOGIN (login.c) --- */
int prosesLogin(void);

/* --- TAMPILAN SIDEBAR & FULLSCREEN (tampilan.c) --- */
void mulaiModeFullscreen(void);
void bersihkanLayar(void);
void tampilkanSidebarDashboard(const char *menu[], int totalMenu, int menuAktif);

/* --- MASTER & LAPORAN (data_master.c) --- */
void tampilkanTabelBarang(void);
void tampilkanTabelSupplier(void);
void menuMasterBarang(void);
void menuMasterSupplier(void);
void menuMasterKategori(void);
void menuMasterAkun(void);
void menuLaporanStok(void);
void menuEksporLaporan(void);

/* --- TRANSAKSI & OPNAME (transaksi.c) --- */
void menuBarangMasuk(void);
void menuBarangKeluar(void);
void menuOpnameInput(void);
void menuOpnamePersetujuan(void);
void menuRiwayatAktivitas(void);
void menuDoPart(void);

/* --- PERMINTAAN & PENGADAAN (permintaan.c) --- */
void menuPermintaanBarang(void);
void menuPengadaanBarang(void);

#endif
