/** === STDISCM PS1 Threaded Prime Number Search (S18) ===
 * Variant 4 (A2B2)
 * A2 - Wait until all threads are done then print everything
 * B2 - The search is linear but the threads are for divisibility testing of individual numbers.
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
 * Check if n is divisible with any number in a given range.
 */
void checkDivisibility(int n, int start, int end, bool &notPrime, mutex &m) {
    for (int i = start; i <= end && !notPrime; ++i) {
        if (n % i == 0) {
            lock_guard<mutex> lock(m);
            notPrime = true;
            return;
        }
    }
}

/**
 * Check for prime using multiple threads.
 * Prints thread ID, timestamp, and number if said number is prime.
 * Returns true if n is prime, otherwise false.
 */
bool isPrimeThreaded(int n, int numThreads) {

    //Base case
    if (n < 2) return false;
    if (n == 2 || n == 3) return true;

    int limit = sqrt(n);
    int range = limit / numThreads;
    bool notPrime = false;
    mutex m;

    // Divide threads
    vector<thread> threads;
    for (int i = 0; i < numThreads; ++i) {
        int start = i * range + 2;
        int end = (i == numThreads - 1) ? limit : (i + 1) * range + 1;
        threads.emplace_back(checkDivisibility, n, start, end, ref(notPrime), ref(m));
    }

    // Wait for all threads to finish
    for (auto &t : threads) t.join();
    return !notPrime;
}

// ---- Main ---- //
int main() {
    Config cfg;
    if (!loadConfig(cfg)) return 1;

    // Start timestamp
    auto startTime = chrono::system_clock::now();
    time_t start_time_t = chrono::system_clock::to_time_t(startTime);
    cout << "Run started at: " << ctime(&start_time_t) << endl;

    // Get and store all prime numbers
    vector<int> primes;
    for (int i = 2; i <= cfg.maxn; ++i) {
        if (isPrimeThreaded(i, cfg.threads))
            primes.push_back(i);
    }

    //  Print after all threads are finished
    auto now = chrono::system_clock::to_time_t(chrono::system_clock::now());
    cout << "[Main | " << put_time(localtime(&now), "%Y-%m-%d %H:%M:%S")
         << "] All threads finished. Now printing all primes:\n" << endl;

    for (int p : primes)
        cout << p << " ";
    cout << "\nTotal primes found: " << primes.size() << endl;

    // End timestamp
    auto endTime = chrono::system_clock::now();
    time_t end_time_t = chrono::system_clock::to_time_t(endTime);
    cout << "\nRun ended at: " << ctime(&end_time_t) << endl;

    // Runtime timestamp
    auto elapsed = chrono::duration_cast<chrono::milliseconds>(endTime - startTime).count();
    cout << "Elapsed time: " << elapsed << " ms" << endl;

    return 0;
}