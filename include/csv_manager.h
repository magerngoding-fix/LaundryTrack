#ifndef CSV_MANAGER_H
#define CSV_MANAGER_H

#include <string>
#include <vector>
#include "models.h"

// Mengganti karakter koma (,) menjadi spasi agar struktur kolom CSV tetap aman
std::string bersihkanTeksCSV(std::string teks);

// Membaca berkas pelanggan.csv dan pesanan.csv ke dalam vector
bool muatDataLaundry(const std::string& filePlg,
                     const std::string& filePsn,
                     std::vector<Pelanggan>& daftarPlg,
                     std::vector<PesananLaundry>& daftarPsn);

// Menulis ulang seluruh data terkini dari kedua vector ke berkas CSV masing-masing
void simpanSemuaData(const std::string& filePlg,
                     const std::string& filePsn,
                     const std::vector<Pelanggan>& daftarPlg,
                     const std::vector<PesananLaundry>& daftarPsn);

#endif