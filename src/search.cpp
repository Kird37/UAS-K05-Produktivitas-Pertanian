#include "search.h"

static std::string toLowerStr(const std::string& s) {
    std::string out = s;
    for (char& c : out) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return out;
}

Node* linearSearchById(LinkedList& list, const std::string& id) {
    // Manual linear search (no std::find)
    Node* cur = list.head();
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

Node* linearSearchByNama(LinkedList& list, const std::string& nama) {
    // Manual linear search by domain attribute (nama), case-insensitive exact match
    std::string key = toLowerStr(nama);
    Node* cur = list.head();
    while (cur != nullptr) {
        if (toLowerStr(cur->data.nama) == key) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}
