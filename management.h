#ifndef HUAWEI_H_INCLUDED
#define HUAWEI_H_INCLUDED

#include <iostream>
using namespace std;

const int POSISI_FIRST = 1;
const int POSISI_LAST = 2;
const int MAX_HARGA = 20000000;
const int MAX_STOK = 100;
const int MAX_TOTAL = MAX_HARGA * MAX_STOK;

typedef struct elemenKategori *adrKategori;
typedef struct elemenProduk *adrProduk;

struct infotypeKategori {
    string idKategori;
    string namaKategori;
};

struct infotypeProduk {
    string sku;
    string namaProduk;
    string spesifikasi;
    string warna;
    int hargaProduksi;
    int stok;
};

struct elemenProduk {
    infotypeProduk info;
    adrProduk next;
    adrProduk prev;
};

struct listProduk {
    adrProduk first;
    adrProduk last;
};

struct elemenKategori {
    infotypeKategori info;
    listProduk produk;
    adrKategori next;
    adrKategori prev;
};

struct listKategori {
    adrKategori first;
    adrKategori last;
};

bool karakterSpasi(char c);
bool teksWajibValid(string teks);
bool validKategori(infotypeKategori data);
bool validProduk(infotypeProduk data);

void createList(listKategori &L);
void createListProduk(listProduk &V);
bool isEmptyParent(listKategori L);
bool isEmptyChild(listProduk V);

adrKategori createParent(infotypeKategori data);
adrProduk createChild(infotypeProduk data);

adrKategori findParent(listKategori L, string idKategori);
adrProduk findChildInParent(adrKategori p, string sku);
adrProduk findChild(listKategori L, string sku);

void insertFirstParent(listKategori &L, adrKategori p);
void insertLastParent(listKategori &L, adrKategori p);
void insertFirstChild(listProduk &V, adrProduk q);
void insertLastChild(listProduk &V, adrProduk q);

void insertParent(listKategori &L, adrKategori p, int posisi);

void insertChild(adrKategori p, adrProduk q, int posisi);

void tambahKategori(listKategori &L, infotypeKategori data, int posisi);
void tambahProduk(listKategori L, string id, infotypeProduk data, int posisi);

void hapusNodeChild(listProduk &V, adrProduk &q);

void hapusNodeParent(listKategori &L, adrKategori &p);
void clearProduk(listProduk &V);
void deleteChild(listKategori L, string id, string sku);

void deleteParent(listKategori &L, string id, bool konfirmasi);
void printInfoKategori(adrKategori p);
void printInfoProduk(adrProduk q);
void printParent(listKategori L);
void printChild(adrKategori p);
void printAll(listKategori L);
void stockIn(listKategori L, string sku, int jumlah);
void stockOut(listKategori L, string sku, int jumlah);

int inventoryValuePerCategory(adrKategori p);
int totalInventoryValue(listKategori L);
int countProductsByCategory(adrKategori p);
bool containsText(string teks, string kata);
void advancedProductSearch(listKategori L, int kriteria, string kata, int minHarga, int maksHarga);
void updateKategori(listKategori L, string idLama, infotypeKategori baru);
void updateProduk(listKategori L, string skuLama, infotypeProduk baru);

void clearList(listKategori &L);

#endif
