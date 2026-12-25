/*
 * ============================================================================
 *  Department of Computing - Data Structures and Algorithms
 *  Lab 15: Hashing and Collision Resolution
 *          (Separate Chaining, Linear Probing, Quadratic Probing,
 *           Double Hashing)
 * ----------------------------------------------------------------------------
 *  Name             : Zarrar Hayat
 *  Registration No. : 543233
 *  Class / Section  : BSDS 3A
 *  Instructor       : Dr. Fahad Satti
 *  Lab Engineer     : Hassan Mohtashim
 * ----------------------------------------------------------------------------
 *  Compile : g++ -std=c++11 -Wall -o lab15 "Lab 15 DSA.cpp"
 *  Run     : ./lab15            (Windows: lab15.exe)
 *  The program runs every labelled test in order and prints
 *  Expected / Actual / PASS-FAIL for each one, then a summary.
 * ----------------------------------------------------------------------------
 *  Acknowledgement: This code was written with the assistance of an AI tool
 *  (Claude, by Anthropic). I have reviewed, compiled and tested it, and I
 *  understand how it works. No other external sources were used.
 * ============================================================================
 *
 *  Rules followed (from the lab handout):
 *   - Keys are non-negative integers; duplicates are not checked.
 *   - h(k) = k % m (division method).
 *   - Chaining uses vector<vector<int>>; open addressing uses int arrays.
 *   - EMPTY = -1, DELETED = -2 in open addressing.
 *   - Every open-addressing operation makes at most m attempts.
 *   - No map / unordered_map / set / unordered_set are used.
 */

#include <iostream>
#include <iomanip>
#include <vector>
#include <string>
#include <sstream>
using namespace std;

/* ============================================================================
 *  Small test helpers
 * ========================================================================== */
static int passCount = 0, failCount = 0;

string b2s(bool b) { return b ? "true" : "false"; }

string i2s(int x) {
    ostringstream os;
    os << x;
    return os.str();
}

string d2s(double x) {
    ostringstream os;
    os << fixed << setprecision(4) << x;
    return os.str();
}

void check(const string& label, const string& expected, const string& actual) {
    bool ok = (expected == actual);
    if (ok) passCount++; else failCount++;
    cout << "  [TEST] " << label << "\n"
         << "         Expected: " << expected
         << " | Actual: " << actual
         << " -> " << (ok ? "PASS" : "FAIL") << "\n";
}

void heading(const string& title) {
    cout << "\n=====================================================================\n"
         << "  " << title << "\n"
         << "=====================================================================\n";
}

void sub(const string& title) {
    cout << "\n--- " << title << " ---\n";
}

/* ============================================================================
 *  TASK 1: Separate chaining using vector<vector<int>>
 * ========================================================================== */
class ChainingHashTable {
private:
    vector<vector<int> > table;   // outer vector = buckets, inner = keys
    int n;                        // number of stored keys
    bool autoRehash;              // optional extension

    static bool isPrime(int x) {
        if (x < 2) return false;
        for (int d = 2; d * d <= x; d++)
            if (x % d == 0) return false;
        return true;
    }
    static int nextPrimeAbove(int x) {      // smallest prime strictly > x
        int p = x + 1;
        while (!isPrime(p)) p++;
        return p;
    }

public:
    ChainingHashTable(int buckets = 7, bool rehashEnabled = false)
        : table(buckets), n(0), autoRehash(rehashEnabled) {}

    int hashIndex(int key) const { return key % (int)table.size(); }

    // Insert at the end of the key's bucket. O(1) (amortised push_back).
    void insertKey(int key) {
        if (key < 0) {
            cout << "  Rejected negative key " << key << "\n";
            return;
        }
        table[hashIndex(key)].push_back(key);
        n++;
        if (autoRehash && loadFactor() > 0.75) rehash();
    }

    // Search only the relevant bucket.
    bool searchKey(int key) const {
        if (key < 0) return false;
        const vector<int>& bucket = table[hashIndex(key)];
        for (size_t j = 0; j < bucket.size(); j++)
            if (bucket[j] == key) return true;
        return false;
    }

    // Erase the matching element. vector::erase shifts every later element
    // in that bucket one position left, so removal costs O(bucket length).
    bool removeKey(int key) {
        if (key < 0) return false;
        vector<int>& bucket = table[hashIndex(key)];
        for (size_t j = 0; j < bucket.size(); j++) {
            if (bucket[j] == key) {
                bucket.erase(bucket.begin() + j);
                n--;
                return true;
            }
        }
        return false;
    }

