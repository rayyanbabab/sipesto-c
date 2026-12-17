#include "sipesto.h"

/* --- PERMINTAAN BARANG (KARYAWAN) & PERSETUJUAN (KEPALA GUDANG) --- */

void menuPermintaanKaryawan(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("MENU PERMINTAAN BARANG");
        printf("  %s1.%s Ajukan Permintaan Barang\n", W_CYAN, W_RESET);
        printf("  %s2.%s Lihat Status Permintaan Saya\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 2);

        if (pilih == 1) {
            if (jumlahPermintaan >= MAX_DATA) {
                printf("  [!] Kapasitas penuh.\n");
                jeda();
                continue;
            }
            tampilkanTabelBarang();
            printf("\n");

            PermintaanBarang p;
            sprintf(p.id, "REQ-%04d", jumlahPermintaan + 1);
            strcpy(p.pemohon, userAktif.username);
            strcpy(p.status, "Pending");
            strcpy(p.catatan_kepala, "-");

            bacaTeks("  Kode Barang: ", p.kode_barang, sizeof(p.kode_barang));
            int idx = cariIndexBarang(p.kode_barang);
            if (idx == -1) {
                printf("  [!] Barang tidak ditemukan.\n");
                jeda();
                continue;
            }
            strcpy(p.kode_barang, daftarBarang[idx].kode);
            printf("  Stok tersedia: %d %s\n", daftarBarang[idx].stok, daftarBarang[idx].satuan);

            p.jumlah = bacaAngka("  Jumlah Dibutuhkan    : ", 1, 1000000);
            if (p.jumlah > daftarBarang[idx].stok) {
                printf("  [!] Stok tidak mencukupi. Ajukan pengadaan jika perlu restock.\n");
                jeda();
                continue;
            }
            bacaTeks("  Alasan / Keterangan  : ", p.alasan, sizeof(p.alasan));
            if (p.alasan[0] == '\0') strcpy(p.alasan, "Operasional");

            bacaTeks("  Tanggal (DD-MM-YYYY) : ", p.tanggal, sizeof(p.tanggal));
            if (p.tanggal[0] == '\0') strcpy(p.tanggal, "16-12-2026");

            daftarPermintaan[jumlahPermintaan] = p;
            jumlahPermintaan++;
            simpanPermintaan();

            printf("  [OK] Permintaan '%s' dicatat (Pending Kepala Gudang).\n", p.id);
            jeda();
        } else if (pilih == 2) {
            judulMenu("STATUS PERMINTAAN SAYA");
            int ada = 0;
            for (int i = 0; i < jumlahPermintaan; i++) {
                if (strcmp(daftarPermintaan[i].pemohon, userAktif.username) == 0) {
                    printf("  %s | %s x %d | Status: ",
                           daftarPermintaan[i].id, daftarPermintaan[i].kode_barang,
                           daftarPermintaan[i].jumlah);
                    cetakStatusBerwarna(daftarPermintaan[i].status, 10);
                    printf(" | Catatan: %s\n", daftarPermintaan[i].catatan_kepala);
                    ada = 1;
                }
            }
            if (ada == 0) printf("  (Belum ada permintaan)\n");
            jeda();
        }
    } while (pilih != 0);
}

