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
    int nominal;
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
    printf("4. Rekap\n");
    printf("5. Cari\n");
    printf("0. Keluar\n");
}


int validasiAngka(const char *pesan, int bawah, int atas) {
    char baris[50];
    int angka;

    while (1) {
        printf("%s", pesan);

        // Memastikan agar input tidak kosong
        if (fgets(baris, sizeof(baris), stdin) == NULL) {
            return -1;
        }

        // Memastikan input berupa angka
        if (sscanf(baris, "%d", &angka) != 1) {
            printf("Input harus berupa angka!\n");
            continue;
        }

        // Memastikan angka berada dalam rentang
        if (angka < bawah || angka > atas) {
            printf("Pilihan harus antara %d dan %d!\n",
                   bawah, atas);
            continue;
        }

        return angka;
    }
}


void validasiTeks(const char *pesan, char tujuan[], int ukuran) {
    do {
        printf("%s", pesan);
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
    data[0].nominal = 2; 
    data[0].sisaHari = 3;
    data[0].status = 0; //Belum kembali

    /*Data Contoh 2*/
    data[1].id = 2;
    strcpy(data[1].namaBarang, "Uang pribadi");
    strcpy(data[1].namaPihak, "Tebor");
    strcpy(data[1].kelompok, "Pribadi");
    data[1].arah = 1; // Saya meminjamkan
    data[1].jenis = 1; // 1 = Uang
    data[1].nominal = 50000; 
    data[1].sisaHari = -2;
    data[1].status = 0; //Belum kembali

    /*Data Contoh 3*/
    data[2].id = 3;
    strcpy(data[2].namaBarang, "Buku catatan");
    strcpy(data[2].namaPihak, "Budi");
    strcpy(data[2].kelompok, "kelas");
    data[2].arah = 2; // Saya meminjam
    data[2].jenis = 2; // Barang
    data[2].nominal = 5; 
    data[2].sisaHari = -2;
    data[2].status = 0; //Belum kembali

    /*Data Contoh 4*/
    data[3].id = 4;
    strcpy(data[3].namaBarang, "Gunting");
    strcpy(data[3].namaPihak, "Olda");
    strcpy(data[3].kelompok, "pribadi");
    data[3].arah = 2; // Saya meminjam
    data[3].jenis = 2; // barang
    data[3].nominal = 1; 
    data[3].sisaHari = 7;
    data[3].status = 0; //Belum kembali

    /*Data Contoh 5*/
    data[4].id = 5;
    strcpy(data[4].namaBarang, "Uang patungan");
    strcpy(data[4].namaPihak, "Zaid");
    strcpy(data[4].kelompok, "kos");
    data[4].arah = 1; // Saya meminjamkan
    data[4].jenis = 1; // 1 = Uang
    data[4].nominal = 5000; 
    data[4].sisaHari = -3;
    data[4].status = 1; //Belum kembali
    
    *jumlahData = 5;
}

// Cetak Header Tabel untuk menampilkan data 
void cetakHeader(void) {
    printf("\n");
    printf("=======================================================================================================================\n");
    printf("%-4s | %-18s | %-15s | %-12s | %-13s | %-15s | %-8s | %-15s\n",
        "ID", "Barang", "Pihak", "Kelompok",
        "Arah", "Nominal", "Tenggat", "Status");
    printf("=======================================================================================================================\n");

}

// Cetak baris tabel untuk menampilkan data
void cetakBaris(pinjaman p) {
    const char *teksArah;
    const char *teksStatus;
    char teksJumlah[30];

    // Menentukan arah peminjaman
    if (p.arah == 1) {
        teksArah = "Meminjamkan";
    } else {
        teksArah = "Meminjam";
    }

    // Menentukan format nominal
    if (p.jenis == 1) {
        snprintf(teksJumlah, sizeof(teksJumlah),
                 "Rp %d", p.nominal);
    } else {
        snprintf(teksJumlah, sizeof(teksJumlah),
                 "%d unit", p.nominal);
    }

    // Menentukan status pengembalian
    if (p.status == 1) {
        teksStatus = "Sudah kembali";
    } else {
        teksStatus = "Belum kembali";
    }

    // Menampilkan seluruh data
    printf("%-4d | %-18s | %-15s | %-12s | %-13s | %-15s | %-8d | %-15s\n",
        p.id,
        p.namaBarang,
        p.namaPihak,
        p.kelompok,
        teksArah,
        teksJumlah,
        p.sisaHari,
        teksStatus);
}


int urutkanData(pinjaman data[], int jumlahData, pinjaman hasil[]) {

    // Salin seluruh data ke array hasil
    for (int i = 0; i < jumlahData; i++) {
        hasil[i] = data[i];
    }

    // Selection Sort berdasarkan sisaHari terkecil
    for (int i = 0; i < jumlahData - 1; i++) {
        int idxMin = i;

        for (int j = i + 1; j < jumlahData; j++) {
            if (hasil[j].sisaHari < hasil[idxMin].sisaHari) {
                idxMin = j;
            }
        }

        // Tukar posisi data
        pinjaman temp = hasil[i];
        hasil[i] = hasil[idxMin];
        hasil[idxMin] = temp;
    }

    return jumlahData;
}

void tampilkanData(pinjaman data[], int jumlahData) {
    pinjaman hasil[KAPASITAS];

    if (jumlahData == 0) {
        printf("Belum ada data.\n");
        return;
    }

    urutkanData(data, jumlahData, hasil);

    cetakHeader();

    for (int i = 0; i < jumlahData; i++) {
        cetakBaris(hasil[i]);
    }

    printf("=======================================================================================================================\n");
}


void tambahData(pinjaman data[], int *jumlahData) {
    pinjaman baru;

    if (*jumlahData >= KAPASITAS) {
        printf("Kapasitas penuh, data tidak bisa ditambah.\n");
        return;
    }

     // Membuat ID otomatis (Pake logika pencarian nilai max)
    int idTerbesar = 0;

    for (int i = 0; i < *jumlahData; i++) {
        if (data[i].id > idTerbesar) {
            idTerbesar = data[i].id;
        }
    }

    baru.id = idTerbesar + 1;

    validasiTeks("Nama barang/uang: ", baru.namaBarang, PANJANG_BARANG);
    validasiTeks("Nama pihak: ", baru.namaPihak, PANJANG_NAMA);
    validasiTeks("Kelompok: ", baru.kelompok, PANJANG_GRUP);
    
    baru.arah = validasiAngka("Arah (1 = saya meminjamkan, 2 = saya meminjam): ", 1, 2);

    baru.jenis = validasiAngka("Jenis (1 = Uang, 2 = Barang): ", 1, 2);

    // Baca Nominal
    if (baru.jenis == 1) {
        baru.nominal = validasiAngka("Nominal(Rp): ", 1, 100000000); // Nominal Rp
    } else {
        baru.nominal = validasiAngka ("Jumlah unit: ", 1, 100); //Jumlah unit barang
    }

    baru.sisaHari = validasiAngka("Tenggat waktu(hari): ", -365, 365);

    baru.status = 0;

    data[*jumlahData] = baru;
    (*jumlahData)++;
    printf("Data berhasil ditambahkan.\n");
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
        pilihan = validasiAngka("Masukkan pilihan: ", 0, 5);

        switch (pilihan) {
            case 1: tambahData(data, &jumlahData); break;
            case 2: tampilkanData(data, jumlahData); break;
            case 3: printf("[Perbarui status - belum dibuat]\n"); break;
            case 4: printf("[Rekap - belum dibuat]\n"); break;
            case 5: printf("[Cari - belum dibuat]\n"); break;
            case 0: printf("[keluar - Terima kasih\n"); break;
        }
    } while (pilihan != 0);

   return 0;
}