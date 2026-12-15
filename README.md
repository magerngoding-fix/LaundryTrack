# LaundryTrack
Aplikasi desktop kasir, manajemen antrean prioritas, dan rekap statistik usaha laundry berbasis C++ & Qt

## Menjalankan di Qt Creator (`qmake`)
1. Buka **Qt Creator** lalu pilih **Open Project** -> `LaundryTrack.pro`.
2. Pilih kit **Desktop Qt 6 MinGW 64-bit** lalu klik **Configure Project**.
3. Tekan `Ctrl+R` (Run) untuk menjalankan aplikasi.

## Struktur UI (`mainwindow.ui` & `mainwindow.cpp`)
- `LaundryTrack.pro`: Proyek `qmake` yang menghubungkan `models.h`, `laundry_logic.h/.cpp`, `mainwindow.ui`, custom widget vektor (`widgets/`), dan stylesheet `resources/style.qss`.
- `mainwindow.cpp`: Sudah terhubung langsung ke 8 fungsi logika pada `laundry_logic.h` (`hitungBiayaDanDeadline`, `tambahPelanggan`, `tambahPesanan`, `urutkanAntreanDeadline`, `filterPesanan`, `perbaruiStatusNota`, `hitungStatistikDanKas`, `hitungRekapLayanan`). Modul penyimpanan CSV (`muatDataLaundry` & `simpanSemuaData`) siap disambungkan dari branch `fitur-csv`.

## Daftar `objectName` Widget (4 Tab `mainwindow.ui`)
- **Navigasi & Header:** `tabWidgetUtama`, `brandLogoHost`, `btnMuatUlangData`
- **Tab 1 (`tabPelanggan`):** `inputNamaPelanggan`, `inputNoHp`, `labelIdOtomatis`, `btnSimpanPelanggan`, `btnBersihkanForm`, `tablePelanggan`, `badgeJumlahPelanggan`, `bannerPelanggan`
- **Tab 2 (`tabPesananBaru`):** `comboPilihPelanggan`, `comboJenisLayanan`, `spinBeratKg`, `checkBayarLunas`, `btnHitungTarif`, `btnSimpanPesanan`, `labelKodeNotaPreview`, `labelPreviewPelanggan`, `labelPreviewPaket`, `labelPreviewKalkulasi`, `labelPreviewDeadline`, `labelTotalHargaPreview`, `labelStatusBayarPreview`, `btnPilihReguler`, `btnPilihKilat`, `btnPilihEkspres`
- **Tab 3 (`tabAntrean`):** `inputCariNota`, `btnCariNota`, `comboFilterStatus`, `checkBelumLunas`, `btnUrutkanDeadline`, `badgeUrutanAntrean`, `tableAntrean`, `btnResetFilterAntrean`, `labelNotaTerpilih`, `inputKodeNotaAksi`, `comboUbahStatus`, `btnUpdateStatus`, `btnKonfirmasiLunas`
- **Tab 4 (`tabStatistik`):** `labelPendapatanLunas`, `labelTotalPiutang`, `labelAntreanAktif`, `labelTotalBerat`, `labelJumlahPelanggan`, `labelPelangganTeraktif`, `labelRasioPelunasan`, `progressRasioLunas`, `tableRekapLayanan`, `donutChartHost`, `btnRefreshRekap`
