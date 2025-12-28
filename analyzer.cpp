#include "analyzer.h"
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <string>
#include <cctype>

using namespace std;

void TripAnalyzer::ingestFile(const string& csvPath) {
    ifstream file(csvPath);
    if (!file.is_open()) return;
    
    string line;
    getline(file, line);
    
    while (getline(file, line)) {
        if (line.empty()) continue;
        
        stringstream ss(line);
        string tripId, zoneId, dropoff, timeStr, fare, distance;
        
        if (!getline(ss, tripId, ',') || 
            !getline(ss, zoneId, ',') || 
            !getline(ss, dropoff, ',') || 
            !getline(ss, timeStr, ',')) {
            continue;
        }
        
        if (zoneId.empty() || timeStr.length() < 16) continue;
        
        int hour;
        try {
            hour = stoi(timeStr.substr(11, 2));
            if (hour < 0 || hour > 23) continue;
        } catch (...) {
            continue;
        }
        
        zoneCounts[zoneId]++;
        slotCounts[zoneId][hour]++;
    }
}

vector<ZoneCount> TripAnalyzer::topZones(int k) const {
    vector<ZoneCount> result;
    
    for (const auto& p : zoneCounts) {
        result.push_back({p.first, p.second});
    }
    
    sort(result.begin(), result.end(), [](const ZoneCount& a, const ZoneCount& b) {
        if (a.count != b.count) return a.count > b.count;
        return a.zone < b.zone;
    });
    
    if (k > 0 && (size_t)k < result.size()) {
        result.resize(k);
    }
    
    return result;
}

vector<SlotCount> TripAnalyzer::topBusySlots(int k) const {
    vector<SlotCount> result;
    
    for (const auto& zonePair : slotCounts) {
        string zone = zonePair.first;
        for (const auto& hourPair : zonePair.second) {
            result.push_back({zone, hourPair.first, hourPair.second});
        }
    }
    
    sort(result.begin(), result.end(), [](const SlotCount& a, const SlotCount& b) {
        if (a.count != b.count) return a.count > b.count;
        if (a.zone != b.zone) return a.zone < b.zone;
        return a.hour < b.hour;
    });
    
    if (k > 0 && (size_t)k < result.size()) {
        result.resize(k);
    }
    
    return result;
}
