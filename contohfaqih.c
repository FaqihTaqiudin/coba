#include <stdio.h>

// Struktur data untuk menyimpan genre dan jumlah penjualannya
typedef struct {
    char genre[50];
    int terjual;
} PenjualanBuku;

PenjualanBuku daftar[100];
int jumlahData = 0;

// Pengganti <ctype.h> & <string.h>: mengubah string ke huruf kecil secara manual
void keHurufKecil(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        if (src[i] >= 'A' && src[i] <= 'Z') {
            dest[i] = src[i] + 32; // Konversi ASCII huruf besar ke kecil
        } else {
            dest[i] = src[i];
        }
        i++;
    }
    dest[i] = '\0';
}

// Pengganti strcpy() dari <string.h>
void salinString(char *dest, const char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

// Pengganti strcmp() dari <string.h>
int bandingkanString(const char *s1, const char *s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return s1[i] - s2[i];
        }
        i++;
    }
    return s1[i] - s2[i];
}

// Pengganti strstr() dari <string.h> untuk mencari potongan kata
int mengandungKata(const char *teks, const char *kata) {
    if (kata[0] == '\0') return 1;
    for (int i = 0; teks[i] != '\0'; i++) {
        int j = 0;
        while (kata[j] != '\0' && teks[i + j] == kata[j]) {
            j++;
        }
        if (kata[j] == '\0') {
            return 1; // Ditemukan
        }
    }
    return 0; // Tidak ditemukan
}

// 1. Fungsi Menyimpan Data ke File (Save)
void simpanKeFile() {
    FILE *file = fopen("data_penjualan_buku.txt", "w");
    if (file == NULL) {
        printf("[Error] Gagal membuka file untuk menyimpan data!\n");
        return;
    }

    for (int i = 0; i < jumlahData; i++) {
        fprintf(file, "%s|%d\n", daftar[i].genre, daftar[i].terjual);
    }

    fclose(file);
    printf("[Sukses] Data berhasil disimpan ke 'data_penjualan_buku.txt'.\n");
}

// 2. Fungsi Memanggil / Memuat Data dari File (Load)
void muatDariFile() {
    FILE *file = fopen("data_penjualan_buku.txt", "r");
    if (file == NULL) {
        printf("[Info] File 'data_penjualan_buku.txt' belum ada. Memulai dengan data kosong.\n");
        return;
    }

    jumlahData = 0;
    while (jumlahData < 100 && 
           fscanf(file, " %49[^|]|%d\n", daftar[jumlahData].genre, &daftar[jumlahData].terjual) == 2) {
        jumlahData++;
    }

    fclose(file);
    printf("[Sukses] Berhasil memuat %d data dari 'data_penjualan_buku.txt'.\n", jumlahData);
}

// 3. Fungsi Input Data Baru
void tambahData() {
    if (jumlahData >= 100) {
        printf("[Peringatan] Kapasitas array penuh!\n");
        return;
    }

    char inputGenre[50];
    int inputJumlah;

    printf("Masukkan nama genre buku: ");
    scanf(" %49[^\n]", inputGenre);

    // Cek apakah genre sudah ada sebelumnya
    char cariKecil[50], dataKecil[50];
    keHurufKecil(cariKecil, inputGenre);
    for (int i = 0; i < jumlahData; i++) {
        keHurufKecil(dataKecil, daftar[i].genre);
        if (bandingkanString(cariKecil, dataKecil) == 0) {
            printf("[Info] Genre '%s' sudah ada dengan penjualan %d.\n", daftar[i].genre, daftar[i].terjual);
            printf("Masukkan tambahan penjualan untuk digabungkan: ");
            scanf("%d", &inputJumlah);
            daftar[i].terjual += inputJumlah;
            printf("[Sukses] Total penjualan '%s' sekarang menjadi %d.\n", daftar[i].genre, daftar[i].terjual);
            return;
        }
    }

    printf("Masukkan jumlah buku terjual: ");
    scanf("%d", &inputJumlah);

    salinString(daftar[jumlahData].genre, inputGenre);
    daftar[jumlahData].terjual = inputJumlah;
    jumlahData++;

    printf("[Sukses] Data genre '%s' berhasil ditambahkan.\n", inputGenre);
}

// 4. Fungsi Menampilkan Semua Data
void tampilkanData() {
    if (jumlahData == 0) {
        printf("\n[Info] Belum ada data penjualan yang tersimpan.\n");
        return;
    }

    printf("\n==============================================\n");
    printf("No. | %-25s | %s\n", "Genre Buku", "Terjual");
    printf("----------------------------------------------\n");
    for (int i = 0; i < jumlahData; i++) {
        printf("%-3d | %-25s | %d buku\n", i + 1, daftar[i].genre, daftar[i].terjual);
    }
    printf("==============================================\n");
}

