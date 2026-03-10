#pragma once
#include <cassert>
#include <filesystem>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

using std::cout, std::endl;

enum TokenId {
    LETTER,
    DIGIT,
    OP,

    LPAREN,
    RPAREN,
    LCBRACKET,
    RCBRACKET,

    COMMA,
    COLON,
    SEMICOLON,

    PLUS,
    MINUS,
    STAR,
    SLASH,

    EQUAL,
    LESS,
    LESS_EQUAL,
    GREATER,
    GREATER_EQUAL,
    ASSIGN,
    IMPLY,

    // Literals
    INTEGER_LITERAL,
    FLOATING_POINT_LITERAL,

    IDENTIFIER,

    // Keywords
    VAL,
    VAR,
    IF,
    ELSE,
    DEF,
    TRUE,
    FALSE,
	FIRST,
	SECOND,
	THIRD,

    // Types
    LONG,
    INT,
    FLOAT,
    DOUBLE,
    BOOLEAN,
    UNIT,

    // Utils
    UNKNOWN,
    NL,
    END,
};

std::string tokenIdToString(TokenId);

using Predicate = std::function<bool(char)>;

struct Token {
    TokenId id;
    std::string attribute;
    size_t start, line, column;
    size_t end() const {
        return start + attribute.length();
    }
    operator std::string() {
        return "ID: " + tokenIdToString(id) + ", attribute: " + attribute;
    }
    Token(TokenId id, size_t begin, size_t line, size_t column,
          std::string attr = "")
        : id(id), attribute(attr), start(begin), line(line), column(column) {
    }
    Token() = default;
};

struct CharStream {
    std::string _source = "";
    size_t cursor{0};
    size_t line{1};
    size_t column{1};
    void newLine();
    size_t getCursor();
    bool end();
    char getchar();
    void getWhile(Predicate);
    void ungetchar();
    char peekchar();
    char lookahead(int);
    std::string slice(size_t);
    bool check(Predicate);
    bool check(char);
    CharStream(std::string);
    CharStream() = default;
};
bool opchar(char ch);
bool name(char ch);
bool whitespace(char ch);
class Scanner {
    std::string fileName;
    CharStream strm;

    Token scanOperator();
    Token scanIdentifier();
    Token scanIntegerLiteral();
    Token scanNumeralLiteral();
    Token scanFloatRest(size_t);
    void scanDecimalNumeral(size_t);

public:
    std::vector<Token> scan();
    Token createTok(const TokenId& id, size_t start);
    Scanner(const std::filesystem::path&);
};
