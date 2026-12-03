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
    printf("==========================\n");
    printf("Masukkan pilihan: ");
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

void dataContoh(pinjaman data[], int *jumlahData){
    /*Data Contoh 1*/
    data[0].id = 1;
    strcpy(data[0].namaBarang, "Charger laptop");
    strcpy(data[0].namaPihak, "Damha");
    strcpy(data[0].kelompok, "Kos");
    data[0].arah = 1; // Saya meminjamkan
    data[0].jenis = 2; // 2 = barang
    data[0].jumlah = 2; 
    data[0].sisaHari = 3;
    data[0].status = 0; //Belum kembali

    /*Data Contoh 2*/
    data[1].id = 2;
    strcpy(data[1].namaBarang, "Uang pribadi");
    strcpy(data[1].namaPihak, "Tebor");
    strcpy(data[1].kelompok, "Pribadi");
    data[1].arah = 1; // Saya meminjamkan
    data[1].jenis = 1; // 1 = Uang
    data[1].jumlah = 50000; 
    data[1].sisaHari = -2;
    data[1].status = 0; //Belum kembali

    /*Data Contoh 3*/
    data[2].id = 3;
    strcpy(data[2].namaBarang, "Buku catatan");
    strcpy(data[2].namaPihak, "Budi");
    strcpy(data[2].kelompok, "kelas");
    data[2].arah = 2; // Saya meminjam
    data[2].jenis = 2; // Barang
    data[2].jumlah = 5; 
    data[2].sisaHari = -2;
    data[2].status = 0; //Belum kembali

    /*Data Contoh 4*/
    data[3].id = 4;
    strcpy(data[3].namaBarang, "Gunting");
    strcpy(data[3].namaPihak, "Olda");
    strcpy(data[3].kelompok, "pribadi");
    data[3].arah = 2; // Saya meminjam
    data[3].jenis = 2; // barang
    data[3].jumlah = 1; 
    data[3].sisaHari = 7;
    data[3].status = 0; //Belum kembali

    /*Data Contoh 5*/
    data[4].id = 5;
    strcpy(data[4].namaBarang, "Uang patungan");
    strcpy(data[4].namaPihak, "Zaid");
    strcpy(data[4].kelompok, "kos");
    data[4].arah = 1; // Saya meminjamkan
    data[4].jenis = 1; // 1 = Uang
    data[4].jumlah = 5000; 
    data[4].sisaHari = -3;
    data[4].status = 1; //Belum kembali
    
    *jumlahData = 5;
}


void tampilkanData(pinjaman data[], int jumlahData) {
    if (jumlahData == 0) {
        printf("Belum ada data.\n");
        return;
    }

    printf("\n%-3s %-16s %-10s %-8s %-12s %-14s %-6s %s\n",
        "ID", "Barang", "Pihak", "Kelompok",
        "Arah", "Jumlah", "Sisa", "Status");

    for (int i = 0; i < jumlahData; i++) {
        const char *teksArah;
        const char *teksStatus;
        char teksJumlah[20];

        // Menentukan arah peminjaman
        if (data[i].arah == 1) {
            teksArah = "Meminjamkan";
        } else {
            teksArah = "Meminjam";
        }

        // Menentukan format jumlah
        if (data[i].jenis == 1) {
            snprintf(teksJumlah, sizeof(teksJumlah),
                     "Rp %d", data[i].jumlah);
        } else {
            snprintf(teksJumlah, sizeof(teksJumlah),
                     "%d unit", data[i].jumlah);
        }

        // Menentukan status pengembalian
        if (data[i].status == 1) {
            teksStatus = "Sudah kembali";
        } else {
            teksStatus = "Belum kembali";
        }

        // Menampilkan seluruh data
        printf("%-3d %-16s %-10s %-8s %-12s %-14s %-6d %s\n",
            data[i].id,
            data[i].namaBarang,
            data[i].namaPihak,
            data[i].kelompok,
            teksArah,
            teksJumlah,
            data[i].sisaHari,
            teksStatus);
    }
}

int main(void) {
   /*Array of struct dan penghitung isinya*/
   pinjaman data[KAPASITAS];
   int jumlahData = 0;
   int pilihan;

    // Muat Data Contoh
    dataContoh(data, &jumlahData);

    do {
        tampilkanMenu();
        pilihan = validasiAngka(0, 6);

        switch (pilihan) {
            case 1: printf("[Tambah data - belum dibuat]\n"); break;
            case 2: tampilkanData(data, jumlahData); break;
            case 3: printf("[Perbarui status - belum dibuat]\n"); break;
            case 4: printf("[Data terlambat - belum dibuat]\n"); break;
            case 5: printf("[Rekap - belum dibuat]\n"); break;
            case 6: printf("[Cari - belum dibuat]\n"); break;
            case 0: printf("[keluar - Terima kasih\n"); break;
        }
    } while (pilihan != 0);

   return 0;
}