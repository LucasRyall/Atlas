#pragma once

#include "token.h"

class Node {
private:
    Location loc;
public:
    Node(Location loc) : loc(loc) {}
    Location get_location() {return loc;}
};
