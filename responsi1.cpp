#include <iostream>
#include <fstream>
using namespace std;

const int MAX_TUGAS = 100;

class Tugas {
private:
    string namaTugas;
    string mataKuliah;
    string deadline;
    bool selesai;

public:
    Tugas() : namaTugas(""), mataKuliah(""), deadline(""), selesai(false) {}

    void setNamaTugas(string n) { namaTugas = n; }
    void setMataKuliah(string m) { mataKuliah = m; }
    void setDeadline(string d) { deadline = d; }
    void setSelesai(bool s) { selesai = s; }

    string getNamaTugas() { return namaTugas; }
    string getMataKuliah() { return mataKuliah; }
    string getDeadline() { return deadline; }
    bool getSelesai() { return selesai; }
};

class User {
private:
    string nama;
    string nim;
    Tugas daftarTugas[MAX_TUGAS];
    int jumlahTugas;

public:
    User() : nama(""), nim(""), jumlahTugas(0) {}

    void setNama(string n) { nama = n; }
    void setNim(string n) { nim = n; }

    string getNama() { return nama; }
    string getNim() { return nim; }
    int getJumlahTugas() { return jumlahTugas; }
    Tugas& getTugas(int i) { return daftarTugas[i]; }

    bool tambahTugas(Tugas t) {
        if (jumlahTugas >= MAX_TUGAS) return false;
        daftarTugas[jumlahTugas] = t;
        jumlahTugas++;
        return true;
    }

    bool hapusTugas(int idx) {
        if (idx < 0 || idx >= jumlahTugas) return false;
        for (int i = idx; i < jumlahTugas - 1; i++) {
            daftarTugas[i] = daftarTugas[i + 1];
        }
        jumlahTugas--;
        return true;
    }
};

User currentUser;

void login() {
    string nama, nim;
    cout << "\n========================================\n";
    cout << "      SELAMAT DATANG DI TASKKU          \n";
    cout << "========================================\n";
    cout << "Masukkan Nama  : ";
    getline(cin, nama);
    cout << "Masukkan NIM   : ";
    getline(cin, nim);
    currentUser.setNama(nama);
    currentUser.setNim(nim);
    cout << "\nLogin berhasil! Halo, " << currentUser.getNama() << " (" << currentUser.getNim() << ")\n";
}

void tampilMenu() {
    cout << "\n========================================\n";
    cout << "          MENU UTAMA TASKKU             \n";
    cout << "  User : " << currentUser.getNama() << " (" << currentUser.getNim() << ")\n";
    cout << "========================================\n";
    cout << "  1. Tambah Tugas\n";
    cout << "  2. Lihat Tugas Aktif\n";
    cout << "  3. Hapus Tugas\n";
    cout << "  4. Tandai Tugas Selesai\n";
    cout << "  5. Lihat Riwayat Tugas Selesai\n";
    cout << "  6. Simpan ke File (.txt)\n";
    cout << "  7. Batalkan Selesai\n";
    cout << "  0. Keluar\n";
    cout << "========================================\n";
    cout << "Pilihan : ";
}

void tambahTugas() {
    Tugas tugasBaru;
    string n, m, d;
    cout << "\n--- Tambah Tugas Baru ---\n";
    cout << "Nama Tugas  : ";
    getline(cin, n);
    cout << "Mata Kuliah : ";
    getline(cin, m);
    cout << "Deadline    : ";
    getline(cin, d);
    tugasBaru.setNamaTugas(n);
    tugasBaru.setMataKuliah(m);
    tugasBaru.setDeadline(d);
    tugasBaru.setSelesai(false);

    if (!currentUser.tambahTugas(tugasBaru)) {
        cout << "\n[!] Daftar tugas penuh!\n";
        return;
    }
    cout << "\nTugas \"" << n << "\" berhasil ditambahkan!\n";
}

void lihatTugasAktif() {
    cout << "\n========================================\n";
    cout << "        DAFTAR TUGAS AKTIF              \n";
    cout << "========================================\n";

    bool adaTugas = false;
    for (int i = 0; i < currentUser.getJumlahTugas(); i++) {
        if (currentUser.getTugas(i).getSelesai() == false) {
            cout << "[" << i << "] " << currentUser.getTugas(i).getNamaTugas() << "\n";
            cout << "     MATA KULIAH : " << currentUser.getTugas(i).getMataKuliah() << "\n";
            cout << "     Deadline    : " << currentUser.getTugas(i).getDeadline() << "\n";
            cout << "  ----------------------------------------\n";
            adaTugas = true;
        }
    }
    if (!adaTugas) cout << "  (Tidak ada tugas aktif)\n";
}

void hapusTugas() {
    lihatTugasAktif();
    if (currentUser.getJumlahTugas() == 0) return;

    int idx;
    cout << "\nMasukkan index tugas yang ingin dihapus: ";
    cin >> idx;
    cin.ignore();

    string nama = currentUser.getTugas(idx).getNamaTugas();
    if (!currentUser.hapusTugas(idx)) {
        cout << "\n[!] Index tidak valid!\n";
        return;
    }
    cout << "\nTugas \"" << nama << "\" berhasil dihapus!\n";
}

