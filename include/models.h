#ifndef MODELS_H
#define MODELS_H

#include <string>

struct Pelanggan {
    std::string id_pelanggan;   // Contoh: PLG001
    std::string nama;           // Nama pelanggan
    std::string no_hp;          // Nomor telepon/WhatsApp
    int total_transaksi;        // Jumlah pesanan pelanggan
};

struct PesananLaundry {
    std::string kode_nota;      // Contoh: NT-001
    std::string id_pelanggan;   // Relasi ke Pelanggan.id_pelanggan
    std::string jenis_layanan;  // "Reguler", "Kilat", atau "Ekspres"
    double berat_kg;            // Berat cucian (kg)
    double total_harga;         // berat_kg * tarif layanan
    int sisa_jam_deadline;      // Sisa jam hingga batas pengambilan
    std::string status_cucian;  // "Menunggu", "Dicuci", "Selesai", "Diambil"
    std::string status_bayar;   // "Lunas" atau "Belum Lunas"
};

struct RekapLayanan {
    std::string jenis_layanan;  // "Reguler", "Kilat", atau "Ekspres"
    int jumlah_pesanan;         // Total nota pada layanan tersebut
    double total_berat_kg;      // Akumulasi berat cucian (kg)
    double total_pendapatan;    // Total nominal pendapatan layanan
    double persentase_omzet;    // Persentase kontribusi terhadap total omzet
};

#endif