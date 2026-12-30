#pragma once

#include "token.h"


class Parser {
private:
    TokenStream token;
public:
    Parser(TokenStream token) : token (token) {} 
    
    void parse_block() {
        
    }

};
