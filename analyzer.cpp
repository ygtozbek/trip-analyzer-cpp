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

void TripAnalyzer::ingestFile(const string& csvPath) {
    ifstream file(csvPath);
    
    bolge_sayac.clear();
    slot_sayac.clear();

    if (!file.is_open()) return;

    string line;
    if (!getline(file, line)) return;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string tripID, zoneID, pickupTime;

        if (!getline(ss, tripID, ',') || 
            !getline(ss, zoneID, ',') || 
            !getline(ss, pickupTime, ',')) {
            continue;
        }

        if (zoneID.empty()) continue;

        if (pickupTime.length() >= 13) {
            try {
                size_t spacePos = pickupTime.find(' ');
                if (spacePos != string::npos) {
                    string hourStr = pickupTime.substr(spacePos + 1, 2);
                    int hour = stoi(hourStr);
                    
                    if (hour >= 0 && hour <= 23) {
                        bolge_sayac[zoneID]++;
                        slot_sayac[zoneID][hour]++;
                    }
                }
            } catch (...) { continue; }
        }
    }
    file.close();
}

vector<ZoneCount> TripAnalyzer::topZones(int k) const {
    vector<ZoneCount> results;
    for (auto const& [zone, count] : bolge_sayac) {
        results.push_back({zone, count});
    }

    sort(results.begin(), results.end(), [](const ZoneCount& a, const ZoneCount& b) {
        if (a.count != b.count) return a.count > b.count;
        return a.zone < b.zone;
    });

    if ((int)results.size() > k) results.resize(k);
    return results;
}

vector<SlotCount> TripAnalyzer::topBusySlots(int k) const {
    vector<SlotCount> results;
    for (auto const& [zone, hours] : slot_counts) {
        for (auto const& [hour, count] : hours) {
            results.push_back({zone, hour, count});
        }
    }

    sort(results.begin(), results.end(), [](const SlotCount& a, const SlotCount& b) {
        if (a.count != b.count) return a.count > b.count;
        if (a.zone != b.zone) return a.zone < b.zone;
        return a.hour < b.hour;
    });

    if ((int)results.size() > k) results.resize(k);
    return results;
}
