# RC Truck ESP32

Build: ESP-IDF v5.5 (Arduino component), idf.py build. Hasil aplikasi di build/rc_dumptruck.bin.

## Zetta RC v2 — lisensi dan OTA bertanda tangan

- Firmware aktif adalah main/main.cpp (ESP-IDF 5.5). File .ino lama adalah arsip; jangan digunakan untuk produk v2.
- **Migrasi awal:** backup data NVS bila diperlukan, program v2 melalui USB untuk board yang tepat, tanpa menghapus NVS, dan uji di meja dengan beban penggerak dilepas. Jangan menyalakan secure boot / flash encryption atau membakar eFuse sebelum prosedur produksi teruji. Lisensi MAC lama tetap dibaca; lisensi v2 terikat MAC SoftAP + tipe produk ECDSA P-256.
- Build versi baru dengan mengubah PROJECT_VER di CMakeLists.txt menjadi semver yang meningkat; idf.py build. Gunakan hanya binary aplikasi build/rc_dumptruck.bin, bukan bootloader/merged image.
- Admin masuk ke https://lisensirc.zetta3dofficialstore.com/admin, pilih Truck, upload aplikasi yang sudah lulus tes; server memeriksa identitas, versi, ukuran dan menandatangani paket .zrc.
- Pembeli: saat HP online buka https://lisensirc.zetta3dofficialstore.com/, masukkan MAC + lisensi, unduh file .zrc. Hubungkan kembali ke Wi-Fi RC, login, matikan kontak dan mesin; buka http://192.168.4.1/update dan unggah file .zrc. Jangan putus baterai saat update.
- ESP32 memverifikasi tanda tangan manifest, jenis produk, versi lebih tinggi, panjang, identitas image, dan SHA-256 sebelum menetapkan slot OTA. File .bin lama tidak diterima melalui OTA v2.
- Software anti-downgrade tidak sama dengan eFuse anti-rollback / Secure Boot. Akses fisik ke flash dan firmware yang belum dimigrasikan masih dapat melewati proteksi. Nonaktifkan lisensi di panel untuk memblokir download, bukan mematikan kendaraan offline.
- Uji host: g++ -std=c++11 tests/test_ota_format.cpp -o /tmp/test-rc-ota && /tmp/test-rc-ota. CI membangun binary tanpa kunci privat. Hardware dan flashing harus divalidasi sebelum penerbitan komersial.
