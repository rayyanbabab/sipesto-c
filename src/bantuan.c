#include "sipesto.h"

/* Membaca input teks dari keyboard secara aman */
void bacaTeks(const char *pesan, char *hasil, int ukuran) {
    printf("%s%s%s", W_PUTIH, pesan, W_RESET);
    fflush(stdout);

    if (fgets(hasil, ukuran, stdin) == NULL) {
        hasil[0] = '\0';
        return;
    }

    /* Hapus karakter enter (\n) di akhir teks */
    int panjang = (int)strlen(hasil);
    while (panjang > 0 && (hasil[panjang - 1] == '\n' || hasil[panjang - 1] == '\r')) {
        hasil[panjang - 1] = '\0';
        panjang--;
    }

    /* Ganti tanda '|' supaya tidak merusak format penyimpanan file */
    for (int i = 0; hasil[i] != '\0'; i++) {
        if (hasil[i] == '|') {
            hasil[i] = '/';
        }
    }
}

/* Membaca input angka bulat dan memastikan nilainya berada di antara min dan max */
int bacaAngka(const char *pesan, int min, int max) {
    char teks[64];
    int angka;
    while (1) {
        bacaTeks(pesan, teks, sizeof(teks));
        if (feof(stdin)) {
            return min;
        }
        if (sscanf(teks, "%d", &angka) == 1 && angka >= min && angka <= max) {
            return angka;
        }
        printf("  %s[!] Masukkan angka antara %d sampai %d.%s\n", W_MERAH, min, max, W_RESET);
    }
}

/* Menahan layar sampai pengguna menekan Enter */
void jeda(void) {
    char sementara[16];
    printf("\n  %sTekan [Enter] untuk kembali...%s", W_REDUP, W_RESET);
    fflush(stdout);
    fgets(sementara, sizeof(sementara), stdin);
}

/* Menampilkan kotak judul halaman berwarna cyan yang rapi */
void judulMenu(const char *judul) {
    printf("\n  %s┌────────────────────────────────────────────────────────────────────────┐%s\n", W_CYAN, W_RESET);
    printf("  %s  │%s %s%-70s%s %s│%s\n", W_CYAN, W_RESET, W_TEBAL W_KUNING, judul, W_RESET, W_CYAN, W_RESET);
    printf("  %s  └────────────────────────────────────────────────────────────────────────┘%s\n", W_CYAN, W_RESET);
}

/* Menampilkan pesan sukses berwarna hijau */
void pesanSukses(const char *teks) {
    printf("  %s[OK] %s%s\n", W_HIJAU W_TEBAL, teks, W_RESET);
}

/* Menampilkan pesan kesalahan berwarna merah */
void pesanError(const char *teks) {
    printf("  %s[!] %s%s\n", W_MERAH W_TEBAL, teks, W_RESET);
}

/* Menampilkan pesan informasi berwarna kuning */
void pesanInfo(const char *teks) {
    printf("  %s[i] %s%s\n", W_KUNING, teks, W_RESET);
}

/* Mencetak teks status dengan warna sesuai artinya */
void cetakStatusBerwarna(const char *status, int lebar) {
    const char *warna = W_KUNING;
    if (strcmp(status, "Aman") == 0 || strcmp(status, "Disetujui") == 0 ||
        strcmp(status, "Selesai") == 0 || strcmp(status, "Diproses") == 0 ||
        strcmp(status, "Selesai Daur Ulang") == 0) {
        warna = W_HIJAU W_TEBAL;
    } else if (strcmp(status, "MENIPIS!") == 0) {
        warna = W_KUNING W_TEBAL;
    } else if (strcmp(status, "HABIS!") == 0 || strcmp(status, "Ditolak") == 0) {
        warna = W_MERAH W_TEBAL;
    } else if (strcmp(status, "Dikirim ke Supplier") == 0 || strcmp(status, "Dikirim oleh Supplier") == 0) {
        warna = W_CYAN W_TEBAL;
    }

    printf("%s", warna);
    int panjang = (int)strlen(status);
    for (int i = 0; i < lebar; i++) {
        if (i < panjang) {
            printf("%c", status[i]);
        } else {
            printf(" ");
        }
    }
    printf("%s", W_RESET);
}

/* Mengubah kode role angka menjadi nama peran */
const char *namaPeran(int role) {
    if (role == ROLE_KEPALA) return "Kepala Gudang";
    if (role == ROLE_STAF)   return "Staf Gudang";
    return "Tidak Diketahui";
}

/* Mengisi string dengan tanggal hari ini secara real-time (DD-MM-YYYY) */
void tanggalSekarang(char *hasil, int ukuran) {
    time_t sekarang = time(NULL);
    struct tm *t = localtime(&sekarang);
    if (t != NULL) {
        strftime(hasil, ukuran, "%d-%m-%Y", t);
    } else {
        strcpy(hasil, "01-01-2026");
    }
}

/* Menentukan status stok barang: 0 = HABIS!, <= minimum = MENIPIS!, lainnya Aman */
const char *statusStokBarang(Barang b) {
    if (b.stok == 0) return "HABIS!";
    if (b.stok <= b.stok_minimum) return "MENIPIS!";
    return "Aman";
}

/* Membandingkan dua teks tanpa membedakan huruf besar/kecil */
int samaTeks(const char *a, const char *b) {
    int i = 0;
    while (a[i] != '\0' && b[i] != '\0') {
        if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i])) {
            return 0;
        }
        i++;
    }
    return (a[i] == '\0' && b[i] == '\0');
}

/* Mengecek apakah kata 'cari' ada di dalam 'teks' (tanpa peduli huruf besar/kecil) */
int mengandungTeks(const char *teks, const char *cari) {
    if (cari[0] == '\0') return 1;

    int pTeks = (int)strlen(teks);
    int pCari = (int)strlen(cari);
    if (pCari > pTeks) return 0;

    for (int i = 0; i <= pTeks - pCari; i++) {
        int cocok = 1;
        for (int j = 0; j < pCari; j++) {
            if (tolower((unsigned char)teks[i + j]) != tolower((unsigned char)cari[j])) {
                cocok = 0;
                break;
            }
        }
        if (cocok == 1) return 1;
    }
    return 0;
}
