#include <iostream>
#include <iomanip>
#include <initializer_list>
#include <string>
using namespace std;

const int POIN_MENANG = 1;
const int LEBAR_NAMA = 18;

// ================= Helper tampilan =================
string potong(const string& s, size_t maks) {
    if (s.size() <= maks) return s;
    return s.substr(0, maks - 2) + "..";
}

void garisKolom(initializer_list<int> lebar) {
    cout << "+";
    for (int w : lebar) cout << string(w + 2, '-') << "+";
    cout << "\n";
}

void judul(const string& teks) {
    cout << "\n" << string(44, '=') << "\n";
    cout << "  " << teks << "\n";
    cout << string(44, '=') << "\n";
}

void sukses(const string& pesan) { cout << pesan << endl; }
void gagal(const string& pesan)  { cout << "[!]  " << pesan << endl; }

// ================= MLL-02: Parent (Tim) -> Child (Match) =================
// List tim juga dipakai sebagai SLL (pendaftaran tim = insert first)
struct Match {
    string idMatch, lawan, status;
    int skorSendiri, skorLawan;
    Match* nextChild;
};
struct Tim {
    string idTim, nama;
    int poin;
    Tim* next;
    Match* firstChild;
};
Tim* headTim = nullptr;
int counterTim = 0, counterMatch = 0;

string buatId(char prefix, int n) {
    string s = to_string(n);
    while (s.size() < 3) s = "0" + s;
    return string(1, prefix) + s;
}

Tim* cariTim(const string& id) {
    for (Tim* t = headTim; t; t = t->next)
        if (t->idTim == id) return t;
    return nullptr;
}

// SLL: Insert First
void daftarTim(const string& nama) {
    Tim* t = new Tim{buatId('T', ++counterTim), nama, 0, headTim, nullptr};
    headTim = t;
    sukses("Tim " + nama + " terdaftar (ID: " + t->idTim + ")");
}

void tampilTim() {
    judul("DAFTAR TIM");
    if (!headTim) { gagal("Belum ada tim."); return; }
    garisKolom({6, LEBAR_NAMA, 6});
    cout << "| " << left << setw(6) << "ID" << " | " << setw(LEBAR_NAMA) << "Nama Tim"
         << " | " << setw(6) << "Poin" << " |\n";
    garisKolom({6, LEBAR_NAMA, 6});
    for (Tim* t = headTim; t; t = t->next)
        cout << "| " << left << setw(6) << t->idTim
             << " | " << setw(LEBAR_NAMA) << potong(t->nama, LEBAR_NAMA)
             << " | " << right << setw(6) << t->poin << " |\n";
    garisKolom({6, LEBAR_NAMA, 6});
}

// MLL-02: Insert Last pada child
void tambahMatch(Tim* t, const string& idM, const string& lawan, int sS, int sL) {
    Match* m = new Match{idM, lawan, (sS > sL ? "WIN" : "LOSS"), sS, sL, nullptr};
    if (!t->firstChild) { t->firstChild = m; return; }
    Match* p = t->firstChild;
    while (p->nextChild) p = p->nextChild;
    p->nextChild = m;
}

// dipakai Undo: hapus child paling akhir
void hapusMatchTerakhir(Tim* t) {
    if (!t->firstChild) return;
    if (!t->firstChild->nextChild) { delete t->firstChild; t->firstChild = nullptr; return; }
    Match* p = t->firstChild;
    while (p->nextChild->nextChild) p = p->nextChild;
    delete p->nextChild;
    p->nextChild = nullptr;
}

void tampilMatchTim(Tim* t) {
    judul("RIWAYAT MATCH: " + potong(t->nama, 24));
    if (!t->firstChild) { gagal("Belum ada match."); return; }
    garisKolom({6, LEBAR_NAMA, 7, 6});
    cout << "| " << left << setw(6) << "Match" << " | " << setw(LEBAR_NAMA) << "Lawan"
         << " | " << setw(7) << "Skor" << " | " << setw(6) << "Status" << " |\n";
    garisKolom({6, LEBAR_NAMA, 7, 6});
    for (Match* m = t->firstChild; m; m = m->nextChild) {
        string skor = to_string(m->skorSendiri) + " - " + to_string(m->skorLawan);
        cout << "| " << left << setw(6) << m->idMatch
             << " | " << setw(LEBAR_NAMA) << potong(m->lawan, LEBAR_NAMA)
             << " | " << setw(7) << skor
             << " | " << setw(6) << m->status << " |\n";
    }
    garisKolom({6, LEBAR_NAMA, 7, 6});
}

// ================= Queue (FIFO): antrean pertandingan =================
struct NodeAntrean { Tim* tim; NodeAntrean* next; };
NodeAntrean *front = nullptr, *rear = nullptr;

