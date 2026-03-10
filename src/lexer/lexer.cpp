#include "lexer/lexer.hpp"

#include <cctype>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <sstream>

#include "tools/exceptions.hpp"

std::string WHITESPACES = "\x20\x09\x0a\x0d";
std::unordered_map<std::string, TokenId> KEYWORDS = {
    {"val", VAL},   {"var", VAR},     {"if", IF},         {"else", ELSE},
    {"def", DEF},   {"true", TRUE},   {"false", FALSE},   {"Int", INT},
    {"Long", LONG}, {"Float", FLOAT}, {"Double", DOUBLE}, {"Boolean", BOOLEAN},
    {"Unit", UNIT}};

std::string tokenIdToString(TokenId token) {
    switch (token) {
        case TokenId::LETTER:
            return "LETTER";
        case TokenId::DIGIT:
            return "DIGIT";
        case TokenId::OP:
            return "OP";

        case TokenId::LPAREN:
            return "LPAREN";
        case TokenId::RPAREN:
            return "RPAREN";
        case TokenId::LCBRACKET:
            return "LCBRACKET";
        case TokenId::RCBRACKET:
            return "RCBRACKET";

        case TokenId::COMMA:
            return "COMMA";
        case TokenId::COLON:
            return "COLON";
        case TokenId::SEMICOLON:
            return "SEMICOLON";

        case TokenId::PLUS:
            return "PLUS";
        case TokenId::MINUS:
            return "MINUS";
        case TokenId::STAR:
            return "STAR";
        case TokenId::SLASH:
            return "SLASH";

        case TokenId::EQUAL:
            return "EQUAL";
        case TokenId::LESS:
            return "LESS";
        case TokenId::LESS_EQUAL:
            return "LESS_EQUAL";
        case TokenId::GREATER:
            return "GREATER";
        case TokenId::GREATER_EQUAL:
            return "GREATER_EQUAL";
        case TokenId::ASSIGN:
            return "ASSIGN";
        case TokenId::IMPLY:
            return "IMPLY";

        case TokenId::INTEGER_LITERAL:
            return "INTEGER_LITERAL";
        case TokenId::FLOATING_POINT_LITERAL:
            return "FLOATING_POINT_LITERAL";

        case TokenId::IDENTIFIER:
            return "IDENTIFIER";

        case TokenId::VAL:
            return "VAL";
        case TokenId::VAR:
            return "VAR";
        case TokenId::IF:
            return "IF";
        case TokenId::ELSE:
            return "ELSE";
        case TokenId::DEF:
            return "DEF";
        case TokenId::TRUE:
            return "TRUE";
        case TokenId::FALSE:
            return "FALSE";

        case TokenId::LONG:
            return "long";
        case TokenId::INT:
            return "int";
        case TokenId::FLOAT:
            return "float";
        case TokenId::DOUBLE:
            return "double";
        case TokenId::BOOLEAN:
            return "boolean";
        case TokenId::UNIT:
            return "unit";

        case TokenId::END:
            return "END";

        case TokenId::FIRST:
            return "first";
        case TokenId::SECOND:
            return "second";
        case TokenId::THIRD:
            return "third";

        default:
            return "UNKNOWN_TOKEN";
    }
}

void CharStream::newLine() {
    line++;
    column = 1;
}
size_t CharStream::getCursor() {
    return cursor;
}
bool CharStream::end() {
    return cursor >= _source.length();
}
char CharStream::getchar() {
    column++;
    if (end()) {
        cursor++;
        return '\0';
    }
    return _source[cursor++];
}

