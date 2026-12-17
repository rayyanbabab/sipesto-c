#include "sipesto.h"

/* Menampilkan halaman login dan mengecek username + password */
int prosesLogin(void) {
    char username[32];
    char password[32];

    judulMenu("LOGIN PENGGUNA SIPESTO-C");
    printf("  %s┌────────────────────────────────────────────────────────────────────────┐%s\n", W_CYAN, W_RESET);
    printf("  %s│%s %sAkun Bawaan untuk Uji Coba:%s                                            %s│%s\n",
           W_CYAN, W_RESET, W_KUNING W_TEBAL, W_RESET, W_CYAN, W_RESET);
    printf("  %s│%s  1. %-14s : %s%-10s%s / %-12s                         %s│%s\n",
           W_CYAN, W_RESET, "Kepala Gudang", W_HIJAU, "kepala", W_RESET, "kepala123", W_CYAN, W_RESET);
    printf("  %s│%s  2. %-14s : %s%-10s%s / %-12s                         %s│%s\n",
           W_CYAN, W_RESET, "Staf Gudang", W_HIJAU, "staf", W_RESET, "staf123", W_CYAN, W_RESET);
    printf("  %s│%s  3. %-14s : %s%-10s%s / %-12s                         %s│%s\n",
           W_CYAN, W_RESET, "Karyawan", W_HIJAU, "karyawan", W_RESET, "karyawan123", W_CYAN, W_RESET);
    printf("  %s│%s  4. %-14s : %s%-10s%s / %-12s                         %s│%s\n",
           W_CYAN, W_RESET, "Supplier", W_HIJAU, "supplier", W_RESET, "supplier123", W_CYAN, W_RESET);
    printf("  %s└────────────────────────────────────────────────────────────────────────┘%s\n", W_CYAN, W_RESET);
    printf("  %s(Ketik 'exit' pada username untuk keluar dari program)%s\n\n", W_REDUP, W_RESET);

    for (int coba = 1; coba <= 3; coba++) {
        bacaTeks("  Username : ", username, sizeof(username));
        if (feof(stdin) || samaTeks(username, "exit")) {
            return -1;
        }

        bacaTeks("  Password : ", password, sizeof(password));

        for (int i = 0; i < jumlahUser; i++) {
            if (strcmp(daftarUser[i].username, username) == 0 &&
                strcmp(daftarUser[i].password, password) == 0) {
                userAktif = daftarUser[i];
                printf("\n");
                pesanSukses("Login berhasil!");
                return 1;
            }
        }
        pesanError("Username atau password salah.\n");
    }

    pesanError("Gagal login 3 kali.");
    return 0;
}