bool sudahAntre(Tim* t) {
    for (NodeAntrean* n = front; n; n = n->next)
        if (n->tim == t) return true;
    return false;
}
// Insert Last
void enqueue(Tim* t) {
    NodeAntrean* n = new NodeAntrean{t, nullptr};
    if (!rear) front = rear = n;
    else { rear->next = n; rear = n; }
}
Tim* dequeue() {
    if (!front) return nullptr;
    NodeAntrean* n = front;
    Tim* t = n->tim;
    front = front->next;
    if (!front) rear = nullptr;
    delete n;
    return t;
}
void tampilAntrean() {
    judul("ANTREAN PERTANDINGAN");
    if (!front) { gagal("Antrean kosong."); return; }
    garisKolom({4, LEBAR_NAMA});
    cout << "| " << left << setw(4) << "No" << " | " << setw(LEBAR_NAMA) << "Nama Tim" << " |\n";
    garisKolom({4, LEBAR_NAMA});
    int i = 1;
    for (NodeAntrean* n = front; n; n = n->next)
        cout << "| " << left << setw(4) << i++
             << " | " << setw(LEBAR_NAMA) << potong(n->tim->nama, LEBAR_NAMA) << " |\n";
    garisKolom({4, LEBAR_NAMA});
}
// hapus satu tim dari posisi mana pun di antrean
void hapusDariAntrean(Tim* t) {
    NodeAntrean *prev = nullptr, *cur = front;
    while (cur && cur->tim != t) { prev = cur; cur = cur->next; }
    if (!cur) return;
    if (prev) prev->next = cur->next;
    else front = cur->next;
    if (cur == rear) rear = prev;
    delete cur;
}

// ================= BST: leaderboard berdasarkan poin =================
struct NodeBST { string nama; int poin; NodeBST *left, *right; };
NodeBST* root = nullptr;

NodeBST* insertBST(NodeBST* n, const string& nama, int poin) {
    if (!n) return new NodeBST{nama, poin, nullptr, nullptr};
    if (poin < n->poin) n->left = insertBST(n->left, nama, poin);
    else n->right = insertBST(n->right, nama, poin);
    return n;
}
void hapusBST(NodeBST* n) {
    if (!n) return;
    hapusBST(n->left);
    hapusBST(n->right);
    delete n;
}
// kanan -> node -> kiri supaya urutan dari poin terbesar
void tampilBST(NodeBST* n, int& rank) {
    if (!n) return;
    tampilBST(n->right, rank);
    cout << "| " << left << setw(9) << rank++
         << " | " << setw(LEBAR_NAMA) << potong(n->nama, LEBAR_NAMA)
         << " | " << right << setw(6) << n->poin << " |\n";
    tampilBST(n->left, rank);
}
// bangun ulang BST dari list tim setiap ada perubahan poin
void updateLeaderboard() {
    hapusBST(root);
    root = nullptr;
    for (Tim* t = headTim; t; t = t->next)
        root = insertBST(root, t->nama, t->poin);
}
void tampilLeaderboard() {
    judul("LEADERBOARD");
    if (!root) { gagal("Leaderboard kosong."); return; }
    garisKolom({9, LEBAR_NAMA, 6});
    cout << "| " << left << setw(9) << "Peringkat" << " | " << setw(LEBAR_NAMA) << "Nama Tim"
         << " | " << setw(6) << "Poin" << " |\n";
    garisKolom({9, LEBAR_NAMA, 6});
    int rank = 1;
    tampilBST(root, rank);
    garisKolom({9, LEBAR_NAMA, 6});
}

// SLL: Delete (head / tengah / akhir)
void hapusTim(const string& id) {
    Tim *prev = nullptr, *cur = headTim;
    while (cur && cur->idTim != id) { prev = cur; cur = cur->next; }
    if (!cur) { gagal("Tim tidak ditemukan."); return; }
    if (cur->firstChild) {
        gagal("Tim sudah punya riwayat match, tidak bisa dihapus. Undo match terkait dulu.");
        return;
    }
    hapusDariAntrean(cur);
    if (prev) prev->next = cur->next;
    else headTim = cur->next;
    sukses("Tim " + cur->nama + " dihapus.");
    delete cur;
    updateLeaderboard();
}

// ================= DLL: log riwayat untuk Undo =================
struct Log {
    string idMatch;
    Tim *a, *b;
    int deltaA, deltaB;
    Log *prev, *next;
};
Log *logHead = nullptr, *logTail = nullptr;

