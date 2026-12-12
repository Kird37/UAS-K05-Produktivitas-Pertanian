#ifndef CSV_LOADER_H
#define CSV_LOADER_H

#include "linked_list.h"
#include <string>

struct LoadResult {
    bool ok = false;
    int totalRows = 0;     // data rows read (excluding header)
    int loadedRows = 0;
    int errorRow = -1;     // 1-based line number in file
    std::string errorMessage;
};

LoadResult loadCsvToList(const std::string& path, LinkedList& list);

#endif
