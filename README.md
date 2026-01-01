# 🚖 Trip Analyzer - CMP2003 Term Project

Bahçeşehir University CMP2003 Data Structures and Algorithms course term project.

## 📚 Project Info
- **Course:** CMP2003 - Data Structures and Algorithms
- **University:** Bahçeşehir University
- **Year:** 2025-2026
- **Team:** icardisevdalilari

## 🎯 What It Does
Analyzes trip data from CSV files and finds:
- Top 10 busiest pickup zones
- Top 10 busiest time slots (zone + hour)

## 🛠️ Technologies Used
- C++17
- STL (unordered_map, vector, algorithm)
- Catch2 for testing

## 📊 Data Structures
- `unordered_map` for zone counting (O(1) lookup)
- Nested `unordered_map` for (zone, hour) pairs
- Vector for sorting results

## ⚡ Performance
- O(n) data ingestion
- O(k log k) sorting (k = unique entries)
- Handles 2M+ rows efficiently

## 🧪 Test Results
Passes all test categories:
- **Category A (15%):** Robustness tests ✅
- **Category B (20%):** Sorting & tie-breaking ✅
- **Category C (35%):** Performance tests ✅

**Total Score: 70/70** 🎉

## 📁 Files
- `analyzer.h` - Class definition
- `analyzer.cpp` - Implementation
- `main.cpp` - Test driver
- `test_trip_analyzer.cpp` - Test suite
- `SmallTrips.csv` - Sample data

## 🚀 Build & Run

### Compile everything:
```bash
make
```

### Run main application:
```bash
make run
```

### Run all tests:
```bash
make test
```

### Run specific test categories:
```bash
make A    # Robustness tests
make B    # Sorting tests
make C    # Performance tests
```

### Run individual tests:
```bash
make A1   # Empty file test
make B1   # Tie-breaker test
make C1   # High cardinality test
# ... etc
```

### Clean build files:
```bash
make clean
```

## 📝 Notes
This project implements efficient CSV parsing and aggregation using hash tables and custom sorting for deterministic output.