    void displayTable() const {
        for (size_t b = 0; b < table.size(); b++) {
            cout << "  Bucket " << setw(2) << b << ": ";
            if (table[b].empty()) cout << "(empty)";
            for (size_t j = 0; j < table[b].size(); j++) {
                cout << table[b][j];
                if (j + 1 < table[b].size()) cout << " -> ";
            }
            cout << "\n";
        }
    }

    int size() const { return n; }
    int bucketCount() const { return (int)table.size(); }
    double loadFactor() const { return (double)n / (double)table.size(); }

    // Optional extension: rebuild with next prime > 2 * old size and
    // recompute every key's index with the new size.
    void rehash() {
        int oldM = (int)table.size();
        int newM = nextPrimeAbove(2 * oldM);
        vector<vector<int> > newTable(newM);
        for (size_t b = 0; b < table.size(); b++)
            for (size_t j = 0; j < table[b].size(); j++)
                newTable[table[b][j] % newM].push_back(table[b][j]);
        table.swap(newTable);
        cout << "  [Rehash] load factor exceeded 0.75: " << oldM
             << " buckets -> " << newM << " buckets\n";
    }
};

/* ============================================================================
 *  TASKS 2-4: Open addressing (shared base, different probe formulas)
 * ========================================================================== */
const int EMPTY   = -1;
const int DELETED = -2;
const int M       = 11;      // fixed table size for Tasks 2, 3 and 4

class OpenAddressingTable {
protected:
    int slots[M];            // integer array, as required
    int n;                   // occupied slots only (DELETED not counted)
    vector<int> visited;     // indices inspected by the last operation

    // Probe formula for attempt i (i = 0 .. M-1). Each subclass defines it.
    virtual int probeIndex(int key, int i) const = 0;

public:
    OpenAddressingTable() { reset(); }
    virtual ~OpenAddressingTable() {}

    void reset() {
        for (int i = 0; i < M; i++) slots[i] = EMPTY;
        n = 0;
        visited.clear();
    }

    // Store in the first EMPTY or DELETED slot; false after M attempts.
    bool insertKey(int key) {
        visited.clear();
        if (key < 0) return false;
        for (int i = 0; i < M; i++) {
            int idx = probeIndex(key, i);
            visited.push_back(idx);
            if (slots[idx] == EMPTY || slots[idx] == DELETED) {
                slots[idx] = key;
                n++;
                return true;
            }
        }
        return false;
    }

    // Continue past DELETED; stop at EMPTY or after M attempts.
    int searchKey(int key) {
        visited.clear();
        if (key < 0) return -1;
        for (int i = 0; i < M; i++) {
            int idx = probeIndex(key, i);
            visited.push_back(idx);
            if (slots[idx] == EMPTY) return -1;
            if (slots[idx] == key) return idx;   // markers are negative, keys are not
        }
        return -1;
    }

    // Same probe sequence as search; replace the key with DELETED.
    bool removeKey(int key) {
        int idx = searchKey(key);
        if (idx == -1) return false;
        slots[idx] = DELETED;
        n--;
        return true;
    }

    void displayTable() const {
        cout << "  Index : ";
        for (int i = 0; i < M; i++) cout << setw(8) << i;
        cout << "\n  Value : ";
        for (int i = 0; i < M; i++) {
            if (slots[i] == EMPTY)        cout << setw(8) << "EMPTY";
            else if (slots[i] == DELETED) cout << setw(8) << "DELETED";
            else                          cout << setw(8) << slots[i];
        }
        cout << "\n  n = " << n << ", m = " << M
             << ", load factor = " << d2s(loadFactor()) << "\n";
    }

    string visitedStr() const {
        ostringstream os;
        os << "[";
        for (size_t i = 0; i < visited.size(); i++) {
            os << visited[i];
            if (i + 1 < visited.size()) os << ", ";
        }
        os << "]";
        return os.str();
    }
    int probes() const { return (int)visited.size(); }
    int slotValue(int i) const { return slots[i]; }
    int size() const { return n; }
    double loadFactor() const { return (double)n / (double)M; }
};

// Task 2: index = (key % m + i) % m
class LinearProbingTable : public OpenAddressingTable {
protected:
    int probeIndex(int key, int i) const { return (key % M + i) % M; }
};

