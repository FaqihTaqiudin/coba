#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_GENRE 100
#define MAX_NAMA 100
#define NAMA_FILE "data_genre.dat"

typedef struct {
    char nama[MAX_NAMA];
    int pembelian;
} Genre;

void bersihkan_buffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

void baca_baris(char *buffer, int ukuran) {
    if (fgets(buffer, ukuran, stdin) != NULL) {
        buffer[strcspn(buffer, "\n")] = '\0';
    }
}

int simpan_ke_file(const Genre *daftar, int jumlah) {
    FILE *fp = fopen(NAMA_FILE, "wb");
    if (fp == NULL) {
        printf("Gagal membuka file '%s' untuk menyimpan data.\n", NAMA_FILE);
        return 0;
    }

    if (fwrite(&jumlah, sizeof(int), 1, fp) != 1) {
        printf("Gagal menulis jumlah genre ke file.\n");
        fclose(fp);
        return 0;
    }

    if (jumlah > 0 && fwrite(daftar, sizeof(Genre), (size_t)jumlah, fp) != (size_t)jumlah) {
        printf("Gagal menulis data genre ke file.\n");
        fclose(fp);
        return 0;
    }

    fclose(fp);
    return 1;
}

int muat_dari_file(Genre *daftar, int *jumlah) {
    FILE *fp = fopen(NAMA_FILE, "rb");
    if (fp == NULL) {
        return 0;
    }

    int n = 0;
    if (fread(&n, sizeof(int), 1, fp) != 1 || n < 0 || n > MAX_GENRE) {
        fclose(fp);
        return 0;
    }

    if (n > 0 && fread(daftar, sizeof(Genre), (size_t)n, fp) != (size_t)n) {
        fclose(fp);
        return 0;
    }

    *jumlah = n;
    fclose(fp);
    return 1;
}

void tampilkan_dan_tentukan_populer(const Genre *daftar, int jumlah) {
    if (jumlah <= 0) {
        printf("\nBelum ada data genre yang tersedia.\n");
        return;
    }

    int maks = daftar[0].pembelian;
    int total = 0;

    for (int i = 0; i < jumlah; i++) {
        total += daftar[i].pembelian;
        if (daftar[i].pembelian > maks) {
            maks = daftar[i].pembelian;
        }
    }

    printf("\n=== DAFTAR GENRE & JUMLAH PEMBELIAN ===\n");
    for (int i = 0; i < jumlah; i++) {
        printf("%d. %-25s : %d pembelian\n", i + 1, daftar[i].nama, daftar[i].pembelian);
    }
    printf("Total seluruh pembelian: %d\n", total);

    printf("\n>>> GENRE TERPOPULER (Pembelian tertinggi: %d) <<<\n", maks);
    for (int i = 0; i < jumlah; i++) {
        if (daftar[i].pembelian == maks) {
            printf("- %s\n", daftar[i].nama);
        }
    }
}

void input_data_baru(Genre *daftar, int *jumlah) {
    int n = 0;
    while (1) {
        printf("\nMasukkan jumlah genre (1 - %d): ", MAX_GENRE);
        if (scanf("%d", &n) == 1 && n >= 1 && n <= MAX_GENRE) {
            bersihkan_buffer();
            break;
        }
        printf("Input tidak valid. Masukkan angka antara 1 sampai %d.\n", MAX_GENRE);
        bersihkan_buffer();
    }

    for (int i = 0; i < n; i++) {
        printf("\nGenre ke-%d:\n", i + 1);
        while (1) {
            printf("  Nama genre: ");
            baca_baris(daftar[i].nama, MAX_NAMA);
            if (strlen(daftar[i].nama) > 0) {
                break;
            }
            printf("  Nama genre tidak boleh kosong.\n");
        }

        while (1) {
            printf("  Jumlah pembelian: ");
            if (scanf("%d", &daftar[i].pembelian) == 1 && daftar[i].pembelian >= 0) {
                bersihkan_buffer();
                break;
            }
            printf("  Jumlah pembelian harus berupa angka 0 atau lebih.\n");
            bersihkan_buffer();
        }
    }

    *jumlah = n;
    if (simpan_ke_file(daftar, *jumlah)) {
        printf("\nData berhasil disimpan ke '%s'.\n", NAMA_FILE);
    }
    tampilkan_dan_tentukan_populer(daftar, *jumlah);
}

