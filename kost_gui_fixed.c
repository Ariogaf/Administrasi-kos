#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// =========================================================================
// KONSTANTA & KONFIGURASI PROGRAM
// =========================================================================
#define MAX_PENGHUNI 50
#define JML_LANTAI 3
#define KAMAR_PER_LANTAI 6
#define NAMA_FILE "data_kost.txt"

// ID Komponen Antarmuka GUI Windows (Tombol & Edit Box)
#define ID_BTN_CHECKIN 101
#define ID_BTN_CHECKOUT 102
#define ID_BTN_HAPUS 103
#define ID_BTN_SORT_TAG 104
#define ID_BTN_SORT_ID 105
#define ID_BTN_CARI_NAMA 106
#define ID_BTN_CARI_ID 107
#define ID_BTN_STATISTIK 108
#define ID_BTN_UPDATE 109

#define ID_EDIT_NAMA 201
#define ID_EDIT_LANTAI 202
#define ID_EDIT_KAMAR 203
#define ID_EDIT_TIPE 204
#define ID_EDIT_DURASI 205
#define ID_EDIT_KWH 206
#define ID_EDIT_TELAT 207
#define ID_EDIT_TARGET 208

// Palet Warna Tema Modern Biru-Putih & Aksen
#define WARNA_BG_UTAMA RGB(240, 245, 252)   
#define WARNA_HEADER RGB(25, 84, 166)       
#define WARNA_PUTIH RGB(255, 255, 255)     
#define WARNA_TEKS_GELAP RGB(30, 41, 59)    
#define WARNA_TEKS_BIRU RGB(25, 84, 166)   
#define WARNA_BTN_MERAH RGB(220, 38, 38)    
#define WARNA_BTN_MERAH_DK RGB(185, 28, 28) 

// =========================================================================
// [MATERI 12: Representasi Data dengan struct, typedef, & Array of Structures]
// [MATERI 1: Variabel & Tipe Data (char, int, float, array karakter)]
// =========================================================================
typedef struct
{
    char idKamar[10];      // String ID Kamar, contoh: "L1-K02" (Materi 10: String)
    char namaPenghuni[50]; // String Nama Penghuni (Materi 10: String)
    char tipeKamar;        // Character: 'K' = Kipas, 'A' = AC, 'V' = VIP (Materi 1)
    int lantai;            // Integer: Indeks lantai 0-2 (Materi 1)
    int nomorKamar;        // Integer: Indeks kamar 0-5 (Materi 1)
    int durasiBulan;       // Integer: Lama sewa dalam bulan
    int pemakaianKwh;      // Integer: Pemakaian listrik bulanan (kWh)
    int telatHari;         // Integer: Keterlambatan pembayaran dalam hari
    float totalTagihan;    // Float: Total biaya sewa + listrik + denda (Materi 1)
    char statusSewa[20];   // String: "AKTIF" atau "CHECKOUT"
    char catatan[25];      // String: Catatan denda/ketepatan waktu
} Penghuni;

// =========================================================================
// [MATERI 8: Array Satu Dimensi]
// Menyimpan tarif dasar sewa per bulan: [0]=Kipas, [1]=AC, [2]=VIP
// =========================================================================
const int TARIF_KAMAR[3] = {800000, 1200000, 1750000};

// =========================================================================
// [MATERI 12: Array of Structures] & [MATERI 9: Array Dua Dimensi]
// =========================================================================
Penghuni daftarPenghuni[MAX_PENGHUNI];         // Array 1D of Structs
char denahKamar[JML_LANTAI][KAMAR_PER_LANTAI]; // Array 2D (3 lantai x 6 kamar)
int jumlahData = 0;

// Handle Komponen GUI & Resource Warna/Font
HWND hEditNama, hEditLantai, hEditKamar, hEditTipe, hEditDurasi, hEditKwh, hEditTelat, hEditTarget;
HWND hLabelHeader, hLabelDenah, hListOutput;
HBRUSH hBrushBgUtama, hBrushHeader, hBrushPutih;
HFONT hFontUI, hFontBold, hFontHeader, hFontMono;

// =========================================================================
// [MATERI 7: Fungsi (Modular Programming - Function Prototypes)]
// =========================================================================
void inisialisasiDenah();
int hitungSewaRekursif(int bulan, int tarifBulanan);
void simpanDataKeFile();
void muatDataDariFile();
void refreshTampilanUI();
void tukarPenghuni(Penghuni *a, Penghuni *b);
void bubbleSortTagihan();
void selectionSortIDKamar();
int sequentialSearchNama(const char targetNama[]);
int binarySearchIDKamar(const char targetID[]);
void prosesCheckInUI(HWND hwnd);
void prosesUpdateUI(HWND hwnd);
void prosesCheckOutUI(HWND hwnd);
void prosesHapusUI(HWND hwnd);
void prosesStatistikUI(HWND hwnd);

// =========================================================================
// [MATERI 6: Perulangan Bersarang (Nested Loop)] & [MATERI 9: Array 2D]
// =========================================================================
void inisialisasiDenah()
{
    for (int i = 0; i < JML_LANTAI; i++)
    {
        for (int j = 0; j < KAMAR_PER_LANTAI; j++)
        {
            denahKamar[i][j] = 'K';
        }
    }
}

