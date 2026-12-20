#include <iostream>
#include "mll.h"
using namespace std;

/* ===================== DASAR ===================== */
void createMLL(MLL &L) {
    L.firstParent = nullptr;
    L.firstChild  = nullptr;
}

adrParent alokasiParent(Game g) {
    adrParent p = new elmParent;
    p->info = g;
    p->next = nullptr;
    p->firstRelasi = nullptr;
    return p;
}

adrChild alokasiChild(Email e) {
    adrChild c = new elmChild;
    c->info = e;
    c->next = nullptr;
    return c;
}

adrRelasi alokasiRelasi(Akun a, adrChild c) {
    adrRelasi r = new elmRelasi;
    r->info = a;
    r->child = c;
    r->next = nullptr;
    return r;
}

/* ===================== FIND ===================== */
adrParent findParent(MLL L, string idGame) {
    adrParent p = L.firstParent;
    while (p != nullptr && p->info.idGame != idGame) p = p->next;
    return p;
}

adrChild findChild(MLL L, string alamatEmail) {
    adrChild c = L.firstChild;
    while (c != nullptr && c->info.alamatEmail != alamatEmail) c = c->next;
    return c;
}

adrRelasi findRelasi(adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) return nullptr;
    adrRelasi r = P->firstRelasi;
    while (r != nullptr && r->child != C) r = r->next;
    return r;
}

/* ===================== INSERT PARENT ===================== */
bool insertFirstParent(MLL &L, Game g) {
    if (findParent(L, g.idGame) != nullptr) return false;   // id harus unik
    adrParent p = alokasiParent(g);
    p->next = L.firstParent;
    L.firstParent = p;
    return true;
}

bool insertLastParent(MLL &L, Game g) {
    if (findParent(L, g.idGame) != nullptr) return false;
    adrParent p = alokasiParent(g);
    if (L.firstParent == nullptr) {
        L.firstParent = p;
    } else {
        adrParent q = L.firstParent;
        while (q->next != nullptr) q = q->next;
        q->next = p;
    }
    return true;
}

bool insertAfterParent(MLL &L, string idPrec, Game g) {
    if (findParent(L, g.idGame) != nullptr) return false;
    adrParent prec = findParent(L, idPrec);
    if (prec == nullptr) return false;
    adrParent p = alokasiParent(g);
    p->next = prec->next;
    prec->next = p;
    return true;
}

/* ===================== INSERT CHILD ===================== */
bool insertFirstChild(MLL &L, Email e) {
    if (findChild(L, e.alamatEmail) != nullptr) return false;   // email harus unik
    adrChild c = alokasiChild(e);
    c->next = L.firstChild;
    L.firstChild = c;
    return true;
}

bool insertLastChild(MLL &L, Email e) {
    if (findChild(L, e.alamatEmail) != nullptr) return false;
    adrChild c = alokasiChild(e);
    if (L.firstChild == nullptr) {
        L.firstChild = c;
    } else {
        adrChild q = L.firstChild;
        while (q->next != nullptr) q = q->next;
        q->next = c;
    }
    return true;
}

bool insertAfterChild(MLL &L, string emailPrec, Email e) {
    if (findChild(L, e.alamatEmail) != nullptr) return false;
    adrChild prec = findChild(L, emailPrec);
    if (prec == nullptr) return false;
    adrChild c = alokasiChild(e);
    c->next = prec->next;
    prec->next = c;
    return true;
}

/* ===================== INSERT RELASI ===================== */
bool insertFirstRelasi(adrParent P, adrChild C, Akun a) {
    if (P == nullptr || C == nullptr) return false;
    if (findRelasi(P, C) != nullptr) return false;   // 1 pasangan game+email = 1 akun
    adrRelasi r = alokasiRelasi(a, C);
    r->next = P->firstRelasi;
    P->firstRelasi = r;
    return true;
}

bool insertLastRelasi(adrParent P, adrChild C, Akun a) {
    if (P == nullptr || C == nullptr) return false;
    if (findRelasi(P, C) != nullptr) return false;
    adrRelasi r = alokasiRelasi(a, C);
    if (P->firstRelasi == nullptr) {
        P->firstRelasi = r;
    } else {
        adrRelasi q = P->firstRelasi;
        while (q->next != nullptr) q = q->next;
        q->next = r;
    }
    return true;
}

bool insertAfterRelasi(adrParent P, adrChild C, adrChild precChild, Akun a) {
    if (P == nullptr || C == nullptr || precChild == nullptr) return false;
    if (findRelasi(P, C) != nullptr) return false;
    adrRelasi prec = findRelasi(P, precChild);
    if (prec == nullptr) return false;
    adrRelasi r = alokasiRelasi(a, C);
    r->next = prec->next;
    prec->next = r;
    return true;
}

/* ===================== DELETE ===================== */
bool deleteRelasi(adrParent P, adrChild C) {
    if (P == nullptr || C == nullptr) return false;
    adrRelasi r = P->firstRelasi, prev = nullptr;
    while (r != nullptr && r->child != C) {
        prev = r;
        r = r->next;
    }
    if (r == nullptr) return false;
    if (prev != nullptr) prev->next = r->next;
    else P->firstRelasi = r->next;
    delete r;
    return true;
}

static void deleteAllRelasi(adrParent P) {
    while (P->firstRelasi != nullptr) {
        adrRelasi r = P->firstRelasi;
        P->firstRelasi = r->next;
        delete r;
    }
}

bool deleteParent(MLL &L, string idGame) {
    adrParent p = L.firstParent, prev = nullptr;
    while (p != nullptr && p->info.idGame != idGame) {
        prev = p;
        p = p->next;
    }
    if (p == nullptr) return false;
    if (prev != nullptr) prev->next = p->next;
    else L.firstParent = p->next;
    deleteAllRelasi(p);       // semua relasi parent ikut terhapus, child tetap ada
    delete p;
    return true;
}