// Insert Last
void tambahLog(const string& idM, Tim* a, Tim* b, int dA, int dB) {
    Log* l = new Log{idM, a, b, dA, dB, logTail, nullptr};
    if (!logHead) logHead = l;
    else logTail->next = l;
    logTail = l;
}
void undo() {
    if (!logTail) { gagal("Tidak ada riwayat untuk di-undo."); return; }
    Log* l = logTail;
    l->a->poin -= l->deltaA;
    l->b->poin -= l->deltaB;
    hapusMatchTerakhir(l->a);
    hapusMatchTerakhir(l->b);
    logTail = l->prev;
    if (logTail) logTail->next = nullptr;
    else logHead = nullptr;
    sukses("Match " + l->idMatch + " dibatalkan.");
    delete l;
    updateLeaderboard();
}

// ================= Alur pertandingan =================
int bacaInt(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        getline(cin, s);
        try {
            size_t p;
            int v = stoi(s, &p);
            if (p == s.size() && v >= 0) return v;
        } catch (...) {}
        gagal("Input tidak valid.");
    }
}

void daftarBanyakTim() {
    judul("DAFTAR TIM BARU");
    int n = bacaInt("Mau daftar berapa tim? ");
    if (n == 0) { gagal("Jumlah harus lebih dari 0."); return; }
    for (int i = 1; i <= n; i++) {
        string nama;
        cout << "Nama tim ke-" << i << ": ";
        getline(cin, nama);
        if (nama.empty()) {
            gagal("Nama tidak boleh kosong, ulangi.");
            i--;          // ulangi nomor yang sama
            continue;
        }
        daftarTim(nama);
    }
}

void mulaiPertandingan() {
    judul("PERTANDINGAN");
    if (!front || !front->next) { gagal("Butuh minimal 2 tim di antrean."); return; }
    Tim* a = dequeue();
    Tim* b = dequeue();
    cout << "  " << a->nama << "  VS  " << b->nama << "\n\n";
    int sa = bacaInt("Skor " + a->nama + ": ");
    int sb = bacaInt("Skor " + b->nama + ": ");
    if (sa == sb) {
        gagal("Skor tidak boleh seri. Kedua tim dikembalikan ke antrean.");
        enqueue(a); enqueue(b);
        return;
    }
    string idM = buatId('M', ++counterMatch);
    tambahMatch(a, idM, b->nama, sa, sb);
    tambahMatch(b, idM, a->nama, sb, sa);
    int dA = (sa > sb) ? POIN_MENANG : 0;
    int dB = (sb > sa) ? POIN_MENANG : 0;
    a->poin += dA;
    b->poin += dB;
    tambahLog(idM, a, b, dA, dB);
    updateLeaderboard();
    Tim* menang = (sa > sb) ? a : b;
    cout << "\n";
    sukses("Match " + idM + " tercatat: " + a->nama + " " + to_string(sa) + " - "
           + to_string(sb) + " " + b->nama);
    sukses("Pemenang: " + menang->nama + " (+" + to_string(POIN_MENANG) + " poin)");
}

void menu() {
    cout << "\n" << string(44, '=') << "\n"
         << "               M O N F L O W\n"
         << "      Match & Online Tournament Flow\n"
         << string(44, '=') << "\n"
         << "  1. Daftar tim\n"
         << "  2. Lihat semua tim\n"
         << "  3. Masukkan tim ke antrean\n"
         << "  4. Lihat antrean\n"
         << "  5. Mulai pertandingan\n"
         << "  6. Riwayat match tim\n"
         << "  7. Leaderboard\n"
         << "  8. Undo match terakhir\n"
         << "  9. Hapus tim\n"
         << "  0. Keluar\n"
         << string(44, '-') << "\n";
}

int main() {
    int pilih;
    do {
        menu();
        pilih = bacaInt("Pilih menu: ");
        string input;
        switch (pilih) {
        case 1:
            daftarBanyakTim();
            break;
        case 2: tampilTim(); break;
        case 3: {
            cout << "ID tim: ";
            getline(cin, input);
            Tim* t = cariTim(input);
            if (!t) gagal("Tim tidak ditemukan.");
            else if (sudahAntre(t)) gagal("Tim sudah ada di antrean.");
            else { enqueue(t); sukses(t->nama + " masuk antrean."); }
            break;
        }
        case 4: tampilAntrean(); break;
        case 5: mulaiPertandingan(); break;
        case 6: {
            cout << "ID tim: ";
            getline(cin, input);
            Tim* t = cariTim(input);
            if (!t) gagal("Tim tidak ditemukan.");
            else tampilMatchTim(t);
            break;
        }
        case 7: tampilLeaderboard(); break;
        case 8: undo(); break;
        case 9:
            cout << "ID tim yang dihapus: ";
            getline(cin, input);
            hapusTim(input);
            break;
        case 0: sukses("Sampai jumpa."); break;
        default: gagal("Menu tidak ada.");
        }
    } while (pilih != 0);
    return 0;
}