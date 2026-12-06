#ifndef MODELS_H
#define MODELS_H

#include <string>

struct Pelanggan {
    std::string id_pelanggan;
    std::string nama;
    std::string no_hp;
    int total_transaksi = 0;
};

struct PesananLaundry {
    std::string kode_nota;
    std::string id_pelanggan;
    std::string jenis_layanan;
    double berat_kg = 0.0;
    double total_harga = 0.0;
    int sisa_jam_deadline = 0;
    std::string status_cucian;
    std::string status_bayar;
};

struct RekapLayanan {
    std::string jenis_layanan;
    int jumlah_pesanan = 0;
    double total_berat_kg = 0.0;
    double total_pendapatan = 0.0;
    double persentase_omzet = 0.0;
};

#endif // MODELS_H
