#include "sipesto.h"

/* --- TRANSAKSI BARANG MASUK (STAF GUDANG) --- */

void menuBarangMasuk(void) {
    if (jumlahMasuk >= MAX_DATA) {
        printf("  [!] Kapasitas riwayat barang masuk penuh.\n");
        return;
    }

    judulMenu("TRANSAKSI BARANG MASUK (INBOUND)");
    printf("  Daftar Supplier:\n");
    tampilkanTabelSupplier();
    printf("\n  Daftar Barang:\n");
    tampilkanTabelBarang();
    printf("\n");

    TransaksiMasuk m;
    sprintf(m.id, "IN-%04d", jumlahMasuk + 1);
    strcpy(m.petugas, userAktif.username);

    int idxSup = -1;
    while (1) {
        bacaTeks("  Kode Supplier (cth: SUP01, kosong=batal): ", m.kode_supplier, sizeof(m.kode_supplier));
        if (m.kode_supplier[0] == '\0') return;
        idxSup = cariIndexSupplier(m.kode_supplier);
        if (idxSup != -1) break;
        printf("  [!] Kode supplier tidak terdaftar. Silakan coba lagi.\n");
    }
    strcpy(m.kode_supplier, daftarSupplier[idxSup].kode);

    int idxBrg = -1;
    while (1) {
        bacaTeks("  Kode Barang (cth: BRG001, kosong=batal) : ", m.kode_barang, sizeof(m.kode_barang));
        if (m.kode_barang[0] == '\0') return;
        idxBrg = cariIndexBarang(m.kode_barang);
        if (idxBrg != -1) break;
        printf("  [!] Kode barang tidak ditemukan. Silakan coba lagi.\n");
    }
    strcpy(m.kode_barang, daftarBarang[idxBrg].kode);

    m.jumlah = bacaAngka("  Jumlah Barang Diterima (0=batal)       : ", 0, 1000000);
    if (m.jumlah == 0) return;
    tanggalSekarang(m.tanggal, sizeof(m.tanggal));
    printf("  Tanggal                      : %s\n", m.tanggal);

    /* Tambah stok barang di data master */
    daftarBarang[idxBrg].stok += m.jumlah;
    daftarMasuk[jumlahMasuk] = m;
    jumlahMasuk++;

    simpanBarang();
    simpanMasuk();

    printf("\n  --- BUKTI PENERIMAAN BARANG ---\n");
    printf("  ID Transaksi : %s\n", m.id);
    printf("  Supplier     : %s - %s\n", daftarSupplier[idxSup].kode, daftarSupplier[idxSup].nama);
    printf("  Barang       : %s - %s\n", daftarBarang[idxBrg].kode, daftarBarang[idxBrg].nama);
    printf("  Jumlah Masuk : +%d %s\n", m.jumlah, daftarBarang[idxBrg].satuan);
    printf("  Stok Terbaru : %d %s\n", daftarBarang[idxBrg].stok, daftarBarang[idxBrg].satuan);
    printf("  -------------------------------\n");
}

/* --- TRANSAKSI BARANG KELUAR (STAF GUDANG) --- */

