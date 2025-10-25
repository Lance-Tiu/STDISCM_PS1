/** === STDISCM PS1 Threaded Prime Number Search (S18) ===
 * Variant 1 (A1B1)
 * A1 - Print immediately
 * B1 - Straight division of search range
 * - Tiu, Lance Wilem
 */

// ---- Libraries ---- //
#include <thread>
#include <iostream>
#include <cmath>
#include <fstream>
#include <string>
#include <vector>
#include <chrono>
#include <mutex>
#include <iomanip>
// ---- Libraries - END ---- //

using namespace std;

struct Config {
    int threads = 4;
    int maxn = 1000;
};

mutex printMutex;

/**
 * Loads config.txt file. Returns true if successful, otherwise false
 */
bool loadConfig(Config &cfg) {
    cout << "Opening config.txt" << endl;
    ifstream configFile("config.txt");
    if (!configFile.is_open()) {
        cerr << "Error: Could not find config.txt" << endl;
        return false;
    }

    cout << "Successfully opened config.txt" << endl;
    string line;
    while (getline(configFile, line)) {
        if (line.empty() || line[0] == '#') continue;

        size_t equalPos = line.find('=');
        if (equalPos == string::npos) continue;

        string key = line.substr(0, equalPos);
        string value = line.substr(equalPos + 1);

        // Trim spaces
        key.erase(0, key.find_first_not_of(" \t\r\n"));
        key.erase(key.find_last_not_of(" \t\r\n") + 1);
        value.erase(0, value.find_first_not_of(" \t\r\n"));
        value.erase(value.find_last_not_of(" \t\r\n") + 1);

        // Config
        if (key == "threads") cfg.threads = stoi(value);
        else if (key == "max") cfg.maxn = stoi(value);
    }

    cout << "Config loaded: threads = " << cfg.threads
         << ", max = " << cfg.maxn << endl;
    return true;
}

/**
 * Check if n is prime. Returns true if n is prime, otherwise false.
 */
bool isPrime(int n) {
    if (n <= 1) return false;
    int limit = sqrt(n);
    for (int i = 2; i <= limit; ++i)
        if (n % i == 0) return false;
    return true;
}

/**
 * Check for prime within a given range.
 * Prints thread ID, timestamp, and number if said number is prime.
 */
void findPrimesInRange(int threadIndex, int start, int end) {
    for (int n = start; n <= end; ++n) {
        if (isPrime(n)) {
            auto now = chrono::system_clock::to_time_t(chrono::system_clock::now());
            lock_guard<mutex> lock(printMutex);
            cout << "[Thread " << threadIndex + 1 << " | "
                 << put_time(localtime(&now), "%Y-%m-%d %H:%M:%S")
                 << "] Prime: " << n << endl;
        }
    }
}

// ---- Main ---- //
int main() {
    Config cfg;
    if (!loadConfig(cfg)) return 1;

    // Start timestamp
    auto startTime = chrono::system_clock::now();
    time_t start_time_t = chrono::system_clock::to_time_t(startTime);
    cout << "Run started at: " << ctime(&start_time_t) << endl;

    int totalNumbers = cfg.maxn;
    int numThreads = cfg.threads;
    int range = totalNumbers / numThreads;

    vector<thread> threads;

    // Create threads for different ranges
    for (int i = 0; i < numThreads; ++i) {
        int start = i * range + 1;
        int end = (i == numThreads - 1) ? totalNumbers : (i + 1) * range;
        threads.emplace_back(findPrimesInRange, i, start, end);
    }

    // Wait for all threads to finish
    for (auto &t : threads) t.join();

    // End timestamp
    auto endTime = chrono::system_clock::now();
    time_t end_time_t = chrono::system_clock::to_time_t(endTime);
    cout << "\nRun ended at: " << ctime(&end_time_t) << endl;

    // Runtime timestamp
    auto elapsed = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();
    cout << "Elapsed time: " << elapsed << " ms" << endl;

    return 0;
}