#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────────────────────
// Hash Table Data Structures
// ─────────────────────────────────────────────────────────────

/*
 * HashNode
 * --------
 * A single node in a singly-linked list (chain) within the hash table.
 * Each node stores:
 *   key   - the student ID
 *   count - how many times this ID has been inserted
 *   next  - pointer to the next node in the same chain (for collision handling)
 */
struct HashNode {
    int key;        // the student registration ID
    int count;      // occurrence count (starts at 1 on first insertion)
    HashNode* next; // pointer to next node in the chain (null if end of chain)

    // Constructor: initializes a new node with count = 1
    HashNode(int k) : key(k), count(1), next(nullptr) {}
};

/*
 * HashTable
 * ---------
 * Custom hash table implemented as an array of linked list heads.
 * Uses separate chaining to handle collisions:
 *   - Each bucket (index) in the array holds a pointer to the
 *     head of a linked list of HashNodes that hash to that index.
 *   - On collision, new nodes are prepended to the existing chain.
 *
 * Hash function: h(key) = key % m
 *   where m is the table size (a prime number for better distribution).
 */
class HashTable {
    int m;                   // number of buckets in the table
    vector<HashNode*> table; // array of pointers to chain heads (all start null)

public:

    /*
     * Constructor
     * -----------
     * Initializes the table with 'size' buckets, all pointing to nullptr.
     */
    explicit HashTable(int size) : m(size), table(size, nullptr) {}

    /*
     * Destructor
     * ----------
     * Frees all dynamically allocated HashNodes to prevent memory leaks.
     * Traverses each chain and deletes every node.
     */
    ~HashTable() {
        for (int i = 0; i < m; ++i) {
            HashNode* cur = table[i];
            while (cur) {
                HashNode* tmp = cur;  // save pointer before advancing
                cur = cur->next;
                delete tmp;           // free the node
            }
        }
    }

    /*
     * hash()
     * ------
     * Computes the bucket index for a given key using:
     *   h(key) = key % m
     * The ((key % m) + m) % m form handles negative keys correctly.
     *
     * Parameters:
     *   key - the integer ID to hash
     * Returns:
     *   Bucket index in range [0, m-1]
     */
    int hash(int key) const { return ((key % m) + m) % m; }

    /*
     * insert()
     * --------
     * Inserts a key into the hash table.
     *   - If the key already exists in its chain, increments its count.
     *   - If the key is new, creates a HashNode and prepends it to the chain.
     *
     * Parameters:
     *   key - the student ID to insert
     *
     * Returns:
     *   true  if this is the FIRST time the key has been seen (new entry)
     *   false if the key already existed (count was incremented)
     */
    bool insert(int key) {
        int idx = hash(key);       // compute bucket index
        HashNode* cur = table[idx]; // start at head of the chain for this bucket

        // Traverse the chain looking for an existing node with this key
        while (cur) {
            if (cur->key == key) {
                ++cur->count;  // duplicate found — increment occurrence count
                return false;  // not a new key
            }
            cur = cur->next;
        }

        // Key not found — create a new node and prepend to the chain
        HashNode* node = new HashNode(key);
        node->next  = table[idx]; // new node points to old head
        table[idx]  = node;       // new node becomes the new head
        return true;              // this is the first occurrence
    }

    /*
     * get_count()
     * -----------
     * Looks up how many times a key has been inserted.
     *
     * Parameters:
     *   key - the student ID to look up
     *
     * Returns:
     *   The occurrence count, or 0 if the key is not in the table
     */
    int get_count(int key) const {
        int idx = hash(key);        // compute bucket index
        HashNode* cur = table[idx]; // start at head of the chain

        // Traverse the chain to find the node with this key
        while (cur) {
            if (cur->key == key) return cur->count;
            cur = cur->next;
        }
        return 0; // key not found
    }
};

// ─────────────────────────────────────────────────────────────
// Duplicate Detection Logic
// ─────────────────────────────────────────────────────────────

