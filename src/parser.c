#include "error.h"
#include "node.h"
#include "symbol.h"
#include "token.h"
#include <stdlib.h>

Scope* cur_scope;

void parse_identifier(void) {
    //TODO do some research to see if we need to do anything else
    //cause present me cannot remember
    add_identifer(cur_scope, token_view.token);
    token_view.next_token();
}   

/**
 * <Statement> ::= <Identifier>? <Expression> ("," <Expression>)* | "if" <Expression> "then" <Statement> "else" <Statement>
 */
void parse_statement(void) {
    if (token_view.is_match(IF)) {
        //TODO
        //
    } else if (token_view.is_match(IDENTIFIER)) {
        parse_identifier();
    }

}

/**
 * <Function> ::= <Identifier> (<Identifier> ("," <Identifier>)*)* ":" (<Statement> | <PatternMatch>+)
 */
void parse_function(void) {
    // function name
    if (token_view.is_match(IDENTIFIER)) {
        parse_identifier();
    } else {
        syntax_error(IDENTIFIER);
    }

    // arg names
    if (token_view.is_match(IDENTIFIER)) {
        parse_identifier();
        
        while (token_view.is_match(COMMA)) {
            parse_identifier();
        }
    } else {
        syntax_error(IDENTIFIER);
    }

    if (token_view.is_match(COLON)) {
        token_view.next_token();
        //TODO other options
        parse_statement();

    } else {
        syntax_error(COLON);
    }
}

/**
 * <Declaration> ::= "include" "string" | "const" <Identifier> "=" <Expression> | "fn" <Function>
 */
Node* parse_declaration(void) {
    if (token_view.is_match(FUNCTION)) {
        token_view.next_token();
        parse_function();
    } else {
        syntax_error(FUNCTION);
    }
}

Node* parse_block(void) {
    Node* block = malloc(sizeof(Node));
    block->BlockNode.header = init_header();
    block->BlockNode.declarations = init_darr(1);
    while (token_view.has_next()) {
        add_darr(block->BlockNode.declarations, parse_declaration());
    }

    return block;
}


Node* parser(void) {
    // do anything else
    //TODO setup symbol table
    cur_scope = init_scope(NULL, 0);  
    return parse_block();
}


