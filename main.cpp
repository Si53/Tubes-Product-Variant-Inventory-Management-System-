#include "management.h"

bool bacaBaris(string &teks) {
    if (!getline(cin, teks)) {
        return false;
    }
    if (!teks.empty() && teks[teks.size() - 1] == '\r') {
        teks.erase(teks.size() - 1);
    }
    return true;
}

bool bacaTeks(string prompt, string &teks) {
    cout << prompt;
    while (bacaBaris(teks)) {
        if (teksWajibValid(teks)) {
            return true;
        }
        cout << "Teks wajib tidak boleh kosong" << endl;
        cout << prompt;
    }
    return false;
}

int bacaBilangan(string prompt, int minimum, int maksimum) {
    int nilai;
    string sisa;
    cout << prompt;
    while (cin) {
        if (cin >> nilai) {
            sisa = "";
            getline(cin, sisa);
            if (!teksWajibValid(sisa) && nilai >= minimum && nilai <= maksimum) {
                return nilai;
            }
        } else {
            if (cin.eof()) {
                return -1;
            }
            cin.clear();
            getline(cin, sisa);
        }
        cout << "Masukkan bilangan bulat dari " << minimum << " sampai " << maksimum << endl;
        cout << prompt;
    }
    return -1;
}


int pilihPosisi() {
    cout << "1. Insert First" << endl;
    cout << "2. Insert Last" << endl;
    return bacaBilangan("Posisi: ", POSISI_FIRST, POSISI_LAST);
}

void menuTambahKategori(listKategori &L) {
    infotypeKategori data;
    if (!bacaTeks("ID kategori: ", data.idKategori)) {
        return;
    }
    if (!bacaTeks("Nama kategori: ", data.namaKategori)) {
        return;
    }
    int posisi = pilihPosisi();
    if (posisi > 0) {
        tambahKategori(L, data, posisi);
    }
}

void menuTambahProduk(listKategori L) {
    string id;
    if (!bacaTeks("ID kategori: ", id)) {
        return;
    }
    adrKategori p = findParent(L, id);
    if (p == nullptr) {
        cout << "Kategori tidak ditemukan. Tambahkan kategori dahulu." << endl;
        return;
    }
    printInfoKategori(p);

    infotypeProduk data;
    if (!bacaTeks("SKU: ", data.sku) || !bacaTeks("Nama produk: ", data.namaProduk)) {
        return;
    }
    if (!bacaTeks("Spesifikasi: ", data.spesifikasi) || !bacaTeks("Warna: ", data.warna)) {
        return;
    }
    data.hargaProduksi = bacaBilangan("Harga produksi per unit: ", 0, MAX_HARGA);
    if (data.hargaProduksi < 0) {
        return;
    }
    data.stok = bacaBilangan("Stok awal: ", 0, MAX_STOK);
    if (data.stok < 0) {
        return;
    }
    int posisi = pilihPosisi();
    if (posisi > 0) {
        tambahProduk(L, id, data, posisi);
    }
}

adrKategori pilihKategori(listKategori L) {
    string id;
    if (!bacaTeks("ID kategori: ", id)) {
        return nullptr;
    }
    adrKategori p = findParent(L, id);
    if (p == nullptr) {
        cout << "Kategori tidak ditemukan" << endl;
    }
    return p;
}

adrProduk pilihProduk(listKategori L) {
    string sku;
    if (!bacaTeks("SKU: ", sku)) {
        return nullptr;
    }
    adrProduk q = findChild(L, sku);
    if (q == nullptr) {
        cout << "Produk tidak ditemukan" << endl;
    }
    return q;
}

void menuHapusKategori(listKategori &L) {
    adrKategori p = pilihKategori(L);
    if (p != nullptr) {
        printInfoKategori(p);
        printChild(p);
        string jawaban;
        if (bacaTeks("Hapus kategori beserta semua produknya? Y/N: ", jawaban)) {
            deleteParent(L, p->info.idKategori, jawaban == "Y" || jawaban == "y");
        }
    }
}

void menuHapusProduk(listKategori L) {
    string id, sku;
    if (bacaTeks("ID kategori: ", id) && bacaTeks("SKU produk: ", sku)) {
        deleteChild(L, id, sku);
    }
}

