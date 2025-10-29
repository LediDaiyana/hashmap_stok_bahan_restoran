#include <iostream>
using namespace std;

const int SIZE = 5;

struct Node {
    int key;          // Kode bahan
    string nama;      // Nama bahan
    int stok;         // Jumlah stok
    Node* next;
};

void initTable(Node* table[]) {
    for (int i = 0; i < SIZE; i++) {
        table[i] = nullptr;
    }
}

int hashFunction(int key) {
    return (key % SIZE + SIZE) % SIZE;
}

void insert(Node* table[], int key, string nama, int jumlah) {
    int index = hashFunction(key);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->key == key) {
            cur->stok += jumlah;  // Jika sudah ada, tambah stok
            return;
        }
        cur = cur->next;
    }
    Node* baru = new Node{key, nama, jumlah, table[index]};
    table[index] = baru;
}

Node* search(Node* table[], int key) {
    int index = hashFunction(key);
    Node* cur = table[index];
    while (cur != nullptr) {
        if (cur->key == key) return cur;
        cur = cur->next;
    }
    return nullptr;
}

bool remove(Node* table[], int key, int jumlah) {
    Node* bahan = search(table, key);
    if (bahan != nullptr && bahan->stok >= jumlah) {
        bahan->stok -= jumlah;
        return true;
    }
    return false;
}

void display(Node* table[]) {
    cout << "\nStok Bahan Restoran:\n";
    for (int i = 0; i < SIZE; i++) {
        cout << "Rak " << i << ": ";
        Node* cur = table[i];
        if (cur == nullptr);
        while (cur != nullptr) {
            cout << "[" << cur->key << "] " << cur->nama << " : " << cur->stok << " pcs -> ";
            cur = cur->next;
        }
        cout << "NULL\n";
    }
}

int main() {
    Node* table[SIZE];
    initTable(table);

    insert(table, 101, "Gula", 50);
    insert(table, 102, "Tepung", 30);
    insert(table, 105, "Margarin", 20);
    insert(table, 111, "Garam", 10);

    display(table);

    int key, jumlah;
    cout << "\nMasukkan kode bahan yang stoknya ingin dikurangi: ";
    cin >> key;
    cout << "Jumlah stok yang dikurangi: ";
    cin >> jumlah;

    if (remove(table, key, jumlah))
        cout << "Stok berhasil dikurangi.\n";
    else
        cout << "Stok tidak cukup atau bahan tidak ditemukan.\n";

    display(table);

    return 0;
}
