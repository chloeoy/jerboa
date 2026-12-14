#include <iostream>
#include <fstream>
#include <cctype>
#include <vector>
#include <memory>
#include "lexer.h"
#include <array>

// just kidding about that last comment

// make a large array of characters that an identifier can be 


enum : uint8_t { // three bits
    IS_WHITESPACE = 1,
    IS_DIGIT = 2,
    IS_ID = 4
};
constexpr std::array<uint8_t, 256> create_table(){
    std::array<uint8_t, 256> _temp{};
    _temp[' '] = IS_WHITESPACE;
    _temp['\t'] = IS_WHITESPACE;
    _temp['\r'] = IS_WHITESPACE; // C++ reference?
    for (int c = 'a'; c <= 'z'; c++) {_temp[c] = IS_ID;}
    for (int c = 'A'; c <= 'Z'; c++) {_temp[c] = IS_ID;}
    for (int c = '0'; c <= '9'; c++) {_temp[c] = IS_DIGIT;}
    _temp['_'] = IS_ID;
    return _temp;
} // table of values we can quickly look up instead of running check function every character
constexpr std::array<uint8_t, 256> id_table = create_table();

// anonymous namespace makes these functions private to this file only. helps the compiler
namespace {

uint8_t get_char_type(const char *p) {
    return id_table[static_cast<unsigned char>(*p)];
}

}




void Lexer::lex_buf(LexerBuffer &buffer){
    // lets just say theres like 4 characters per token probably a good guess
    // plus 16 for small source code files
    buffer.tokens.reserve(buffer.source_code.size() / 4 + 16);
    lex(buffer.source_code);
    return buffer.tokens;
}

void lex(std::string &source){

}


