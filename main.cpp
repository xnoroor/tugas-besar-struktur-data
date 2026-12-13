#include <iostream>
#include <sstream>
#include "mll.h"
using namespace std;

/* ===================== INPUT HELPER ===================== */
string readStr(const string &label) {
    string s;
    while (true) {
        cout << label;
        getline(cin, s);
        if (!s.empty()) return s;
        cout << "  Input tidak boleh kosong.\n";
    }
}

int readInt(const string &label, int minVal, int maxVal = 1000000000) {
    string s;
    while (true) {
        cout << label;
        getline(cin, s);
        stringstream ss(s);
        int x; char extra;
        if ((ss >> x) && !(ss >> extra) && x >= minVal && x <= maxVal) return x;
        cout << "  Masukkan angka (minimal " << minVal << ").\n";
    }
}

/* ===================== MENU ===================== */
void printMenu() {
    cout << "\n=========== SISTEM PENGELOLAAN AKUN ONLINE (MLL TIPE A) ===========\n"
         << "Parent = Game | Child = Email | Relasi = Akun\n"
         << "-------------------------------------------------------------------\n"
         << " 1. Insert element parent (Game)\n"
         << " 2. Insert element child (Email)\n"
         << " 3. Insert element relation (Akun)\n"
         << " 4. Delete element parent\n"
         << " 5. Delete element child\n"
         << " 6. Delete element relation\n"
         << " 7. Find element parent\n"
         << " 8. Find element child\n"
         << " 9. Find element relation (detail + statistik akun)\n"
         << "10. Show all data di List Parent\n"
         << "11. Show all data di List Child\n"
         << "12. Show data child dari parent tertentu\n"
         << "13. Show setiap parent beserta child yang berelasi\n"
         << "14. Show setiap child beserta parent yang dimiliki\n"
         << "15. Show data parent yang berelasi dengan child tertentu\n"
         << "16. Count relation dari setiap element parent\n"
         << "17. Count relation yang dimiliki child tertentu\n"
         << "18. Count element child yang tidak memiliki relasi\n"
         << "19. Edit relasi / ganti child dari parent tertentu\n"
         << "20. Isi data contoh (untuk demo)\n"
         << " 0. Keluar\n"
         << "-------------------------------------------------------------------\n";
}

int readMode(const string &namaList) {
    cout << "Posisi insert " << namaList << ":\n"
         << "  1. Insert first\n  2. Insert last\n  3. Insert after\n";
    return readInt("Pilih posisi (1-3): ", 1, 3);
}

/* ===================== AKSI ===================== */
void aksiInsertParent(MLL &L) {
    Game g;
    g.idGame = readStr("ID Game    : ");
    if (findParent(L, g.idGame) != nullptr) { cout << "Gagal: ID Game sudah ada.\n"; return; }
    g.namaGame = readStr("Nama Game  : ");
    g.genre    = readStr("Genre      : ");
    int mode = readMode("parent");
    bool ok = false;
    if (mode == 1) ok = insertFirstParent(L, g);
    else if (mode == 2) ok = insertLastParent(L, g);
    else {
        string prec = readStr("Insert setelah ID Game: ");
        if (findParent(L, prec) == nullptr) { cout << "Gagal: ID Game acuan tidak ditemukan.\n"; return; }
        ok = insertAfterParent(L, prec, g);
    }
    cout << (ok ? "Parent berhasil ditambahkan.\n" : "Gagal menambahkan parent.\n");
}

void aksiInsertChild(MLL &L) {
    Email e;
    e.alamatEmail = readStr("Alamat email: ");
    if (findChild(L, e.alamatEmail) != nullptr) { cout << "Gagal: email sudah ada.\n"; return; }
    e.provider = readStr("Provider    : ");
    int mode = readMode("child");
    bool ok = false;
    if (mode == 1) ok = insertFirstChild(L, e);
    else if (mode == 2) ok = insertLastChild(L, e);
    else {
        string prec = readStr("Insert setelah email: ");
        if (findChild(L, prec) == nullptr) { cout << "Gagal: email acuan tidak ditemukan.\n"; return; }
        ok = insertAfterChild(L, prec, e);
    }
    cout << (ok ? "Child berhasil ditambahkan.\n" : "Gagal menambahkan child.\n");
}

