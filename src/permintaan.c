#include "sipesto.h"

/* --- PERMINTAAN BARANG (SESUAI PROPOSAL A.4 & B.4) ---
   - Jika barang terdaftar & stok mencukupi -> dicatat ke Permintaan (siap diproses di Barang Keluar)
   - Jika barang belum ada atau stok tidak mencukupi -> otomatis dicatat sebagai Pengajuan Pengadaan (Menunggu Kepala)
*/

void menuPermintaanBarang(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("MENU PERMINTAAN BARANG");
        printf("  %s1.%s Catat Permintaan Barang (Karyawan / Divisi)\n", W_CYAN, W_RESET);
        printf("  %s2.%s Lihat Daftar Permintaan Barang\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 2);

        if (pilih == 1) {
            tampilkanTabelBarang();
            printf("\n");

            char pemohon[32], kodeInput[16], alasan[128];
            bacaTeks("  Nama Pemohon / Karyawan (kosong=batal): ", pemohon, sizeof(pemohon));
            if (pemohon[0] == '\0') continue;

            bacaTeks("  Kode Barang / 'BARU' (kosong=batal)   : ", kodeInput, sizeof(kodeInput));
            if (kodeInput[0] == '\0') continue;
            int idx = cariIndexBarang(kodeInput);

            if (idx != -1) {
                printf("  Barang                         : %s\n", daftarBarang[idx].nama);
                printf("  Stok tersedia                  : %d %s\n",
                       daftarBarang[idx].stok, daftarBarang[idx].satuan);

                int jumlah = bacaAngka("  Jumlah Dibutuhkan (0=batal)    : ", 0, 1000000);
                if (jumlah == 0) continue;
                bacaTeks("  Alasan / Keterangan            : ", alasan, sizeof(alasan));
                if (alasan[0] == '\0') strcpy(alasan, "Operasional");

                if (jumlah <= daftarBarang[idx].stok) {
                    if (jumlahPermintaan >= MAX_DATA) {
                        printf("  [!] Kapasitas data permintaan penuh.\n");
                        jeda();
                        continue;
                    }
                    PermintaanBarang p;
                    sprintf(p.id, "REQ-%04d", jumlahPermintaan + 1);
                    strcpy(p.pemohon, pemohon);
                    strcpy(p.kode_barang, daftarBarang[idx].kode);
                    p.jumlah = jumlah;
                    strcpy(p.alasan, alasan);
                    strcpy(p.status, "Menunggu Staf");
                    strcpy(p.catatan_kepala, "-");
                    tanggalSekarang(p.tanggal, sizeof(p.tanggal));

                    daftarPermintaan[jumlahPermintaan] = p;
                    jumlahPermintaan++;
                    simpanPermintaan();

                    printf("  [OK] Stok mencukupi! Permintaan '%s' dari %s siap diproses di Barang Keluar.\n",
                           p.id, p.pemohon);
                } else {
                    if (jumlahPengadaan >= MAX_DATA) {
                        printf("  [!] Kapasitas data pengadaan penuh.\n");
                        jeda();
                        continue;
                    }
                    PengadaanBarang pg;
                    sprintf(pg.id, "PRC-%04d", jumlahPengadaan + 1);
                    strcpy(pg.pemohon, userAktif.username);
                    strcpy(pg.role_pemohon, namaPeran(userAktif.role));
                    strcpy(pg.kode_barang, daftarBarang[idx].kode);
                    strcpy(pg.nama_barang, daftarBarang[idx].nama);
                    pg.jumlah = jumlah;
                    strcpy(pg.keterangan, "Untuk ");
                strncat(pg.keterangan, pemohon, 30);
                strcat(pg.keterangan, " - ");
                strncat(pg.keterangan, alasan, 80);
                    strcpy(pg.status, "Menunggu Kepala");
                    tanggalSekarang(pg.tanggal, sizeof(pg.tanggal));
                    strcpy(pg.kode_supplier, "-");
                    strcpy(pg.no_surat_jalan, "-");
                    strcpy(pg.catatan_kepala, "-");

                    daftarPengadaan[jumlahPengadaan] = pg;
                    jumlahPengadaan++;
                    simpanPengadaan();

                    printf("  [i] Stok tidak mencukupi (%d < %d).\n", daftarBarang[idx].stok, jumlah);
                    printf("  [OK] Otomatis dicatat ke Pengadaan Barang '%s' (Status: Menunggu Kepala).\n",
                           pg.id);
                }
            } else {
                if (jumlahPengadaan >= MAX_DATA) {
                    printf("  [!] Kapasitas data pengadaan penuh.\n");
                    jeda();
                    continue;
                }
                PengadaanBarang pg;
                sprintf(pg.id, "PRC-%04d", jumlahPengadaan + 1);
                strcpy(pg.pemohon, userAktif.username);
                strcpy(pg.role_pemohon, namaPeran(userAktif.role));
                strcpy(pg.kode_barang, "BARU");
                bacaTeks("  Nama Barang Baru               : ", pg.nama_barang, sizeof(pg.nama_barang));
                if (pg.nama_barang[0] == '\0') {
                    if (kodeInput[0] != '\0' && !samaTeks(kodeInput, "BARU")) {
                        strncpy(pg.nama_barang, kodeInput, sizeof(pg.nama_barang) - 1);
                        pg.nama_barang[sizeof(pg.nama_barang) - 1] = '\0';
                    } else {
                        strcpy(pg.nama_barang, "Barang Baru");
                    }
                }
                pg.jumlah = bacaAngka("  Jumlah Dibutuhkan (0=batal)    : ", 0, 1000000);
                if (pg.jumlah == 0) continue;
                bacaTeks("  Alasan / Keterangan            : ", alasan, sizeof(alasan));
                if (alasan[0] == '\0') strcpy(alasan, "Operasional");

                strcpy(pg.keterangan, "Untuk ");
                strncat(pg.keterangan, pemohon, 30);
                strcat(pg.keterangan, " - ");
                strncat(pg.keterangan, alasan, 80);
                strcpy(pg.status, "Menunggu Kepala");
                tanggalSekarang(pg.tanggal, sizeof(pg.tanggal));
                strcpy(pg.kode_supplier, "-");
                strcpy(pg.no_surat_jalan, "-");
                strcpy(pg.catatan_kepala, "-");

                daftarPengadaan[jumlahPengadaan] = pg;
                jumlahPengadaan++;
                simpanPengadaan();

                printf("  [i] Barang belum tersedia di Master Gudang.\n");
                printf("  [OK] Otomatis dicatat ke Pengadaan Barang '%s' (Status: Menunggu Kepala).\n",
                       pg.id);
            }
            jeda();
        } else if (pilih == 2) {
            bersihkanLayar();
            judulMenu("DAFTAR PERMINTAAN BARANG");
            if (jumlahPermintaan == 0) {
                pesanInfo("(Belum ada permintaan barang)");
            } else {
                printf("  %s%-8s │ %-15s │ %-8s │ %5s │ %-13s │ %-10s │ %s%s\n",
                       W_CYAN W_TEBAL, "ID", "Pemohon", "Kode", "Jml", "Status", "Tanggal", "Alasan", W_RESET);
                printf("  %s─────────┼─────────────────┼──────────┼───────┼───────────────┼────────────┼────────────────%s\n",
                       W_CYAN, W_RESET);
                for (int i = 0; i < jumlahPermintaan; i++) {
                    PermintaanBarang p = daftarPermintaan[i];
                    printf("  %-8s %s│%s %-15.15s %s│%s %-8.8s %s│%s %5d %s│%s ",
                           p.id, W_CYAN, W_RESET, p.pemohon, W_CYAN, W_RESET,
                           p.kode_barang, W_CYAN, W_RESET, p.jumlah, W_CYAN, W_RESET);
                    cetakStatusBerwarna(p.status, 13);
                    printf(" %s│%s %-10.10s %s│%s %s\n",
                           W_CYAN, W_RESET, p.tanggal, W_CYAN, W_RESET, p.alasan);
                }
            }
            jeda();
        }
    } while (pilih != 0);
}

