# Sistem Manajemen Peminjaman Barang dan Uang Antar Mahasiswa Berbasis Terminal

| Identitas | Keterangan |
|---|---|
| **Nama lengkap** | M Rajwa Sidqi Musali |
| **Kelas** | MKB 1A |

## 1. Ringkasan proyek

| Aspek | Keterangan |
|---|---|
| **Masalah** | Sebagian mahasiswa mengalami kesulitan perihal manajemen peminjaman barang atau uang pribadi, yang terkadang dapat menambah beban stres di tengah tugas akademik yang menumpuk. |
| **Calon pengguna** | Calon pengguna dari sistem ini adalah mahasiswa. |
| **Solusi** | Solusinya berupa program terminal untuk mencatat peminjaman, menampilkan seluruh status peminjaman, mengurutkan prioritas pinjaman berdasarkan batas pengembalian, dan mencari berdasarkan nama pihak. Program juga menghitung total uang yang belum kembali, jumlah barang yang masih dipinjam, dan daftar pinjaman yang melewati batas. Pengguna menjadi tahu mana yang harus ditagih atau dikembalikan terlebih dahulu. |
| **Batasan** | 1. Program tidak menyediakan fitur penghapusan data dan pembatalan perubahan status.<br>2. Tenggat dihitung berdasarkan jumlah hari, bukan tanggal kalender, serta transaksi hanya mencakup uang dan barang.<br>3. Program belum menyediakan fitur konfirmasi kepada pengguna setelah suatu fungsi selesai dijalankan, sehingga pengguna langsung diarahkan kembali ke menu utama. |

## 2. Daftar fitur

**Fitur utama**

| No. | Fitur | Fungsi |
|:---:|---|---|
| 1 | **Tambah Data Peminjaman** | Menambahkan catatan transaksi peminjaman baru ke dalam sistem. |
| 2 | **Tampilkan Data** | Menampilkan seluruh data peminjaman dalam bentuk tabel. |
| 3 | **Urutkan Data (Selection Sort)** | Mengurutkan data berdasarkan sisa hari atau tenggat waktu, dari nilai terkecil ke terbesar. |
| 4 | **Perbarui Status** | Mengubah status transaksi dari belum kembali menjadi sudah kembali berdasarkan ID peminjaman. |
| 5 | **Rekap Data** | Mengolah data untuk menghasilkan ringkasan transaksi peminjaman. |
| 6 | **Cari Data (Linear Search)** | Mencari transaksi berdasarkan nama pihak yang terlibat dalam peminjaman. |
| 7 | **Keluar dari Program** | Mengakhiri program melalui pilihan menu. |

## 3.Pemetaan Konsep

Semua kode berada di `src/main.c`.

| Konsep | Penerapan | Lokasi (fungsi / bagian) |
|--------|-----------|--------------------------|
| **Struct** | `typedef struct` bernama `pinjaman` berisi id, nama barang, nama pihak, kelompok, arah, jenis, nominal, sisa hari, dan status | Bagian atas file, setelah `#define` |
| **Array of struct** | `pinjaman data[KAPASITAS]` di `main()` sebagai penyimpan seluruh catatan, dengan `jumlahData` sebagai penghitung isi | `main()`, `dataContoh()`, `tambahData()` |
| **Fungsi** | Program dipecah menjadi fungsi dengan tugas masing-masing, memakai parameter array dan pointer (`int *jumlahData`) | `tampilkanMenu()`, `validasiAngka()`, `validasiTeks()`, `dataContoh()`, `cetakHeader()`, `cetakBaris()`, `tampilkanData()`, `tambahData()`, `urutkanData()`, `sorting()`, `cariData()`, `perbaruiStatus()`, `rekapData()` |
| **Sorting** | Selection sort berdasarkan `sisaHari` dari terkecil. Data asli disalin ke array `hasil` dulu, sehingga urutan data asli tidak berubah | `urutkanData()` (algoritma), `sorting()` (menu 3), blok pengurutan di dalam `cariData()` |
| **Searching** | Sequential (linear) search berdasarkan nama pihak (`strcmp`) pada menu Cari, dan berdasarkan ID pada menu Perbarui status | `cariData()`, `perbaruiStatus()` |
| **Validasi input** | Input angka dicek harus berupa angka dan berada dalam rentang, input teks tidak boleh kosong | `validasiAngka()`, `validasiTeks()` |
| **Percabangan dan perulangan** | Menu utama memakai `do-while` dan `switch-case` | `main()` |


## 4. Lingkungan dan cara menjalankan

| Aspek | Keterangan |
|---|---|
| **Sistem operasi** | Windows 10 |
| **Compiler** | gcc (Rev5, Built by MSYS2 project) 16.1.0 |
| **Perintah kompilasi** | `gcc src/main.c -o program -Wall` |
| **Cara menjalankan** | saya pakai ekstensi code runner di VScode, jadi tinggal pake short cut (ctrl + alt + n) |

### Contoh penggunaan

**Menu utama**

```text
==========================
  LOAN MANAGEMENT SYSTEM
==========================
1. Tambah data
2. Tampilkan data
3. Urutkan data (selection sort)
4. Perbarui status
5. Rekap
6. Cari
0. Keluar
Masukkan pilihan:
```

**Tambah data (menu 1)**

```text
Masukkan pilihan: 1
Nama barang/uang: Powerbank
Nama pihak: Rina
Kelompok: Kelas
Arah (1 = saya meminjamkan, 2 = saya meminjam): 1
Jenis (1 = Uang, 2 = Barang): 2
Jumlah unit: 1
Tenggat waktu(hari): 5
Data berhasil ditambahkan.
```