void aksiInsertRelasi(MLL &L) {
    adrParent P = findParent(L, readStr("ID Game    : "));
    if (P == nullptr) { cout << "Gagal: Game tidak ditemukan.\n"; return; }
    adrChild C = findChild(L, readStr("Email      : "));
    if (C == nullptr) { cout << "Gagal: Email tidak ditemukan.\n"; return; }
    if (findRelasi(P, C) != nullptr) {
        cout << "Gagal: pasangan game+email ini sudah punya akun.\n";
        return;
    }
    Akun a;
    a.username = readStr("Username   : ");
    a.password = readStr("Password   : ");
    a.level = readInt("Level (>=1)       : ", 1);
    a.jumlahAchievement = readInt("Jumlah achievement: ", 0);
    a.totalKarakter = readInt("Total karakter    : ", 0);

    int mode = readMode("relasi");
    bool ok = false;
    if (mode == 1) ok = insertFirstRelasi(P, C, a);
    else if (mode == 2) ok = insertLastRelasi(P, C, a);
    else {
        adrChild prec = findChild(L, readStr("Insert setelah akun milik email: "));
        if (prec == nullptr || findRelasi(P, prec) == nullptr) {
            cout << "Gagal: akun acuan tidak ditemukan pada game ini.\n";
            return;
        }
        ok = insertAfterRelasi(P, C, prec, a);
    }
    cout << (ok ? "Relasi (akun) berhasil ditambahkan.\n" : "Gagal menambahkan relasi.\n");
}

void aksiDeleteParent(MLL &L) {
    string id = readStr("ID Game yang dihapus: ");
    cout << (deleteParent(L, id)
        ? "Parent beserta seluruh relasinya berhasil dihapus.\n"
        : "Gagal: Game tidak ditemukan.\n");
}

void aksiDeleteChild(MLL &L) {
    string em = readStr("Email yang dihapus: ");
    cout << (deleteChild(L, em)
        ? "Child beserta seluruh relasi yang menunjuknya berhasil dihapus.\n"
        : "Gagal: Email tidak ditemukan.\n");
}

void aksiDeleteRelasi(MLL &L) {
    adrParent P = findParent(L, readStr("ID Game : "));
    if (P == nullptr) { cout << "Gagal: Game tidak ditemukan.\n"; return; }
    adrChild C = findChild(L, readStr("Email   : "));
    if (C == nullptr) { cout << "Gagal: Email tidak ditemukan.\n"; return; }
    cout << (deleteRelasi(P, C) ? "Relasi berhasil dihapus.\n"
                                : "Gagal: relasi tidak ditemukan.\n");
}

void aksiFindParent(MLL &L) {
    adrParent P = findParent(L, readStr("ID Game dicari: "));
    if (P == nullptr) { cout << "Game tidak ditemukan.\n"; return; }
    cout << "Ditemukan -> ID: " << P->info.idGame << ", Nama: " << P->info.namaGame
         << ", Genre: " << P->info.genre
         << ", jumlah akun: " << countRelasiParent(P) << "\n";
}

void aksiFindChild(MLL &L) {
    adrChild C = findChild(L, readStr("Email dicari: "));
    if (C == nullptr) { cout << "Email tidak ditemukan.\n"; return; }
    cout << "Ditemukan -> Email: " << C->info.alamatEmail << ", Provider: " << C->info.provider
         << ", dipakai di " << countRelasiChild(L, C) << " game\n";
}

void aksiFindRelasi(MLL &L) {
    adrParent P = findParent(L, readStr("ID Game : "));
    if (P == nullptr) { cout << "Game tidak ditemukan.\n"; return; }
    adrChild C = findChild(L, readStr("Email   : "));
    if (C == nullptr) { cout << "Email tidak ditemukan.\n"; return; }
    adrRelasi R = findRelasi(P, C);
    if (R == nullptr) { cout << "Relasi (akun) tidak ditemukan.\n"; return; }
    cout << "Relasi ditemukan:\n";
    showDetailRelasi(P, C, R);
}

void aksiShowChildOfParent(MLL &L) {
    adrParent P = findParent(L, readStr("ID Game: "));
    if (P == nullptr) { cout << "Game tidak ditemukan.\n"; return; }
    showChildOfParent(P);
}

void aksiShowParentOfChild(MLL &L) {
    adrChild C = findChild(L, readStr("Email: "));
    if (C == nullptr) { cout << "Email tidak ditemukan.\n"; return; }
    showParentOfChild(L, C);
}

void aksiCountRelasiChild(MLL &L) {
    adrChild C = findChild(L, readStr("Email: "));
    if (C == nullptr) { cout << "Email tidak ditemukan.\n"; return; }
    cout << "Email " << C->info.alamatEmail << " memiliki "
         << countRelasiChild(L, C) << " relasi.\n";
}

