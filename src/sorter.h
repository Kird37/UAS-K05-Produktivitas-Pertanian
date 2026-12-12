#ifndef SORTER_H
#define SORTER_H

#include "model.h"
#include <vector>

bool isBetter(const Candidate& a, const Candidate& b);
void selectionSortByScoreDesc(std::vector<Candidate>& arr);

#endif
