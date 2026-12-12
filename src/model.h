#ifndef MODEL_H
#define MODEL_H

#include <string>

enum class RecordStatus {
    VALID,
    DATA_INCOMPLETE,
    INVALID
};

inline std::string statusToString(RecordStatus s) {
    switch (s) {
        case RecordStatus::VALID: return "VALID";
        case RecordStatus::DATA_INCOMPLETE: return "DATA_INCOMPLETE";
        case RecordStatus::INVALID: return "INVALID";
    }
    return "UNKNOWN";
}

struct Candidate {
    std::string id;
    std::string nama;
    std::string periode;
    double areaHa = 0.0;
    double hasilPanenKgPerHa = 0.0;
    double kualitas = 0.0;
    int frekuensiPanen = 0;
    double totalHasilKg = 0.0;
    double volumeAirM3 = 0.0;
    double pupukKg = 0.0;
    double jamOrang = 0.0;
    double efisiensiAir = 0.0;
    double efisiensiPupuk = 0.0;
    double efisiensiTenagaKerja = 0.0;
    RecordStatus status = RecordStatus::VALID;
    std::string statusReason;
    double skorM1 = 0.0;
    double skorM2 = 0.0;
    double skorAkhir = 0.0;
    bool skorTerhitung = false;
};

struct Node {
    Candidate data;
    Node* next;

    explicit Node(const Candidate& c) : data(c), next(nullptr) {}
};

#endif