**Hasil sorting (menu 3), data contoh awal**

```text
DATA SETELAH DIURUTKAN (SELECTION SORT)

=======================================================================================================================
ID   | Barang             | Pihak           | Kelompok     | Arah          | Nominal         | Tenggat  | Status
=======================================================================================================================
5    | Uang patungan      | Zaid            | kos          | Meminjamkan   | Rp 5000         | -3       | Sudah kembali
2    | Uang pribadi       | Tebor           | Pribadi      | Meminjamkan   | Rp 50000        | -2       | Belum kembali
3    | Buku catatan       | Budi            | kelas        | Meminjam      | 5 unit          | -2       | Belum kembali
1    | Charger laptop     | Damha           | Kos          | Meminjamkan   | 2 unit          | 3        | Belum kembali
4    | Gunting            | Olda            | pribadi      | Meminjam      | 1 unit          | 7        | Belum kembali
=======================================================================================================================
```

**Hasil searching (menu 6)**

```text
Masukkan pilihan: 6
Masukkan nama pihak yang dicari: Damha

Hasil pencarian untuk 'Damha':

=======================================================================================================================
ID   | Barang             | Pihak           | Kelompok     | Arah          | Nominal         | Tenggat  | Status
=======================================================================================================================
1    | Charger laptop     | Damha           | Kos          | Meminjamkan   | 2 unit          | 3        | Belum kembali
=======================================================================================================================
Ditemukan 1 data.
```

**Hasil rekap (menu 5), data contoh awal**

```text
====================================
       REKAP DATA PEMINJAMAN
====================================
Total transaksi       : 5
Belum kembali         : 4
Sudah kembali         : 1
Terlambat             : 2
------------------------------------
Saya meminjamkan      : 3
Saya meminjam         : 2
====================================
```

## 5. Dokumentasi di repositori

| Dokumen | Link file |
|---|---|
| Usulan masalah | [docs/usulan-masalah.pdf](docs/usulan-masalah.pdf) |
| Rancangan | [docs/rancangan.pdf](docs/rancangan.pdf) |
| Laporan | [docs/laporan.pdf](docs/laporan.pdf) |
| Pengujian | [docs/pengujian.pdf](docs/pengujian.pdf) |
| Catatan proses | [docs/catatan-proses.pdf](docs/catatan-proses.pdf) |
| Pernyataan penggunaan AI | [docs/penggunaan-ai.pdf](docs/penggunaan-ai.pdf) |

## 6. Video presentasi

[Tonton video presentasi](ISI_LINK_VIDEO)

## 7. Keterbatasan program

- Data hanya disimpan di memori. Semua data yang ditambahkan hilang saat program ditutup, lalu program kembali memuat 5 data contoh.
- Kapasitas maksimal 20 catatan.
- Belum ada fitur hapus data, ubah data, dan pembatalan perubahan status.
- Tenggat berupa jumlah hari yang diinput manual, bukan tanggal kalender, sehingga tidak berkurang otomatis seiring waktu.
- Pencarian hanya berdasarkan nama pihak, harus sama persis, dan membedakan huruf besar/kecil (misalnya "damha" tidak menemukan "Damha").
- Transaksi hanya mencakup uang dan barang.
- Panjang teks dibatasi (nama barang 40 karakter, nama pihak dan kelompok masing-masing 20 karakter), nominal uang maksimal Rp 100.000.000, dan jumlah unit maksimal 100.

## 8. Sumber pustaka dan kode yang digunakan

| Sumber | Bagian yang digunakan |
|---|---|
| [Selection Sort, GeeksforGeeks](https://www.geeksforgeeks.org/selection-sort/) | Konsep dan langkah algoritma selection sort (cari indeks minimum, lalu tukar posisi) pada `urutkanData()` dan blok pengurutan di `cariData()` |
| [Selection sort, Wikipedia](https://en.wikipedia.org/wiki/Selection_sort) | Referensi tambahan untuk algoritma selection sort |
| [Linear Search, GeeksforGeeks](https://www.geeksforgeeks.org/linear-search/) | Konsep sequential/linear search pada `cariData()` (berdasarkan nama pihak) dan `perbaruiStatus()` (berdasarkan ID) |
| [fgets, cppreference](https://en.cppreference.com/w/c/io/fgets) | Pembacaan input satu baris pada `validasiAngka()` dan `validasiTeks()` |
| [sscanf, cppreference](https://en.cppreference.com/w/c/io/fscanf) | Konversi teks menjadi angka dan pengecekan input angka pada `validasiAngka()` |
| [strcspn, cppreference](https://en.cppreference.com/w/c/string/byte/strcspn) | Menghapus karakter newline dari hasil `fgets` pada `validasiTeks()` |
| [strcmp, cppreference](https://en.cppreference.com/w/c/string/byte/strcmp) | Membandingkan nama pihak pada `cariData()` |
| [strcpy, cppreference](https://en.cppreference.com/w/c/string/byte/strcpy) | Mengisi data teks pada `dataContoh()` |
| [snprintf, cppreference](https://en.cppreference.com/w/c/io/fprintf) | Menyusun teks nominal ("Rp ..." / "... unit") pada `cetakBaris()` |
| [C programming/String manipulation, Wikibooks](https://en.wikibooks.org/wiki/C_programming/String_manipulation) | Referensi umum penggunaan fungsi string di `string.h` |
| [isi materi / modul perkuliahan] | [isi bagian yang kamu ambil, misalnya struct, array of struct, atau pola menu do-while] |
| Claude (Anthropic), asisten AI | Bantuan penulisan dokumentasi README. Rincian lengkap di [docs/penggunaan-ai.pdf](docs/penggunaan-ai.pdf) |