// Task 3: index = (key % m + i*i) % m, always from the ORIGINAL hash value
class QuadraticProbingTable : public OpenAddressingTable {
protected:
    int probeIndex(int key, int i) const { return (key % M + i * i) % M; }
};

// Task 4: h1 = key % 11, h2 = 7 - key % 7, index = (h1 + i*h2) % 11
// h2 depends only on the key, so it is fixed for the whole operation.
class DoubleHashingTable : public OpenAddressingTable {
public:
    static int h1(int key) { return key % M; }
    static int h2(int key) { return 7 - (key % 7); }   // always in 1..7
protected:
    int probeIndex(int key, int i) const { return (h1(key) + i * h2(key)) % M; }
};

/* Helpers that print each operation with its probe sequence */
bool doInsert(OpenAddressingTable& t, int key) {
    bool ok = t.insertKey(key);
    cout << "  insert(" << setw(2) << key << ") visited " << t.visitedStr()
         << "  probes=" << t.probes() << "  -> " << (ok ? "SUCCESS" : "FAILED") << "\n";
    return ok;
}
int doSearch(OpenAddressingTable& t, int key) {
    int idx = t.searchKey(key);
    cout << "  search(" << setw(2) << key << ") visited " << t.visitedStr()
         << "  probes=" << t.probes() << "  -> index " << idx << "\n";
    return idx;
}
bool doRemove(OpenAddressingTable& t, int key) {
    bool ok = t.removeKey(key);
    cout << "  remove(" << setw(2) << key << ") visited " << t.visitedStr()
         << "  probes=" << t.probes() << "  -> " << b2s(ok) << "\n";
    return ok;
}

/* Full-table test reused for Task 2 and Task 4 */
void fullTableTest(OpenAddressingTable& t, const string& tag) {
    sub(tag + ": full-table test (fresh table)");
    t.reset();
    bool all = true;
    for (int k = 0; k <= 10; k++) all = t.insertKey(k) && all;
    cout << "  Inserted keys 0..10\n";
    t.displayTable();
    check(tag + ": inserting 0..10 all succeed", "true", b2s(all));
    check(tag + ": load factor when full", d2s(1.0), d2s(t.loadFactor()));
    check(tag + ": insert 11 into full table fails", "false", b2s(doInsert(t, 11)));
    check(tag + ": remove 5", "true", b2s(doRemove(t, 5)));
    check(tag + ": insert 11 succeeds (reuses DELETED slot 5)", "true", b2s(doInsert(t, 11)));
    check(tag + ": 11 stored at index 5", "5", i2s(t.searchKey(11)));
    t.displayTable();

    sub(tag + ": operations on an empty table");
    t.reset();
    check(tag + ": search(5) on empty table", "-1", i2s(doSearch(t, 5)));
    check(tag + ": search stops at first EMPTY (1 probe)", "1", i2s(t.probes()));
    check(tag + ": remove(5) on empty table", "false", b2s(doRemove(t, 5)));
}

/* ============================================================================
 *  TASK 1 TESTS
 * ========================================================================== */
void task1() {
    heading("TASK 1: Separate Chaining (m = 7, h(k) = k % 7)");
    ChainingHashTable ht(7);
    int keys[] = {7, 18, 25, 10, 15, 20};
    for (int i = 0; i < 6; i++) {
        ht.insertKey(keys[i]);
        cout << "  insert(" << keys[i] << ") -> bucket " << keys[i] % 7 << "\n";
    }
    cout << "  Collision: 18 and 25 both hash to bucket 4.\n\n";
    ht.displayTable();

    check("Stored-key count after insertions", "6", i2s(ht.size()));
    check("Load factor before deletion (6/7)", d2s(6.0 / 7.0), d2s(ht.loadFactor()));
    check("search(25)", "true", b2s(ht.searchKey(25)));
    check("search(99) (bucket 1, not present)", "false", b2s(ht.searchKey(99)));
    check("remove(25)", "true", b2s(ht.removeKey(25)));
    check("search(25) after removal", "false", b2s(ht.searchKey(25)));
    check("remove(99) (absent)", "false", b2s(ht.removeKey(99)));
    check("18 still found after removing 25 from same bucket", "true", b2s(ht.searchKey(18)));
    check("Stored-key count after deletion", "5", i2s(ht.size()));
    check("Load factor after deletion (5/7)", d2s(5.0 / 7.0), d2s(ht.loadFactor()));
    cout << "\n  Table after deletion:\n";
    ht.displayTable();
}

