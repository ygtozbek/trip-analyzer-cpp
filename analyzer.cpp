#include "analyzer.h"
#include <fstream>
#include <algorithm>

void TripAnalyzer::ingestFile(const std::string& csvPath) {
    std::ifstream file(csvPath);
    if (!file.is_open()) return;
    
    std::string line;
    bool first = true;
    
    while (std::getline(file, line)) {
        if (first) {
            first = false;
            continue;
        }
        
        if (line.empty()) continue;
        
        std::vector<std::string> fields;
        std::string temp = "";
        
        for (size_t i = 0; i < line.size(); i++) {
            if (line[i] == ',') {
                fields.push_back(temp);
                temp = "";
            } else {
                temp += line[i];
            }
        }
        fields.push_back(temp);
        
        std::string zone = "";
        std::string time = "";
        
        if (fields.size() == 3) {
            zone = fields[1];
            time = fields[2];
        } else if (fields.size() >= 6) {
            zone = fields[1];
            time = fields[3];
        } else {
            continue;
        }
        
        if (zone.empty() || time.empty()) continue;
        
        size_t space = time.find(' ');
        if (space == std::string::npos) continue;
        
        size_t colon = time.find(':', space);
        if (colon == std::string::npos) continue;
        
        std::string h = time.substr(space + 1, colon - space - 1);
        int hour = -1;
        
        try {
            hour = std::stoi(h);
        } catch (...) {
            continue;
        }
        
        if (hour < 0 || hour > 23) continue;
        
        zones[zone]++;
        slots[zone][hour]++;
    }
    
    file.close();
}

std::vector<ZoneCount> TripAnalyzer::topZones(int k) const {
    std::vector<ZoneCount> result;
    
    for (auto& p : zones) {
        ZoneCount zc;
        zc.zone = p.first;
        zc.count = p.second;
        result.push_back(zc);
    }
    
    std::sort(result.begin(), result.end(), [](const ZoneCount& a, const ZoneCount& b) {
        if (a.count != b.count) return a.count > b.count;
        return a.zone < b.zone;
    });
    
    if (result.size() > (size_t)k) result.resize(k);
    
    return result;
}

std::vector<SlotCount> TripAnalyzer::topBusySlots(int k) const {
    std::vector<SlotCount> result;
    
    for (auto& z : slots) {
        for (auto& h : z.second) {
            SlotCount sc;
            sc.zone = z.first;
            sc.hour = h.first;
            sc.count = h.second;
            result.push_back(sc);
        }
    }
    
    std::sort(result.begin(), result.end(), [](const SlotCount& a, const SlotCount& b) {
        if (a.count != b.count) return a.count > b.count;
        if (a.zone != b.zone) return a.zone < b.zone;
        return a.hour < b.hour;
    });
    
    if (result.size() > (size_t)k) result.resize(k);
    
    return result;
}
