# 🏢 Sistem Manajemen Kost & Kontrakan (Bahasa C - Win32 GUI)

Sistem Manajemen Kost & Kontrakan adalah aplikasi desktop berbasis antarmuka grafis (GUI) yang dibangun menggunakan bahasa pemrograman **C (Standard C11/C17)** dan **Win32 API (`<windows.h>`)**. Aplikasi ini dirancang sebagai proyek akhir praktikum Dasar Pemrograman yang secara komprehensif menerapkan 13 materi silabus C.

---

## 🚀 Fitur-Fitur Utama

1. **Visualisasi Denah Kamar 2D (Interactive Layout)**
   - Menampilkan peta status kamar 3 Lantai × 6 Kamar secara *real-time*.
   - Indikator status visual: `[K]` = Kosong (Available), `[T]` = Terisi (Occupied).

2. **Check-In Penghuni Baru (Auto-Save)**
   - Formulir input lengkap: Nama, Nomor Lantai, Nomor Kamar, Tipe Kamar (Kipas, AC, VIP), Durasi Sewa, Listrik (kWh), dan Hari Keterlambatan.
   - Pengecekan ketersediaan kamar dan validasi input defensif.
   - Perhitungan otomatis biaya sewa (menggunakan algoritma **Rekursi**), listrik, denda, serta total tagihan.
   - Otomatis menyimpan (*Auto-Save*) data baru ke dalam file `data_kost.txt`.

3. **Check-Out & Pengosongan Kamar**
   - Mengubah status sewa penghuni menjadi `CHECKOUT` dan mengosongkan kembali posisi denah kamar (`'K'`).

4. **Hapus Data Permanen**
   - Menghapus *record* penghuni dari daftar secara permanen menggunakan algoritma *Array Shifting Loop*.

5. **Laporan Statistik Pemasukan**
   - Menampilkan ringkasan total penyewa, total akumulasi pemasukan, dan rata-rata biaya sewa (memanfaatkan *Type Casting* `float` & `long long`).

6. **Pengurutan Data (Sorting)**
   - **Bubble Sort**: Mengurutkan daftar tagihan dari yang tertinggi ke terendah (*Descending*).
   - **Selection Sort**: Mengurutkan ID Kamar secara alfabetis A-Z (*Ascending*) sebagai syarat utama pencarian *Binary Search*.

7. **Pencarian Data (Searching)**
   - **Sequential Search**: Mencari data berdasarkan potongan nama penghuni.
   - **Binary Search**: Pencarian cepat ID Kamar berakurasi tinggi ($\mathcal{O}(\log N)$).

8. **Manajemen Berkas (File Handling Auto-Save & Auto-Load)**
   - Membaca (*Auto-Load*) data transaksi secara otomatis saat aplikasi dibuka dari file `data_kost.txt`.
   - Menyimpan (*Auto-Save*) setiap perubahan data menggunakan pembatas delimiter tanda pipa (`|`).

---

## 📚 Pemetaan 13 Materi Silabus Pemrograman C

Program ini mencakup seluruh topik inti Dasar Pemrograman:
1. **Input, Output, Variabel & Tipe Data**: `struct Penghuni`, `GetWindowText()`, `MessageBox()`.
2. **Operator, Ekspresi & Type Casting**: Konversi `atoi()`, operasi aritmatika, dan *casting* `(float)`.
3. **Tracing Program**: Pelacakan event komponen antarmuka GUI (`WM_COMMAND`).
4. **Percabangan (`if`, `else-if`, *Nested if*, `switch`)**: Validasi input, struktur denda, dan handler tombol Windows.
5. **Perulangan (`for`, `while`)**: Iterasi array, *array shifting*, dan *Windows Event Loop*.
6. **Perulangan Bersarang (*Nested Loop*)**: Inisialisasi & pembacaan matriks 2D `denahKamar`.
7. **Fungsi & Rekursi**: Fungsi modular dan perhitungan sewa berdiskon kelipatan 6 bulan secara rekursif (`hitungSewaRekursif`).
8. **Array 1 Dimensi**: Menyimpan tarif dasar kamar (`TARIF_KAMAR`).
9. **Array 2 Dimensi**: Matriks denah lantai × kamar (`denahKamar`).
10. **Karakter & String (`<string.h>`)**: Manipulasi string (`strcpy`, `strcmp`, `strlen`, `strchr`).
11. **Pointer & Dereference**: Pass-by-reference `tukarPenghuni(&a, &b)` dan perbaikan denah langsung `*ptrKamar = 'T'`.
12. **Struct & Array of Structures**: Deklarasi `typedef struct Penghuni` dan `daftarPenghuni`.
13. **Searching & Sorting**: Pengimplementasian *Bubble Sort*, *Selection Sort*, *Sequential Search*, dan *Binary Search*.

---

## 🛠️ Persyaratan Sistem & Pengembangan

* **Sistem Operasi**: Windows 10 / 11 (64-bit)
* **Compiler**: GCC via **MSYS2 UCRT64** (`x86_64-w64-mingw32`)
* **Text Editor / IDE**: Visual Studio Code / Dev-C++ / Code::Blocks
* **Library C Standard**: `<windows.h>`, `<stdio.h>`, `<stdlib.h>`, `<string.h>`

---

## 💻 Cara Menjalankan & Mengomplikasi Program

### 1. Clone atau Unduh Repositori
Buka terminal (Git Bash / PowerShell), lalu jalankan:
```bash
git clone https://github.com/Ariogaf/Administrasi-kos.git
cd Administrasi-kos
```

### 2. Kompilasi Kode Menggunakan GCC (MinGW / MSYS2)
Jalankan perintah kompilasi berikut untuk menghasilkan file executable GUI tanpa jendela console terminal:
```powershell
gcc -static kost_gui_fixed.c -o KostApp.exe -mwindows
```

### 3. Jalankan Aplikasi
Setelah kompilasi berhasil, jalankan aplikasi dengan perintah:
```powershell
.\KostApp.exe
```
*(Atau klik dua kali file `KostApp.exe` di dalam folder proyek Anda).*

---

## 📁 Struktur File Repositori

```text
├── kost_gui_fixed.c       # Kode sumber utama C (Win32 GUI & Logic)
├── data_kost.txt          # Database lokal file teks (Otomatis dibuat saat run)
└── README.md              # Dokumentasi proyek
```

---

## 👥 Penulis / Anggota Kelompok
* **Kelompok 3** - Praktikum Dasar Pemrograman
* **Program Studi**: S1 Informatika, UPN "Veteran" Jakarta
