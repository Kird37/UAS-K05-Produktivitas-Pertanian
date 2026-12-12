#ifndef MENU_H
#define MENU_H

#include "linked_list.h"
#include "stack.h"
#include <string>

struct AppContext {
    LinkedList list;
    UndoStack undo;
    bool hasData = false;
    std::string dataPath = "data/dataset_synthetic.csv";
};

void mainMenu(AppContext& ctx);

#endif
