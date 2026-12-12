#ifndef UTILS_H
#define UTILS_H

#include "model.h"
#include <string>

std::string trimStr(const std::string& s);
std::string toLowerStr(const std::string& s);
bool parseDoubleStrict(const std::string& s, double& out);
bool parseIntStrict(const std::string& s, int& out);
const char* statusCStr(RecordStatus s);

#endif