/* ============================================================================
 *  TASK 2 TESTS
 * ========================================================================== */
void task2() {
    heading("TASK 2: Linear Probing (m = 11, index = (k % m + i) % m)");
    LinearProbingTable t;

    sub("Insert 10, 21, 32 (all hash to 10)");
    doInsert(t, 10);
    check("10 visited [10]", "[10]", t.visitedStr());
    doInsert(t, 21);
    check("21 wraps around: visited [10, 0]", "[10, 0]", t.visitedStr());
    doInsert(t, 32);
    check("32 visited [10, 0, 1]", "[10, 0, 1]", t.visitedStr());
    t.displayTable();

    sub("Delete 21, then search 32");
    check("remove(21)", "true", b2s(doRemove(t, 21)));
    t.displayTable();
    check("search(32) continues past DELETED slot 0", "1", i2s(doSearch(t, 32)));

    sub("Insert 43 (should reuse DELETED slot 0)");
    doInsert(t, 43);
    check("43 placed at index 0 (deleted slot reused)", "0", i2s(t.searchKey(43)));
    t.displayTable();

    sub("Search missing key 99");
    check("search(99) terminates at EMPTY and returns -1", "-1", i2s(doSearch(t, 99)));
    check("search(99) probes <= m", "true", b2s(t.probes() <= M));

    fullTableTest(t, "Linear");
}

/* ============================================================================
 *  TASK 3 TESTS
 * ========================================================================== */
void task3() {
    heading("TASK 3: Quadratic Probing (m = 11, index = (k % m + i*i) % m)");
    QuadraticProbingTable t;

    sub("Insert 4, 15, 26, 37, 48, 59 (all hash to 4)");
    int keys[] = {4, 15, 26, 37, 48, 59};
    int expectIdx[] = {4, 5, 8, 2, 9, 7};
    for (int i = 0; i < 6; i++) {
        doInsert(t, keys[i]);
        check("key " + i2s(keys[i]) + " stored at index " + i2s(expectIdx[i]),
              i2s(expectIdx[i]), i2s(t.searchKey(keys[i])));
    }

    sub("Attempt to insert 70 (hash 4)");
    bool ok70 = doInsert(t, 70);
    check("insert(70) fails although table is not full", "false", b2s(ok70));
    check("insert(70) used exactly m = 11 attempts", "11", i2s(t.probes()));
    t.displayTable();
    cout << "  Empty slots never reached from home index 4: 0, 1, 3, 6, 10\n";
    /*
     * WHY INSERTION FAILS BEFORE THE TABLE IS FULL:
     * Offsets i*i mod 11 for i = 0..10 are 0,1,4,9,5,3,3,5,9,4,1.
     * Only 6 distinct offsets {0,1,3,4,5,9} exist (the quadratic residues
     * mod 11 plus 0), so from home 4 the sequence can only reach indices
     * {4,5,8,2,9,7}. Once those six are occupied, 70 fails even though
     * slots 0, 1, 3, 6 and 10 are EMPTY. For prime m, quadratic probing is
     * only guaranteed to find a slot when the load factor is <= 0.5.
     */
    for (int s = 0; s < M; s++) {
        if (s == 0 || s == 1 || s == 3 || s == 6 || s == 10)
            check("slot " + i2s(s) + " is EMPTY but unreachable", "EMPTY",
                  t.slotValue(s) == EMPTY ? "EMPTY" : i2s(t.slotValue(s)));
    }

    sub("Delete 15, search 59, insert 70 again");
    check("remove(15)", "true", b2s(doRemove(t, 15)));
    check("search(59) passes DELETED slot 5 and finds 59", "7", i2s(doSearch(t, 59)));
    bool ok70b = doInsert(t, 70);
    check("insert(70) now succeeds", "true", b2s(ok70b));
    check("70 reuses DELETED slot 5", "5", i2s(t.searchKey(70)));
    t.displayTable();
    /*
     * EFFECT OF THE DELETED MARKER:
     * Slot 5 lies on the probe path of 26, 37, 48 and 59. Marking it DELETED
     * (instead of EMPTY) lets searches for those keys keep going past it,
     * while insertion may reuse it. That is why 59 is still found and why
     * 70 can now be stored at index 5.
     */

    sub("Search a missing key whose probe sequence repeats");
    check("search(81) (hash 4, absent) returns -1", "-1", i2s(doSearch(t, 81)));
    check("search(81) stops after exactly m = 11 attempts", "11", i2s(t.probes()));
    check("search(4) still works", "4", i2s(t.searchKey(4)));
}

