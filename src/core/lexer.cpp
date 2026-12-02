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

uint8_t get_char_type(const char *p) {return id_table[static_cast<unsigned char>(*p)];}

}




TokenVector Lexer::lex_buf(LexerBuffer &buffer){
    // lets just say theres like 4 characters per token probably a good guess
    // plus 16 for small source code files
    buffer.tokens.reserve(buffer.source_code.size() / 4 + 16);
    lex(buffer.source_code);
    return buffer.tokens;
}

TokenVector lex(std::string &line){
    std::string selection;
    TokenVector objects;

    // size_t = unsigned int + automatic architecture pointer size
    std::size_t cursor = 0;
    while (cursor<line.length()){
        char current_character = line[cursor];
        // letter = line[cursor]

        // we have to return a Token value with the correct type.
        // large switch statement.
        // if the current character is that, cursor++ and append new token to objects
        // for double tokens, look ahead and check if its the second char, then add accordingly.
        // for characters keep adding to selection until it's not a letter
        if (current_character=='~') {return objects;}
        if (current_character==' ') {cursor++; continue;}

        while (is_a_digit(current_character)){
            selection.push_back(current_character);
            cursor++;
            current_character = line[cursor];
        }
        if (!(selection.empty())) {
            objects.push_back(std::make_unique<TokenComplex>(TokenComplex(DIGITS, line_number, cursor, selection)));
            selection.clear();
            continue;
        }

        while (is_valid_identifier_letter(current_character)){
            selection.push_back(current_character);
            cursor++;
            current_character = line[cursor];
        }
        if (!(selection.empty())) {
            objects.push_back(std::make_unique<TokenComplex>(TokenComplex(IDENTIFIER, line_number, cursor, selection)));
            selection.clear();
            continue;
        }

        // REMEMBER! When making a unique ptr, DO NOT PASS IN THE BASE CLASS!
        // will result in seg fault if you try to read memory that doesnt exist!

        switch (current_character){
            case '{': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(OPENCURLY, line_number, cursor))); continue;
            case '}': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(CLOSEDCURLY, line_number, cursor))); continue;
            case '(': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(OPENPARENTHESIS, line_number, cursor))); continue;
            case ')': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(CLOSEDPARENTHESIS, line_number, cursor))); continue;
            case '[': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(OPENBRACKET, line_number, cursor))); continue;
            case ']': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(CLOSEDBRACKET, line_number, cursor))); continue;
            case '%': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(PERCENT, line_number, cursor))); continue;
            case '.': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(DOT, line_number, cursor))); continue;
            case ';': cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(STATEMENTEND, line_number, cursor))); continue;
        }
        char next_character = (cursor+1<line.length()) ? line[cursor+1] : '\0';
        switch (current_character){
            case '+': cursor++; if (next_character=='+') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(PLUSPLUS, line_number, cursor)));}        else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(PLUS, line_number, cursor)));} continue;
            case '-': cursor++; if (next_character=='-') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(MINUSMINUS, line_number, cursor)));}      else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(MINUS, line_number, cursor)));} continue;
            case '*': cursor++; if (next_character=='*') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(STARSTAR, line_number, cursor)));}        else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(STAR, line_number, cursor)));} continue;
            case '/': cursor++; if (next_character=='/') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(SLASHSLASH, line_number, cursor)));}      else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(SLASH, line_number, cursor)));} continue;
            case '#': cursor++; if (next_character=='#') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(DOUBLEHASH, line_number, cursor)));}      else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(HASHTAG, line_number, cursor)));} continue;
            case '=': cursor++; if (next_character=='=') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(EQEQ, line_number, cursor)));}            else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(EQ, line_number, cursor)));} continue;
            case '&': cursor++; if (next_character=='&') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(DOUBLEAMPERSAND, line_number, cursor)));} else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(AMPERSAND, line_number, cursor)));} continue;
            case '|': cursor++; if (next_character=='|') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(DOUBLEBAR, line_number, cursor)));}       else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(BAR, line_number, cursor)));} continue;
            case '>': cursor++; if (next_character=='=') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(GTEQ, line_number, cursor)));}            else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(GT, line_number, cursor)));} continue;
            case '<': cursor++; if (next_character=='=') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(LTEQ, line_number, cursor)));}            else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(LT, line_number, cursor)));} continue;
            case '!': cursor++; if (next_character=='=') {cursor++; objects.push_back(std::make_unique<TokenSimple>(TokenSimple(NTEQ, line_number, cursor)));}            else {objects.push_back(std::make_unique<TokenSimple>(TokenSimple(EXCLAMATION, line_number, cursor)));} continue;
        }
        // only arrive here if none of the switches or id/num loop continue.
        cursor++; 
        objects.push_back(std::make_unique<TokenComplex>(TokenComplex(TOKENERROR, line_number, cursor, "Unknown symbol while lexing.")));

    }
    if (objects.at(objects.size()-1)->type!=STATEMENTEND){
        objects.push_back(std::make_unique<TokenSimple>(TokenSimple(STATEMENTEND, line_number, cursor)));
    }
    for (const std::unique_ptr<Token>& object : objects){
        Token* p_object = object.get();

        if ( (p_object->type == IDENTIFIER) || (p_object->type == DIGITS) ) {
            auto* complex = static_cast<TokenComplex*>(p_object);
            std::cout << '(' << complex->content << ')' << ' ';
        } else if (p_object->type == TOKENERROR) {
            auto* complex = static_cast<TokenComplex*>(p_object);
            std::cout << "(E: " << complex->content << ')' << ' ';
        } else {
            auto* simple = static_cast<TokenSimple*>(p_object);
            std::cout << '(' << 'T' << static_cast<int>(simple->type) << ')' << ' ';
        }
    }
    std::cout << '\n';
    return objects;
}


