#include "analyzer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

unordered_map<string, long long> bolge_sayac;
unordered_map<string, unordered_map<int, long long>> slot_sayac;

void TripAnalyzer::ingestFile(const string& dosya_adi) {
    ifstream dosya(dosya_adi);
    
    bolge_sayac.clear();
    slot_sayac.clear();

    if (!dosya.is_open()) return;

    string satir;
    if (!getline(dosya, satir)) return;

    while (getline(dosya, satir)) {
        if (satir.empty()) continue;
        stringstream ss(satir);
        string parcalar[6];
        bool tamam = true;

        for (int i = 0; i < 6; i++) {
            if (!getline(ss, parcalar[i], ',')) {
                tamam = false;
                break;
            }
        }
        if (!tamam) continue;

        string bolge = parcalar[1];
        size_t basla = bolge.find_first_not_of(" \t\r\n");
        if (basla != string::npos) {
            size_t bit = bolge.find_last_not_of(" \t\r\n");
            bolge = bolge.substr(basla, bit - basla + 1);
        }

        string tarih = parcalar[3];
        size_t t_basla = tarih.find_first_not_of(" \t\r\n");
        if (t_basla != string::npos) {
            size_t t_bit = tarih.find_last_not_of(" \t\r\n");
            tarih = tarih.substr(t_basla, t_bit - t_basla + 1);
        }

        if (tarih.length() < 13) continue;
        size_t spacePos = tarih.find(' ');
        if (spacePos == string::npos) continue;

        try {
            int saat = stoi(tarih.substr(spacePos + 1, 2));
            if (saat >= 0 && saat <= 23) {
                bolge_sayac[bolge]++;
                slot_sayac[bolge][saat]++;
            }
        } catch (...) { continue; }
    }
}

vector<ZoneCount> TripAnalyzer::topZones(int k) const {
    vector<ZoneCount> sonuc;
    for (auto const& cift : bolge_sayac) {
        sonuc.push_back({cift.first, cift.second});
    }
    sort(sonuc.begin(), sonuc.end(), [](const ZoneCount& a, const ZoneCount& b) {
        if (a.count != b.count) return a.count > b.count;
        return a.zone < b.zone;
    });
    if ((int)sonuc.size() > k) sonuc.resize(k);
    return sonuc;
}

vector<SlotCount> TripAnalyzer::topBusySlots(int k) const {
    vector<SlotCount> sonuc;
    for (auto const& b_cift : slot_sayac) {
        for (auto const& s_cift : b_cift.second) {
            sonuc.push_back({b_cift.first, s_cift.first, s_cift.second});
        }
    }
    sort(sonuc.begin(), sonuc.end(), [](const SlotCount& a, const SlotCount& b) {
        if (a.count != b.count) return a.count > b.count;
        if (a.zone != b.zone) return a.zone < b.zone;
        return a.hour < b.hour;
    });
    if ((int)sonuc.size() > k) sonuc.resize(k);
    return sonuc;
}