/* ============================================================================
 *  TASK 4 TESTS
 * ========================================================================== */
void task4() {
    heading("TASK 4: Double Hashing (h1 = k % 11, h2 = 7 - k % 7)");
    DoubleHashingTable t;

    sub("Insert 4, 15, 26, 37, 48, 59, 70");
    int keys[] = {4, 15, 26, 37, 48, 59, 70};
    int expectIdx[] = {4, 10, 6, 9, 5, 8, 0};
    int probes70 = 0;
    bool ok70 = false;
    for (int i = 0; i < 7; i++) {
        cout << "  key " << setw(2) << keys[i] << ": h1 = " << DoubleHashingTable::h1(keys[i])
             << ", h2 = " << DoubleHashingTable::h2(keys[i]) << "\n";
        bool ok = doInsert(t, keys[i]);
        if (keys[i] == 70) { probes70 = t.probes(); ok70 = ok; }
        check("key " + i2s(keys[i]) + " stored at index " + i2s(expectIdx[i]),
              i2s(expectIdx[i]), i2s(t.searchKey(keys[i])));
    }
    t.displayTable();
    check("insert(70) succeeds (Task 3: failed)", "true", b2s(ok70));
    check("insert(70) needed 2 probes (Task 3: 11 probes)", "2", i2s(probes70));
    /*
     * COMPARISON WITH TASK 3:
     * In quadratic probing every key hashing to 4 follows the SAME sequence,
     * so 70 hit the same six full slots and failed after 11 probes.
     * With double hashing, 70 has its own step h2 = 7 and goes 4 -> 0,
     * succeeding in 2 probes. Different keys with the same h1 get different
     * steps, which removes secondary clustering.
     *
     * WHY A STEP FROM 1 TO 7 VISITS EVERY SLOT WHEN m = 11:
     * Index_i = (h1 + i*h2) mod 11. Two attempts i and j collide only if
     * (i - j)*h2 = 0 (mod 11). Since 11 is prime and 1 <= h2 <= 7 < 11,
     * gcd(h2, 11) = 1, so this requires i = j (mod 11). Hence the 11 attempts
     * i = 0..10 give 11 different indices: the whole table is covered.
     * h2 can never be 0 because 7 - (k % 7) is in 1..7.
     */

    sub("Search existing and missing keys");
    check("search(37) existing", "9", i2s(doSearch(t, 37)));
    check("search(99) missing (h1=0, h2=6)", "-1", i2s(doSearch(t, 99)));

    sub("Delete 26 and search for it again");
    check("remove(26)", "true", b2s(doRemove(t, 26)));
    check("search(26) after deletion", "-1", i2s(doSearch(t, 26)));
    check("search(99) still terminates (passes DELETED 6, stops at EMPTY 1)",
          "-1", i2s(doSearch(t, 99)));

    sub("Delete 4 (home slot of every key) and search all others");
    check("remove(4)", "true", b2s(doRemove(t, 4)));
    t.displayTable();
    int rest[] = {15, 37, 48, 59, 70};
    int restIdx[] = {10, 9, 5, 8, 0};
    for (int i = 0; i < 5; i++)
        check("search(" + i2s(rest[i]) + ") passes DELETED slot 4",
              i2s(restIdx[i]), i2s(doSearch(t, rest[i])));

    fullTableTest(t, "Double");
}

/* ============================================================================
 *  INSERTION PROBE COMPARISON (same keys, initially empty tables)
 * ========================================================================== */
void comparison() {
    heading("PROBE COMPARISON: keys 4,15,26,37,48,59,70 into empty tables");
    LinearProbingTable lin;
    QuadraticProbingTable quad;
    DoubleHashingTable dbl;
    OpenAddressingTable* tables[] = {&lin, &quad, &dbl};
    string names[] = {"Linear", "Quadratic", "Double"};
    int keys[] = {4, 15, 26, 37, 48, 59, 70};

    cout << "  " << left << setw(11) << "Method";
    for (int k = 0; k < 7; k++) cout << setw(5) << keys[k];
    cout << "Total  Failures\n";
    int totals[3];
    for (int t = 0; t < 3; t++) {
        int total = 0, fails = 0;
        cout << "  " << setw(11) << names[t];
        for (int k = 0; k < 7; k++) {
            bool ok = tables[t]->insertKey(keys[k]);
            total += tables[t]->probes();
            if (!ok) fails++;
            cout << setw(5) << (i2s(tables[t]->probes()) + (ok ? "" : "x"));
        }
        cout << setw(7) << total << fails << "\n";
        totals[t] = total;
    }
    cout << right << "  (x = insertion failed)\n";
    check("Linear total probes", "28", i2s(totals[0]));
    check("Quadratic total probes (70 fails after 11)", "32", i2s(totals[1]));
    check("Double total probes", "13", i2s(totals[2]));
}

