#include <iostream>
#include <vector>
#include <map>
#include <queue>
#include <string>
#include <climits>
#include <algorithm>

using namespace std;

map<string, vector<pair<string, int> > > graf;
vector<string> daftarKota;

bool kotaAda(const string& kota) {
    for (int i = 0; i < daftarKota.size(); i++)
        if (daftarKota[i] == kota) return true;
    return false;
}

void tambahKota(const string& kota) {
    if (!kotaAda(kota)) {
        daftarKota.push_back(kota);
        graf[kota];
    }
}

void tambahRute(const string& dari, const string& ke, int jarak) {
    tambahKota(dari);
    tambahKota(ke);
    graf[dari].push_back(make_pair(ke, jarak));
    graf[ke].push_back(make_pair(dari, jarak));
}

struct Bandingkan {
    bool operator()(pair<int,string> a, pair<int,string> b) {
        return a.first > b.first;
    }
};

void dijkstra(const string& asal, const string& tujuan) {
    if (!kotaAda(asal)) {
        cout << "Kota asal \"" << asal << "\" tidak ditemukan!\n";
        return;
    }
    if (!kotaAda(tujuan)) {
        cout << "Kota tujuan \"" << tujuan << "\" tidak ditemukan!\n";
        return;
    }

    map<string, int> jarak;
    map<string, string> sebelumnya;
    for (int i = 0; i < daftarKota.size(); i++) {
        jarak[daftarKota[i]] = INT_MAX;
        sebelumnya[daftarKota[i]] = "";
    }
    jarak[asal] = 0;

    priority_queue<pair<int,string>, vector<pair<int,string> >, Bandingkan> pq;
    pq.push(make_pair(0, asal));

    while (!pq.empty()) {
        pair<int,string> top = pq.top();
        pq.pop();
        int d = top.first;
        string kota = top.second;

        if (d > jarak[kota]) continue;
        if (kota == tujuan) break;

        for (int i = 0; i < graf[kota].size(); i++) {
            string tetangga = graf[kota][i].first;
            int berat = graf[kota][i].second;
            int jarakBaru = jarak[kota] + berat;
            if (jarakBaru < jarak[tetangga]) {
                jarak[tetangga] = jarakBaru;
                sebelumnya[tetangga] = kota;
                pq.push(make_pair(jarakBaru, tetangga));
            }
        }
    }

    cout << "\n========================================\n";
    cout << "  HASIL PENCARIAN JARAK TERPENDEK\n";
    cout << "========================================\n";

    if (jarak[tujuan] == INT_MAX) {
        cout << "Tidak ada rute dari " << asal << " ke " << tujuan << "!\n";
        return;
    }

    vector<string> rute;
    string saat = tujuan;
    while (saat != "") {
        rute.push_back(saat);
        saat = sebelumnya[saat];
    }
    reverse(rute.begin(), rute.end());

    cout << "Kota Asal    : " << asal << "\n";
    cout << "Kota Tujuan  : " << tujuan << "\n";
    cout << "Rute         : ";
    for (int i = 0; i < rute.size(); i++) {
        cout << rute[i];
        if (i < (int)rute.size() - 1) cout << " -> ";
    }
    cout << "\nJarak        : " << jarak[tujuan] << " km\n";
    cout << "========================================\n";
}

void tampilKota() {
    cout << "\nDaftar kota yang tersedia:\n";
    for (int i = 0; i < daftarKota.size(); i++)
        cout << "  " << i+1 << ". " << daftarKota[i] << "\n";
}

void tampilRute() {
    cout << "\nDaftar rute yang tersedia:\n";
    map<string, bool> sudah;
    for (map<string, vector<pair<string,int> > >::iterator it = graf.begin(); it != graf.end(); it++) {
        string kota = it->first;
        for (int i = 0; i < it->second.size(); i++) {
            string tujuan = it->second[i].first;
            int j = it->second[i].second;
            string key = kota < tujuan ? kota+"-"+tujuan : tujuan+"-"+kota;
            if (!sudah[key]) {
                cout << "  " << kota << " <-> " << tujuan << " : " << j << " km\n";
                sudah[key] = true;
            }
        }
    }
}

int main() {
    tambahRute("Jakarta",    "Bogor",       60);
    tambahRute("Jakarta",    "Bandung",     150);
    tambahRute("Jakarta",    "Serang",      90);
    tambahRute("Bogor",      "Bandung",     120);
    tambahRute("Bogor",      "Sukabumi",    50);
    tambahRute("Bandung",    "Cirebon",     130);
    tambahRute("Bandung",    "Tasikmalaya", 110);
    tambahRute("Sukabumi",   "Tasikmalaya", 80);
    tambahRute("Cirebon",    "Semarang",    200);
    tambahRute("Cirebon",    "Tasikmalaya", 90);
    tambahRute("Tasikmalaya","Semarang",    250);
    tambahRute("Semarang",   "Solo",        100);
    tambahRute("Semarang",   "Yogyakarta",  130);
    tambahRute("Solo",       "Yogyakarta",  65);
    tambahRute("Yogyakarta", "Surabaya",    320);
    tambahRute("Solo",       "Surabaya",    260);

    cout << "========================================\n";
    cout << "   PROGRAM JARAK TERPENDEK ANTAR KOTA  \n";
    cout << "========================================\n";

    int pilihan;
    do {
        cout << "\nMENU:\n";
        cout << "1. Cari jarak terpendek\n";
        cout << "2. Lihat daftar kota\n";
        cout << "3. Lihat daftar rute\n";
        cout << "4. Keluar\n";
        cout << "Pilihan: ";
        cin >> pilihan;
        cin.ignore();

        switch (pilihan) {
            case 1: {
                string asal, tujuan;
                tampilKota();
                cout << "\nMasukkan kota asal   : ";
                getline(cin, asal);
                cout << "Masukkan kota tujuan : ";
                getline(cin, tujuan);
                dijkstra(asal, tujuan);
                break;
            }
            case 2:
                tampilKota();
                break;
            case 3:
                tampilRute();
                break;
            case 4:
                cout << "\nProgram selesai. Sampai jumpa!!!\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 4);

    return 0;
}
