#pragma once

#include <string>
#include <vector>
#include <memory>


// ideas to save memory
// 1. store entire file in string. use string view to avoid storing characters or strings in tokens themselves
// 2. make sure each token is a set size, (works with 1).
// 3. 


// we only need 1 byte since we arent storing more than 255 tokens, therefore u_int8_t (unsigned integer with 8 bits type)
// dont use old linux nonsense
enum Lexical : uint8_t{
    TOKENERROR,
    IDENTIFIER,
    DIGITS,
    STATEMENTEND,
    OPENPARENTHESIS,
    CLOSEDPARENTHESIS,
    OPENBRACKET,
    CLOSEDBRACKET,
    OPENCURLY,
    CLOSEDCURLY,
    PLUS, PLUSPLUS,
    MINUS, MINUSMINUS,
    STAR, STARSTAR,
    SLASH, SLASHSLASH,
    PERCENT,
    DOT,
    GT, LT,
    EQ,
    NTEQ, EQEQ, GTEQ, LTEQ,
    AMPERSAND, DOUBLEAMPERSAND,
    BAR, DOUBLEBAR,
    EXCLAMATION,
    HASHTAG, DOUBLEHASH
};
// 4-4-1-1 (10+2:4)
struct Token {
    uint32_t offset; // store offset from the first character in the source code (also the column)
    uint32_t line; // the line number its found on
    uint8_t length; // how many bytes to expect from the offset. 255 characters max
    uint8_t type; // uint8_t lexical

    Lexical get_type() {return static_cast<Lexical>(type);}
};
typedef std::vector<Token> TokenVector;

// 24-32 (56:8)
struct LexerBuffer{
    TokenVector tokens;
    std::string source_code;
};


namespace Lexer{
    TokenVector lex_buf(LexerBuffer buffer);
    uint32_t column_of(Token &t);
    std::string_view content_of(Token &t);
}