void menuBarangKeluar(void) {
    if (jumlahKeluar >= MAX_DATA) {
        printf("  [!] Kapasitas riwayat barang keluar penuh.\n");
        return;
    }

    judulMenu("TRANSAKSI BARANG KELUAR (OUTBOUND)");

    /* Tampilkan permintaan barang yang siap diproses Staf Gudang */
    int adaSiap = 0;
    for (int i = 0; i < jumlahPermintaan; i++) {
        if (strcmp(daftarPermintaan[i].status, "Menunggu Staf") == 0 ||
            strcmp(daftarPermintaan[i].status, "Disetujui") == 0) {
            if (adaSiap == 0) {
                printf("  [i] Permintaan Barang Siap Diproses:\n");
                adaSiap = 1;
            }
            printf("   - %s | Pemohon: %s | %s x %d\n",
                   daftarPermintaan[i].id, daftarPermintaan[i].pemohon,
                   daftarPermintaan[i].kode_barang, daftarPermintaan[i].jumlah);
        }
    }
    if (adaSiap) printf("\n");

    tampilkanTabelBarang();
    printf("\n");

    char idMinta[20];
    int idxMinta = -1;
    while (1) {
        bacaTeks("  ID Permintaan (kosongkan jika langsung): ", idMinta, sizeof(idMinta));
        if (idMinta[0] == '\0') break;
        for (int i = 0; i < jumlahPermintaan; i++) {
            if (samaTeks(daftarPermintaan[i].id, idMinta) &&
                (strcmp(daftarPermintaan[i].status, "Menunggu Staf") == 0 ||
                 strcmp(daftarPermintaan[i].status, "Disetujui") == 0)) {
                idxMinta = i;
                break;
            }
        }
        if (idxMinta != -1) break;
        printf("  [!] ID Permintaan tidak ditemukan atau sudah diproses. Silakan coba lagi.\n");
    }

    TransaksiKeluar k;
    sprintf(k.id, "OUT-%04d", jumlahKeluar + 1);
    strcpy(k.petugas, userAktif.username);

    int idxBrg = -1;
    if (idxMinta != -1) {
        strcpy(k.kode_barang, daftarPermintaan[idxMinta].kode_barang);
        strcpy(k.penerima, daftarPermintaan[idxMinta].pemohon);
        k.jumlah = daftarPermintaan[idxMinta].jumlah;
        idxBrg = cariIndexBarang(k.kode_barang);
        printf("  Barang: %s | Penerima: %s | Jumlah: %d\n", k.kode_barang, k.penerima, k.jumlah);
        if (idxBrg == -1) {
            printf("  [!] Kode barang tidak ditemukan.\n");
            return;
        }
        if (k.jumlah > daftarBarang[idxBrg].stok) {
            printf("  [!] Stok tidak mencukupi! Sisa stok: %d %s.\n",
                   daftarBarang[idxBrg].stok, daftarBarang[idxBrg].satuan);
            return;
        }
    } else {
        while (1) {
            bacaTeks("  Kode Barang (kosong=batal): ", k.kode_barang, sizeof(k.kode_barang));
            if (k.kode_barang[0] == '\0') return;
            idxBrg = cariIndexBarang(k.kode_barang);
            if (idxBrg == -1) {
                printf("  [!] Kode barang tidak ditemukan. Silakan coba lagi.\n");
            } else if (daftarBarang[idxBrg].stok <= 0) {
                printf("  [!] Stok '%s' habis (0). Pilih barang lain.\n", daftarBarang[idxBrg].nama);
            } else {
                break;
            }
        }
        bacaTeks("  Tujuan / Nama Penerima    : ", k.penerima, sizeof(k.penerima));
        if (k.penerima[0] == '\0') strcpy(k.penerima, "-");
        printf("  Stok tersedia: %d %s\n", daftarBarang[idxBrg].stok, daftarBarang[idxBrg].satuan);
        k.jumlah = bacaAngka("  Jumlah Barang Keluar (0=batal): ", 0, daftarBarang[idxBrg].stok);
        if (k.jumlah == 0) return;
    }
    strcpy(k.kode_barang, daftarBarang[idxBrg].kode);

    tanggalSekarang(k.tanggal, sizeof(k.tanggal));
    printf("  Tanggal                  : %s\n", k.tanggal);

    /* Kurangi stok barang */
    daftarBarang[idxBrg].stok -= k.jumlah;
    daftarKeluar[jumlahKeluar] = k;
    jumlahKeluar++;

    if (idxMinta != -1) {
        strcpy(daftarPermintaan[idxMinta].status, "Diproses");
        simpanPermintaan();
    }

    simpanBarang();
    simpanKeluar();

    printf("\n  --- BUKTI PENGELUARAN BARANG ---\n");
    printf("  ID Transaksi  : %s\n", k.id);
    printf("  Barang        : %s - %s\n", daftarBarang[idxBrg].kode, daftarBarang[idxBrg].nama);
    printf("  Penerima      : %s\n", k.penerima);
    printf("  Jumlah Keluar : -%d %s\n", k.jumlah, daftarBarang[idxBrg].satuan);
    printf("  Sisa Stok     : %d %s\n", daftarBarang[idxBrg].stok, daftarBarang[idxBrg].satuan);
    printf("  --------------------------------\n");

    /* Peringatan jika stok berada di bawah batas minimum */
    if (daftarBarang[idxBrg].stok == 0) {
        printf("\n  %s[PERINGATAN - STOK HABIS!]%s\n", W_MERAH W_TEBAL, W_RESET);
        printf("  %sStok '%s' sekarang 0 (HABIS)! Segera ajukan pengadaan.%s\n",
               W_MERAH, daftarBarang[idxBrg].nama, W_RESET);
    } else if (daftarBarang[idxBrg].stok <= daftarBarang[idxBrg].stok_minimum) {
        printf("\n  %s[PERINGATAN - LOW STOCK ALERT]%s\n", W_KUNING W_TEBAL, W_RESET);
        printf("  %sStok '%s' (%d) menyentuh/di bawah batas minimum (%d)!%s\n",
               W_KUNING, daftarBarang[idxBrg].nama, daftarBarang[idxBrg].stok,
               daftarBarang[idxBrg].stok_minimum, W_RESET);
    }
}