// =========================================================================
// [MATERI 7: Fungsi dan Rekursi]
// =========================================================================
int hitungSewaRekursif(int bulan, int tarifBulanan)
{
    if (bulan <= 0)
        return 0;
    if (bulan == 1)
        return tarifBulanan;
    int potongan = (bulan % 6 == 0) ? 50000 : 0;
    return (tarifBulanan - potongan) + hitungSewaRekursif(bulan - 1, tarifBulanan);
}

// =========================================================================
// [FILE HANDLING: Auto-Save & Auto-Load data ke data_kost.txt]
// =========================================================================
void simpanDataKeFile()
{
    FILE *file = fopen(NAMA_FILE, "w");
    if (!file)
        return;
    for (int i = 0; i < jumlahData; i++)
    {
        fprintf(file, "%s|%s|%c|%d|%d|%d|%d|%d|%.2f|%s|%s\n",
                daftarPenghuni[i].idKamar, daftarPenghuni[i].namaPenghuni,
                daftarPenghuni[i].tipeKamar, daftarPenghuni[i].lantai,
                daftarPenghuni[i].nomorKamar, daftarPenghuni[i].durasiBulan,
                daftarPenghuni[i].pemakaianKwh, daftarPenghuni[i].telatHari,
                daftarPenghuni[i].totalTagihan, daftarPenghuni[i].statusSewa,
                daftarPenghuni[i].catatan);
    }
    fclose(file);
}

void muatDataDariFile()
{
    FILE *file = fopen(NAMA_FILE, "r");
    if (!file)
        return;
    jumlahData = 0;
    Penghuni temp;
    while (jumlahData < MAX_PENGHUNI &&
           fscanf(file, "%9[^|]|%49[^|]|%c|%d|%d|%d|%d|%d|%f|%19[^|]|%24[^\n]\n",
                  temp.idKamar, temp.namaPenghuni, &temp.tipeKamar,
                  &temp.lantai, &temp.nomorKamar, &temp.durasiBulan,
                  &temp.pemakaianKwh, &temp.telatHari, &temp.totalTagihan,
                  temp.statusSewa, temp.catatan) == 11)
    {
        daftarPenghuni[jumlahData] = temp;
        if (strcmp(temp.statusSewa, "AKTIF") == 0 &&
            temp.lantai >= 0 && temp.lantai < JML_LANTAI &&
            temp.nomorKamar >= 0 && temp.nomorKamar < KAMAR_PER_LANTAI)
        {
            denahKamar[temp.lantai][temp.nomorKamar] = 'T';
        }
        jumlahData++;
    }
    fclose(file);
}

// =========================================================================
// [MATERI 1: Output], [MATERI 5: Perulangan Tunggal], [MATERI 6: Nested Loop]
// =========================================================================
void refreshTampilanUI()
{
    char bufferDenah[512] = "  Keterangan: [K] = Kamar Kosong (Tersedia)   |   [T] = Kamar Terisi (Aktif)\r\n\r\n";
    char baris[120];

    for (int i = 0; i < JML_LANTAI; i++)
    {
        sprintf(baris, "  Lantai %d  :   ", i + 1);
        strcat(bufferDenah, baris);
        for (int j = 0; j < KAMAR_PER_LANTAI; j++)
        {
            sprintf(baris, "[ K0%d : %c ]   ", j + 1, denahKamar[i][j]);
            strcat(bufferDenah, baris);
        }
        strcat(bufferDenah, "\r\n");
    }
    SetWindowText(hLabelDenah, bufferDenah);

    char bufferList[8192] = " No | ID     | Nama Penghuni        | Tipe | Durasi |  Tagihan (Rp)  | Status   | Catatan\r\n";
    strcat(bufferList, " -----------------------------------------------------------------------------------------------\r\n");
    char barisData[256];

    for (int i = 0; i < jumlahData; i++)
    {
        sprintf(barisData, " %-2d | %-6s | %-20s |  %c   | %2d bln | %14.2f | %-8s | %s\r\n",
                i + 1, daftarPenghuni[i].idKamar, daftarPenghuni[i].namaPenghuni,
                daftarPenghuni[i].tipeKamar, daftarPenghuni[i].durasiBulan,
                daftarPenghuni[i].totalTagihan, daftarPenghuni[i].statusSewa,
                daftarPenghuni[i].catatan);
        strcat(bufferList, barisData);
    }
    SetWindowText(hListOutput, bufferList);
}

// =========================================================================
// [MATERI 11: Pointer Dasar, Alamat Memori, Dereference, & Parameter Address]
// =========================================================================
void tukarPenghuni(Penghuni *a, Penghuni *b)
{
    Penghuni temp = *a;
    *a = *b;
    *b = temp;
}

// =========================================================================
// [MATERI 13: Sorting - Bubble Sort & Selection Sort]
// =========================================================================
void bubbleSortTagihan()
{
    for (int i = 0; i < jumlahData - 1; i++)
    {
        for (int j = 0; j < jumlahData - i - 1; j++)
        {
            if (daftarPenghuni[j].totalTagihan < daftarPenghuni[j + 1].totalTagihan)
            {
                tukarPenghuni(&daftarPenghuni[j], &daftarPenghuni[j + 1]);
            }
        }
    }
}