void menuUpdateKategori(listKategori L) {
    adrKategori p = pilihKategori(L);
    if (p == nullptr) {
        return;
    }
    printInfoKategori(p);
    cout << "1. ID kategori" << endl;
    cout << "2. Nama kategori" << endl;
    cout << "0. Kembali" << endl;
    int pilihan = bacaBilangan("Koreksi bagian: ", 0, 2);
    if (pilihan <= 0) {
        return;
    }

    infotypeKategori baru = p->info;
    if (pilihan == 1) {
        if (!bacaTeks("ID baru: ", baru.idKategori)) {
            return;
        }
    } else if (!bacaTeks("Nama kategori baru: ", baru.namaKategori)) {
        return;
    }
    updateKategori(L, p->info.idKategori, baru);
}

void menuUpdateProduk(listKategori L) {
    adrProduk q = pilihProduk(L);
    if (q == nullptr) {
        return;
    }
    printInfoProduk(q);
    cout << "1. SKU" << endl;
    cout << "2. Nama produk" << endl;
    cout << "3. Spesifikasi" << endl;
    cout << "4. Warna" << endl;
    cout << "5. Harga produksi per unit" << endl;
    cout << "0. Kembali" << endl;
    int pilihan = bacaBilangan("Koreksi bagian: ", 0, 5);
    if (pilihan <= 0) {
        return;
    }

    infotypeProduk baru = q->info;
    bool lengkap = true;
    if (pilihan == 1) {
        lengkap = bacaTeks("SKU baru: ", baru.sku);
    } else if (pilihan == 2) {
        lengkap = bacaTeks("Nama produk baru: ", baru.namaProduk);
    } else if (pilihan == 3) {
        lengkap = bacaTeks("Spesifikasi baru: ", baru.spesifikasi);
    } else if (pilihan == 4) {
        lengkap = bacaTeks("Warna baru: ", baru.warna);
    } else {
        baru.hargaProduksi = bacaBilangan("Harga produksi baru per unit: ", 0, MAX_HARGA);
        lengkap = baru.hargaProduksi >= 0;
    }
    if (lengkap) {
        updateProduk(L, q->info.sku, baru);
    }
}

void menuStock(listKategori L, int jenis) {
    string sku;
    if (!bacaTeks("SKU: ", sku)) {
        return;
    }
    int jumlah = bacaBilangan("Jumlah unit positif: ", 0, MAX_STOK);
    if (jumlah < 0) {
        return;
    }
    if (jenis == 1) {
        stockIn(L, sku, jumlah);
    } else {
        stockOut(L, sku, jumlah);
    }
}

void menuInventoryValue(listKategori L) {
    cout << "1. Nilai inventaris per kategori" << endl;
    cout << "2. Nilai seluruh inventaris" << endl;
    cout << "0. Kembali" << endl;
    int pilihan = bacaBilangan("Pilihan: ", 0, 2);
    if (pilihan <= 0) {
        return;
    }
    int total;
    if (pilihan == 1) {
        adrKategori p = pilihKategori(L);
        if (p == nullptr) {
            return;
        }
        printInfoKategori(p);
        total = inventoryValuePerCategory(p);
    } else {
        total = totalInventoryValue(L);
    }
    if (total >= 0) {
        cout << "Nilai inventaris berdasarkan harga produksi: Rp" << total << endl;
    }
}

void menuAdvancedSearch(listKategori L) {
    cout << "1. Nama produk (sebagian teks)" << endl;
    cout << "2. Nama kategori (persis)" << endl;
    cout << "3. Warna (persis)" << endl;
    cout << "4. Spesifikasi (sebagian teks)" << endl;
    cout << "5. Rentang harga produksi" << endl;
    cout << "0. Kembali" << endl;
    int kriteria = bacaBilangan("Satu kriteria: ", 0, 5);
    if (kriteria <= 0) {
        return;
    }

    string kata;
    int minimum = 0;
    int maksimum = 0;
    if (kriteria == 5) {
        minimum = bacaBilangan("Harga produksi minimum: ", 0, MAX_HARGA);
        if (minimum < 0) {
            return;
        }
        maksimum = bacaBilangan("Harga produksi maksimum: ", 0, MAX_HARGA);
        if (maksimum < 0) {
            return;
        }
    } else if (!bacaTeks("Kata kunci (case-sensitive): ", kata)) {
        return;
    }
    advancedProductSearch(L, kriteria, kata, minimum, maksimum);
}