/* --- STOCK OPNAME: INPUT STAF & PERSETUJUAN KEPALA --- */

void menuOpnameInput(void) {
    judulMenu("STOCK OPNAME (INPUT STOK FISIK)");

    for (int i = 0; i < jumlahOpname; i++) {
        if (strcmp(daftarOpname[i].status, "Ditolak") == 0) {
            printf("  [!] Ditolak (Hitung Ulang): %s | %s | Catatan: %s\n",
                   daftarOpname[i].id, daftarOpname[i].kode_barang, daftarOpname[i].catatan_kepala);
        }
    }

    if (jumlahOpname >= MAX_DATA) {
        printf("  [!] Kapasitas stock opname penuh.\n");
        return;
    }

    tampilkanTabelBarang();
    printf("\n");

    char kode[16];
    int idx = -1;
    while (1) {
        bacaTeks("  Masukkan Kode Barang (kosongkan untuk batal): ", kode, sizeof(kode));
        if (kode[0] == '\0') return;
        idx = cariIndexBarang(kode);
        if (idx != -1) break;
        printf("  [!] Barang tidak ditemukan. Silakan coba lagi.\n");
    }

    StockOpname o;
    sprintf(o.id, "OPN-%04d", jumlahOpname + 1);
    strcpy(o.kode_barang, daftarBarang[idx].kode);
    o.stok_sistem = daftarBarang[idx].stok;
    strcpy(o.petugas, userAktif.username);
    strcpy(o.status, "Pending");
    strcpy(o.catatan_kepala, "-");

    printf("  Barang      : %s\n", daftarBarang[idx].nama);
    printf("  Stok Sistem : %d\n", o.stok_sistem);

    o.stok_fisik = bacaAngka("  Stok Fisik (-1=batal): ", -1, 1000000);
    if (o.stok_fisik == -1) return;
    o.selisih = o.stok_fisik - o.stok_sistem;
    printf("  Selisih     : %+d\n", o.selisih);

    if (o.selisih == 0) {
        strcpy(o.keterangan, "Tidak ada selisih");
        strcpy(o.status, "Disetujui");
        strcpy(o.catatan_kepala, "Otomatis (tanpa selisih)");
    } else {
        bacaTeks("  Keterangan Selisih   : ", o.keterangan, sizeof(o.keterangan));
        if (o.keterangan[0] == '\0') strcpy(o.keterangan, "-");
    }

    tanggalSekarang(o.tanggal, sizeof(o.tanggal));
    printf("  Tanggal     : %s\n", o.tanggal);

    daftarOpname[jumlahOpname] = o;
    jumlahOpname++;
    simpanOpname();

    if (o.selisih == 0) {
        printf("  [OK] Tidak ada selisih. Data opname '%s' langsung tercatat (Status: Disetujui).\n", o.id);
    } else {
        printf("  [OK] Data opname '%s' disimpan (Status: Pending Kepala Gudang).\n", o.id);
    }
}