void tandaiSelesai() {
    lihatTugasAktif();

    int idx;
    cout << "\nMasukkan index tugas yang selesai: ";
    cin >> idx;
    cin.ignore();

    if (idx < 0 || idx >= currentUser.getJumlahTugas()) {
        cout << "\n[!] Index tidak valid!\n";
        return;
    }
    if (currentUser.getTugas(idx).getSelesai()) {
        cout << "\n[!] Tugas sudah ditandai selesai.\n";
        return;
    }
    currentUser.getTugas(idx).setSelesai(true);
    cout << "\nTugas \"" << currentUser.getTugas(idx).getNamaTugas() << "\" ditandai selesai!\n";
}

void tampilRiwayatRekursif(int index, int &nomor) {
    if (index >= currentUser.getJumlahTugas()) return;

    if (currentUser.getTugas(index).getSelesai()) {
        cout << nomor << ". " << currentUser.getTugas(index).getNamaTugas() << "\n";
        cout << "     MATA KULIAH       : " << currentUser.getTugas(index).getMataKuliah() << "\n";
        cout << "     Deadline          : " << currentUser.getTugas(index).getDeadline() << "\n";
        cout << "     Status            : [SELESAI]\n";
        cout << "  ----------------------------------------\n";
        nomor++;
    }
    tampilRiwayatRekursif(index + 1, nomor);
}

void lihatRiwayat() {
    cout << "\n========================================\n";
    cout << "       RIWAYAT TUGAS SELESAI            \n";
    cout << "========================================\n";

    int nomor = 1;
    tampilRiwayatRekursif(0, nomor);
    if (nomor == 1) cout << "  (Belum ada tugas yang diselesaikan)\n";
}

void simpanKeFile() {
    string namaFile = currentUser.getNim() + "_taskku.txt";
    ofstream file(namaFile.c_str());

    if (!file.is_open()) {
        cout << "\n[!] Gagal membuat file!\n";
        return;
    }

    file << "========================================\n";
    file << "  ARSIP TUGAS - TASKKU\n";
    file << "  Nama : " << currentUser.getNama() << "\n";
    file << "  NIM  : " << currentUser.getNim() << "\n";
    file << "========================================\n\n";

    file << "--- TUGAS AKTIF ---\n";
    bool adaAktif = false;
    for (int i = 0; i < currentUser.getJumlahTugas(); i++) {
        if (!currentUser.getTugas(i).getSelesai()) {
            file << "- " << currentUser.getTugas(i).getNamaTugas()
                 << " | " << currentUser.getTugas(i).getMataKuliah()
                 << " | Deadline: " << currentUser.getTugas(i).getDeadline() << "\n";
            adaAktif = true;
        }
    }
    if (!adaAktif) file << "(tidak ada)\n";

    file << "\n--- TUGAS SELESAI ---\n";
    bool adaSelesai = false;
    for (int i = 0; i < currentUser.getJumlahTugas(); i++) {
        if (currentUser.getTugas(i).getSelesai()) {
            file << "- [DONE] " << currentUser.getTugas(i).getNamaTugas()
                 << " | " << currentUser.getTugas(i).getMataKuliah()
                 << " | Deadline: " << currentUser.getTugas(i).getDeadline() << "\n";
            adaSelesai = true;
        }
    }
    if (!adaSelesai) file << "(tidak ada)\n";

    file.close();
    cout << "\nData berhasil disimpan ke file: " << namaFile << "\n";
}

void batalkanSelesai() {
    cout << "\n========================================\n";
    cout << "       RIWAYAT TUGAS SELESAI            \n";
    cout << "========================================\n";

    bool ada = false;
    for (int i = 0; i < currentUser.getJumlahTugas(); i++) {
        if (currentUser.getTugas(i).getSelesai()) {
            cout << "[" << i << "] " << currentUser.getTugas(i).getNamaTugas() << "\n";
            cout << "     MK       : " << currentUser.getTugas(i).getMataKuliah() << "\n";
            cout << "     Deadline : " << currentUser.getTugas(i).getDeadline() << "\n";
            cout << "  ----------------------------------------\n";
            ada = true;
        }
    }
    if (!ada) {
        cout << "  (Tidak ada tugas yang selesai)\n";
        return;
    }

    int idx;
    cout << "\nMasukkan index tugas yang ingin dibatalkan: ";
    cin >> idx;
    cin.ignore();

    if (idx < 0 || idx >= currentUser.getJumlahTugas()) {
        cout << "\n[!] Index tidak valid!\n";
        return;
    }
    if (!currentUser.getTugas(idx).getSelesai()) {
        cout << "\n[!] Tugas ini belum ditandai selesai.\n";
        return;
    }
    currentUser.getTugas(idx).setSelesai(false);
    cout << "\nTugas \"" << currentUser.getTugas(idx).getNamaTugas() << "\" dikembalikan ke aktif!\n";
}

int main() {
    login();

    int pilihan;
    do {
        tampilMenu();
        cin >> pilihan;
        cin.ignore();

        if (pilihan == 1) tambahTugas();
        else if (pilihan == 2) lihatTugasAktif();
        else if (pilihan == 3) hapusTugas();
        else if (pilihan == 4) tandaiSelesai();
        else if (pilihan == 5) lihatRiwayat();
        else if (pilihan == 6) simpanKeFile();
        else if (pilihan == 7) batalkanSelesai();
        else if (pilihan == 0) cout << "\nTerima kasih telah menggunakan TASKKU. Sampai jumpa!\n\n";
        else cout << "\n[!] Pilihan tidak valid. Coba lagi.\n";

    } while (pilihan != 0);

    return 0;
}
