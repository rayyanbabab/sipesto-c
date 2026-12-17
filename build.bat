@echo off
gcc -Wall -Wextra -std=c11 -Iinclude src/utama.c src/bantuan.c src/penyimpanan.c src/login.c src/data_master.c src/transaksi.c src/permintaan.c src/tampilan.c -o sipesto.exe
if %errorlevel% neq 0 (
    echo Build gagal!
    exit /b %errorlevel%
)
echo Build berhasil: sipesto.exe