void menuOpnamePersetujuan(void) {
    judulMenu("PERSETUJUAN STOCK OPNAME");
    int pending = 0;
    printf("  %-8s | %-8s | %6s | %6s | %7s | %-20s | %s\n",
           "ID", "Kode", "Sistem", "Fisik", "Selisih", "Keterangan", "Petugas");
    printf("  ---------+----------+--------+--------+---------+----------------------+---------\n");

    for (int i = 0; i < jumlahOpname; i++) {
        if (strcmp(daftarOpname[i].status, "Pending") == 0) {
            printf("  %-8s | %-8s | %6d | %6d | %+7d | %-20.20s | %s\n",
                   daftarOpname[i].id, daftarOpname[i].kode_barang,
                   daftarOpname[i].stok_sistem, daftarOpname[i].stok_fisik,
                   daftarOpname[i].selisih, daftarOpname[i].keterangan, daftarOpname[i].petugas);
            pending++;
        }
    }

    if (pending == 0) {
        printf("  (Tidak ada stock opname berstatus Pending)\n");
        return;
    }

    char id[20];
    int idx = -1;
    while (1) {
        bacaTeks("\n  Masukkan ID Opname (kosongkan untuk batal): ", id, sizeof(id));
        if (id[0] == '\0') return;
        for (int i = 0; i < jumlahOpname; i++) {
            if (samaTeks(daftarOpname[i].id, id) && strcmp(daftarOpname[i].status, "Pending") == 0) {
                idx = i;
                break;
            }
        }
        if (idx != -1) break;
        printf("  [!] ID Opname tidak ditemukan. Silakan coba lagi.\n");
    }

    printf("  1. Setujui (Perbarui stok master sesuai stok fisik)\n");
    printf("  2. Tolak (Stok tetap, minta Staf hitung ulang)\n");
    printf("  0. Batal\n");
    int aksi = bacaAngka("  Pilih keputusan: ", 0, 2);

    if (aksi == 1) {
        bacaTeks("  Catatan Kepala Gudang: ", daftarOpname[idx].catatan_kepala, 128);
        if (daftarOpname[idx].catatan_kepala[0] == '\0') strcpy(daftarOpname[idx].catatan_kepala, "Disetujui");

        int idxBrg = cariIndexBarang(daftarOpname[idx].kode_barang);
        if (idxBrg != -1) {
            daftarBarang[idxBrg].stok = daftarOpname[idx].stok_fisik;
            simpanBarang();
        }
        strcpy(daftarOpname[idx].status, "Disetujui");
        simpanOpname();
        printf("  [OK] Disetujui. Stok diperbarui menjadi %d.\n", daftarOpname[idx].stok_fisik);
    } else if (aksi == 2) {
        bacaTeks("  Alasan Penolakan: ", daftarOpname[idx].catatan_kepala, 128);
        if (daftarOpname[idx].catatan_kepala[0] == '\0') strcpy(daftarOpname[idx].catatan_kepala, "Hitung ulang");
        strcpy(daftarOpname[idx].status, "Ditolak");
        simpanOpname();
        printf("  [OK] Stock opname ditolak.\n");
    }
}

/* --- DO PART: BARANG DAUR ULANG (STAF GUDANG) --- */