void menuPersetujuanPermintaan(void) {
    judulMenu("PERSETUJUAN PERMINTAAN BARANG");
    int pending = 0;
    for (int i = 0; i < jumlahPermintaan; i++) {
        if (strcmp(daftarPermintaan[i].status, "Pending") == 0) {
            printf("  %s | %s | %s x %d | %s\n",
                   daftarPermintaan[i].id, daftarPermintaan[i].pemohon,
                   daftarPermintaan[i].kode_barang, daftarPermintaan[i].jumlah,
                   daftarPermintaan[i].alasan);
            pending++;
        }
    }
    if (pending == 0) {
        printf("  (Tidak ada permintaan berstatus Pending)\n");
        return;
    }

    char id[20];
    bacaTeks("\n  Masukkan ID Permintaan (kosongkan untuk batal): ", id, sizeof(id));
    if (id[0] == '\0') return;

    int idx = -1;
    for (int i = 0; i < jumlahPermintaan; i++) {
        if (samaTeks(daftarPermintaan[i].id, id) && strcmp(daftarPermintaan[i].status, "Pending") == 0) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("  [!] ID Permintaan tidak ditemukan.\n");
        return;
    }

    printf("  1. Setujui (Diteruskan ke Staf Gudang)\n");
    printf("  2. Tolak\n");
    printf("  0. Batal\n");
    int aksi = bacaAngka("  Pilih keputusan: ", 0, 2);

    if (aksi == 1) {
        bacaTeks("  Catatan Kepala: ", daftarPermintaan[idx].catatan_kepala, 128);
        if (daftarPermintaan[idx].catatan_kepala[0] == '\0') strcpy(daftarPermintaan[idx].catatan_kepala, "Disetujui");
        strcpy(daftarPermintaan[idx].status, "Disetujui");
        simpanPermintaan();
        printf("  [OK] Permintaan %s disetujui.\n", daftarPermintaan[idx].id);
    } else if (aksi == 2) {
        bacaTeks("  Alasan Penolakan: ", daftarPermintaan[idx].catatan_kepala, 128);
        if (daftarPermintaan[idx].catatan_kepala[0] == '\0') strcpy(daftarPermintaan[idx].catatan_kepala, "Ditolak");
        strcpy(daftarPermintaan[idx].status, "Ditolak");
        simpanPermintaan();
        printf("  [OK] Permintaan %s ditolak.\n", daftarPermintaan[idx].id);
    }
}

/* --- PENGADAAN BARANG 4 TAHAP: KARYAWAN -> STAF -> KEPALA -> SUPPLIER --- */

static void tampilkanDaftarPengadaan(void) {
    judulMenu("DAFTAR PENGADAAN BARANG");
    if (jumlahPengadaan == 0) {
        pesanInfo("(Belum ada data pengadaan)");
        return;
    }
    printf("  %s%-8s │ %-10s │ %-8s │ %-18s │ %5s │ %-7s │ %-21s │ %s%s\n",
           W_CYAN W_TEBAL, "ID", "Pemohon", "Kode", "Nama Barang", "Jml", "Sup", "Status", "Surat Jalan", W_RESET);
    printf("  %s─────────┼────────────┼──────────┼────────────────────┼───────┼─────────┼───────────────────────┼────────────%s\n",
           W_CYAN, W_RESET);
    for (int i = 0; i < jumlahPengadaan; i++) {
        PengadaanBarang p = daftarPengadaan[i];
        printf("  %-8s %s│%s %-10.10s %s│%s %-8.8s %s│%s %-18.18s %s│%s %5d %s│%s %-7.7s %s│%s ",
               p.id, W_CYAN, W_RESET, p.pemohon, W_CYAN, W_RESET, p.kode_barang,
               W_CYAN, W_RESET, p.nama_barang, W_CYAN, W_RESET, p.jumlah,
               W_CYAN, W_RESET, p.kode_supplier, W_CYAN, W_RESET);
        cetakStatusBerwarna(p.status, 21);
        printf(" %s│%s %s\n", W_CYAN, W_RESET, p.no_surat_jalan);
    }
}