void selectionSortIDKamar()
{
    for (int i = 0; i < jumlahData - 1; i++)
    {
        int minIdx = i;
        for (int j = i + 1; j < jumlahData; j++)
        {
            if (strcmp(daftarPenghuni[j].idKamar, daftarPenghuni[minIdx].idKamar) < 0)
            {
                minIdx = j;
            }
        }
        if (minIdx != i)
        {
            tukarPenghuni(&daftarPenghuni[i], &daftarPenghuni[minIdx]);
        }
    }
}

// =========================================================================
// [MATERI 13: Searching - Sequential Search & Binary Search]
// =========================================================================
int sequentialSearchNama(const char targetNama[])
{
    for (int i = 0; i < jumlahData; i++)
    {
        if (strstr(daftarPenghuni[i].namaPenghuni, targetNama) != NULL)
        {
            return i;
        }
    }
    return -1;
}

int binarySearchIDKamar(const char targetID[])
{
    int kiri = 0;
    int kanan = jumlahData - 1;
    while (kiri <= kanan)
    {
        int tengah = kiri + (kanan - kiri) / 2;
        int cmp = strcmp(daftarPenghuni[tengah].idKamar, targetID);
        if (cmp == 0)
            return tengah;
        else if (cmp < 0)
            kiri = tengah + 1;
        else
            kanan = tengah - 1;
    }
    return -1;
}

// =========================================================================
// [MATERI 1, 2, 3, 4, 10] PROSES CHECK-IN PENGHUNI BARU
// =========================================================================
void prosesCheckInUI(HWND hwnd)
{
    if (jumlahData >= MAX_PENGHUNI)
    {
        MessageBox(hwnd, "Kapasitas data penghuni penuh (Maksimal 50)!", "Error Kapasitas", MB_ICONERROR);
        return;
    }

    char bufNama[50], bufLantai[10], bufKamar[10], bufTipe[10], bufDurasi[10], bufKwh[10], bufTelat[10];
    GetWindowText(hEditNama, bufNama, 50);
    GetWindowText(hEditLantai, bufLantai, 10);
    GetWindowText(hEditKamar, bufKamar, 10);
    GetWindowText(hEditTipe, bufTipe, 10);
    GetWindowText(hEditDurasi, bufDurasi, 10);
    GetWindowText(hEditKwh, bufKwh, 10);
    GetWindowText(hEditTelat, bufTelat, 10);

    int inLantai = atoi(bufLantai);
    int inKamar = atoi(bufKamar);
    int idxLantai = inLantai - 1;
    int idxKamar = inKamar - 1;
    int inDurasi = atoi(bufDurasi);
    int inKwh = atoi(bufKwh);
    int inTelat = atoi(bufTelat);

    char tipeUpper = bufTipe[0];
    if (tipeUpper == 'k')
        tipeUpper = 'K';
    if (tipeUpper == 'a')
        tipeUpper = 'A';
    if (tipeUpper == 'v')
        tipeUpper = 'V';

    if (strlen(bufNama) < 3 || strchr(bufNama, '|') != NULL)
    {
        MessageBox(hwnd, "Nama minimal 3 karakter dan tidak boleh mengandung '|'!", "Validasi Input", MB_ICONWARNING);
        return;
    }
    else if (tipeUpper != 'K' && tipeUpper != 'A' && tipeUpper != 'V')
    {
        MessageBox(hwnd, "Tipe kamar tidak valid! Harus K (Kipas), A (AC), atau V (VIP).", "Validasi Input", MB_ICONWARNING);
        return;
    }
    else if (idxLantai < 0 || idxLantai >= JML_LANTAI || idxKamar < 0 || idxKamar >= KAMAR_PER_LANTAI)
    {
        MessageBox(hwnd, "Lantai harus (1-3) dan Nomor Kamar harus (1-6)!", "Error Navigasi", MB_ICONERROR);
        return;
    }
    else if (inDurasi <= 0 || inKwh < 0 || inTelat < 0)
    {
        MessageBox(hwnd, "Durasi sewa minimal 1 bulan, kWh & Telat Hari tidak boleh negatif!", "Validasi Input", MB_ICONWARNING);
        return;
    }
    else if (denahKamar[idxLantai][idxKamar] == 'T')
    {
        MessageBox(hwnd, "Kamar tersebut sudah terisi ('T')!", "Kamar Penuh", MB_ICONWARNING);
        return;
    }

    Penghuni pBaru;
    strcpy(pBaru.namaPenghuni, bufNama);
    sprintf(pBaru.idKamar, "L%d-K0%d", inLantai, inKamar);
    pBaru.tipeKamar = tipeUpper;
    pBaru.lantai = idxLantai;
    pBaru.nomorKamar = idxKamar;
    pBaru.durasiBulan = inDurasi;
    pBaru.pemakaianKwh = inKwh;
    pBaru.telatHari = inTelat;

    int tarifDasar = 0;
    if (pBaru.tipeKamar == 'K')
        tarifDasar = TARIF_KAMAR[0];
    else if (pBaru.tipeKamar == 'A')
        tarifDasar = TARIF_KAMAR[1];
    else if (pBaru.tipeKamar == 'V')
        tarifDasar = TARIF_KAMAR[2];

    int biayaSewa = hitungSewaRekursif(pBaru.durasiBulan, tarifDasar);
    int biayaListrik = pBaru.pemakaianKwh * 1500;
    int denda = 0;

    if (pBaru.telatHari > 5)
    {
        if (pBaru.tipeKamar == 'V')
        {
            denda = 100000;
            strcpy(pBaru.catatan, "Telat (+Denda 100rb)");
        }
        else
        {
            denda = 50000;
            strcpy(pBaru.catatan, "Telat (+Denda 50rb)");
        }
    }
    else
    {
        strcpy(pBaru.catatan, "Tepat Waktu");
    }

    pBaru.totalTagihan = (float)(biayaSewa + biayaListrik + denda);
    strcpy(pBaru.statusSewa, "AKTIF");

    char *ptrKamar = &denahKamar[idxLantai][idxKamar];
    *ptrKamar = 'T';

    daftarPenghuni[jumlahData++] = pBaru;
    simpanDataKeFile();
    refreshTampilanUI();

    SetWindowText(hEditNama, "");
    MessageBox(hwnd, "Check-In berhasil dan data otomatis tersimpan!", "Sukses", MB_ICONINFORMATION);
}

