#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <random>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <unordered_map>
#include <ctime>

using namespace std;
using namespace chrono;

// =================== ARRAY GENERATORS ===================
vector<int> generateRandomArray(int length, int minVal, int maxVal) {
    vector<int> array(length);
    static random_device rd;
    static mt19937 generator((uint32_t)rd() ^ (uint32_t)high_resolution_clock::now().time_since_epoch().count());
    uniform_int_distribution<int> dist(minVal, maxVal);
    for (int i = 0; i < length; ++i) array[i] = dist(generator);
    return array;
}

vector<int> generateAscendingArray(int length) {
    vector<int> array(length);
    for (int i = 0; i < length; ++i) array[i] = i;
    return array;
}

vector<int> generateDescendingArray(int length) {
    vector<int> array(length);
    for (int i = 0; i < length; ++i) array[i] = length - 1 - i;
    return array;
}

bool isSorted(const vector<int>& array) {
    return is_sorted(array.begin(), array.end());
}

// =================== BUCKET SORT ===================
vector<int> bucketSort(const vector<int>& array) {
    if (array.empty()) return {};
    int n = (int)array.size();
    int minVal = *min_element(array.begin(), array.end());
    int maxVal = *max_element(array.begin(), array.end());
    if (minVal == maxVal) return array;

    int bucketCount = max(1, (int)sqrt(n));
    vector<vector<int>> buckets(bucketCount);
    double range = double(maxVal - minVal + 1);

    for (int num : array) {
        int index = int(((num - minVal) / range) * bucketCount);
        if (index >= bucketCount) index = bucketCount - 1;
        buckets[index].push_back(num);
    }

    vector<int> sortedArray; sortedArray.reserve(n);
    for (auto &b : buckets) {
        if (b.size() <= 32) {
            for (size_t i = 1; i < b.size(); ++i) {
                int key = b[i];
                int j = int(i) - 1;
                while (j >= 0 && b[j] > key) { b[j+1] = b[j]; --j; }
                b[j+1] = key;
            }
        } else {
            sort(b.begin(), b.end());
        }
        sortedArray.insert(sortedArray.end(), b.begin(), b.end());
    }
    return sortedArray;
}

// =================== PIGEONHOLE SORT ===================
vector<int> pigeonholeSort(const vector<int>& array) {
    if (array.empty()) return {};
    int minVal = *min_element(array.begin(), array.end());
    int maxVal = *max_element(array.begin(), array.end());
    int range = maxVal - minVal + 1;

    if (range > (int)array.size() * 50) {
        unordered_map<int, vector<int>> bucketsMap;
        for (int num : array) bucketsMap[num].push_back(num);
        vector<int> keys;
        for (auto &p : bucketsMap) keys.push_back(p.first);
        sort(keys.begin(), keys.end());
        vector<int> result; result.reserve(array.size());
        for (int k : keys) result.insert(result.end(), bucketsMap[k].begin(), bucketsMap[k].end());
        return result;
    }

    vector<vector<int>> holes(range);
    for (int num : array) holes[num - minVal].push_back(num);

    vector<int> sortedArray; sortedArray.reserve(array.size());
    for (auto &hole : holes) sortedArray.insert(sortedArray.end(), hole.begin(), hole.end());
    return sortedArray;
}

// =================== COUNTING SORT ===================
vector<int> countingSortStable(const vector<int>& array) {
    if (array.empty()) return {};
    int minVal = *min_element(array.begin(), array.end());
    int maxVal = *max_element(array.begin(), array.end());
    int range = maxVal - minVal + 1;

    vector<int> count(range, 0);
    for (int num : array) ++count[num - minVal];
    for (int i = 1; i < range; ++i) count[i] += count[i - 1];

    vector<int> sortedArray(array.size());
    for (int i = int(array.size()) - 1; i >= 0; --i) {
        int idx = array[i] - minVal;
        count[idx]--;
        sortedArray[count[idx]] = array[i];
    }
    return sortedArray;
}

// =================== RADIX SORT ===================
void countingDigitSort(vector<int>& array, int exp) {
    int n = int(array.size());
    vector<int> output(n);
    vector<int> count(10, 0);

    for (int num : array) count[(abs(num)/exp)%10]++;
    for (int i = 1; i < 10; ++i) count[i] += count[i-1];
    for (int i = n-1; i >= 0; --i) {
        int digit = (abs(array[i])/exp) % 10;
        count[digit]--;
        output[count[digit]] = array[i];
    }
    array.swap(output);
}

