#pragma once

#include <fstream>
#include <optional>
#include <string>

enum Tokens {
    IDENTIFIER,
    NUMBER,
    COLON,
    WHITESPACE,
    EOF_TOK,
};

using Location = struct Location {
    int row;
    int col;
};

using Token = struct Token {
    Tokens tok;
    Location loc;
    std::optional<std::string> value;
};

class TokenStream {
private:
    std::ifstream* file;
    std::optional<Token> curr_tok;
    std::optional<Token> next_tok;
    Location loc;
    std::string curr_line {};

    Token get_token();
public:
    TokenStream(char* path);
    Token peek(); 
    Token next();
    Token current();
};
