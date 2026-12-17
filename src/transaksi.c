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

    bacaTeks("  Kode Supplier (cth: SUP01) : ", m.kode_supplier, sizeof(m.kode_supplier));
    int idxSup = cariIndexSupplier(m.kode_supplier);
    if (idxSup == -1) {
        printf("  [!] Kode supplier tidak terdaftar.\n");
        return;
    }
    strcpy(m.kode_supplier, daftarSupplier[idxSup].kode);

    bacaTeks("  Kode Barang (cth: BRG001)  : ", m.kode_barang, sizeof(m.kode_barang));
    int idxBrg = cariIndexBarang(m.kode_barang);
    if (idxBrg == -1) {
        printf("  [!] Kode barang tidak ditemukan.\n");
        return;
    }
    strcpy(m.kode_barang, daftarBarang[idxBrg].kode);

    m.jumlah = bacaAngka("  Jumlah Barang Diterima     : ", 1, 1000000);
    bacaTeks("  Tanggal (DD-MM-YYYY)       : ", m.tanggal, sizeof(m.tanggal));
    if (m.tanggal[0] == '\0') strcpy(m.tanggal, "16-12-2026");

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

    /* Tampilkan permintaan barang yang sudah disetujui Kepala Gudang */
    int adaSiap = 0;
    for (int i = 0; i < jumlahPermintaan; i++) {
        if (strcmp(daftarPermintaan[i].status, "Disetujui") == 0) {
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
    bacaTeks("  ID Permintaan (kosongkan jika langsung): ", idMinta, sizeof(idMinta));
    int idxMinta = -1;
    if (idMinta[0] != '\0') {
        for (int i = 0; i < jumlahPermintaan; i++) {
            if (samaTeks(daftarPermintaan[i].id, idMinta) &&
                strcmp(daftarPermintaan[i].status, "Disetujui") == 0) {
                idxMinta = i;
                break;
            }
        }
        if (idxMinta == -1) {
            printf("  [!] ID Permintaan tidak ditemukan atau belum disetujui.\n");
            return;
        }
    }

    TransaksiKeluar k;
    sprintf(k.id, "OUT-%04d", jumlahKeluar + 1);
    strcpy(k.petugas, userAktif.username);

    if (idxMinta != -1) {
        strcpy(k.kode_barang, daftarPermintaan[idxMinta].kode_barang);
        strcpy(k.penerima, daftarPermintaan[idxMinta].pemohon);
        k.jumlah = daftarPermintaan[idxMinta].jumlah;
        printf("  Barang: %s | Penerima: %s | Jumlah: %d\n", k.kode_barang, k.penerima, k.jumlah);
    } else {
        bacaTeks("  Kode Barang            : ", k.kode_barang, sizeof(k.kode_barang));
        bacaTeks("  Tujuan / Nama Penerima : ", k.penerima, sizeof(k.penerima));
        if (k.penerima[0] == '\0') strcpy(k.penerima, "-");
        k.jumlah = bacaAngka("  Jumlah Barang Keluar   : ", 1, 1000000);
    }

    int idxBrg = cariIndexBarang(k.kode_barang);
    if (idxBrg == -1) {
        printf("  [!] Kode barang tidak ditemukan.\n");
        return;
    }
    if (k.jumlah > daftarBarang[idxBrg].stok) {
        printf("  [!] Stok tidak mencukupi! Sisa stok: %d %s.\n",
               daftarBarang[idxBrg].stok, daftarBarang[idxBrg].satuan);
        return;
    }
    strcpy(k.kode_barang, daftarBarang[idxBrg].kode);

    bacaTeks("  Tanggal (DD-MM-YYYY)   : ", k.tanggal, sizeof(k.tanggal));
    if (k.tanggal[0] == '\0') strcpy(k.tanggal, "16-12-2026");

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
    if (daftarBarang[idxBrg].stok < daftarBarang[idxBrg].stok_minimum) {
        printf("\n  %s[PERINGATAN - LOW STOCK ALERT]%s\n", W_MERAH W_TEBAL, W_RESET);
        printf("  %sStok '%s' (%d) di bawah batas minimum (%d)!%s\n",
               W_MERAH, daftarBarang[idxBrg].nama, daftarBarang[idxBrg].stok,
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
    bacaTeks("  Masukkan Kode Barang: ", kode, sizeof(kode));
    int idx = cariIndexBarang(kode);
    if (idx == -1) {
        printf("  [!] Barang tidak ditemukan.\n");
        return;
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

    o.stok_fisik = bacaAngka("  Stok Fisik  : ", 0, 1000000);
    o.selisih = o.stok_fisik - o.stok_sistem;
    printf("  Selisih     : %+d\n", o.selisih);

    bacaTeks("  Keterangan Selisih   : ", o.keterangan, sizeof(o.keterangan));
    if (o.keterangan[0] == '\0') strcpy(o.keterangan, "-");

    bacaTeks("  Tanggal (DD-MM-YYYY) : ", o.tanggal, sizeof(o.tanggal));
    if (o.tanggal[0] == '\0') strcpy(o.tanggal, "16-12-2026");

    daftarOpname[jumlahOpname] = o;
    jumlahOpname++;
    simpanOpname();

    printf("  [OK] Data opname '%s' disimpan (Status: Pending).\n", o.id);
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
    bacaTeks("\n  Masukkan ID Opname (kosongkan untuk batal): ", id, sizeof(id));
    if (id[0] == '\0') return;

    int idx = -1;
    for (int i = 0; i < jumlahOpname; i++) {
        if (samaTeks(daftarOpname[i].id, id) && strcmp(daftarOpname[i].status, "Pending") == 0) {
            idx = i;
            break;
        }
    }
    if (idx == -1) {
        printf("  [!] ID Opname tidak ditemukan.\n");
        return;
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

/* --- RIWAYAT AKTIVITAS (KEPALA GUDANG) --- */

void menuRiwayatAktivitas(void) {
    int pilih;
    do {
        bersihkanLayar();
        judulMenu("RIWAYAT AKTIVITAS GUDANG");
        printf("  %s1.%s Riwayat Barang Masuk (%d)\n", W_CYAN, W_RESET, jumlahMasuk);
        printf("  %s2.%s Riwayat Barang Keluar (%d)\n", W_CYAN, W_RESET, jumlahKeluar);
        printf("  %s3.%s Riwayat Stock Opname (%d)\n", W_CYAN, W_RESET, jumlahOpname);
        printf("  %s0.%s Kembali\n\n", W_MERAH, W_RESET);
        pilih = bacaAngka("  Pilih menu: ", 0, 3);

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
        }
    } while (pilih != 0);
}