void perbarui_data(Genre *daftar, int *jumlah) {
    if (*jumlah <= 0) {
        printf("\nData masih kosong. Silakan input data baru terlebih dahulu.\n");
        return;
    }

    int pilihan = 0;
    while (1) {
        printf("\n=== MENU PERBARUI DATA ===\n");
        printf("1. Ubah jumlah pembelian (set nilai baru)\n");
        printf("2. Tambah jumlah pembelian (akumulasi)\n");
        printf("3. Ubah nama genre\n");
        printf("4. Tambah genre baru ke daftar\n");
        printf("5. Kembali ke menu utama\n");
        printf("Pilih (1-5): ");

        if (scanf("%d", &pilihan) == 1 && pilihan >= 1 && pilihan <= 5) {
            bersihkan_buffer();
            break;
        }
        printf("Pilihan tidak valid.\n");
        bersihkan_buffer();
    }

    if (pilihan == 5) {
        return;
    }

    if (pilihan == 4) {
        if (*jumlah >= MAX_GENRE) {
            printf("Kapasitas maksimal genre (%d) sudah penuh.\n", MAX_GENRE);
            return;
        }
        Genre baru;
        while (1) {
            printf("Nama genre baru: ");
            baca_baris(baru.nama, MAX_NAMA);
            if (strlen(baru.nama) > 0) break;
            printf("Nama genre tidak boleh kosong.\n");
        }
        while (1) {
            printf("Jumlah pembelian awal: ");
            if (scanf("%d", &baru.pembelian) == 1 && baru.pembelian >= 0) {
                bersihkan_buffer();
                break;
            }
            printf("Masukkan angka 0 atau lebih.\n");
            bersihkan_buffer();
        }
        daftar[*jumlah] = baru;
        (*jumlah)++;
        if (simpan_ke_file(daftar, *jumlah)) {
            printf("Genre baru ditambahkan dan disimpan.\n");
        }
        tampilkan_dan_tentukan_populer(daftar, *jumlah);
        return;
    }

    printf("\nPilih nomor genre:\n");
    for (int i = 0; i < *jumlah; i++) {
        printf("%d. %s (%d pembelian)\n", i + 1, daftar[i].nama, daftar[i].pembelian);
    }

    int idx = 0;
    while (1) {
        printf("Nomor genre (1 - %d): ", *jumlah);
        if (scanf("%d", &idx) == 1 && idx >= 1 && idx <= *jumlah) {
            bersihkan_buffer();
            idx -= 1;
            break;
        }
        printf("Nomor tidak valid.\n");
        bersihkan_buffer();
    }

    if (pilihan == 1) {
        int nilai_baru = 0;
        while (1) {
            printf("Jumlah pembelian baru untuk '%s': ", daftar[idx].nama);
            if (scanf("%d", &nilai_baru) == 1 && nilai_baru >= 0) {
                bersihkan_buffer();
                break;
            }
            printf("Masukkan angka 0 atau lebih.\n");
            bersihkan_buffer();
        }
        daftar[idx].pembelian = nilai_baru;
    } else if (pilihan == 2) {
        int tambahan = 0;
        while (1) {
            printf("Tambahan pembelian untuk '%s': ", daftar[idx].nama);
            if (scanf("%d", &tambahan) == 1 && tambahan >= 0) {
                bersihkan_buffer();
                break;
            }
            printf("Masukkan angka 0 atau lebih.\n");
            bersihkan_buffer();
        }
        daftar[idx].pembelian += tambahan;
    } else if (pilihan == 3) {
        char nama_baru[MAX_NAMA];
        while (1) {
            printf("Nama baru untuk '%s': ", daftar[idx].nama);
            baca_baris(nama_baru, MAX_NAMA);
            if (strlen(nama_baru) > 0) break;
            printf("Nama genre tidak boleh kosong.\n");
        }
        strcpy(daftar[idx].nama, nama_baru);
    }

    if (simpan_ke_file(daftar, *jumlah)) {
        printf("Perubahan berhasil disimpan ke '%s'.\n", NAMA_FILE);
    }
    tampilkan_dan_tentukan_populer(daftar, *jumlah);
}

int main(void) {
    Genre daftar[MAX_GENRE];
    int jumlah = 0;

    if (muat_dari_file(daftar, &jumlah)) {
        printf("Data tersimpan berhasil dimuat dari '%s' (%d genre).\n", NAMA_FILE, jumlah);
    } else {
        printf("Belum ada file '%s' atau data masih kosong.\n", NAMA_FILE);
    }

    int menu = 0;
    while (1) {
        printf("\n=== ANALISIS GENRE BUKU TERPOPULER ===\n");
        printf("1. Input data genre & pembelian baru\n");
        printf("2. Panggil & lihat data tersimpan + genre terpopuler\n");
        printf("3. Perbarui data genre / pembelian\n");
        printf("4. Keluar\n");
        printf("Pilih menu (1-4): ");

        if (scanf("%d", &menu) != 1) {
            printf("Input harus berupa angka.\n");
            bersihkan_buffer();
            continue;
        }
        bersihkan_buffer();

        switch (menu) {
            case 1:
                input_data_baru(daftar, &jumlah);
                break;
            case 2:
                if (muat_dari_file(daftar, &jumlah)) {
                    tampilkan_dan_tentukan_populer(daftar, jumlah);
                } else {
                    printf("Tidak dapat memuat data dari '%s'.\n", NAMA_FILE);
                }
                break;
            case 3:
                perbarui_data(daftar, &jumlah);
                break;
            case 4:
                printf("Program selesai. Sampai jumpa!\n");
                return 0;
            default:
                printf("Pilihan menu tidak tersedia.\n");
                break;
        }
    }
}