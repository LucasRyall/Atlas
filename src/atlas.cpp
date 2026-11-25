
#include <cstdlib>
#include <iostream>
#include "lexer.h"

int main(int argc, char** argv) {
    if (argc < 2) {
       exit(1);
    }
        
    TokenStream token_stream {argv[1]};
    while (token_stream.next().tok != EOF_TOK) {
        std::cout << "Token: ";
        std::cout << token_stream.current().tok;
        std::cout << '\n';
        std::cout << "Location: ";
        std::cout << '{';
        std::cout << token_stream.current().loc.row;
        std::cout << ',';
        std::cout << token_stream.current().loc.col;
        std::cout << '}';
        std::cout << '\n';
        if (token_stream.current().tok == NUMBER || token_stream.current().tok == IDENTIFIER) {
            std::cout << "Value: ";
            std::cout << token_stream.current().value.value_or("");
            std::cout << '\n';
        }
    }
    return 0;
}