void menuPengadaanBarang(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("PERMINTAAN PENGADAAN BARANG");
        printf("  %s1.%s Ajukan Permintaan Pengadaan\n", W_CYAN, W_RESET);
        printf("  %s2.%s Lihat Daftar Pengadaan\n", W_CYAN, W_RESET);
        if (userAktif.role == ROLE_STAF) {
            printf("  %s3.%s Teruskan ke Kepala / Tandai Selesai (Staf)\n", W_CYAN, W_RESET);
        } else if (userAktif.role == ROLE_KEPALA) {
            printf("  %s3.%s Setujui & Kirim ke Supplier (Kepala)\n", W_CYAN, W_RESET);
        }
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        int maks = (userAktif.role == ROLE_KARYAWAN) ? 2 : 3;
        pilih = bacaAngka("  Pilih menu: ", 0, maks);

        if (pilih == 1) {
            if (jumlahPengadaan >= MAX_DATA) {
                printf("  [!] Kapasitas penuh.\n");
                jeda();
                continue;
            }
            PengadaanBarang p;
            sprintf(p.id, "PRC-%04d", jumlahPengadaan + 1);
            strcpy(p.pemohon, userAktif.username);
            strcpy(p.role_pemohon, namaPeran(userAktif.role));
            strcpy(p.kode_supplier, "-");
            strcpy(p.no_surat_jalan, "-");

            /* Karyawan -> Menunggu Staf, sedangkan Staf/Kepala -> Menunggu Kepala */
            if (userAktif.role == ROLE_KARYAWAN) strcpy(p.status, "Menunggu Staf");
            else strcpy(p.status, "Menunggu Kepala");

            bacaTeks("  Kode Barang (atau 'BARU'): ", p.kode_barang, sizeof(p.kode_barang));
            int idxBrg = cariIndexBarang(p.kode_barang);
            if (idxBrg != -1) {
                strcpy(p.kode_barang, daftarBarang[idxBrg].kode);
                strcpy(p.nama_barang, daftarBarang[idxBrg].nama);
                printf("  Nama Barang: %s\n", p.nama_barang);
            } else {
                if (p.kode_barang[0] == '\0') strcpy(p.kode_barang, "BARU");
                bacaTeks("  Nama Barang Baru: ", p.nama_barang, sizeof(p.nama_barang));
                if (p.nama_barang[0] == '\0') strcpy(p.nama_barang, "Barang Baru");
            }

            p.jumlah = bacaAngka("  Jumlah Pengadaan    : ", 1, 1000000);
            bacaTeks("  Keterangan          : ", p.keterangan, sizeof(p.keterangan));
            if (p.keterangan[0] == '\0') strcpy(p.keterangan, "-");

            bacaTeks("  Tanggal (DD-MM-YYYY): ", p.tanggal, sizeof(p.tanggal));
            if (p.tanggal[0] == '\0') strcpy(p.tanggal, "16-12-2026");

            daftarPengadaan[jumlahPengadaan] = p;
            jumlahPengadaan++;
            simpanPengadaan();

            printf("  [OK] Pengadaan '%s' disimpan (Status: %s).\n", p.id, p.status);
            jeda();
        } else if (pilih == 2) {
            tampilkanDaftarPengadaan();
            jeda();
        } else if (pilih == 3 && (userAktif.role == ROLE_STAF || userAktif.role == ROLE_KEPALA)) {
            tampilkanDaftarPengadaan();
            if (jumlahPengadaan == 0) { jeda(); continue; }

            char id[20];
            bacaTeks("\n  Masukkan ID Pengadaan (kosongkan untuk batal): ", id, sizeof(id));
            if (id[0] == '\0') continue;

            int idx = -1;
            for (int i = 0; i < jumlahPengadaan; i++) {
                if (samaTeks(daftarPengadaan[i].id, id)) { idx = i; break; }
            }
            if (idx == -1) {
                printf("  [!] ID tidak ditemukan.\n");
                jeda();
                continue;
            }

            if (userAktif.role == ROLE_STAF) {
                if (strcmp(daftarPengadaan[idx].status, "Menunggu Staf") == 0) {
                    printf("  1. Teruskan ke Kepala Gudang\n  2. Tolak\n  0. Batal\n");
                    int a = bacaAngka("  Pilih: ", 0, 2);
                    if (a == 1) {
                        strcpy(daftarPengadaan[idx].status, "Menunggu Kepala");
                        simpanPengadaan();
                        printf("  [OK] Diteruskan ke Kepala Gudang.\n");
                    } else if (a == 2) {
                        strcpy(daftarPengadaan[idx].status, "Ditolak");
                        simpanPengadaan();
                        printf("  [OK] Pengadaan ditolak.\n");
                    }
                } else if (strcmp(daftarPengadaan[idx].status, "Dikirim oleh Supplier") == 0) {
                    printf("  1. Tandai Selesai (Barang sudah diterima)\n  0. Batal\n");
                    int a = bacaAngka("  Pilih: ", 0, 1);
                    if (a == 1) {
                        strcpy(daftarPengadaan[idx].status, "Selesai");
                        simpanPengadaan();
                        printf("  [OK] Pengadaan Selesai. Silakan catat di menu Barang Masuk.\n");
                    }
                } else {
                    printf("  [i] Status saat ini '%s', tidak perlu aksi Staf.\n", daftarPengadaan[idx].status);
                }
            } else if (userAktif.role == ROLE_KEPALA) {
                if (strcmp(daftarPengadaan[idx].status, "Menunggu Kepala") != 0) {
                    printf("  [i] Hanya status 'Menunggu Kepala' yang bisa disetujui.\n");
                } else {
                    printf("  1. Setujui & Kirim ke Supplier\n  2. Tolak\n  0. Batal\n");
                    int a = bacaAngka("  Pilih: ", 0, 2);
                    if (a == 1) {
                        tampilkanTabelSupplier();
                        char kodeSup[16];
                        bacaTeks("  Masukkan Kode Supplier tujuan: ", kodeSup, sizeof(kodeSup));
                        int idxSup = cariIndexSupplier(kodeSup);
                        if (idxSup == -1) {
                            printf("  [!] Supplier tidak ditemukan.\n");
                        } else {
                            strcpy(daftarPengadaan[idx].kode_supplier, daftarSupplier[idxSup].kode);
                            strcpy(daftarPengadaan[idx].status, "Dikirim ke Supplier");
                            simpanPengadaan();
                            printf("  [OK] Dikirim ke Supplier %s.\n", daftarPengadaan[idx].kode_supplier);
                        }
                    } else if (a == 2) {
                        strcpy(daftarPengadaan[idx].status, "Ditolak");
                        simpanPengadaan();
                        printf("  [OK] Pengadaan ditolak.\n");
                    }
                }
            }
            jeda();
        }
    } while (pilih != 0);
}