void menuKategori(listKategori &L) {
    while (cin) {
        cout << "=== MENU KATEGORI ===" << endl;
        cout << "1. Tambah kategori" << endl;
        cout << "2. Hapus kategori" << endl;
        cout << "3. Cari kategori berdasarkan ID" << endl;
        cout << "4. Tampilkan semua kategori" << endl;
        cout << "5. Update data kategori (koreksi input)" << endl;
        cout << "0. Kembali ke menu utama" << endl;
        int pilihan = bacaBilangan("Pilihan: ", 0, 5);
        if (pilihan <= 0) {
            return;
        }
        if (pilihan == 1) {
            menuTambahKategori(L);
        } else if (pilihan == 2) {
            menuHapusKategori(L);
        } else if (pilihan == 3) {
            printInfoKategori(pilihKategori(L));
        } else if (pilihan == 4) {
            printParent(L);
        } else {
            menuUpdateKategori(L);
        }
    }
}

void menuProduk(listKategori L) {
    while (cin) {
        cout << "=== MENU PRODUK ===" << endl;
        cout << "1. Tambah produk pada kategori" << endl;
        cout << "2. Hapus produk pada kategori" << endl;
        cout << "3. Cari produk berdasarkan SKU global" << endl;
        cout << "4. Tampilkan produk pada kategori" << endl;
        cout << "5. Update data produk (koreksi input)" << endl;
        cout << "0. Kembali ke menu utama" << endl;
        int pilihan = bacaBilangan("Pilihan: ", 0, 5);
        if (pilihan <= 0) {
            return;
        }
        if (pilihan == 1) {
            menuTambahProduk(L);
        } else if (pilihan == 2) {
            menuHapusProduk(L);
        } else if (pilihan == 3) {
            printInfoProduk(pilihProduk(L));
        } else if (pilihan == 4) {
            adrKategori p = pilihKategori(L);
            if (p != nullptr) {
                printInfoKategori(p);
                printChild(p);
            }
        } else {
            menuUpdateProduk(L);
        }
    }
}

void menuTambahan(listKategori L) {
    while (cin) {
        cout << "=== MENU TAMBAHAN ===" << endl;
        cout << "1. Tampilkan seluruh MLL" << endl;
        cout << "2. Stock In" << endl;
        cout << "3. Stock Out" << endl;
        cout << "4. Nilai inventaris berdasarkan harga produksi" << endl;
        cout << "5. Hitung produk per kategori" << endl;
        cout << "6. Advanced Product Search" << endl;
        cout << "0. Kembali ke menu utama" << endl;
        int pilihan = bacaBilangan("Pilihan: ", 0, 6);
        if (pilihan <= 0) {
            return;
        }
        if (pilihan == 1) {
            printAll(L);
        } else if (pilihan == 2) {
            menuStock(L, 1);
        } else if (pilihan == 3) {
            menuStock(L, 2);
        } else if (pilihan == 4) {
            menuInventoryValue(L);
        } else if (pilihan == 5) {
            adrKategori p = pilihKategori(L);
            if (p != nullptr) {
                printInfoKategori(p);
                cout << "Jumlah produk dalam kategori: " << countProductsByCategory(p) << endl;
            }
        } else {
            menuAdvancedSearch(L);
        }
    }
}

int main() {
    listKategori L;
    createList(L);
    while (cin) {
        cout << "=== PRODUCT & INVENTORY MANAGEMENT ===" << endl;
        cout << "1. Kategori" << endl;
        cout << "2. Produk" << endl;
        cout << "3. Tambahan" << endl;
        cout << "0. Keluar" << endl;
        int pilihan = bacaBilangan("Pilihan: ", 0, 3);
        if (pilihan <= 0) {
            break;
        }
        if (pilihan == 1) {
            menuKategori(L);
        } else if (pilihan == 2) {
            menuProduk(L);
        } else {
            menuTambahan(L);
        }
    }
    clearList(L);
    cout << "Program ditutup. Memori inventaris sudah dibersihkan." << endl;
    return 0;
}
