#include <iostream>
#include <vector>
#include <list>
#include <string>
#include <utility>
#include <iomanip>
#include <cstdlib>
#include <ctime>

using namespace std;

class HashTable {
private:
    vector<list<pair<string, int>>> table;
    int currentSize;
    int capacity;
    int collisionCount;

    // Hash function using polynomial rolling hash
    int hashFunction(const string& key) const {
        const int prime = 31;
        long long hash = 0;

        for (char ch : key) {
            hash = hash * prime + ch;
        }

        return static_cast<int>(hash % capacity);
    }

    // Resize the table and reinsert all old elements
    void rehash() {
        vector<list<pair<string, int>>> oldTable = table;

        capacity *= 2;
        table.clear();
        table.resize(capacity);

        currentSize = 0;
        collisionCount = 0;

        for (const auto& bucket : oldTable) {
            for (const auto& item : bucket) {
                insert(item.first, item.second);
            }
        }
    }

public:
    HashTable(int size = 11) {
        capacity = size;
        currentSize = 0;
        collisionCount = 0;
        table.resize(capacity);
    }

    void insert(const string& key, int value) {
        int index = hashFunction(key);

        // If key already exists, just update its value
        for (auto& item : table[index]) {
            if (item.first == key) {
                item.second = value;
                return;
            }
        }

        // If bucket is not empty, that means a collision happened
        if (!table[index].empty()) {
            collisionCount++;
        }

        table[index].push_back({key, value});
        currentSize++;

        // Rehash if load factor gets too high
        if (loadFactor() > 0.75) {
            rehash();
        }
    }

    bool remove(const string& key) {
        int index = hashFunction(key);

        for (auto it = table[index].begin(); it != table[index].end(); ++it) {
            if (it->first == key) {
                table[index].erase(it);
                currentSize--;
                return true;
            }
        }

        return false;
    }

    int search(const string& key) const {
        int index = hashFunction(key);

        for (const auto& item : table[index]) {
            if (item.first == key) {
                return item.second;
            }
        }

        return -1; // key not found
    }

    double loadFactor() const {
        return static_cast<double>(currentSize) / capacity;
    }

    int size() const {
        return currentSize;
    }

    bool isEmpty() const {
        return currentSize == 0;
    }

    int getCapacity() const {
        return capacity;
    }

    int getCollisionCount() const {
        return collisionCount;
    }

    int getMaxBucketSize() const {
        int maxSize = 0;

        for (const auto& bucket : table) {
            if ((int)bucket.size() > maxSize) {
                maxSize = bucket.size();
            }
        }

        return maxSize;
    }

    double getAverageBucketLength() const {
        int nonEmptyBuckets = 0;
        int totalItems = 0;

        for (const auto& bucket : table) {
            if (!bucket.empty()) {
                nonEmptyBuckets++;
                totalItems += bucket.size();
            }
        }

        if (nonEmptyBuckets == 0) {
            return 0.0;
        }

        return static_cast<double>(totalItems) / nonEmptyBuckets;
    }

    void printTable() const {
        for (int i = 0; i < capacity; i++) {
            cout << "[" << i << "] -> ";
            for (const auto& item : table[i]) {
                cout << "(" << item.first << ", " << item.second << ") -> ";
            }
            cout << "nullptr" << endl;
        }
    }
};

// Generate a random lowercase string
string makeRandomString(int length) {
    string result;

    for (int i = 0; i < length; i++) {
        result += 'a' + rand() % 26;
    }

    return result;
}

// Run one experiment and print the results
void runExperiment(const string& testName, const vector<string>& keys) {
    HashTable ht;

    for (int i = 0; i < (int)keys.size(); i++) {
        ht.insert(keys[i], i + 1);
    }

    cout << "\n===== " << testName << " =====" << endl;
    cout << "Capacity: " << ht.getCapacity() << endl;
    cout << "Number of Elements: " << ht.size() << endl;
    cout << "Load Factor: " << fixed << setprecision(2) << ht.loadFactor() << endl;
    cout << "Total Collisions: " << ht.getCollisionCount() << endl;
    cout << "Maximum Bucket Size: " << ht.getMaxBucketSize() << endl;
    cout << "Average Bucket Length: " << fixed << setprecision(2)
         << ht.getAverageBucketLength() << endl;
}

int main() {
    srand(time(0));

    HashTable ht;

    vector<string> words = {
        "apple", "banana", "cherry", "date", "elderberry", "fig", "grape", "honeydew",
        "kiwi", "lemon", "mango", "nectarine", "orange", "papaya", "quince", "raspberry",
        "strawberry", "tangerine", "ugli", "vanilla", "watermelon", "xigua", "yam", "zucchini",
        "ant", "bear", "cat", "dog", "elephant", "fox", "goat", "horse", "iguana", "jaguar",
        "kangaroo", "lion", "monkey", "newt", "owl", "panda", "quail", "rabbit", "snake",
        "tiger", "urchin", "vulture", "wolf", "yak", "zebra",
        "red", "blue", "green", "yellow", "purple", "black", "white", "orange_color",
        "silver", "gold", "bronze", "cyan", "magenta", "pink", "gray", "brown",
        "table", "chair", "desk", "lamp", "sofa", "shelf", "window", "door",
        "floor", "ceiling", "pillow", "blanket", "mirror", "clock", "fan", "curtain",
        "student", "teacher", "school", "college", "university", "book", "notebook", "pen",
        "pencil", "eraser", "marker", "paper", "folder", "backpack", "lesson", "exam",
        "computer", "keyboard", "mouse", "monitor"
    };

    for (int i = 0; i < (int)words.size(); i++) {
        ht.insert(words[i], i + 1);
    }

    cout << "===== BASIC TESTING =====" << endl;
    cout << "Table Capacity: " << ht.getCapacity() << endl;
    cout << "Number of Elements: " << ht.size() << endl;
    cout << "Load Factor: " << fixed << setprecision(2) << ht.loadFactor() << endl;
    cout << "Total Collisions: " << ht.getCollisionCount() << endl;

    cout << "\nSearch for existing key 'apple': " << ht.search("apple") << endl;
    cout << "Search for existing key 'computer': " << ht.search("computer") << endl;
    cout << "Search for non-existing key 'ghost': " << ht.search("ghost") << endl;

    cout << "\nRemoving 'apple': " << (ht.remove("apple") ? "Success" : "Failed") << endl;
    cout << "Removing 'zebra': " << (ht.remove("zebra") ? "Success" : "Failed") << endl;
    cout << "Removing 'ghost': " << (ht.remove("ghost") ? "Success" : "Failed") << endl;

    cout << "\nSearch for 'apple' after removal: " << ht.search("apple") << endl;
    cout << "Current size after removals: " << ht.size() << endl;

    vector<string> randomKeys;
    vector<string> sequentialKeys;
    vector<string> samePrefixKeys;

    for (int i = 1; i <= 100; i++) {
        randomKeys.push_back(makeRandomString(6));
        sequentialKeys.push_back("student" + to_string(i));

        string number = to_string(i);
        while (number.length() < 4) {
            number = "0" + number;
        }
        samePrefixKeys.push_back("data_" + number);
    }

    runExperiment("Random Strings", randomKeys);
    runExperiment("Sequential Keys", sequentialKeys);
    runExperiment("Same Prefix Keys", samePrefixKeys);

    return 0;
}
