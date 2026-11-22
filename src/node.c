#include <node.h>
#include <stdlib.h>

Header* init_header() {
    Location* loc = malloc(sizeof(Location));
    loc->column = token_view.token->loc->column;
    loc->line = token_view.token->loc->line;
    Header* header = malloc(sizeof(Header));
    header->loc = loc;
    return header;
}