// =========================================================================
// PROSES UPDATE / EDIT DATA PENGHUNI BERDASARKAN TARGET ID KAMAR
// =========================================================================
void prosesUpdateUI(HWND hwnd)
{
    char targetID[20];
    GetWindowText(hEditTarget, targetID, 20);

    int idx = -1;
    for (int i = 0; i < jumlahData; i++)
    {
        if (strcmp(daftarPenghuni[i].idKamar, targetID) == 0)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        MessageBox(hwnd, "Masukkan ID Kamar yang akan diupdate pada kotak 'Target ID / Nama' (misal L1-K01)!", "Tidak Ditemukan", MB_ICONWARNING);
        return;
    }

    char bufNama[50], bufLantai[10], bufKamar[10], bufTipe[10], bufDurasi[10], bufKwh[10], bufTelat[10];
    GetWindowText(hEditNama, bufNama, 50);
    GetWindowText(hEditLantai, bufLantai, 10);
    GetWindowText(hEditKamar, bufKamar, 10);
    GetWindowText(hEditTipe, bufTipe, 10);
    GetWindowText(hEditDurasi, bufDurasi, 10);
    GetWindowText(hEditKwh, bufKwh, 10);
    GetWindowText(hEditTelat, bufTelat, 10);

    int inLantai = atoi(bufLantai);
    int inKamar = atoi(bufKamar);
    int idxLantai = inLantai - 1;
    int idxKamar = inKamar - 1;
    int inDurasi = atoi(bufDurasi);
    int inKwh = atoi(bufKwh);
    int inTelat = atoi(bufTelat);

    char tipeUpper = bufTipe[0];
    if (tipeUpper == 'k')
        tipeUpper = 'K';
    if (tipeUpper == 'a')
        tipeUpper = 'A';
    if (tipeUpper == 'v')
        tipeUpper = 'V';

    if (strlen(bufNama) < 3 || strchr(bufNama, '|') != NULL)
    {
        MessageBox(hwnd, "Nama minimal 3 karakter dan tidak boleh mengandung '|'!", "Validasi Input", MB_ICONWARNING);
        return;
    }
    else if (tipeUpper != 'K' && tipeUpper != 'A' && tipeUpper != 'V')
    {
        MessageBox(hwnd, "Tipe kamar tidak valid! Harus K (Kipas), A (AC), atau V (VIP).", "Validasi Input", MB_ICONWARNING);
        return;
    }
    else if (idxLantai < 0 || idxLantai >= JML_LANTAI || idxKamar < 0 || idxKamar >= KAMAR_PER_LANTAI)
    {
        MessageBox(hwnd, "Lantai harus (1-3) dan Nomor Kamar harus (1-6)!", "Error Navigasi", MB_ICONERROR);
        return;
    }
    else if (inDurasi <= 0 || inKwh < 0 || inTelat < 0)
    {
        MessageBox(hwnd, "Durasi sewa minimal 1 bulan, kWh & Telat Hari tidak boleh negatif!", "Validasi Input", MB_ICONWARNING);
        return;
    }

    int pindahKamar = (idxLantai != daftarPenghuni[idx].lantai || idxKamar != daftarPenghuni[idx].nomorKamar);
    if (pindahKamar && strcmp(daftarPenghuni[idx].statusSewa, "AKTIF") == 0)
    {
        if (denahKamar[idxLantai][idxKamar] == 'T')
        {
            MessageBox(hwnd, "Kamar tujuan sudah terisi ('T')!", "Kamar Penuh", MB_ICONWARNING);
            return;
        }
        denahKamar[daftarPenghuni[idx].lantai][daftarPenghuni[idx].nomorKamar] = 'K';
        denahKamar[idxLantai][idxKamar] = 'T';
    }

    strcpy(daftarPenghuni[idx].namaPenghuni, bufNama);
    sprintf(daftarPenghuni[idx].idKamar, "L%d-K0%d", inLantai, inKamar);
    daftarPenghuni[idx].tipeKamar = tipeUpper;
    daftarPenghuni[idx].lantai = idxLantai;
    daftarPenghuni[idx].nomorKamar = idxKamar;
    daftarPenghuni[idx].durasiBulan = inDurasi;
    daftarPenghuni[idx].pemakaianKwh = inKwh;
    daftarPenghuni[idx].telatHari = inTelat;

    int tarifDasar = 0;
    if (tipeUpper == 'K')
        tarifDasar = TARIF_KAMAR[0];
    else if (tipeUpper == 'A')
        tarifDasar = TARIF_KAMAR[1];
    else if (tipeUpper == 'V')
        tarifDasar = TARIF_KAMAR[2];

    int biayaSewa = hitungSewaRekursif(inDurasi, tarifDasar);
    int biayaListrik = inKwh * 1500;
    int denda = 0;

    if (inTelat > 5)
    {
        if (tipeUpper == 'V')
        {
            denda = 100000;
            strcpy(daftarPenghuni[idx].catatan, "Telat (+Denda 100rb)");
        }
        else
        {
            denda = 50000;
            strcpy(daftarPenghuni[idx].catatan, "Telat (+Denda 50rb)");
        }
    }
    else
    {
        strcpy(daftarPenghuni[idx].catatan, "Tepat Waktu");
    }

    daftarPenghuni[idx].totalTagihan = (float)(biayaSewa + biayaListrik + denda);

    simpanDataKeFile();
    refreshTampilanUI();
    MessageBox(hwnd, "Data penghuni berhasil diperbarui dan disimpan!", "Update Sukses", MB_ICONINFORMATION);
}