/* --- PENGADAAN BARANG (2 HAK AKSES: STAF <-> KEPALA -> SUPPLIER) --- */

static void tampilkanDaftarPengadaan(void) {
    judulMenu("DAFTAR PENGADAAN BARANG");
    if (jumlahPengadaan == 0) {
        pesanInfo("(Belum ada data pengadaan)");
        return;
    }
    printf("  %s%-8s │ %-9s │ %-6s │ %-16s │ %4s │ %-5s │ %-19s │ %-10s │ %s%s\n",
           W_CYAN W_TEBAL, "ID", "Pemohon", "Kode", "Nama Barang", "Jml", "Sup", "Status", "Srt Jalan", "Catatan/Alasan", W_RESET);
    printf("  %s─────────┼───────────┼────────┼──────────────────┼──────┼───────┼─────────────────────┼────────────┼─────────────────%s\n",
           W_CYAN, W_RESET);
    for (int i = 0; i < jumlahPengadaan; i++) {
        PengadaanBarang p = daftarPengadaan[i];
        printf("  %-8s %s│%s %-9.9s %s│%s %-6.6s %s│%s %-16.16s %s│%s %4d %s│%s %-5.5s %s│%s ",
               p.id, W_CYAN, W_RESET, p.pemohon, W_CYAN, W_RESET, p.kode_barang,
               W_CYAN, W_RESET, p.nama_barang, W_CYAN, W_RESET, p.jumlah,
               W_CYAN, W_RESET, p.kode_supplier, W_CYAN, W_RESET);
        cetakStatusBerwarna(p.status, 19);
        printf(" %s│%s %-10.10s %s│%s %s\n",
               W_CYAN, W_RESET, p.no_surat_jalan, W_CYAN, W_RESET, p.catatan_kepala);
    }
}

