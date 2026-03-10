#include "lexer/lexer.hpp"

#include "gtest/gtest.h"

TEST(LexerTest, Keywords) {
    auto str = "ifelse if else den def";
    Scanner tknzr(str);
    auto tkns = tknzr.scan();

    ASSERT_EQ(tkns.at(0).id, IDENTIFIER);
    ASSERT_EQ(tkns.at(0).attribute, "ifelse");

    ASSERT_EQ(tkns.at(1).id, IF);
    ASSERT_EQ(tkns.at(1).attribute, "if");

    ASSERT_EQ(tkns.at(2).id, ELSE);
    ASSERT_EQ(tkns.at(2).attribute, "else");

    ASSERT_EQ(tkns.at(4).id, DEF);
    ASSERT_EQ(tkns.at(4).attribute, "def");

    str = "def";
    tknzr = Scanner(str);
    tkns = tknzr.scan();
    ASSERT_EQ(tkns.at(0).attribute, "def");
}

TEST(LexerTest, EndOfStringKeyword) {
    auto str = "abc bca * def";
    Scanner tknzr(str);
    auto tkns = tknzr.scan();
    ASSERT_EQ(tkns.at(3).id, DEF);
    ASSERT_EQ(tkns.at(3).attribute, "def");
}

TEST(LexerTest, EndOfStringIdentifier) {
    auto str = "abc bca * deff";
    Scanner tknzr(str);
    auto tkns = tknzr.scan();
    ASSERT_EQ(tkns.at(3).id, IDENTIFIER);
    ASSERT_EQ(tkns.at(3).attribute, "deff");
}

TEST(LexerTest, Zero) {
    auto h = "0";
    Scanner tknzr(h);
    auto tkns = tknzr.scan();
    ASSERT_EQ(INTEGER_LITERAL, tkns.at(0).id);
    ASSERT_EQ("0", tkns.at(0).attribute);
}

TEST(LexerTest, ZeroLong) {
    auto h = "0L";
    Scanner tknzr(h);
    auto tkns = tknzr.scan();
    ASSERT_EQ(INTEGER_LITERAL, tkns.at(0).id);
    ASSERT_EQ(h, tkns.at(0).attribute);

    h = "0l";
    tknzr = Scanner(h);
    tkns = tknzr.scan();
    ASSERT_EQ(INTEGER_LITERAL, tkns.at(0).id);
    ASSERT_EQ(h, tkns.at(0).attribute);
}

TEST(LexerTest, DecimalDigit) {
    auto h = "6";
    Scanner tknzr(h);
    auto tkns = tknzr.scan();
    ASSERT_EQ(INTEGER_LITERAL, tkns.at(0).id);
    ASSERT_EQ("6", tkns.at(0).attribute);
}

TEST(LexerTest, DecimalNumeral) {
    auto h = "123456";
    Scanner tknzr(h);
    auto tkns = tknzr.scan();
    ASSERT_EQ(INTEGER_LITERAL, tkns.at(0).id);
    ASSERT_EQ(h, tkns.at(0).attribute);
}

TEST(LexerTest, IntegerUnderscores) {
    auto h = "1_2_3_456____4";
    Scanner tknzr(h);
    auto tkns = tknzr.scan();
    ASSERT_EQ(INTEGER_LITERAL, tkns.at(0).id);
    ASSERT_EQ(h, tkns.at(0).attribute);
}

TEST(LexerTest, InvalidIntegerUnderscore) {
    auto h = "134_";
    Scanner tknzr(h);
    auto tkns = tknzr.scan();
}

TEST(LexerTest, ValidIntegerLiteral) {
    auto low = "1234l";
    auto cap = "1234L";
    Scanner tknzr(low);
    auto tkns = tknzr.scan();
    ASSERT_EQ(INTEGER_LITERAL, tkns.at(0).id);
    ASSERT_EQ(low, tkns.at(0).attribute);

    tknzr = Scanner(cap);
    tkns = tknzr.scan();
    ASSERT_EQ(INTEGER_LITERAL, tkns.at(0).id);
    ASSERT_EQ(cap, tkns.at(0).attribute);
}
TEST(LexerTest, FloatSimple) {
    auto f = "1.0";
    Scanner tknzr(f);
    auto tkns = tknzr.scan();
    ASSERT_EQ(FLOATING_POINT_LITERAL, tkns.at(0).id);
    ASSERT_EQ(f, tkns.at(0).attribute);
}
TEST(LexerTest, FloatOnlyFraction) {
    auto f = ".1234";
    Scanner tknzr(f);
    auto tkns = tknzr.scan();
    ASSERT_EQ(FLOATING_POINT_LITERAL, tkns.at(0).id);
    ASSERT_EQ(f, tkns.at(0).attribute);
}

TEST(LexerTest, FloatWithFraction) {
    auto f = "1234.1234";
    Scanner tknzr(f);
    auto tkns = tknzr.scan();
    ASSERT_EQ(FLOATING_POINT_LITERAL, tkns.at(0).id);
    ASSERT_EQ(f, tkns.at(0).attribute);
}

TEST(LexerTest, FloatWithTypeAndFraction) {
    auto f = "1234.123f";
    Scanner tknzr(f);
    auto tkns = tknzr.scan();
    ASSERT_EQ(FLOATING_POINT_LITERAL, tkns.at(0).id);

    f = "1234.123F";
    tknzr = Scanner(f);
    tkns = tknzr.scan();
    ASSERT_EQ(FLOATING_POINT_LITERAL, tkns.at(0).id);
    ASSERT_EQ(f, tkns.at(0).attribute);
    ASSERT_EQ(f, tkns.at(0).attribute);
}

TEST(LexerTest, FloatWithType) {
    auto f = "1234F";
    Scanner tknzr(f);
    auto tkns = tknzr.scan();
    ASSERT_EQ(FLOATING_POINT_LITERAL, tkns.at(0).id);
    ASSERT_EQ(f, tkns.at(0).attribute);
}

TEST(LexerTest, Kek) {
    auto f = "123.0f";
    Scanner tknzr(f);
    auto tkns = tknzr.scan();
	cout << tkns.at(0).attribute << endl;
    ASSERT_EQ(FLOATING_POINT_LITERAL, tkns.at(0).id);
    ASSERT_EQ(f, tkns.at(0).attribute);
}