// =========================================================================
// PROSES CHECK-OUT & HAPUS DATA PERMANEN
// =========================================================================
void prosesCheckOutUI(HWND hwnd)
{
    char targetID[20];
    GetWindowText(hEditTarget, targetID, 20);

    int idx = -1;
    for (int i = 0; i < jumlahData; i++)
    {
        if (strcmp(daftarPenghuni[i].idKamar, targetID) == 0 &&
            strcmp(daftarPenghuni[i].statusSewa, "AKTIF") == 0)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        MessageBox(hwnd, "Masukkan ID Kamar aktif pada kotak 'Target ID / Nama' (misal L1-K01)!", "Tidak Ditemukan", MB_ICONWARNING);
        return;
    }

    strcpy(daftarPenghuni[idx].statusSewa, "CHECKOUT");
    char *ptrKamar = &denahKamar[daftarPenghuni[idx].lantai][daftarPenghuni[idx].nomorKamar];
    *ptrKamar = 'K';

    simpanDataKeFile();
    refreshTampilanUI();
    MessageBox(hwnd, "Check-Out berhasil! Kamar kembali kosong ('K').", "Sukses", MB_ICONINFORMATION);
}

void prosesHapusUI(HWND hwnd)
{
    char targetID[20];
    GetWindowText(hEditTarget, targetID, 20);

    int idx = -1;
    for (int i = 0; i < jumlahData; i++)
    {
        if (strcmp(daftarPenghuni[i].idKamar, targetID) == 0)
        {
            idx = i;
            break;
        }
    }

    if (idx == -1)
    {
        MessageBox(hwnd, "Masukkan ID Kamar yang akan dihapus pada kotak 'Target ID / Nama'!", "Tidak Ditemukan", MB_ICONWARNING);
        return;
    }

    if (strcmp(daftarPenghuni[idx].statusSewa, "AKTIF") == 0)
    {
        char *ptrKamar = &denahKamar[daftarPenghuni[idx].lantai][daftarPenghuni[idx].nomorKamar];
        *ptrKamar = 'K';
    }

    for (int i = idx; i < jumlahData - 1; i++)
    {
        daftarPenghuni[i] = daftarPenghuni[i + 1];
    }
    jumlahData--;

    simpanDataKeFile();
    refreshTampilanUI();
    MessageBox(hwnd, "Data penghuni berhasil dihapus permanen!", "Terhapus", MB_ICONINFORMATION);
}

// =========================================================================
// [MATERI 2: Type Casting] STATISTIK PEMASUKAN
// =========================================================================
void prosesStatistikUI(HWND hwnd)
{
    if (jumlahData == 0)
    {
        MessageBox(hwnd, "Belum ada data transaksi.", "Info", MB_ICONINFORMATION);
        return;
    }
    long long totalBulat = 0;
    for (int i = 0; i < jumlahData; i++)
    {
        totalBulat += (long long)daftarPenghuni[i].totalTagihan;
    }
    float rataRata = (float)totalBulat / jumlahData;

    char info[256];
    sprintf(info, "Total Transaksi : %d Penyewa\nTotal Pemasukan : Rp %lld\nRata-Rata Sewa  : Rp %.2f",
            jumlahData, totalBulat, rataRata);
    MessageBox(hwnd, info, "Laporan Statistik Pemasukan", MB_ICONINFORMATION);
}