bool deleteChild(MLL &L, string alamatEmail) {
    adrChild c = L.firstChild, prev = nullptr;
    while (c != nullptr && c->info.alamatEmail != alamatEmail) {
        prev = c;
        c = c->next;
    }
    if (c == nullptr) return false;

    // hapus semua relasi (di semua parent) yang menunjuk ke child ini
    for (adrParent p = L.firstParent; p != nullptr; p = p->next)
        deleteRelasi(p, c);

    if (prev != nullptr) prev->next = c->next;
    else L.firstChild = c->next;
    delete c;
    return true;
}

/* ===================== SHOW ===================== */
static void printParent(adrParent P) {
    cout << "[" << P->info.idGame << "] " << P->info.namaGame
         << " (" << P->info.genre << ")";
}

static void printChild(adrChild C) {
    cout << C->info.alamatEmail << " (" << C->info.provider << ")";
}

void showAllParent(MLL L) {
    if (L.firstParent == nullptr) { cout << "List parent (Game) kosong.\n"; return; }
    int i = 1;
    for (adrParent p = L.firstParent; p != nullptr; p = p->next) {
        cout << i++ << ". ";
        printParent(p);
        cout << "\n";
    }
}

void showAllChild(MLL L) {
    if (L.firstChild == nullptr) { cout << "List child (Email) kosong.\n"; return; }
    int i = 1;
    for (adrChild c = L.firstChild; c != nullptr; c = c->next) {
        cout << i++ << ". ";
        printChild(c);
        cout << "\n";
    }
}

void showChildOfParent(adrParent P) {
    cout << "Game: ";
    printParent(P);
    cout << "\n";
    if (P->firstRelasi == nullptr) { cout << "   (belum punya akun/relasi)\n"; return; }
    for (adrRelasi r = P->firstRelasi; r != nullptr; r = r->next) {
        cout << "   - ";
        printChild(r->child);
        cout << " | username: " << r->info.username << "\n";
    }
}

void showParentWithChild(MLL L) {
    if (L.firstParent == nullptr) { cout << "List parent (Game) kosong.\n"; return; }
    for (adrParent p = L.firstParent; p != nullptr; p = p->next) {
        showChildOfParent(p);
        cout << "\n";
    }
}

void showChildWithParent(MLL L) {
    if (L.firstChild == nullptr) { cout << "List child (Email) kosong.\n"; return; }
    for (adrChild c = L.firstChild; c != nullptr; c = c->next) {
        cout << "Email: ";
        printChild(c);
        cout << "\n";
        bool ada = false;
        for (adrParent p = L.firstParent; p != nullptr; p = p->next) {
            adrRelasi r = findRelasi(p, c);
            if (r != nullptr) {
                cout << "   - ";
                printParent(p);
                cout << " | username: " << r->info.username << "\n";
                ada = true;
            }
        }
        if (!ada) cout << "   (belum dipakai di game manapun)\n";
        cout << "\n";
    }
}

void showParentOfChild(MLL L, adrChild C) {
    cout << "Email: ";
    printChild(C);
    cout << "\n";
    bool ada = false;
    for (adrParent p = L.firstParent; p != nullptr; p = p->next) {
        adrRelasi r = findRelasi(p, C);
        if (r != nullptr) {
            cout << "   - ";
            printParent(p);
            cout << " | username: " << r->info.username << "\n";
            ada = true;
        }
    }
    if (!ada) cout << "   (belum dipakai di game manapun)\n";
}

void showDetailRelasi(adrParent P, adrChild C, adrRelasi R) {
    cout << "Game     : ";
    printParent(P);
    cout << "\nEmail    : ";
    printChild(C);
    cout << "\nUsername : " << R->info.username
         << "\nPassword : " << R->info.password
         << "\nLevel    : " << R->info.level
         << "\nAchievement  : " << R->info.jumlahAchievement
         << "\nTotal karakter: " << R->info.totalKarakter << "\n";
}

/* ===================== COUNT ===================== */
int countRelasiParent(adrParent P) {
    int n = 0;
    for (adrRelasi r = P->firstRelasi; r != nullptr; r = r->next) n++;
    return n;
}

void showCountRelasiEveryParent(MLL L) {
    if (L.firstParent == nullptr) { cout << "List parent (Game) kosong.\n"; return; }
    for (adrParent p = L.firstParent; p != nullptr; p = p->next) {
        printParent(p);
        cout << " -> " << countRelasiParent(p) << " relasi\n";
    }
}

int countRelasiChild(MLL L, adrChild C) {
    int n = 0;
    for (adrParent p = L.firstParent; p != nullptr; p = p->next)
        if (findRelasi(p, C) != nullptr) n++;
    return n;
}

int countChildTanpaRelasi(MLL L) {
    int n = 0;
    for (adrChild c = L.firstChild; c != nullptr; c = c->next)
        if (countRelasiChild(L, c) == 0) n++;
    return n;
}

/* ===================== EDIT ===================== */
// Ganti child pada relasi milik parent P. Statistik akun ikut terbawa.
bool editRelasiChild(adrParent P, adrChild oldC, adrChild newC) {
    if (P == nullptr || oldC == nullptr || newC == nullptr) return false;
    if (oldC == newC) return false;
    adrRelasi r = findRelasi(P, oldC);
    if (r == nullptr) return false;
    if (findRelasi(P, newC) != nullptr) return false;   // pasangan baru sudah punya akun
    r->child = newC;
    return true;
}