void CharStream::getWhile(Predicate pred) {
    while (pred(peekchar())) getchar();
}
void CharStream::ungetchar() {
    if (cursor > 0) {
        cursor--;
        column--;
    }
}
char CharStream::peekchar() {
    char ch = getchar();
    ungetchar();
    return ch;
}
char CharStream::lookahead(int k) {
    if (cursor + k >= _source.length()) return 0;
    return _source[cursor + k];
}
bool CharStream::check(Predicate pred) {
    if (pred(getchar())) return true;
    ungetchar();
    return false;
}
bool CharStream::check(char ch) {
    if (ch == getchar()) return true;
    ungetchar();
    return false;
}
std::string CharStream::slice(size_t begin) {
    return _source.substr(begin, cursor - begin);
}
CharStream::CharStream(std::string source) : _source(source) {
}
Scanner::Scanner(const std::filesystem::path& srcPath)
    : fileName(srcPath.filename()) {
    std::ifstream input{srcPath};
    std::stringstream buf;
    buf << input.rdbuf();
    strm = CharStream{buf.str()};
}
bool name(char ch) {
    return std::isalpha(ch) || ch == '_' || std::isdigit(ch);
}
bool whitespace(char ch) {
    return WHITESPACES.find(ch) != std::string::npos;
}
bool isbdigit(char ch) {
    return '0' <= ch && ch <= '1';
}
bool floatType(char ch) {
    return ch == 'f' || ch == 'F' || ch == 'd' || ch == 'D';
}
Token Scanner::scanIdentifier() {
    size_t begin = strm.getCursor();
    strm.getWhile(name);
    auto attr = strm.slice(begin);
    if (KEYWORDS.count(attr) > 0) {
        return createTok(KEYWORDS.at(attr), begin);
    }
    return createTok(IDENTIFIER, begin);
}
void Scanner::scanDecimalNumeral(size_t begin) {
    if (strm.check('0')) { return; }
    while (strm.check(isdigit) || strm.check('_'));
    strm.ungetchar();
    if (std::isxdigit(strm.getchar())) return;
    std::string actual = strm.end() ? "EOF" : std::string{strm.peekchar()};
    throw AccurateException(fileName, "Expect digit, got " + actual, strm.line,
                            strm.column);
}
Token Scanner::scanFloatRest(size_t begin) {
    strm.check('0');
    scanDecimalNumeral(begin);
    strm.check(floatType);
    return Token(FLOATING_POINT_LITERAL, begin, strm.line, strm.column,
                 strm.slice(begin));
}
Token Scanner::scanNumeralLiteral() {
    auto begin = strm.getCursor();
    scanDecimalNumeral(begin);
    if (strm.check('l') || strm.check('L')) {
        return createTok(INTEGER_LITERAL, begin);
    }
    if (strm.check('f') || strm.check('F') || strm.check('d') ||
        strm.check('D')) {
        return createTok(FLOATING_POINT_LITERAL, begin);
    }
    if (strm.check('.')) { return scanFloatRest(begin); }
    return createTok(INTEGER_LITERAL, begin);
}
Token Scanner::createTok(const TokenId& id, size_t start) {
    auto att = strm._source.substr(start, strm.cursor - start);
    return Token(id, start, strm.line, strm.column - att.length(), att);
}
std::vector<Token> Scanner::scan() {
    std::vector<Token> tokens;
    char ch;
    size_t begin;
    // TODO: rewrite this sh*t without check function
    // coz it adds a lot implicit behavior
    while ((ch = strm.peekchar())) {
        begin = strm.getCursor();
        if (strm.check('\n')) {
            strm.newLine();
            continue;
        }
        if (strm.check(whitespace)) { continue; }
        try {
            if (std::isalpha(ch) || ch == '_') {
                tokens.push_back(scanIdentifier());
            } else if (std::isdigit(ch)) {
                tokens.push_back(scanNumeralLiteral());
            } else if (ch == '.') {
                strm.check('.');
                tokens.push_back(scanFloatRest(strm.getCursor() - 1));
            } else if (strm.check('(')) {
                tokens.push_back(createTok(LPAREN, begin));
            } else if (strm.check(')')) {
                tokens.push_back(createTok(RPAREN, begin));
            } else if (strm.check('{')) {
                tokens.push_back(createTok(LCBRACKET, begin));
            } else if (strm.check('}')) {
                tokens.push_back(createTok(RCBRACKET, begin));
            } else if (strm.check(',')) {
                tokens.push_back(
                    Token(COMMA, begin, strm.line, strm.column, ","));
            } else if (strm.check(':')) {
                tokens.push_back(createTok(COLON, begin));
            } else if (strm.check(';')) {
                tokens.push_back(createTok(SEMICOLON, begin));
            } else if (strm.check('=')) {
                if (strm.check('=')) {
                    tokens.push_back(createTok(EQUAL, begin));
                } else if (strm.check('>')) {
                    tokens.push_back(createTok(IMPLY, begin));
                } else {
                    tokens.push_back(createTok(ASSIGN, begin));
                }
            } else if (strm.check('<')) {
                if (strm.check('=')) {
                    tokens.push_back(createTok(LESS_EQUAL, begin));
                } else {
                    tokens.push_back(createTok(LESS, begin));
                }
            } else if (strm.check('>')) {
                if (strm.check('=')) {
                    tokens.push_back(createTok(GREATER_EQUAL, begin));
                } else {
                    tokens.push_back(createTok(GREATER, begin));
                }
            } else if (strm.check('+')) {
                tokens.push_back(createTok(PLUS, begin));
            } else if (strm.check('-')) {
                tokens.push_back(createTok(MINUS, begin));
            } else if (strm.check('*')) {
                tokens.push_back(createTok(STAR, begin));
            } else if (strm.check('/')) {
                tokens.push_back(createTok(SLASH, begin));
            } else {
                throw AccurateException(
                    fileName, std::string("Unknown symbol: ") + strm.peekchar(),
                    strm.line, strm.column);
            }
        } catch (AccurateException& ex) { throw AccurateException(ex); }
    }
    tokens.push_back(
        Token(END, strm.getCursor(), strm.line, strm.column, "EOF"));
    return tokens;
}