static void tampilkanTabelDoPart(void) {
    if (jumlahDoPart == 0) {
        pesanInfo("(Belum ada data DO Part / barang daur ulang)");
        return;
    }
    printf("  %s%-8s │ %-8s │ %-18s │ %5s │ %-14s │ %-18s │ %-10s │ %s%s\n",
           W_CYAN W_TEBAL, "ID", "Kode", "Nama Barang", "Jml", "Kondisi", "Status", "Tanggal", "Petugas", W_RESET);
    printf("  %s─────────┼──────────┼────────────────────┼───────┼────────────────┼────────────────────┼────────────┼──────────%s\n",
           W_CYAN, W_RESET);
    for (int i = 0; i < jumlahDoPart; i++) {
        DoPart d = daftarDoPart[i];
        printf("  %-8s %s│%s %-8.8s %s│%s %-18.18s %s│%s %5d %s│%s %-14.14s %s│%s ",
               d.id, W_CYAN, W_RESET, d.kode_barang, W_CYAN, W_RESET, d.nama_barang,
               W_CYAN, W_RESET, d.jumlah, W_CYAN, W_RESET, d.kondisi, W_CYAN, W_RESET);
        cetakStatusBerwarna(d.status, 18);
        printf(" %s│%s %-10.10s %s│%s %s\n",
               W_CYAN, W_RESET, d.tanggal, W_CYAN, W_RESET, d.petugas);
    }
}

