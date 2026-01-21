#include "Lexer.h"

#include <print>

Lexer::Lexer(std::string &content) : content(content) {
    this->start = 0;
    this->currentPos = 0;
    this->terms = {};
}

void Lexer::scanNumber() {
    while (isNumber(peek())) currentPos++;
    if (peek() == '.') {
        currentPos++;
        while (isNumber(peek())) currentPos++;
    }

    this->terms.emplace_back(content.substr(start, currentPos - start));
}

void Lexer::scanWord() {
    while (isAlphabet(peek()) || isNumber(peek()) || peek() == '_' ||
           peek() == '\'')
        currentPos++;

    this->terms.emplace_back(content.substr(start, currentPos - start));
}

bool Lexer::isAtEOF() {
    if (this->content[currentPos] == '\0') return true;
    return false;
}

char Lexer::peek() {
    if (this->isAtEOF()) return '\0';
    return this->content[currentPos];
}

bool Lexer::isNumber(const char &c) {
    if (c >= '0' && c <= '9') return true;
    return false;
}

bool Lexer::isAlphabet(const char &c) {
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z')) return true;
    return false;
}

std::vector<std::string> Lexer::process() {
    while (!this->isAtEOF()) {
        this->start = this->currentPos;
        char c = content[this->currentPos++];
        switch (c) {
            case ' ':
            case '\n':
            case '\r':
            case '\t':
                break;
            case '.':
            case '!':
                break;
            default:
                if (isNumber(c)) {
                    scanNumber();
                    break;
                }

                if (isAlphabet(c)) {
                    scanWord();
                    break;
                }
        }
    }

    return this->terms;
}
