#ifndef CSV_WRITER_H
#define CSV_WRITER_H

#include "linked_list.h"
#include <string>

struct SaveResult {
    bool ok = false;
    int writtenRows = 0;
    std::string errorMessage;
};

std::string escapeCsvField(const std::string& s);
SaveResult saveListToCsv(const std::string& path, const LinkedList& list);

#endif
