#include "lexer.h"
#include <fstream>
#include <iostream>
#include <optional>
#include <string>
#include <ctre.hpp>


Token TokenStream::get_token() {
    Token tok {};
    while (curr_line.length() == loc.col) {
        std::getline(*file, curr_line);
        loc.row++;
        loc.col = 0;
        if ((*file).eof()) {
            return {EOF_TOK, loc, std::nullopt};
        }
    }
    ctre::regex_results<const char *> res;
    res = ctre::starts_with<"^[\t\n\v\f\r ]*">(&curr_line[loc.col]);
    loc.col += res.to_string().length();
    switch (curr_line[loc.col]) {
        //case '\t': case '\n': case '\v': case '\f': case '\r': case ' ':
            //whitespace, we do not care
          //  res = ctre::starts_with<"^[\t\n\v\f\r ]*">(&curr_line[loc.col]);
            //loc.col += res.to_string().length();
            //break;

        case ':':
            tok = {COLON, loc, std::nullopt};
            loc.col++;
            break;
            
        case 'a' ... 'z': case 'A' ... 'Z':
            res = ctre::starts_with<"[a-zA-Z_][a-zA-Z0-9_]*">(&curr_line[loc.col]);
            tok = {IDENTIFIER, loc, res.to_string()};
            loc.col += res.size();
            break;

        case '0' ... '9':
            res = ctre::starts_with<"^[0-9]+\\.[0-9]+|^[0-9]+">(&curr_line[loc.col]);
            tok = {NUMBER, loc, res.to_string()};
            loc.col += res.size();
            break;
    }
    return tok;
}

TokenStream::TokenStream(char* path) {
        file = new std::ifstream(path);
        loc = {-1, 0};
    }

/**
 * looks ahead to the next token without consuming current one
 */
Token TokenStream::peek() {
    if (next_tok) {
        return next_tok.value();
    } 
    next_tok = get_token();
    return next_tok.value();
}

/**
 * moves onto the next token
 */
Token TokenStream::next() {
    if (next_tok) {
        curr_tok = next_tok;
        next_tok = std::nullopt;
        return curr_tok.value();
    }
    curr_tok = get_token();
    return curr_tok.value();
}

/**
 * gets the current token 
 */
Token TokenStream::current() {
    return curr_tok.value();
}
