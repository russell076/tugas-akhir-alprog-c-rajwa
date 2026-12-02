#include <stdio.h>
#include <string.h>

/*--------- Deklarasi Konstanta ---------*/
#define KAPASITAS 20
#define PANJANG_BARANG 40
#define PANJANG_NAMA 20
#define PANJANG_GRUP 20

/*Struct: Kumpulan informasi catatan peminjaman*/
typedef struct {
    int id;
    char namaBarang[PANJANG_BARANG];
    char namaPihak[PANJANG_NAMA];
    char kelompok[PANJANG_GRUP];
    int arah;
    int jenis;
    int jumlah;
    int sisaHari;
    int status;
} pinjaman;

void tampilkanMenu(void) {
    printf("\n==========================\n");
    printf("  LOAN MANAGEMENT SYSTEM   \n");            
    printf("==========================\n");
    printf("1. Tambah data\n");
    printf("2. Tampilkan data\n");
    printf("3. Perbarui status\n");
    printf("4. Lihat yang telat\n");
    printf("5. Rekap\n");
    printf("6. Cari\n");
    printf("0. Keluar\n");
}

int validasiAngka(int bawah, int atas) {
    char baris[50];
    int angka;

    if (fgets(baris, sizeof(baris), stdin) != NULL && sscanf(baris, "%d", &angka) == 1 ) {
        if (angka >= bawah && angka <= atas) {
            return angka;
        }
    }
    printf("Input tidak valid, coba lagi.");
}

void validasiTeks(const char *pesan, char tujuan[], int ukuran) {
    printf("%s", pesan);
    do {
        fgets(tujuan, ukuran, stdin);
        tujuan[strcspn(tujuan, "\n")] = '\0';

        if (tujuan[0] == '\0') {
            printf("Tidak boleh kosong.\n");
        }
    } while (tujuan[0] == '\0');   
}


int main(void) {
   /*Array of struct dan penghitung isinya*/
   pinjaman data[KAPASITAS];
   int jumlahData = 0;
   int pilihan;

    do {
        tampilkanMenu();
        pilihan = validasiAngka(0, 6);

        switch (pilihan) {
            case 1: printf("[Tambah data - belum dibuat]\n"); break;
            case 2: printf("[Tampilkan data - belum dibuat]\n"); break;
            case 3: printf("[Perbarui status - belum dibuat]\n"); break;
            case 4: printf("[Data terlambat - belum dibuat]\n"); break;
            case 5: printf("[Rekap - belum dibuat]\n"); break;
            case 6: printf("[Cari - belum dibuat]\n"); break;
            case 0: printf("[keluar - Terima kasih\n"); break;
        }
    } while (pilihan != 0);

   return 0;
}