void aksiEditRelasi(MLL &L) {
    adrParent P = findParent(L, readStr("ID Game          : "));
    if (P == nullptr) { cout << "Game tidak ditemukan.\n"; return; }
    adrChild oldC = findChild(L, readStr("Email lama (saat ini): "));
    if (oldC == nullptr) { cout << "Email lama tidak ditemukan.\n"; return; }
    if (findRelasi(P, oldC) == nullptr) {
        cout << "Game ini tidak punya akun dengan email tersebut.\n";
        return;
    }
    adrChild newC = findChild(L, readStr("Email baru         : "));
    if (newC == nullptr) { cout << "Email baru tidak ditemukan di list child.\n"; return; }
    if (oldC == newC) { cout << "Email baru sama dengan email lama.\n"; return; }
    if (findRelasi(P, newC) != nullptr) {
        cout << "Gagal: email baru sudah punya akun di game ini.\n";
        return;
    }
    cout << (editRelasiChild(P, oldC, newC)
        ? "Child pada relasi berhasil diganti (statistik akun tetap).\n"
        : "Gagal mengganti child.\n");
}

/* ===================== DATA CONTOH ===================== */
void isiDataContoh(MLL &L) {
    insertLastParent(L, {"G01", "Mobile Legends", "MOBA"});
    insertLastParent(L, {"G02", "Genshin Impact", "RPG"});
    insertLastParent(L, {"G03", "Valorant", "FPS"});
    insertLastParent(L, {"G04", "Minecraft", "Sandbox"});

    insertLastChild(L, {"andi@gmail.com", "Gmail"});
    insertLastChild(L, {"budi@yahoo.com", "Yahoo"});
    insertLastChild(L, {"citra@outlook.com", "Outlook"});
    insertLastChild(L, {"dewi@gmail.com", "Gmail"});
    insertLastChild(L, {"eko@student.telkomuniversity.ac.id", "Telkom University"});

    adrParent g1 = findParent(L, "G01"), g2 = findParent(L, "G02");
    adrParent g3 = findParent(L, "G03"), g4 = findParent(L, "G04");
    adrChild  e1 = findChild(L, "andi@gmail.com");
    adrChild  e2 = findChild(L, "budi@yahoo.com");
    adrChild  e3 = findChild(L, "citra@outlook.com");
    adrChild  e4 = findChild(L, "dewi@gmail.com");

    // G01 punya 3 akun (seperti D1 pada sketsa), G02 1 akun, G03 tanpa akun, G04 2 akun
    insertLastRelasi(g1, e1, {"andi_ml",  "pass123", 45, 120, 80});
    insertLastRelasi(g1, e2, {"budi_ml",  "pass456", 30,  75, 52});
    insertLastRelasi(g1, e3, {"citra_ml", "pass789", 12,  20, 15});
    insertLastRelasi(g2, e2, {"budi_gi",  "genshin1", 58, 210, 36});
    insertLastRelasi(g4, e1, {"andi_mc",  "craft01", 20,  40,  5});
    insertLastRelasi(g4, e4, {"dewi_mc",  "craft02",  8,  10,  3});
    (void)g3;
    cout << "Data contoh dimuat (data yang sudah ada dilewati).\n"
         << "Catatan: Valorant tanpa akun, dan eko@student... belum punya relasi.\n";
}

/* ===================== MAIN ===================== */
int main() {
    MLL L;
    createMLL(L);
    int pilih;
    do {
        printMenu();
        pilih = readInt("Pilih menu (0-20): ", 0, 20);
        cout << "\n";
        switch (pilih) {
            case 1:  aksiInsertParent(L); break;
            case 2:  aksiInsertChild(L); break;
            case 3:  aksiInsertRelasi(L); break;
            case 4:  aksiDeleteParent(L); break;
            case 5:  aksiDeleteChild(L); break;
            case 6:  aksiDeleteRelasi(L); break;
            case 7:  aksiFindParent(L); break;
            case 8:  aksiFindChild(L); break;
            case 9:  aksiFindRelasi(L); break;
            case 10: showAllParent(L); break;
            case 11: showAllChild(L); break;
            case 12: aksiShowChildOfParent(L); break;
            case 13: showParentWithChild(L); break;
            case 14: showChildWithParent(L); break;
            case 15: aksiShowParentOfChild(L); break;
            case 16: showCountRelasiEveryParent(L); break;
            case 17: aksiCountRelasiChild(L); break;
            case 18: cout << "Jumlah child tanpa relasi: " << countChildTanpaRelasi(L) << "\n"; break;
            case 19: aksiEditRelasi(L); break;
            case 20: isiDataContoh(L); break;
            case 0:  cout << "Terima kasih. Program selesai.\n"; break;
        }
    } while (pilih != 0);
    return 0;
}
