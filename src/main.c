#include <stdio.h>
#include <string.h>

/*--------- Deklarasi Konstanta ---------*/
#define KAPASITAS 20
#define PANJANG_BARANG 40
#define PANJANG_NAMA 20
#define PANJANG_GRUP 20

/*Struct: Kumpulan informasi catatan peminjamn*/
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

int main(void) {
   /*Array of struct dan penghitung isinya*/
   pinjaman data[KAPASITAS];
   int jumlahData = 0;
}