/*
 * detect_duplicates()
 * --------------------
 * Main detection function. Inserts all IDs into the hash table,
 * then reports any ID that appears more than once — in the order
 * each ID was first encountered in the input array.
 *
 * A separate 'first_seen_order' vector preserves insertion order,
 * since hash tables do not maintain insertion order on their own.
 *
 * Parameters:
 *   ids - vector of student registration IDs (may contain duplicates)
 */
void detect_duplicates(const vector<int>& ids) {

    int m = 101;        // table size — prime number reduces clustering/collisions
    HashTable ht(m);

    // Tracks the order in which unique IDs were first seen
    vector<int> first_seen_order;

    // Insert every ID into the hash table
    for (int id : ids) {
        bool is_new = ht.insert(id); // returns true only on first occurrence
        if (is_new)
            first_seen_order.push_back(id); // record first-seen order
    }

    // Report duplicates in first-seen order
    cout << "\nDuplicates found (in order of first appearance):\n";

    int total_unique    = 0; // IDs appearing exactly once
    int total_duplicate = 0; // IDs appearing more than once

    for (int id : first_seen_order) {
        int cnt = ht.get_count(id);
        if (cnt > 1) {
            // This ID is a duplicate — print it
            cout << "  " << id << " -> appears " << cnt << " times\n";
            ++total_duplicate;
        } else {
            // This ID appears only once — count it but don't print
            ++total_unique;
        }
    }

    // Summary statistics
    cout << "Total unique IDs:    " << total_unique    << "\n";
    cout << "Total duplicate IDs: " << total_duplicate << "\n";
}

// ─────────────────────────────────────────────────────────────
// File Reading
// ─────────────────────────────────────────────────────────────

/*
 * read_ids_from_file()
 * ---------------------
 * Reads integer IDs from a text file. Supports IDs separated by
 * spaces, tabs, or commas, across one or multiple lines.
 *
 * Parameters:
 *   filename - path to the input file
 *
 * Returns:
 *   Vector of integer IDs read from the file (empty on error)
 */
vector<int> read_ids_from_file(const string& filename) {
    vector<int> ids;
    ifstream fin(filename);

    if (!fin.is_open()) {
        cerr << "Error: could not open file \"" << filename << "\"\n";
        return ids; // return empty vector on failure
    }

    string line;
    while (getline(fin, line)) {
        // Replace commas with spaces so istringstream can parse uniformly
        replace(line.begin(), line.end(), ',', ' ');

        // Parse all integers from the (now space-separated) line
        istringstream ss(line);
        int val;
        while (ss >> val) ids.push_back(val);
    }

    return ids;
}

// ─────────────────────────────────────────────────────────────
// Main Entry Point
// ─────────────────────────────────────────────────────────────

/*
 * main()
 * ------
 * Entry point. Supports two input modes:
 *   1. File mode:   pass a filename as a command-line argument
 *                   e.g., ./algo2 ids.txt
 *   2. Manual mode: no arguments — user types IDs interactively
 *
 * After loading IDs, calls detect_duplicates() to find and
 * report all duplicate registration IDs.
 */
int main(int argc, char* argv[]) {
    vector<int> ids;

    if (argc >= 2) {
        // --- File Input Mode ---
        // A filename was provided as a command-line argument
        string filename = argv[1];
        cout << "Reading IDs from file: " << filename << "\n";
        ids = read_ids_from_file(filename);
        if (ids.empty()) {
            cerr << "No IDs loaded from file.\n";
            return 1; // exit with error code
        }
    } else {
        // --- Manual Input Mode ---
        // Prompt the user to enter IDs one at a time
        int n;
        cout << "Enter number of IDs: ";
        cin >> n;
        ids.resize(n);
        cout << "Enter each ID:\n";
        for (int i = 0; i < n; ++i) {
            cout << "  ID " << (i + 1) << ": ";
            cin >> ids[i];
        }
    }

    // Echo back the full list of IDs for confirmation
    cout << "\nInput IDs: ";
    for (int i = 0; i < (int)ids.size(); ++i) {
        if (i) cout << ", ";
        cout << ids[i];
    }
    cout << "\n";

    // Run duplicate detection and print results
    detect_duplicates(ids);

    return 0;
}