void menuDoPart(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("DO PART (BARANG DAUR ULANG)");
        printf("  %s1.%s Catat DO Part (Barang Akan Didaur Ulang)\n", W_CYAN, W_RESET);
        printf("  %s2.%s Lihat Daftar DO Part\n", W_CYAN, W_RESET);
        printf("  %s3.%s Tandai Selesai Daur Ulang\n", W_CYAN, W_RESET);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 3);

        if (pilih == 1) {
            if (jumlahDoPart >= MAX_DATA) {
                printf("  [!] Kapasitas data DO Part penuh.\n");
                jeda();
                continue;
            }
            bersihkanLayar();
            judulMenu("CATAT DO PART (BARANG DAUR ULANG)");
            tampilkanTabelBarang();
            printf("\n");

            char kode[16];
            int idxBrg = -1;
            while (1) {
                bacaTeks("  Kode Barang yang akan didaur ulang (kosong=batal): ", kode, sizeof(kode));
                if (kode[0] == '\0') break;
                idxBrg = cariIndexBarang(kode);
                if (idxBrg == -1) {
                    printf("  [!] Kode barang tidak ditemukan. Silakan coba lagi.\n");
                } else if (daftarBarang[idxBrg].stok <= 0) {
                    printf("  [!] Stok barang '%s' kosong (0), pilih barang lain.\n",
                           daftarBarang[idxBrg].nama);
                    idxBrg = -1;
                } else {
                    break;
                }
            }
            if (idxBrg == -1) continue;

            DoPart d;
            sprintf(d.id, "DO-%04d", jumlahDoPart + 1);
            strcpy(d.kode_barang, daftarBarang[idxBrg].kode);
            strcpy(d.nama_barang, daftarBarang[idxBrg].nama);
            strcpy(d.status, "Siap Daur Ulang");
            strcpy(d.petugas, userAktif.username);

            printf("  Barang        : %s (%s)\n", d.nama_barang, d.kode_barang);
            printf("  Stok Aktif    : %d %s\n", daftarBarang[idxBrg].stok, daftarBarang[idxBrg].satuan);
            d.jumlah = bacaAngka("  Jumlah DO Part (0=batal): ", 0, daftarBarang[idxBrg].stok);
            if (d.jumlah == 0) continue;

            printf("  Kondisi Barang (0 = Batal):\n");
            printf("    1. Rusak\n");
            printf("    2. Cacat Produksi\n");
            printf("    3. Kadaluarsa\n");
            printf("    4. Bekas Pakai / Scrap\n");
            int k = bacaAngka("  Pilih kondisi (0-4): ", 0, 4);
            if (k == 0) continue;
            if (k == 1) strcpy(d.kondisi, "Rusak");
            else if (k == 2) strcpy(d.kondisi, "Cacat Produksi");
            else if (k == 3) strcpy(d.kondisi, "Kadaluarsa");
            else strcpy(d.kondisi, "Bekas Pakai");

            bacaTeks("  Keterangan Daur Ulang: ", d.keterangan, sizeof(d.keterangan));
            if (d.keterangan[0] == '\0') strcpy(d.keterangan, "Masuk antrean daur ulang");

            tanggalSekarang(d.tanggal, sizeof(d.tanggal));
            printf("  Tanggal              : %s\n", d.tanggal);

            /* Keluarkan part daur ulang dari stok aktif gudang */
            daftarBarang[idxBrg].stok -= d.jumlah;
            daftarDoPart[jumlahDoPart] = d;
            jumlahDoPart++;

            simpanBarang();
            simpanDoPart();

            printf("\n  [OK] DO Part '%s' dicatat (%s x %d - %s). Stok aktif tersisa: %d %s.\n",
                   d.id, d.kode_barang, d.jumlah, d.kondisi,
                   daftarBarang[idxBrg].stok, daftarBarang[idxBrg].satuan);

            if (daftarBarang[idxBrg].stok == 0) {
                printf("  %s[PERINGATAN - STOK HABIS!] Stok '%s' sekarang 0.%s\n",
                       W_MERAH W_TEBAL, daftarBarang[idxBrg].nama, W_RESET);
            } else if (daftarBarang[idxBrg].stok <= daftarBarang[idxBrg].stok_minimum) {
                printf("  %s[PERINGATAN - LOW STOCK ALERT] Stok '%s' (%d) menyentuh batas minimum (%d).%s\n",
                       W_KUNING W_TEBAL, daftarBarang[idxBrg].nama, daftarBarang[idxBrg].stok,
                       daftarBarang[idxBrg].stok_minimum, W_RESET);
            }
            jeda();
        } else if (pilih == 2) {
            bersihkanLayar();
            judulMenu("DAFTAR DO PART (BARANG DAUR ULANG)");
            tampilkanTabelDoPart();
            jeda();
        } else if (pilih == 3) {
            bersihkanLayar();
            judulMenu("SELESAIKAN PROSES DAUR ULANG");
            tampilkanTabelDoPart();
            if (jumlahDoPart == 0) { jeda(); continue; }

            char id[20];
            int idx = -1;
            while (1) {
                bacaTeks("\n  Masukkan ID DO Part (kosongkan untuk batal): ", id, sizeof(id));
                if (id[0] == '\0') break;
                for (int i = 0; i < jumlahDoPart; i++) {
                    if (samaTeks(daftarDoPart[i].id, id) &&
                        strcmp(daftarDoPart[i].status, "Siap Daur Ulang") == 0) {
                        idx = i;
                        break;
                    }
                }
                if (idx != -1) break;
                printf("  [!] ID DO Part tidak ditemukan atau sudah selesai didaur ulang. Silakan coba lagi.\n");
            }
            if (idx == -1) continue;
            {
                strcpy(daftarDoPart[idx].status, "Selesai Daur Ulang");
                simpanDoPart();

                char kodeDu[16];
                strncpy(kodeDu, daftarDoPart[idx].kode_barang, 12);
                kodeDu[12] = '\0';
                strcat(kodeDu, "-DU");
                int idxDu = cariIndexBarang(kodeDu);

                if (idxDu != -1) {
                    daftarBarang[idxDu].stok += daftarDoPart[idx].jumlah;
                    simpanBarang();
                    printf("  [OK] DO Part '%s' selesai! Stok '%s' bertambah +%d (Total: %d).\n",
                           daftarDoPart[idx].id, kodeDu, daftarDoPart[idx].jumlah,
                           daftarBarang[idxDu].stok);
                } else if (jumlahBarang < MAX_DATA) {
                    int idxAsal = cariIndexBarang(daftarDoPart[idx].kode_barang);
                    Barang baru;
                    strcpy(baru.kode, kodeDu);
                    strncpy(baru.nama, daftarDoPart[idx].nama_barang, 48);
                    baru.nama[48] = '\0';
                    strcat(baru.nama, " (Daur Ulang)");
                    if (idxAsal != -1) {
                        strcpy(baru.kategori, daftarBarang[idxAsal].kategori);
                        strcpy(baru.satuan, daftarBarang[idxAsal].satuan);
                    } else {
                        strcpy(baru.kategori, "Daur Ulang");
                        strcpy(baru.satuan, "Pcs");
                    }
                    baru.stok = daftarDoPart[idx].jumlah;
                    baru.stok_minimum = 0;

                    daftarBarang[jumlahBarang] = baru;
                    jumlahBarang++;
                    simpanBarang();
                    printf("  [OK] DO Part '%s' selesai! Dibuat stok terpisah '%s - %s' (Stok: %d).\n",
                           daftarDoPart[idx].id, baru.kode, baru.nama, baru.stok);
                } else {
                    printf("  [OK] DO Part '%s' ditandai Selesai Daur Ulang (Master Barang penuh).\n",
                           daftarDoPart[idx].id);
                }
            }
            jeda();
        }
    } while (pilih != 0);
}