void menuPengadaanBarang(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("PENGADAAN BARANG");
        printf("  %s1.%s Ajukan Permintaan Pengadaan\n", W_CYAN, W_RESET);
        printf("  %s2.%s Lihat Daftar Pengadaan\n", W_CYAN, W_RESET);
        if (userAktif.role == ROLE_STAF) {
            printf("  %s3.%s Konfirmasi Barang Datang / Selesai (Staf)\n", W_CYAN, W_RESET);
        } else if (userAktif.role == ROLE_KEPALA) {
            printf("  %s3.%s ACC / Tolak Pengadaan Staf (Kepala)\n", W_CYAN, W_RESET);
        }
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 3);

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
            strcpy(p.catatan_kepala, "-");

            /* Staf -> Menunggu Kepala, Kepala -> langsung pilih Supplier */
            if (userAktif.role == ROLE_STAF) strcpy(p.status, "Menunggu Kepala");
            else strcpy(p.status, "Dikirim ke Supplier");

            bacaTeks("  Kode Barang / 'BARU' (kosong=batal): ", p.kode_barang, sizeof(p.kode_barang));
            if (p.kode_barang[0] == '\0') continue;
            int idxBrg = cariIndexBarang(p.kode_barang);
            if (idxBrg != -1) {
                strcpy(p.kode_barang, daftarBarang[idxBrg].kode);
                strcpy(p.nama_barang, daftarBarang[idxBrg].nama);
                printf("  Nama Barang: %s\n", p.nama_barang);
            } else {
                bacaTeks("  Nama Barang Baru (kosong=batal)    : ", p.nama_barang, sizeof(p.nama_barang));
                if (p.nama_barang[0] == '\0') continue;
            }

            p.jumlah = bacaAngka("  Jumlah Pengadaan (0=batal)         : ", 0, 1000000);
            if (p.jumlah == 0) continue;
            bacaTeks("  Keterangan          : ", p.keterangan, sizeof(p.keterangan));
            if (p.keterangan[0] == '\0') strcpy(p.keterangan, "-");

            tanggalSekarang(p.tanggal, sizeof(p.tanggal));
            printf("  Tanggal             : %s\n", p.tanggal);

            if (userAktif.role == ROLE_KEPALA) {
                tampilkanTabelSupplier();
                char kodeSup[16];
                int idxSup = -1;
                while (1) {
                    bacaTeks("  Masukkan Kode Supplier tujuan (kosong=batal): ", kodeSup, sizeof(kodeSup));
                    if (kodeSup[0] == '\0') break;
                    idxSup = cariIndexSupplier(kodeSup);
                    if (idxSup != -1) break;
                    printf("  [!] Supplier tidak ditemukan. Silakan coba lagi.\n");
                }
                if (idxSup == -1) {
                    printf("  [i] Pengajuan dibatalkan.\n");
                    jeda();
                    continue;
                }
                strcpy(p.kode_supplier, daftarSupplier[idxSup].kode);
                strcpy(p.catatan_kepala, "Langsung oleh Kepala Gudang");
            }

            daftarPengadaan[jumlahPengadaan] = p;
            jumlahPengadaan++;
            simpanPengadaan();

            if (userAktif.role == ROLE_KEPALA) {
                printf("  [OK] Pengadaan '%s' langsung dikirim ke Supplier %s (Status: %s).\n",
                       p.id, p.kode_supplier, p.status);
            } else {
                printf("  [OK] Pengadaan '%s' disimpan (Status: %s).\n", p.id, p.status);
            }
            jeda();
        } else if (pilih == 2) {
            bersihkanLayar();
            tampilkanDaftarPengadaan();
            jeda();
        } else if (pilih == 3) {
            bersihkanLayar();
            tampilkanDaftarPengadaan();
            if (jumlahPengadaan == 0) { jeda(); continue; }

            char id[20];
            int idx = -1;
            while (1) {
                bacaTeks("\n  Masukkan ID Pengadaan (kosongkan untuk batal): ", id, sizeof(id));
                if (id[0] == '\0') break;
                for (int i = 0; i < jumlahPengadaan; i++) {
                    if (samaTeks(daftarPengadaan[i].id, id)) { idx = i; break; }
                }
                if (idx != -1) break;
                printf("  [!] ID tidak ditemukan. Silakan coba lagi.\n");
            }
            if (idx == -1) continue;

            if (userAktif.role == ROLE_STAF) {
                if (strcmp(daftarPengadaan[idx].status, "Dikirim ke Supplier") == 0 ||
                    strcmp(daftarPengadaan[idx].status, "Dikirim oleh Supplier") == 0) {
                    printf("  1. Konfirmasi Barang Diterima (Input No. Surat Jalan / DO)\n  0. Batal\n");
                    int a = bacaAngka("  Pilih: ", 0, 1);
                    if (a == 1) {
                        bacaTeks("  Nomor Surat Jalan / DO Supplier: ",
                                 daftarPengadaan[idx].no_surat_jalan, 32);
                        if (daftarPengadaan[idx].no_surat_jalan[0] == '\0') {
                            char idSementara[20];
                            strcpy(idSementara, daftarPengadaan[idx].id);
                            sprintf(daftarPengadaan[idx].no_surat_jalan, "SJ-%s", idSementara);
                        }
                        strcpy(daftarPengadaan[idx].status, "Selesai");
                        simpanPengadaan();

                        int idxBrg = cariIndexBarang(daftarPengadaan[idx].kode_barang);
                        if (idxBrg != -1 && jumlahMasuk < MAX_DATA) {
                            daftarBarang[idxBrg].stok += daftarPengadaan[idx].jumlah;

                            TransaksiMasuk m;
                            sprintf(m.id, "IN-%04d", jumlahMasuk + 1);
                            strcpy(m.kode_supplier, daftarPengadaan[idx].kode_supplier);
                            strcpy(m.kode_barang, daftarBarang[idxBrg].kode);
                            m.jumlah = daftarPengadaan[idx].jumlah;
                            tanggalSekarang(m.tanggal, sizeof(m.tanggal));
                            strcpy(m.petugas, userAktif.username);

                            daftarMasuk[jumlahMasuk] = m;
                            jumlahMasuk++;
                            simpanBarang();
                            simpanMasuk();

                            printf("  [OK] Pengadaan selesai! Stok %s +%d otomatis tercatat di Barang Masuk (%s).\n",
                                   daftarBarang[idxBrg].kode, m.jumlah, m.id);
                        } else {
                            printf("  [OK] Pengadaan selesai (Surat Jalan: %s).\n",
                                   daftarPengadaan[idx].no_surat_jalan);
                            printf("  [i] Kode '%s' belum ada di Master Barang. Minta Kepala Gudang daftarkan terlebih dahulu.\n",
                                   daftarPengadaan[idx].kode_barang);
                        }
                    }
                } else {
                    printf("  [i] Status saat ini '%s'. Hanya pengadaan 'Dikirim ke Supplier' yang bisa dikonfirmasi Staf.\n",
                           daftarPengadaan[idx].status);
                }
            } else if (userAktif.role == ROLE_KEPALA) {
                if (strcmp(daftarPengadaan[idx].status, "Menunggu Kepala") != 0) {
                    printf("  [i] Hanya status 'Menunggu Kepala' yang bisa disetujui.\n");
                } else {
                    printf("  1. Setujui & Kirim ke Supplier\n  2. Tolak (Input Alasan Penolakan)\n  0. Batal\n");
                    int a = bacaAngka("  Pilih: ", 0, 2);
                    if (a == 1) {
                        tampilkanTabelSupplier();
                        char kodeSup[16];
                        int idxSup = -1;
                        while (1) {
                            bacaTeks("  Masukkan Kode Supplier tujuan (kosong=batal): ", kodeSup, sizeof(kodeSup));
                            if (kodeSup[0] == '\0') break;
                            idxSup = cariIndexSupplier(kodeSup);
                            if (idxSup != -1) break;
                            printf("  [!] Supplier tidak ditemukan. Silakan coba lagi.\n");
                        }
                        if (idxSup != -1) {
                            bacaTeks("  Catatan Kepala (opsional)    : ",
                                     daftarPengadaan[idx].catatan_kepala, 128);
                            if (daftarPengadaan[idx].catatan_kepala[0] == '\0') {
                                strcpy(daftarPengadaan[idx].catatan_kepala, "Disetujui");
                            }
                            strcpy(daftarPengadaan[idx].kode_supplier, daftarSupplier[idxSup].kode);
                            strcpy(daftarPengadaan[idx].status, "Dikirim ke Supplier");
                            simpanPengadaan();
                            printf("  [OK] Disetujui & dikirim ke Supplier %s.\n",
                                   daftarPengadaan[idx].kode_supplier);
                        }
                    } else if (a == 2) {
                        bacaTeks("  Alasan Penolakan             : ",
                                 daftarPengadaan[idx].catatan_kepala, 128);
                        if (daftarPengadaan[idx].catatan_kepala[0] == '\0') {
                            strcpy(daftarPengadaan[idx].catatan_kepala, "Ditolak");
                        }
                        strcpy(daftarPengadaan[idx].status, "Ditolak");
                        simpanPengadaan();
                        printf("  [OK] Pengadaan ditolak (Alasan: %s). Staf dapat melihat alasan di Daftar Pengadaan.\n",
                               daftarPengadaan[idx].catatan_kepala);
                    }
                }
            }
            jeda();
        }
    } while (pilih != 0);
}
