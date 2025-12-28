#include "analyzer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_map>
#include <vector>
#include <algorithm>

using namespace std;

// Tek bir harita seti kullanıyoruz
static unordered_map<string, long long> zone_map;
static unordered_map<string, unordered_map<int, long long>> slot_map;

void TripAnalyzer::ingestFile(const string& csvPath) {
    // Her yeni dosya çağrısında hafızayı temizle (A2 Testi için)
    zone_map.clear();
    slot_map.clear();

    ifstream file(csvPath);
    if (!file.is_open()) return;

    string line;
    if (!getline(file, line)) return; // Header atla

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string parts[6];
        int col = 0;
        string temp;

        // 6 sütunlu veriyi güvenli parçala
        while (getline(ss, temp, ',') && col < 6) {
            parts[col++] = temp;
        }

        if (col < 4) continue; // Eksik veri varsa atla (A1 Testi)

        string zoneID = parts[1];
        string timeStr = parts[3];

        // Trim: Boşlukları temizle ama harf büyüklüğünü koru (B3 Testi)
        size_t first = zoneID.find_first_not_of(" \t\r\n");
        if (first == string::npos) continue;
        size_t last = zoneID.find_last_not_of(" \t\r\n");
        zoneID = zoneID.substr(first, last - first + 1);

        // Saat Ayıklama (A3: 00 ve 23 boundary testleri)
        size_t space = timeStr.find(' ');
        if (space != string::npos && space + 2 < timeStr.length()) {
            try {
                int hour = stoi(timeStr.substr(space + 1, 2));
                if (hour >= 0 && hour <= 23) {
                    zone_map[zoneID]++;
                    slot_map[zoneID][hour]++;
                }
            } catch (...) { continue; }
        }
    }
    file.close();
}

vector<ZoneCount> TripAnalyzer::topZones(int k) const {
    vector<ZoneCount> result;
    for (auto const& [name, count] : zone_map) {
        result.push_back({name, count});
    }

    // Tie-breaker: Count desc, zone asc
    sort(result.begin(), result.end(), [](const ZoneCount& a, const ZoneCount& b) {
        if (a.count != b.count) return a.count > b.count;
        return a.zone < b.zone;
    });

    if ((int)result.size() > k) result.resize(k);
    return result;
}

vector<SlotCount> TripAnalyzer::topBusySlots(int k) const {
    vector<SlotCount> result;
    for (auto const& [z_name, hours] : slot_map) {
        for (auto const& [h, c] : hours) {
            result.push_back({z_name, h, c});
        }
    }

    // Tie-breaker: Count desc, zone asc, hour asc
    sort(result.begin(), result.end(), [](const SlotCount& a, const SlotCount& b) {
        if (a.count != b.count) return a.count > b.count;
        if (a.zone != b.zone) return a.zone < b.zone;
        return a.hour < b.hour;
    });

    if ((int)result.size() > k) result.resize(k);
    return result;
}