/* ============================================================================
 *  OPTIONAL EXTENSION: Rehashing for chaining
 * ========================================================================== */
void extension() {
    heading("OPTIONAL EXTENSION: Chaining with rehashing (alpha > 0.75)");
    ChainingHashTable ht(7, true);
    int keys[] = {7, 18, 25, 10, 15, 20};
    for (int i = 0; i < 6; i++) {
        ht.insertKey(keys[i]);
        cout << "  insert(" << keys[i] << ")  n = " << ht.size()
             << ", m = " << ht.bucketCount()
             << ", alpha = " << d2s(ht.loadFactor()) << "\n";
    }
    ht.displayTable();
    check("Bucket count after rehash (next prime > 14)", "17", i2s(ht.bucketCount()));
    check("Load factor after rehash (6/17)", d2s(6.0 / 17.0), d2s(ht.loadFactor()));
    bool all = true;
    for (int i = 0; i < 6; i++) all = ht.searchKey(keys[i]) && all;
    check("All keys still searchable after rehash", "true", b2s(all));
    check("25 now in bucket 25 % 17 = 8", "8", i2s(ht.hashIndex(25)));
}

/* ============================================================================
 *  REVIEW ANSWERS
 * ----------------------------------------------------------------------------
 *  Q1. Why must search continue past DELETED but stop at EMPTY?
 *      DELETED means "a key used to be here", so a key inserted later may
 *      have probed past this slot and be stored further along; stopping
 *      there would wrongly report it missing. EMPTY means no key has ever
 *      been placed there, so no insertion could have passed it: the key
 *      cannot be further along, and the search can safely stop.
 *
 *  Q2. Why can quadratic probing fail while linear probing still finds space?
 *      Linear probing (step 1) visits all m slots in m attempts. Quadratic
 *      offsets i*i mod m repeat, so only about (m+1)/2 distinct slots are
 *      reachable from a home index (6 of 11 here). If those are full,
 *      insertion fails even when other slots are empty (Task 3, key 70).
 *
 *  Q3. How does the second hash function affect double hashing?
 *      h2 sets the step size between probes. Keys with the same h1 but
 *      different h2 follow different sequences, which avoids primary and
 *      secondary clustering. h2 must never be 0 and should be coprime with m
 *      (guaranteed here because m = 11 is prime and h2 is in 1..7), so the
 *      sequence covers the whole table.
 *
 *  Q4. What does load factor measure, and how does it affect search cost?
 *      alpha = n / m: average number of keys per bucket/slot (how full the
 *      table is). In chaining, the expected chain length is alpha, so an
 *      average search costs O(1 + alpha). In open addressing, alpha <= 1 and
 *      expected probes grow roughly like 1/(1 - alpha), so performance
 *      degrades sharply as the table approaches full. Keeping alpha low
 *      (e.g. rehashing above 0.75) keeps operations close to O(1).
 *      Task 1: 6/7 = 0.857 before deletion, 5/7 = 0.714 after.
 *
 *  Q5. Worst-case search time.
 *      Chaining: O(n), where n is the number of stored keys - all keys may
 *      hash to the same bucket, forming one chain of length n.
 *      Open addressing: O(m), where m is the number of slots - the search may
 *      inspect every slot (bounded here by m attempts).
 *
 *  Chaining erase cost: vector::erase removes from the middle of a bucket by
 *  shifting all later elements left by one, so deletion is O(L) for a
 *  bucket of length L (finding the key is also O(L)). With short chains
 *  (low alpha) this is cheap.
 * ========================================================================== */

int main() {
    cout << "Lab 15 - Hashing and Collision Resolution\n";
    task1();
    task2();
    task3();
    task4();
    comparison();
    extension();

    heading("SUMMARY");
    cout << "  Tests passed: " << passCount << "\n"
         << "  Tests failed: " << failCount << "\n";
    return failCount == 0 ? 0 : 1;
}
