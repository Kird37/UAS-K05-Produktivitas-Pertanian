#include "utils.h"
#include <cctype>
#include <cstdlib>
#include <cmath>

std::string trimStr(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace(static_cast<unsigned char>(s[start]))) ++start;
    size_t end = s.size();
    while (end > start && std::isspace(static_cast<unsigned char>(s[end - 1]))) --end;
    return s.substr(start, end - start);
}

std::string toLowerStr(const std::string& s) {
    std::string out = s;
    for (char c : s) out.push_back(static_cast<char>(std::tolower(static_cast<unsigned char>(c))));
    return out;
}

bool parseDoubleStrict(const std::string& s, double& out) {
    std::string t = trimStr(s);
    if (t.empty()) return false;
    char* end = nullptr;
    out = std::strtod(t.c_str(), &end);
    if (end == t.c_str() || *end != '\0') return false;
    if (!std::isfinite(out)) return false;
    return true;
}

bool parseIntStrict(const std::string& s, int& out) {
    std::string t = trimStr(s);
    if (t.empty()) return false;
    char* end = nullptr;
    long v = std::strtol(t.c_str(), &end, 10);
    if (end == t.c_str() || *end != '\0') return false;
    out = static_cast<int>(v);
    return true;
}

const char* statusCStr(RecordStatus s) {
    switch (s) {
        case RecordStatus::VALID: return "VALID";
        case RecordStatus::DATA_INCOMPLETE: return "DATA_INCOMPLETE";
        case RecordStatus::INVALID: return "INVALID";
    }
    return "UNKNOWN";
}
