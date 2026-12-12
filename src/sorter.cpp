#include "sorter.h"
#include <cstddef>

bool isBetter(const Candidate& a, const Candidate& b) {
    // tie-break: skor akhir desc, M1 desc, ID asc (sesuai spesifikasi tahap 05)
    if (a.skorAkhir != b.skorAkhir) return a.skorAkhir > b.skorAkhir;
    if (a.skorM1 != b.skorM1) return a.skorM1 > b.skorM1;
    return a.id < b.id;
}

void selectionSortByScoreDesc(std::vector<Candidate>& arr) {
    // Manual Selection Sort (no std::sort). Swaps whole Candidate records.
    for (size_t i = 0; i + 1 < arr.size(); ++i) {
        size_t bestIdx = i;
        for (size_t j = i + 1; j < arr.size(); ++j) {
            if (isBetter(arr[j], arr[bestIdx])) {
                bestIdx = j;
            }
        }
        if (bestIdx != i) {
            Candidate temp = arr[i];
            arr[i] = arr[bestIdx];
            arr[bestIdx] = temp;
        }
    }
}
