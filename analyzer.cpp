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
    if (!dosya.is_open()) {
        return;
    }
    
    dosya.seekg(0, ios::end);
    if (dosya.tellg() == 0) {
        dosya.close();
        return;
    }
    dosya.seekg(0, ios::beg);
    
    string satir;
    getline(dosya, satir);
    
    while (getline(dosya, satir)) {
        stringstream ss(satir);
        vector<string> parcalar;
        string parca;
        
        while (getline(ss, parca, ',')) {
            parcalar.push_back(parca);
        }
        
        if (parcalar.size() != 6) {
            continue;
        }
        
        string bolge = parcalar[1];
        
        size_t basla = bolge.find_first_not_of(" \t");
        if (basla == string::npos) continue;
        size_t bit = bolge.find_last_not_of(" \t");
        bolge = bolge.substr(basla, bit - basla + 1);
        
        if (bolge.empty()) continue;
        
        string tarih = parcalar[3];
        
        size_t basla_t = tarih.find_first_not_of(" \t");
        if (basla_t == string::npos) continue;
        size_t bit_t = tarih.find_last_not_of(" \t");
        tarih = tarih.substr(basla_t, bit_t - basla_t + 1);
        
        if (tarih.length() < 16) continue;
        
        string saat_str = tarih.substr(11, 2);
        int saat;
        
        try {
            saat = stoi(saat_str);
        } catch (...) {
            continue;
        }
        
        if (saat < 0 || saat > 23) continue;
        
        bolge_sayac[bolge]++;
        slot_sayac[bolge][saat]++;
    }
    
    dosya.close();
}

vector<ZoneCount> TripAnalyzer::topZones(int k) const {
    vector<ZoneCount> sonuc;
    
    for (auto& cift : bolge_sayac) {
        ZoneCount z;
        z.zone = cift.first;
        z.count = cift.second;
        sonuc.push_back(z);
    }
    
    sort(sonuc.begin(), sonuc.end(), 
        [](const ZoneCount& a, const ZoneCount& b) {
            if (a.count == b.count) {
                return a.zone < b.zone;
            }
            return a.count > b.count;
        });
    
    if (sonuc.size() > k) {
        sonuc.resize(k);
    }
    
    return sonuc;
}

vector<SlotCount> TripAnalyzer::topBusySlots(int k) const {
    vector<SlotCount> sonuc;
    
    for (auto& bolge_cift : slot_sayac) {
        string bolge = bolge_cift.first;
        
        for (auto& saat_cift : bolge_cift.second) {
            SlotCount s;
            s.zone = bolge;
            s.hour = saat_cift.first;
            s.count = saat_cift.second;
            sonuc.push_back(s);
        }
    }
    
    sort(sonuc.begin(), sonuc.end(),
        [](const SlotCount& a, const SlotCount& b) {
            if (a.count != b.count) return a.count > b.count;
            if (a.zone != b.zone) return a.zone < b.zone;
            return a.hour < b.hour;
        });
    
    if (sonuc.size() > k) {
        sonuc.resize(k);
    }
    
    return sonuc;
}
