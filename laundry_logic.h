#ifndef LAUNDRY_LOGIC_H
#define LAUNDRY_LOGIC_H

#include <string>
#include <vector>
#include "models.h"

// Hitung biayaa dan estimasi deadline
void hitungBiayaDanDeadline(const std::string& jenisLayanan,
                            double beratKg,
                            double& totalHarga,
                            int& sisaJam);

// Validasi input dan menambah pelanggan baru dengan ID otomatis
bool tambahPelanggan(std::vector<Pelanggan>& daftarPlg,
                     const std::string& nama,
                     const std::string& noHp);

// Validasi pesanan, buat kode nota (NT-00x), dan tambah total_transaksi pelanggan
bool tambahPesanan(std::vector<PesananLaundry>& daftarPsn,
                   std::vector<Pelanggan>& daftarPlg,
                   PesananLaundry baru);

// urutkan pesanan dari sisa_jam_deadline terkecil menggunakan std::sort
void urutkanAntreanDeadline(std::vector<PesananLaundry>& daftarPsn);

// filter pesanan berdasarkan status & kata kunci (kode nota / nama) via std::copy_if
std::vector<PesananLaundry> filterPesanan(const std::vector<PesananLaundry>& daftarPsn,
                                          const std::vector<Pelanggan>& daftarPlg,
                                          const std::string& kriteriaStatus,
                                          const std::string& kataKunci);

// update status cucian atau pelunasan berdasarkan kode_nota via std::find_if
bool perbaruiStatusNota(std::vector<PesananLaundry>& daftarPsn,
                        const std::string& kodeNota,
                        const std::string& statusBaru,
                        bool isBayar);

// Menghitung statistik kas & operasional (std::accumulate, std::count_if, std::max_element)
void hitungStatistikDanKas(const std::vector<PesananLaundry>& daftarPsn,
                           const std::vector<Pelanggan>& daftarPlg,
                           double& lunas,
                           double& piutang,
                           int& aktif,
                           double& totalBerat,
                           double& rataNota,
                           double& persenLunas,
                           std::string& plgTeraktif);

// hitung rekap masing-masing layanan (Ekspres, Kilat, Reguler)
void hitungRekapLayanan(const std::vector<PesananLaundry>& daftarPsn,
                        std::vector<RekapLayanan>& hasilRekap);

#endif // LAUNDRY_LOGIC_H