// 5. Fungsi Searching (Linear Search berdasarkan nama genre)
void cariData() {
    if (jumlahData == 0) {
        printf("[Info] Data masih kosong.\n");
        return;
    }

    char keyword[50], keywordKecil[50], tempGenre[50];
    printf("Masukkan nama genre yang dicari: ");
    scanf(" %49[^\n]", keyword);
    keHurufKecil(keywordKecil, keyword);

    int ditemukan = 0;
    printf("\n--- Hasil Pencarian ---\n");
    for (int i = 0; i < jumlahData; i++) {
        keHurufKecil(tempGenre, daftar[i].genre);
        if (mengandungKata(tempGenre, keywordKecil)) {
            printf("- Genre: %s | Terjual: %d buku (Indeks ke-%d)\n", 
                   daftar[i].genre, daftar[i].terjual, i + 1);
            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        printf("Genre dengan kata kunci '%s' tidak ditemukan.\n", keyword);
    }
}

// 6. Fungsi Mengganti / Edit Data
void ubahData() {
    if (jumlahData == 0) {
        printf("[Info] Data masih kosong.\n");
        return;
    }

    tampilkanData();
    int nomor;
    printf("Pilih nomor urut data yang ingin diganti (1 - %d): ", jumlahData);
    scanf("%d", &nomor);

    if (nomor < 1 || nomor > jumlahData) {
        printf("[Error] Nomor urut tidak valid!\n");
        return;
    }

    int idx = nomor - 1;
    printf("Data saat ini -> Genre: %s | Terjual: %d\n", daftar[idx].genre, daftar[idx].terjual);

    printf("Masukkan nama genre baru: ");
    scanf(" %49[^\n]", daftar[idx].genre);
    printf("Masukkan jumlah penjualan baru: ");
    scanf("%d", &daftar[idx].terjual);

    printf("[Sukses] Data nomor %d berhasil diperbarui!\n", nomor);
}

// 7. Fungsi Sorting (Bubble Sort berdasarkan jumlah penjualan)
void urutkanData() {
    if (jumlahData < 2) {
        printf("[Info] Data terlalu sedikit untuk diurutkan.\n");
        return;
    }

    int pilihan;
    printf("\nUrutkan berdasarkan jumlah penjualan:\n");
    printf("1. Terbanyak ke Tersedikit (Descending)\n");
    printf("2. Tersedikit ke Terbanyak (Ascending)\n");
    printf("Pilihan: ");
    scanf("%d", &pilihan);

    for (int i = 0; i < jumlahData - 1; i++) {
        for (int j = 0; j < jumlahData - i - 1; j++) {
            int kondisiTukar = 0;
            if (pilihan == 1 && daftar[j].terjual < daftar[j + 1].terjual) {
                kondisiTukar = 1;
            } else if (pilihan == 2 && daftar[j].terjual > daftar[j + 1].terjual) {
                kondisiTukar = 1;
            }

            if (kondisiTukar) {
                PenjualanBuku temp = daftar[j];
                daftar[j] = daftar[j + 1];
                daftar[j + 1] = temp;
            }
        }
    }

    printf("[Sukses] Data berhasil diurutkan!\n");
    tampilkanData();
}

// 8. Fungsi Menampilkan Genre yang Sedang Tren (Penjualan Tertinggi)
void tampilkanGenreTren() {
    if (jumlahData == 0) {
        printf("\n[Info] Data masih kosong, belum ada genre yang sedang tren.\n");
        return;
    }

    // Mencari nilai penjualan tertinggi
    int maxTerjual = daftar[0].terjual;
    for (int i = 1; i < jumlahData; i++) {
        if (daftar[i].terjual > maxTerjual) {
            maxTerjual = daftar[i].terjual;
        }
    }

    if (maxTerjual <= 0) {
        printf("\n[Info] Belum ada buku yang terjual (semua penjualan bernilai 0).\n");
        return;
    }

    printf("\n==============================================\n");
    printf("       GENRE YANG SEDANG TREN SAAT INI\n");
    printf("----------------------------------------------\n");
    for (int i = 0; i < jumlahData; i++) {
        if (daftar[i].terjual == maxTerjual) {
            printf(" * %-25s (%d buku terjual)\n", daftar[i].genre, daftar[i].terjual);
        }
    }
    printf("==============================================\n");
}

int main() {
    int menu;

    muatDariFile();

    do {
        printf("\n=== SISTEM PENDATAAN PENJUALAN BUKU ===\n");
        printf("1. Tambah Data Penjualan Genre\n");
        printf("2. Tampilkan Semua Data\n");
        printf("3. Cari Genre (Searching)\n");
        printf("4. Urutkan Penjualan (Sorting)\n");
        printf("5. Ganti / Edit Data\n");
        printf("6. Simpan Data ke File\n");
        printf("7. Muat Ulang Data dari File\n");
        printf("8. Lihat Genre Sedang Tren\n");
        printf("0. Keluar\n");
        printf("Pilih menu (0-8): ");
        scanf("%d", &menu);

        switch (menu) {
            case 1: tambahData(); break;
            case 2: tampilkanData(); break;
            case 3: cariData(); break;
            case 4: urutkanData(); break;
            case 5: ubahData(); break;
            case 6: simpanKeFile(); break;
            case 7: muatDariFile(); break;
            case 8: tampilkanGenreTren(); break;
            case 0: 
                printf("Menyimpan perubahan terakhir...\n");
                simpanKeFile();
                printf("Program selesai. Terima kasih!\n"); 
                break;
            default: 
                printf("[Error] Pilihan menu tidak tersedia.\n");
        }
    } while (menu != 0);

    return 0;
}
