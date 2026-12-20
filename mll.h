#ifndef MLL_H
#define MLL_H

#include <string>
using namespace std;

/* ===== Info (data) ===== */
struct Game {                 // PARENT
    string idGame;
    string namaGame;
    string genre;
};

struct Email {                // CHILD
    string alamatEmail;
    string provider;
};

struct Akun {                 // RELASI (game + email)
    string username;
    string password;
    int level;                // >= 1
    int jumlahAchievement;    // >= 0
    int totalKarakter;        // >= 0
};

/* ===== Node ===== */
struct elmChild;
struct elmRelasi;
struct elmParent;

typedef elmChild*  adrChild;
typedef elmRelasi* adrRelasi;
typedef elmParent* adrParent;

struct elmChild {
    Email info;
    adrChild next;
};

struct elmRelasi {
    Akun info;
    adrChild child;           // pointer langsung ke node child
    adrRelasi next;           // relasi berikutnya (parent yang sama)
};

struct elmParent {
    Game info;
    adrParent next;
    adrRelasi firstRelasi;    // list relasi milik parent ini
};

struct MLL {
    adrParent firstParent;
    adrChild  firstChild;
};

/* ===== Dasar ===== */
void createMLL(MLL &L);
adrParent  alokasiParent(Game g);
adrChild   alokasiChild(Email e);
adrRelasi  alokasiRelasi(Akun a, adrChild c);

/* ===== Find (g, h, i) ===== */
adrParent findParent(MLL L, string idGame);
adrChild  findChild(MLL L, string alamatEmail);
adrRelasi findRelasi(adrParent P, adrChild C);

/* ===== Insert parent (a) ===== */
bool insertFirstParent(MLL &L, Game g);
bool insertLastParent(MLL &L, Game g);
bool insertAfterParent(MLL &L, string idPrec, Game g);

/* ===== Insert child (b) ===== */
bool insertFirstChild(MLL &L, Email e);
bool insertLastChild(MLL &L, Email e);
bool insertAfterChild(MLL &L, string emailPrec, Email e);

/* ===== Insert relasi (c) ===== */
bool insertFirstRelasi(adrParent P, adrChild C, Akun a);
bool insertLastRelasi(adrParent P, adrChild C, Akun a);
bool insertAfterRelasi(adrParent P, adrChild C, adrChild precChild, Akun a);

/* ===== Delete (d, e, f) ===== */
bool deleteParent(MLL &L, string idGame);          // relasinya ikut terhapus
bool deleteChild(MLL &L, string alamatEmail);      // relasi ke child ini ikut terhapus
bool deleteRelasi(adrParent P, adrChild C);

/* ===== Show (j - o) ===== */
void showAllParent(MLL L);                         // j
void showAllChild(MLL L);                          // k
void showChildOfParent(adrParent P);               // l
void showParentWithChild(MLL L);                   // m
void showChildWithParent(MLL L);                   // n
void showParentOfChild(MLL L, adrChild C);         // o
void showDetailRelasi(adrParent P, adrChild C, adrRelasi R);   // i (statistik)

/* ===== Count (p, q, r) ===== */
int  countRelasiParent(adrParent P);
void showCountRelasiEveryParent(MLL L);            // p
int  countRelasiChild(MLL L, adrChild C);          // q
int  countChildTanpaRelasi(MLL L);                 // r

/* ===== Edit (s) ===== */
bool editRelasiChild(adrParent P, adrChild oldC, adrChild newC);

#endif
