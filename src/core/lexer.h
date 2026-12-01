#ifndef LEXER
#define LEXER

#include <string>
#include <vector>
#include <memory>


// ideas to save memory
// 1. store entire file in string. use string view to avoid storing characters or strings in tokens themselves
// 2. make sure each token is a set size, (works with 1).
// 3. 


// we only need 1 byte since we arent storing more than 255 tokens, therefore u_int8_t (unsigned integer with 8 bits type)
enum Lexical : u_int8_t{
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
struct Token {
    Lexical type;
    int line;
    int col;
    virtual ~Token() = default;
};
struct TokenSimple : Token{
    TokenSimple(Lexical _type, int _line, int _col){
        type = _type;
        line = _line;
        col = _col;
    }
};

struct TokenComplex : Token{
    std::string content;
    TokenComplex(Lexical _type, int _line, int _col, std::string _content){
        content = _content;
        type = _type;
        line = _line;
        col = _col;
    }
};

typedef std::vector<std::unique_ptr<Token>> TokenVector;

// just in case
typedef std::vector<std::string> LineVector;

namespace Lexer{
    TokenVector lex_file(std::ifstream &filestream);
    TokenVector lex_line(std::string &line, int &line_number);
}


#endif