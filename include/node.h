#ifndef NODE
#define NODE

#include "token.h"
#include "util/dynamic_array.h"


// header for each node
// TODO if this is only location, we can probably get rid of it
typedef struct Header {
    Location* loc;
} Header;

typedef union Node {
    struct BlockNode {
        Header* header;
        DynamicArray* declarations;
    } BlockNode;

    struct IdentiferNode {
        Header* header;
        char* name;
        //Type type;
    } IdentiferNode;

    struct StatementNode {
        Header* header;

    } StatementNode;

    struct FunctionNode {
        Header* header;
        //Identifer_Nodes, maybe?
        DynamicArray* arguments;

    } FunctionNode;

    // if we cannot parse a node for whatever reason we transform it into this
    struct ErrorNode {
        Header* header;
    } ErrorNode;

} Node;

Header* init_header();


#endif
