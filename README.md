# Trip Analyzer

A C++17 command-line tool that reads trip records from a CSV file and reports the 10 busiest pickup zones and the 10 busiest (zone, hour) time slots. It is built to handle large files with millions of rows and to skip malformed lines without crashing.

Developed as a team term project for CMP2003 Data Structures and Algorithms at Bahçeşehir University (2025-2026).

## How it works

Each row is parsed once. The pickup zone and the hour of the pickup time are extracted, and two hash tables keep running counts:

- `unordered_map<string, long long>` for trips per zone
- `unordered_map<string, unordered_map<int, long long>>` for trips per zone and hour

After ingestion, the counts are copied into vectors and sorted. Ties are broken deterministically: by count (descending), then zone name, then hour.

Rows that are empty, have missing fields or contain an invalid timestamp or hour are skipped.

| Step | Complexity |
|------|------------|
| Ingestion | O(n), n = number of rows |
| Sorting | O(k log k), k = number of unique zones or slots |

## Build and run

Requires `g++` with C++17 support and `make`.

```bash
make          # build the app and the test runner
make run      # run on SmallTrips.csv
make test     # run the full Catch2 test suite
make clean    # remove build files
```

Individual tests can be run with `make A1`, `make B2`, `make C3`, etc.

## Example output

Running `make run` on the included `SmallTrips.csv` (5,000 rows):

```
TOP_ZONES
ZONE_MAIN_A,506
ZONE_MAIN_B,498
zone01,134
ZONE01,133
...
TOP_SLOTS
ZONE_MAIN_A,11,31
ZONE_MAIN_A,23,28
ZONE_MAIN_B,9,28
...
EXEC_MS
3
```

## Tests

The Catch2 test suite (`test_trip_analyzer.cpp`) covers three areas:

- **Robustness:** dirty data, empty files and malformed rows
- **Sorting:** correct ordering and tie-breaking
- **Performance:** high-cardinality and large inputs

All 9 test cases pass.

## Files

| File | Description |
|------|-------------|
| `analyzer.h` / `analyzer.cpp` | `TripAnalyzer` class and implementation |
| `main.cpp` | Runs the analyzer on the sample file and prints results |
| `test_trip_analyzer.cpp` | Catch2 test suite |
| `SmallTrips.csv` | Sample dataset |
| `catch_amalgamated.*` | Catch2 single-file test framework |
