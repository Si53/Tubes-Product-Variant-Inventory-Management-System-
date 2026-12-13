#include "management.h"

bool karakterSpasi(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

bool teksWajibValid(string teks) {
    for (char huruf : teks) {
        if (!karakterSpasi(huruf)) {
            return true;
        }
    }
    return false;
}

bool validKategori(infotypeKategori data) {
    return teksWajibValid(data.idKategori) && teksWajibValid(data.namaKategori);
}

bool validProduk(infotypeProduk data) {
    return teksWajibValid(data.sku) && teksWajibValid(data.namaProduk) &&
           teksWajibValid(data.spesifikasi) && teksWajibValid(data.warna) &&
           data.hargaProduksi >= 0 && data.hargaProduksi <= MAX_HARGA &&
           data.stok >= 0 && data.stok <= MAX_STOK;
}

void createList(listKategori &L) {
    L.first = nullptr;
    L.last = nullptr;
}

void createListProduk(listProduk &V) {
    V.first = nullptr;
    V.last = nullptr;
}

bool isEmptyParent(listKategori L) {
    return L.first == nullptr && L.last == nullptr;
}

bool isEmptyChild(listProduk V) {
    return V.first == nullptr && V.last == nullptr;
}

adrKategori createParent(infotypeKategori data) {
    adrKategori p = new elemenKategori;
    p->info = data;
    p->next = nullptr;
    p->prev = nullptr;
    createListProduk(p->produk);
    return p;
}

adrProduk createChild(infotypeProduk data) {
    adrProduk q = new elemenProduk;
    q->info = data;
    q->next = nullptr;
    q->prev = nullptr;
    return q;
}

adrKategori findParent(listKategori L, string idKategori) {
    adrKategori p = L.first;
    while (p != nullptr) {
        if (p->info.idKategori == idKategori) {
            return p;
        }
        p = p->next;
    }
    return nullptr;
}

adrProduk findChildInParent(adrKategori p, string sku) {
    adrProduk q;

    if (p == nullptr) {
        return nullptr;
    }
    q = p->produk.first;
    while (q != nullptr) {
        if (q->info.sku == sku) {
            return q;
        }
        q = q->next;
    }
    return nullptr;
}

adrProduk findChild(listKategori L, string sku) {
    adrKategori p;
    adrProduk q;

    p = L.first;
    while (p != nullptr) {
        q = findChildInParent(p, sku);
        if (q != nullptr) {
            return q;
        }
        p = p->next;
    }
    return nullptr;
}

void insertFirstParent(listKategori &L, adrKategori p) {
    if (isEmptyParent(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->next = L.first;
        L.first->prev = p;
        L.first = p;
    }
}

void insertLastParent(listKategori &L, adrKategori p) {
    if (isEmptyParent(L)) {
        L.first = p;
        L.last = p;
    } else {
        p->prev = L.last;
        L.last->next = p;
        L.last = p;
    }
}

void insertFirstChild(listProduk &V, adrProduk q) {
    if (isEmptyChild(V)) {
        V.first = q;
        V.last = q;
    } else {
        q->next = V.first;
        V.first->prev = q;
        V.first = q;
    }
}

void insertLastChild(listProduk &V, adrProduk q) {
    if (isEmptyChild(V)) {
        V.first = q;
        V.last = q;
    } else {
        q->prev = V.last;
        V.last->next = q;
        V.last = q;
    }
}

void insertParent(listKategori &L, adrKategori p, int posisi) {
    if (p == nullptr) {
        return;
    }
    if (posisi == POSISI_FIRST) {
        insertFirstParent(L, p);
    } else {
        insertLastParent(L, p);
    }
}

void insertChild(adrKategori p, adrProduk q, int posisi) {
    if (p == nullptr || q == nullptr) {
        return;
    }
    if (posisi == POSISI_FIRST) {
        insertFirstChild(p->produk, q);
    } else {
        insertLastChild(p->produk, q);
    }
}

void tambahKategori(listKategori &L, infotypeKategori data, int posisi) {
    if (!validKategori(data)) {
        cout << "ID dan nama kategori wajib terisi" << endl;
    } else if (posisi != POSISI_FIRST && posisi != POSISI_LAST) {
        cout << "Posisi insert tidak valid" << endl;
    } else if (findParent(L, data.idKategori) != nullptr) {
        cout << "ID kategori sudah digunakan" << endl;
    } else {
        adrKategori p = createParent(data);
        insertParent(L, p, posisi);
        cout << "Kategori berhasil ditambahkan" << endl;
    }
}

void tambahProduk(listKategori L, string id, infotypeProduk data, int posisi) {
    adrKategori p = findParent(L, id);
    if (p == nullptr) {
        cout << "Kategori tidak ditemukan" << endl;
    } else if (!validProduk(data)) {
        cout << "Periksa data produk, harga produksi, dan stok" << endl;
    } else if (posisi != POSISI_FIRST && posisi != POSISI_LAST) {
        cout << "Posisi insert tidak valid" << endl;
    } else if (findChild(L, data.sku) != nullptr) {
        cout << "SKU sudah digunakan di inventaris" << endl;
    } else {
        adrProduk q = createChild(data);
        insertChild(p, q, posisi);
        cout << "Produk berhasil ditambahkan" << endl;
    }
}

void hapusNodeChild(listProduk &V, adrProduk &q) {
    if (isEmptyChild(V) || q == nullptr) {
        return;
    }
    if (q == V.first && q == V.last) {
        V.first = nullptr;
        V.last = nullptr;
    } else if (q == V.first) {
        V.first = q->next;
        V.first->prev = nullptr;
    } else if (q == V.last) {
        V.last = q->prev;
        V.last->next = nullptr;
    } else {
        q->prev->next = q->next;
        q->next->prev = q->prev;
    }
    delete q;
    q = nullptr;
}

void hapusNodeParent(listKategori &L, adrKategori &p) {
    if (isEmptyParent(L) || p == nullptr) {
        return;
    }
    if (p == L.first && p == L.last) {
        L.first = nullptr;
        L.last = nullptr;
    } else if (p == L.first) {
        L.first = p->next;
        L.first->prev = nullptr;
    } else if (p == L.last) {
        L.last = p->prev;
        L.last->next = nullptr;
    } else {
        p->prev->next = p->next;
        p->next->prev = p->prev;
    }
    delete p;
    p = nullptr;
}

void clearProduk(listProduk &V) {
    while (V.first != nullptr) {
        adrProduk q = V.first;
        hapusNodeChild(V, q);
    }
}

void deleteChild(listKategori L, string id, string sku) {
    adrKategori p = findParent(L, id);
    adrProduk q = findChildInParent(p, sku);
    if (p == nullptr) {
        cout << "Kategori tidak ditemukan" << endl;
    } else if (q == nullptr) {
        cout << "Produk tidak ditemukan pada kategori tersebut" << endl;
    } else if (q->info.stok != 0) {
        cout << "Penghapusan ditolak: stok produk belum nol" << endl;
    } else {
        hapusNodeChild(p->produk, q);
        cout << "Produk berhasil dihapus" << endl;
    }
}

void deleteParent(listKategori &L, string id, bool konfirmasi) {
    adrKategori p = findParent(L, id);
    if (p == nullptr) {
        cout << "Kategori tidak ditemukan" << endl;
        return;
    }
    if (!konfirmasi) {
        cout << "Penghapusan dibatalkan" << endl;
        return;
    }

    adrProduk q = p->produk.first;
    while (q != nullptr) {
        if (q->info.stok > 0) {
            cout << "Penghapusan ditolak: terdapat child dengan stok positif" << endl;
            return;
        }
        q = q->next;
    }
    clearProduk(p->produk);
    hapusNodeParent(L, p);
    cout << "Kategori dan seluruh child stok nol berhasil dihapus" << endl;
}

void printInfoKategori(adrKategori p) {
    if (p != nullptr) {
        cout << "ID kategori   : " << p->info.idKategori << endl;
        cout << "Nama kategori : " << p->info.namaKategori << endl;
    }
}

void printInfoProduk(adrProduk q) {
    if (q != nullptr) {
        cout << "SKU                : " << q->info.sku << endl;
        cout << "Nama produk        : " << q->info.namaProduk << endl;
        cout << "Spesifikasi        : " << q->info.spesifikasi << endl;
        cout << "Warna              : " << q->info.warna << endl;
        cout << "Harga produksi/unit: Rp" << q->info.hargaProduksi << endl;
        cout << "Stok               : " << q->info.stok << endl;
    }
}

void printParent(listKategori L) {
    adrKategori p;

    if (isEmptyParent(L)) {
        cout << "List kategori kosong" << endl;
        return;
    }
    p = L.first;
    while (p != nullptr) {
        printInfoKategori(p);
        cout << "------------------------" << endl;
        p = p->next;
    }
}

void printChild(adrKategori p) {
    adrProduk q;

    if (p == nullptr) {
        cout << "Kategori tidak ditemukan" << endl;
        return;
    }
    if (isEmptyChild(p->produk)) {
        cout << "Kategori belum memiliki produk" << endl;
        return;
    }
    q = p->produk.first;
    while (q != nullptr) {
        printInfoProduk(q);
        cout << "------------------------" << endl;
        q = q->next;
    }
}

void printAll(listKategori L) {
    adrKategori p;

    if (isEmptyParent(L)) {
        cout << "Inventaris kosong" << endl;
        return;
    }
    p = L.first;
    while (p != nullptr) {
        cout << "========================" << endl;
        printInfoKategori(p);
        cout << "DAFTAR PRODUK" << endl;
        printChild(p);
        p = p->next;
    }
}

void stockIn(listKategori L, string sku, int jumlah) {
    adrProduk q;

    if (jumlah <= 0) {
        cout << "Jumlah harus positif" << endl;
        return;
    }
    q = findChild(L, sku);
    if (q == nullptr) {
        cout << "SKU tidak ditemukan" << endl;
        return;
    }
    if (jumlah > MAX_STOK - q->info.stok) {
        cout << "Stok melebihi batas " << MAX_STOK << " unit per SKU" << endl;
        return;
    }
    q->info.stok = q->info.stok + jumlah;
    cout << "Stock In berhasil" << endl;
    printInfoProduk(q);
}

void stockOut(listKategori L, string sku, int jumlah) {
    adrProduk q;

    if (jumlah <= 0) {
        cout << "Jumlah harus positif" << endl;
        return;
    }
    q = findChild(L, sku);
    if (q == nullptr) {
        cout << "SKU tidak ditemukan" << endl;
        return;
    }
    if (jumlah > q->info.stok) {
        cout << "Stok tidak mencukupi" << endl;
        return;
    }
    q->info.stok = q->info.stok - jumlah;
    cout << "Stock Out berhasil" << endl;
    printInfoProduk(q);
}

int inventoryValuePerCategory(adrKategori p) {
    if (p == nullptr) {
        cout << "Kategori tidak ditemukan" << endl;
        return -1;
    }
    int total = 0;
    adrProduk q = p->produk.first;
    while (q != nullptr) {
        int subtotal = q->info.hargaProduksi * q->info.stok;
        if (subtotal > MAX_TOTAL - total) {
            cout << "Nilai inventaris kategori melebihi batas Rp" << MAX_TOTAL << endl;
            return -1;
        }
        total += subtotal;
        q = q->next;
    }
    return total;
}

int totalInventoryValue(listKategori L) {
    int total = 0;
    adrKategori p = L.first;
    while (p != nullptr) {
        int subtotal = inventoryValuePerCategory(p);
        if (subtotal < 0) {
            return -1;
        }
        if (subtotal > MAX_TOTAL - total) {
            cout << "Total inventaris melebihi batas Rp" << MAX_TOTAL << endl;
            return -1;
        }
        total = total + subtotal;
        p = p->next;
    }
    return total;
}

int countProductsByCategory(adrKategori p) {
    adrProduk q;
    int jumlah;

    if (p == nullptr) {
        return -1;
    }
    jumlah = 0;
    q = p->produk.first;
    while (q != nullptr) {
        jumlah = jumlah + 1;
        q = q->next;
    }
    return jumlah;
}

bool containsText(string teks, string kata) {
    return !kata.empty() && teks.find(kata) < teks.length();
}

void advancedProductSearch(listKategori L, int kriteria, string kata, int minHarga, int maksHarga) {
    adrKategori p;
    adrProduk q;
    bool cocok;

    int jumlah = 0;
    if (kriteria < 1 || kriteria > 5) {
        cout << "Kriteria pencarian tidak valid" << endl;
        return;
    }
    if (kriteria == 5) {
        if (minHarga < 0 || maksHarga < minHarga || maksHarga > MAX_HARGA) {
            cout << "Rentang harga produksi tidak valid" << endl;
            return;
        }
    } else {
        if (!teksWajibValid(kata)) {
            cout << "Kata kunci wajib terisi" << endl;
            return;
        }
    }
    p = L.first;
    while (p != nullptr) {
        if (kriteria == 2) {
            if (p->info.namaKategori == kata) {
                printInfoKategori(p);
                printChild(p);
                cout << "------------------------" << endl;
                jumlah = jumlah + 1;
            }
        } else {
            q = p->produk.first;
            while (q != nullptr) {
                cocok = false;
                if (kriteria == 1) {
                    cocok = containsText(q->info.namaProduk, kata);
                } else if (kriteria == 3) {
                    cocok = q->info.warna == kata;
                } else if (kriteria == 4) {
                    cocok = containsText(q->info.spesifikasi, kata);
                } else {
                    cocok = q->info.hargaProduksi >= minHarga &&
                            q->info.hargaProduksi <= maksHarga;
                }
                if (cocok) {
                    printInfoKategori(p);
                    printInfoProduk(q);
                    cout << "------------------------" << endl;
                    jumlah = jumlah + 1;
                }
                q = q->next;
            }
        }
        p = p->next;
    }
    if (jumlah == 0) {
        cout << "Tidak ada hasil yang cocok" << endl;
    } else if (kriteria == 2) {
        cout << "Pencarian selesai; jumlah menghitung kategori" << endl;
    } else {
        cout << "Pencarian selesai; jumlah menghitung produk" << endl;
    }
    cout << "Jumlah hasil: " << jumlah << endl;
}

void updateKategori(listKategori L, string idLama, infotypeKategori baru) {
    adrKategori p = findParent(L, idLama);
    if (p == nullptr) {
        cout << "Kategori tidak ditemukan" << endl;
        return;
    }
    if (!validKategori(baru)) {
        cout << "ID dan nama kategori wajib terisi" << endl;
        return;
    }
    adrKategori pemilikID = findParent(L, baru.idKategori);
    if (pemilikID != nullptr && pemilikID != p) {
        cout << "ID kategori sudah digunakan" << endl;
        return;
    }
    p->info = baru;
    cout << "Data kategori berhasil diperbarui" << endl;
}

void updateProduk(listKategori L, string skuLama, infotypeProduk baru) {
    adrProduk q = findChild(L, skuLama);
    if (q == nullptr) {
        cout << "Produk tidak ditemukan" << endl;
        return;
    }
    if (!validProduk(baru)) {
        cout << "Lengkapi data produk dan masukkan harga produksi yang valid" << endl;
        return;
    }
    if (baru.stok != q->info.stok) {
        cout << "Gunakan Stock In atau Stock Out untuk mengubah stok" << endl;
        return;
    }
    adrProduk pemilikSKU = findChild(L, baru.sku);
    if (pemilikSKU != nullptr && pemilikSKU != q) {
        cout << "SKU sudah digunakan di inventaris" << endl;
        return;
    }
    q->info = baru;
    cout << "Data produk berhasil diperbarui" << endl;
}

void clearList(listKategori &L) {
    while (L.first != nullptr) {
        adrKategori p = L.first;
        clearProduk(p->produk);
        hapusNodeParent(L, p);
    }
}