/* --- MENU KHUSUS SUPPLIER --- */

void menuPengadaanSupplier(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("MENU SUPPLIER - PENGADAAN BARANG");
        printf("  %s1.%s Lihat Pengadaan Masuk dari Kepala Gudang\n", W_CYAN, W_RESET);
        printf("  %s2.%s Konfirmasi Pengiriman (Input Surat Jalan)\n", W_CYAN, W_RESET);
        printf("  %s3.%s Lihat Semua Riwayat Pengadaan\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 3);

        if (pilih == 1) {
            int ada = 0;
            for (int i = 0; i < jumlahPengadaan; i++) {
                if (strcmp(daftarPengadaan[i].status, "Dikirim ke Supplier") == 0) {
                    printf("  %s | Sup: %s | %s (%s) x %d | %s\n",
                           daftarPengadaan[i].id, daftarPengadaan[i].kode_supplier,
                           daftarPengadaan[i].nama_barang, daftarPengadaan[i].kode_barang,
                           daftarPengadaan[i].jumlah, daftarPengadaan[i].keterangan);
                    ada = 1;
                }
            }
            if (ada == 0) printf("  (Belum ada pengadaan untuk dikirim)\n");
            jeda();
        } else if (pilih == 2) {
            char id[20];
            bacaTeks("  Masukkan ID Pengadaan: ", id, sizeof(id));
            int idx = -1;
            for (int i = 0; i < jumlahPengadaan; i++) {
                if (samaTeks(daftarPengadaan[i].id, id) &&
                    strcmp(daftarPengadaan[i].status, "Dikirim ke Supplier") == 0) {
                    idx = i;
                    break;
                }
            }
            if (idx == -1) {
                printf("  [!] ID Pengadaan tidak ditemukan atau bukan status 'Dikirim ke Supplier'.\n");
                jeda();
                continue;
            }
            bacaTeks("  Nomor Surat Jalan (cth: SJ-001): ", daftarPengadaan[idx].no_surat_jalan, 32);
            if (daftarPengadaan[idx].no_surat_jalan[0] == '\0') {
                char idSementara[20];
                strcpy(idSementara, daftarPengadaan[idx].id);
                sprintf(daftarPengadaan[idx].no_surat_jalan, "SJ-%s", idSementara);
            }
            strcpy(daftarPengadaan[idx].status, "Dikirim oleh Supplier");
            simpanPengadaan();
            printf("  [OK] Pengiriman dikonfirmasi dengan Surat Jalan %s.\n", daftarPengadaan[idx].no_surat_jalan);
            jeda();
        } else if (pilih == 3) {
            tampilkanDaftarPengadaan();
            jeda();
        }
    } while (pilih != 0);
}
