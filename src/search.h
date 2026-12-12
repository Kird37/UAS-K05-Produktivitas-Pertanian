#ifndef SEARCH_H
#define SEARCH_H

#include "linked_list.h"
#include <string>

Node* linearSearchById(LinkedList& list, const std::string& id);
Node* linearSearchByNama(LinkedList& list, const std::string& nama);

#endif