vector<int> radixSort(const vector<int>& array) {
    if (array.empty()) return {};

    vector<int> positives, negatives;
    for (int num : array) (num >= 0 ? positives : negatives).push_back(abs(num));

    if (!positives.empty()) {
        int maxVal = *max_element(positives.begin(), positives.end());
        for (int exp = 1; maxVal/exp > 0; exp*=10) countingDigitSort(positives, exp);
    }

    if (!negatives.empty()) {
        int maxVal = *max_element(negatives.begin(), negatives.end());
        for (int exp = 1; maxVal/exp > 0; exp*=10) countingDigitSort(negatives, exp);
        reverse(negatives.begin(), negatives.end());
        for (int &num : negatives) num = -num;
    }

    vector<int> sortedArray;
    sortedArray.reserve(array.size());
    sortedArray.insert(sortedArray.end(), negatives.begin(), negatives.end());
    sortedArray.insert(sortedArray.end(), positives.begin(), positives.end());
    return sortedArray;
}

// =================== DEMONSTRATION ===================
void displayDemo() {
    cout << "\n***** SORTING DEMONSTRATION *****\n";
    vector<int> sample = {170, 45, 75, 90, 802, 24, 2, 66};

    cout << "Original array: ";
    for (int num : sample) cout << num << " ";
    cout << "\n\n";

    vector<pair<string, vector<int>>> demoCases = {
        {"Bucket Sort", bucketSort(sample)},
        {"Pigeonhole Sort", pigeonholeSort(sample)},
        {"Counting Sort (Stable)", countingSortStable(sample)},
        {"Radix Sort", radixSort(sample)}
    };

    for (auto &p : demoCases) {
        cout << "--- " << p.first << " Result ---\n";
        for (int num : p.second) cout << num << " ";
        cout << "\n\n";
    }
}

// =================== PERFORMANCE HARNESS ===================
struct PerformanceResult {
    string algorithm;
    string arrayType;
    int size;
    long long timeMs;
    bool sortedCorrectly;
};

void runPerformanceTests(ofstream &csvFile) {
    vector<int> sizes = {1000, 5000, 10000, 50000, 100000};
    vector<PerformanceResult> results;

    csvFile << "Algorithm|ArrayType|Size|TimeMs|SortedCorrect\n";

    for (int size : sizes) {
        vector<pair<string, vector<int>>> testArrays = {
            {"Random(0-1000)", generateRandomArray(size, 0, 1000)},
            {"Random(0-10000)", generateRandomArray(size, 0, 10000)},
            {"Sorted", generateAscendingArray(size)},
            {"Reverse", generateDescendingArray(size)}
        };

        for (auto &arrPair : testArrays) {
            const string &arrayType = arrPair.first;
            const vector<int> &data = arrPair.second;

            vector<pair<string, vector<int>>> sortingAlgorithms = {
                {"Counting Sort (Stable)", countingSortStable(data)},
                {"Radix Sort", radixSort(data)},
                {"Bucket Sort", bucketSort(data)},
                {"Pigeonhole Sort", pigeonholeSort(data)}
            };

            for (auto &algPair : sortingAlgorithms) {
                auto start = high_resolution_clock::now();
                vector<int> sortedArray = algPair.second;
                auto end = high_resolution_clock::now();

                long long duration = duration_cast<milliseconds>(end - start).count();
                bool ok = isSorted(sortedArray);
                results.push_back({algPair.first, arrayType, size, duration, ok});
                csvFile << algPair.first << "|" << arrayType << "|" << size << "|" << duration << "|" << (ok ? "Yes" : "No") << "\n";
            }
        }
    }

    cout << "\n***** PERFORMANCE SUMMARY (size=10000) *****\n";
    cout << "| Algorithm                | Array Type          | Size     | Time(ms) | Correct |\n";
    cout << string(70, '-') << "\n";
    for (const auto &r : results) {
        if (r.size == 10000) {
            cout << "| " << left << setw(24) << r.algorithm
                 << "| " << setw(19) << r.arrayType
                 << "| " << setw(9) << r.size
                 << "| " << setw(9) << r.timeMs
                 << "| " << (r.sortedCorrectly ? "Yes" : "No") << " |\n";
        }
    }
    cout << "*********************************************\n";
}

// =================== MAIN ===================
int main() {
    cout << "==============================================\n";
    cout << "       SORTING ALGORITHMS SUITE\n";
    cout << "==============================================\n";

    displayDemo();

    ofstream csvFile("sorting_results_refactored.csv");
    if (!csvFile) {
        cerr << "Failed to create CSV file.\n";
        return 1;
    }

    runPerformanceTests(csvFile);
    csvFile.close();

    cout << "\nResults saved to sorting_results_refactored.csv\n";
    return 0;
}
