/** === STDISCM PS1 Threaded Prime Number Search (S18) ===
 * Variant 3 (A2B1)
 * A2 - Wait until all threads are done then print everything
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

        size_t eqPos = line.find('=');
        if (eqPos == string::npos) continue;

        string key = line.substr(0, eqPos);
        string value = line.substr(eqPos + 1);

        // Trim whitespace
        key.erase(0, key.find_first_not_of(" \t\r\n"));
        key.erase(key.find_last_not_of(" \t\r\n") + 1);
        value.erase(0, value.find_first_not_of(" \t\r\n"));
        value.erase(value.find_last_not_of(" \t\r\n") + 1);

        //Config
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
    if (n < 2) return false;
    int limit = sqrt(n);
    for (int i = 2; i <= limit; ++i)
        if (n % i == 0) return false;
    return true;
}

/**
 * Check for prime within a given range.
 * Prints thread ID, timestamp, and number if said number is prime.
 */
void findPrimesInRange(int start, int end, int threadId, vector<vector<int>> &results) {
    vector<int> primes;
    for (int i = start; i <= end; ++i) {
        if (isPrime(i)) {
            primes.push_back(i);
        }
    }
    results[threadId - 1] = primes;
}

// ---- Main ---- //
int main() {
    Config cfg;
    if (!loadConfig(cfg)) return 1;

    // Start timestamp
    auto startTime = chrono::system_clock::now();
    time_t start_time_t = chrono::system_clock::to_time_t(startTime);
    cout << "Run started at: " << ctime(&start_time_t) << endl;

    int numThreads = cfg.threads;
    int maxNumber = cfg.maxn;
    int range = maxNumber / numThreads;

    vector<vector<int>> results(numThreads);
    vector<thread> threads;

    // Create threads with divided ranges
    for (int i = 0; i < numThreads; ++i) {
        int start = i * range + 1;
        int end = (i == numThreads - 1) ? maxNumber : (i + 1) * range;
        threads.emplace_back(findPrimesInRange, start, end, i + 1, ref(results));
    }

    // Wait for all threads to finish
    for (auto &t : threads) t.join();

    //  Print after all threads are finished
    cout << "\nAll threads finished. Now printing results:\n" << endl;

    for (int i = 0; i < numThreads; ++i) {
        auto now = chrono::system_clock::to_time_t(chrono::system_clock::now());
        cout << "[Thread " << i + 1 << " | "
             << put_time(localtime(&now), "%Y-%m-%d %H:%M:%S")
             << "] Primes found (" << results[i].size() << "): ";
        for (int p : results[i]) cout << p << " ";
        cout << "\n";
    }

    // End timestamp
    auto endTime = chrono::system_clock::now();
    time_t end_time_t = chrono::system_clock::to_time_t(endTime);
    cout << "\nRun ended at: " << ctime(&end_time_t) << endl;

    // Runtime timestamp
    auto elapsed = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();
    cout << "Elapsed time: " << elapsed << " ms\n";

    return 0;
}