/* --- RIWAYAT AKTIVITAS (KEPALA GUDANG) --- */

void menuRiwayatAktivitas(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("RIWAYAT AKTIVITAS GUDANG");
        printf("  %s1.%s Riwayat Barang Masuk (%d)\n", W_CYAN, W_RESET, jumlahMasuk);
        printf("  %s2.%s Riwayat Barang Keluar (%d)\n", W_CYAN, W_RESET, jumlahKeluar);
        printf("  %s3.%s Riwayat Stock Opname (%d)\n", W_CYAN, W_RESET, jumlahOpname);
        printf("  %s4.%s Riwayat DO Part / Daur Ulang (%d)\n", W_CYAN, W_RESET, jumlahDoPart);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 4);

        if (pilih == 1) {
            bersihkanLayar();
            judulMenu("RIWAYAT BARANG MASUK");
            for (int i = 0; i < jumlahMasuk; i++) {
                printf("  %s | Sup: %-6s | Brg: %-6s | %s+%d%s | %s | %s\n",
                       daftarMasuk[i].id, daftarMasuk[i].kode_supplier, daftarMasuk[i].kode_barang,
                       W_HIJAU, daftarMasuk[i].jumlah, W_RESET,
                       daftarMasuk[i].tanggal, daftarMasuk[i].petugas);
            }
            if (jumlahMasuk == 0) pesanInfo("(Kosong)");
            jeda();
        } else if (pilih == 2) {
            bersihkanLayar();
            judulMenu("RIWAYAT BARANG KELUAR");
            for (int i = 0; i < jumlahKeluar; i++) {
                printf("  %s | Brg: %-6s | Ke: %-15s | %s-%d%s | %s | %s\n",
                       daftarKeluar[i].id, daftarKeluar[i].kode_barang, daftarKeluar[i].penerima,
                       W_MERAH, daftarKeluar[i].jumlah, W_RESET,
                       daftarKeluar[i].tanggal, daftarKeluar[i].petugas);
            }
            if (jumlahKeluar == 0) pesanInfo("(Kosong)");
            jeda();
        } else if (pilih == 3) {
            bersihkanLayar();
            judulMenu("RIWAYAT STOCK OPNAME");
            for (int i = 0; i < jumlahOpname; i++) {
                printf("  %s | %s | Sis:%d Fis:%d Sel:%+d | ",
                       daftarOpname[i].id, daftarOpname[i].kode_barang,
                       daftarOpname[i].stok_sistem, daftarOpname[i].stok_fisik,
                       daftarOpname[i].selisih);
                cetakStatusBerwarna(daftarOpname[i].status, 10);
                printf(" | %s\n", daftarOpname[i].catatan_kepala);
            }
            if (jumlahOpname == 0) pesanInfo("(Kosong)");
            jeda();
        } else if (pilih == 4) {
            bersihkanLayar();
            judulMenu("RIWAYAT DO PART (BARANG DAUR ULANG)");
            tampilkanTabelDoPart();
            jeda();
        }
    } while (pilih != 0);
}