// =========================================================================
// [MATERI 4: Percabangan switch] HANDLER EVENT WINDOWS (TEMA MODERN)
// =========================================================================
LRESULT CALLBACK WindowProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp)
{
    switch (msg)
    {
    case WM_CREATE:
    {
        // Inisialisasi Font Modern (Segoe UI & Consolas)
        hFontHeader = CreateFont(22, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                                 ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                                 CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        hFontBold = CreateFont(16, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
                               ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                               CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        hFontUI = CreateFont(16, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                             ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                             CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_SWISS, "Segoe UI");
        hFontMono = CreateFont(15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                               ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                               CLEARTYPE_QUALITY, FIXED_PITCH | FF_MODERN, "Consolas");

        // Inisialisasi Kuas Warna Tema Biru-Putih
        hBrushBgUtama = CreateSolidBrush(WARNA_BG_UTAMA);
        hBrushHeader = CreateSolidBrush(WARNA_HEADER);
        hBrushPutih = CreateSolidBrush(WARNA_PUTIH);

        // --- BANNER HEADER APLIKASI ---
        hLabelHeader = CreateWindow("STATIC", "   SISTEM MANAJEMEN KOST & KONTRAKAN",
                                    WS_VISIBLE | WS_CHILD | SS_CENTERIMAGE,
                                    0, 0, 860, 48, hwnd, NULL, NULL, NULL);
        SendMessage(hLabelHeader, WM_SETFONT, (WPARAM)hFontHeader, TRUE);

        // --- GROUPBOX 1: DENAH KETERSEDIAAN KAMAR (ARRAY 2D) ---
        HWND gbDenah = CreateWindow("BUTTON", " Visualisasi Denah Kamar (Array 2D & Nested Loop) ",
                                    WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
                                    20, 60, 805, 115, hwnd, NULL, NULL, NULL);
        SendMessage(gbDenah, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        hLabelDenah = CreateWindow("STATIC", "", WS_VISIBLE | WS_CHILD | WS_BORDER,
                                   35, 85, 775, 78, hwnd, NULL, NULL, NULL);
        SendMessage(hLabelDenah, WM_SETFONT, (WPARAM)hFontMono, TRUE);

        // --- GROUPBOX 2: FORMULIR REGISTRASI CHECK-IN ---
        HWND gbCheckIn = CreateWindow("BUTTON", " Registrasi Penghuni Baru (Check-In & Kalkulasi Otomatis) ",
                                      WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
                                      20, 185, 805, 115, hwnd, NULL, NULL, NULL);
        SendMessage(gbCheckIn, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        // Baris Input 1
        HWND lbl1 = CreateWindow("STATIC", "Nama Penghuni:", WS_VISIBLE | WS_CHILD, 35, 215, 110, 22, hwnd, NULL, NULL, NULL);
        hEditNama = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 150, 212, 220, 26, hwnd, (HMENU)ID_EDIT_NAMA, NULL, NULL);

        HWND lbl2 = CreateWindow("STATIC", "Lantai (1-3):", WS_VISIBLE | WS_CHILD, 390, 215, 80, 22, hwnd, NULL, NULL, NULL);
        hEditLantai = CreateWindow("EDIT", "1", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER, 475, 212, 40, 26, hwnd, (HMENU)ID_EDIT_LANTAI, NULL, NULL);

        HWND lbl3 = CreateWindow("STATIC", "Kamar (1-6):", WS_VISIBLE | WS_CHILD, 535, 215, 85, 22, hwnd, NULL, NULL, NULL);
        hEditKamar = CreateWindow("EDIT", "1", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER, 625, 212, 40, 26, hwnd, (HMENU)ID_EDIT_KAMAR, NULL, NULL);

        HWND lbl4 = CreateWindow("STATIC", "Tipe (K/A/V):", WS_VISIBLE | WS_CHILD, 685, 215, 85, 22, hwnd, NULL, NULL, NULL);
        hEditTipe = CreateWindow("EDIT", "A", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER, 770, 212, 40, 26, hwnd, (HMENU)ID_EDIT_TIPE, NULL, NULL);

        // Baris Input 2
        HWND lbl5 = CreateWindow("STATIC", "Durasi (Bln):", WS_VISIBLE | WS_CHILD, 35, 255, 85, 22, hwnd, NULL, NULL, NULL);
        hEditDurasi = CreateWindow("EDIT", "1", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER, 125, 252, 45, 26, hwnd, (HMENU)ID_EDIT_DURASI, NULL, NULL);

        HWND lbl6 = CreateWindow("STATIC", "Listrik (kWh):", WS_VISIBLE | WS_CHILD, 190, 255, 90, 22, hwnd, NULL, NULL, NULL);
        hEditKwh = CreateWindow("EDIT", "100", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER, 285, 252, 55, 26, hwnd, (HMENU)ID_EDIT_KWH, NULL, NULL);

        HWND lbl7 = CreateWindow("STATIC", "Telat (Hari):", WS_VISIBLE | WS_CHILD, 360, 255, 80, 22, hwnd, NULL, NULL, NULL);
        hEditTelat = CreateWindow("EDIT", "0", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_CENTER, 445, 252, 45, 26, hwnd, (HMENU)ID_EDIT_TELAT, NULL, NULL);

        HWND btnCheckIn = CreateWindow("BUTTON", "Simpan Check-In", WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
                                       515, 250, 145, 30, hwnd, (HMENU)ID_BTN_CHECKIN, NULL, NULL);
        HWND btnStatistik = CreateWindow("BUTTON", "Laporan Statistik", WS_VISIBLE | WS_CHILD,
                                         670, 250, 140, 30, hwnd, (HMENU)ID_BTN_STATISTIK, NULL, NULL);

        // --- GROUPBOX 3: PENCARIAN, PENGURUTAN & MANAJEMEN DATA ---
        HWND gbAksi = CreateWindow("BUTTON", " Pencarian, Pengurutan & Pengelolaan Status Penghuni ",
                                   WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
                                   20, 310, 805, 105, hwnd, NULL, NULL, NULL);
        SendMessage(gbAksi, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        HWND lbl8 = CreateWindow("STATIC", "Target ID / Nama:", WS_VISIBLE | WS_CHILD, 35, 340, 115, 22, hwnd, NULL, NULL, NULL);
        hEditTarget = CreateWindow("EDIT", "L1-K01", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_AUTOHSCROLL, 155, 337, 115, 26, hwnd, (HMENU)ID_EDIT_TARGET, NULL, NULL);

        HWND btnCariNama = CreateWindow("BUTTON", "Cari Nama", WS_VISIBLE | WS_CHILD, 280, 336, 105, 28, hwnd, (HMENU)ID_BTN_CARI_NAMA, NULL, NULL);
        HWND btnCariID = CreateWindow("BUTTON", "Cari ID", WS_VISIBLE | WS_CHILD, 393, 336, 95, 28, hwnd, (HMENU)ID_BTN_CARI_ID, NULL, NULL);
        HWND btnUpdate = CreateWindow("BUTTON", "Update Data", WS_VISIBLE | WS_CHILD, 496, 336, 100, 28, hwnd, (HMENU)ID_BTN_UPDATE, NULL, NULL);
        HWND btnCheckOut = CreateWindow("BUTTON", "Check-Out", WS_VISIBLE | WS_CHILD, 604, 336, 98, 28, hwnd, (HMENU)ID_BTN_CHECKOUT, NULL, NULL);

        // Tombol Hapus Data berwarna merah (BS_OWNERDRAW)
        HWND btnHapus = CreateWindow("BUTTON", "Hapus Data", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
                                     710, 336, 100, 28, hwnd, (HMENU)ID_BTN_HAPUS, NULL, NULL);

        HWND btnSortTag = CreateWindow("BUTTON", "Urutkan Tagihan Tertinggi (Bubble Sort)", WS_VISIBLE | WS_CHILD,
                                       35, 375, 380, 28, hwnd, (HMENU)ID_BTN_SORT_TAG, NULL, NULL);
        HWND btnSortID = CreateWindow("BUTTON", "Urutkan ID Kamar A-Z (Selection Sort)", WS_VISIBLE | WS_CHILD,
                                      430, 375, 380, 28, hwnd, (HMENU)ID_BTN_SORT_ID, NULL, NULL);

        // --- GROUPBOX 4: TABEL DAFTAR PENGHUNI ---
        HWND gbTabel = CreateWindow("BUTTON", " Daftar Rekaman Data Penghuni (Array of Structs) ",
                                    WS_VISIBLE | WS_CHILD | BS_GROUPBOX,
                                    20, 425, 805, 260, hwnd, NULL, NULL, NULL);
        SendMessage(gbTabel, WM_SETFONT, (WPARAM)hFontBold, TRUE);

        hListOutput = CreateWindow("EDIT", "", WS_VISIBLE | WS_CHILD | WS_BORDER | ES_MULTILINE | ES_READONLY | WS_VSCROLL,
                                   35, 450, 775, 220, hwnd, NULL, NULL, NULL);
        SendMessage(hListOutput, WM_SETFONT, (WPARAM)hFontMono, TRUE);

        // Terapkan Font Segoe UI ke seluruh kontrol
        HWND controls[] = {
            lbl1, lbl2, lbl3, lbl4, lbl5, lbl6, lbl7, lbl8,
            hEditNama, hEditLantai, hEditKamar, hEditTipe, hEditDurasi, hEditKwh, hEditTelat, hEditTarget,
            btnCheckIn, btnStatistik, btnCariNama, btnCariID, btnUpdate, btnCheckOut, btnHapus, btnSortTag, btnSortID};
        for (int i = 0; i < 25; i++)
        {
            SendMessage(controls[i], WM_SETFONT, (WPARAM)hFontUI, TRUE);
        }

        refreshTampilanUI();
        break;
    }

    // Menggambar Tombol Hapus Data berwarna merah
    case WM_DRAWITEM:
    {
        LPDRAWITEMSTRUCT pDIS = (LPDRAWITEMSTRUCT)lp;
        if (pDIS->CtlID == ID_BTN_HAPUS)
        {
            BOOL ditekan = (pDIS->itemState & ODS_SELECTED);
            COLORREF warnaBg = ditekan ? WARNA_BTN_MERAH_DK : WARNA_BTN_MERAH;

            HBRUSH hBrushBtn = CreateSolidBrush(warnaBg);
            HPEN hPenBtn = CreatePen(PS_SOLID, 1, warnaBg);
            SelectObject(pDIS->hDC, hBrushBtn);
            SelectObject(pDIS->hDC, hPenBtn);

            RoundRect(pDIS->hDC, pDIS->rcItem.left, pDIS->rcItem.top,
                      pDIS->rcItem.right, pDIS->rcItem.bottom, 6, 6);

            char teksTombol[64];
            GetWindowText(pDIS->hwndItem, teksTombol, 64);
            SetBkMode(pDIS->hDC, TRANSPARENT);
            SetTextColor(pDIS->hDC, WARNA_PUTIH);
            SelectObject(pDIS->hDC, hFontBold);
            DrawText(pDIS->hDC, teksTombol, -1, &pDIS->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            DeleteObject(hBrushBtn);
            DeleteObject(hPenBtn);
            return TRUE;
        }
        break;
    }

    // Pewarnaan Latar Belakang & Teks (Denah Kamar kembali warna Biru)
    case WM_CTLCOLORSTATIC:
    {
        HDC hdcStatic = (HDC)wp;
        HWND hwndCtrl = (HWND)lp;

        if (hwndCtrl == hLabelHeader)
        {
            SetTextColor(hdcStatic, WARNA_PUTIH);
            SetBkColor(hdcStatic, WARNA_HEADER);
            return (INT_PTR)hBrushHeader;
        }
        if (hwndCtrl == hLabelDenah)
        {
            SetTextColor(hdcStatic, WARNA_TEKS_BIRU);
            SetBkColor(hdcStatic, WARNA_PUTIH);
            return (INT_PTR)hBrushPutih;
        }
        SetTextColor(hdcStatic, WARNA_TEKS_GELAP);
        SetBkColor(hdcStatic, WARNA_BG_UTAMA);
        return (INT_PTR)hBrushBgUtama;
    }

    // Pewarnaan Kotak Input & Tabel Output agar Putih Bersih
    case WM_CTLCOLOREDIT:
    {
        HDC hdcEdit = (HDC)wp;
        SetTextColor(hdcEdit, WARNA_TEKS_GELAP);
        SetBkColor(hdcEdit, WARNA_PUTIH);
        return (INT_PTR)hBrushPutih;
    }

    case WM_COMMAND:
    {
        switch (LOWORD(wp))
        {
        case ID_BTN_CHECKIN:
            prosesCheckInUI(hwnd);
            break;
        case ID_BTN_UPDATE:
            prosesUpdateUI(hwnd);
            break;
        case ID_BTN_CHECKOUT:
            prosesCheckOutUI(hwnd);
            break;
        case ID_BTN_HAPUS:
            prosesHapusUI(hwnd);
            break;
        case ID_BTN_STATISTIK:
            prosesStatistikUI(hwnd);
            break;
        case ID_BTN_SORT_TAG:
            bubbleSortTagihan();
            simpanDataKeFile();
            refreshTampilanUI();
            break;
        case ID_BTN_SORT_ID:
            selectionSortIDKamar();
            simpanDataKeFile();
            refreshTampilanUI();
            break;
        case ID_BTN_CARI_NAMA:
        {
            char target[50], hasil[256];
            GetWindowText(hEditTarget, target, 50);
            int idx = sequentialSearchNama(target);
            if (idx != -1)
            {
                sprintf(hasil, "Ditemukan (Sequential Search):\nID: %s | Nama: %s | Tagihan: Rp %.2f | Status: %s",
                        daftarPenghuni[idx].idKamar, daftarPenghuni[idx].namaPenghuni,
                        daftarPenghuni[idx].totalTagihan, daftarPenghuni[idx].statusSewa);
                MessageBox(hwnd, hasil, "Hasil Pencarian", MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(hwnd, "Nama tidak ditemukan!", "Hasil Pencarian", MB_ICONWARNING);
            }
            break;
        }
        case ID_BTN_CARI_ID:
        {
            char target[20], hasil[256];
            GetWindowText(hEditTarget, target, 20);
            selectionSortIDKamar();
            refreshTampilanUI();
            int idx = binarySearchIDKamar(target);
            if (idx != -1)
            {
                sprintf(hasil, "Ditemukan (Binary Search):\nID: %s | Nama: %s | Tagihan: Rp %.2f | Status: %s",
                        daftarPenghuni[idx].idKamar, daftarPenghuni[idx].namaPenghuni,
                        daftarPenghuni[idx].totalTagihan, daftarPenghuni[idx].statusSewa);
                MessageBox(hwnd, hasil, "Hasil Pencarian", MB_ICONINFORMATION);
            }
            else
            {
                MessageBox(hwnd, "ID Kamar tidak ditemukan!", "Hasil Pencarian", MB_ICONWARNING);
            }
            break;
        }
        }
        break;
    }

    case WM_DESTROY:
        DeleteObject(hBrushBgUtama);
        DeleteObject(hBrushHeader);
        DeleteObject(hBrushPutih);
        DeleteObject(hFontUI);
        DeleteObject(hFontBold);
        DeleteObject(hFontHeader);
        DeleteObject(hFontMono);
        PostQuitMessage(0);
        break;

    default:
        return DefWindowProc(hwnd, msg, wp, lp);
    }
    return 0;
}

// =========================================================================
// [MATERI 5: Perulangan while] Event Loop Utama Windows (WinMain)
// =========================================================================
int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow)
{
    inisialisasiDenah();
    muatDataDariFile();

    WNDCLASS wc = {0};
    wc.hbrBackground = CreateSolidBrush(WARNA_BG_UTAMA);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hInstance = hInst;
    wc.lpszClassName = "KostAppModernClass";
    wc.lpfnWndProc = WindowProcedure;

    if (!RegisterClass(&wc))
        return -1;

    CreateWindow("KostAppModernClass", "Sistem Manajemen Kost & Kontrakan - GUI Modern",
                 WS_OVERLAPPEDWINDOW | WS_VISIBLE,
                 100, 40, 860, 740, NULL, NULL, hInst, NULL);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0))
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return 0;
}