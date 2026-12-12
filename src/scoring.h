#ifndef SCORING_H
#define SCORING_H

#include "linked_list.h"
#include <vector>

struct MinMax {
    double minVal = 0.0;
    double maxVal = 0.0;
    bool hasData = false;
};

struct MinMaxSet {
    MinMax hasil;
    MinMax kualitas;
    MinMax frekuensi;
    MinMax air;
    MinMax pupuk;
    MinMax tenaga;
};

double skorBenefit(double x, double minVal, double maxVal);
MinMaxSet collectMinMax(const LinkedList& list);
void calculateScores(LinkedList& list, const MinMaxSet& mm); // sets M1/M2/S for VALID
std::vector<Candidate> buildRanking(LinkedList& list); // calculates scores then returns sorted VALID
void showRanking(LinkedList& list); // call-stack demo: showRanking->buildRanking->calculateScores->skorBenefit

#endif
