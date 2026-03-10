#pragma once

#include "exprNode.hpp"
#include "lexer/lexer.hpp"
#include "typeNode.hpp"

class Number : public Expr {
    // TODO:
    double value;
};
class IntLiteral : public Expr,
                   public std::enable_shared_from_this<IntLiteral> {
public:
    int value;
    Token tok;
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        return std::make_shared<IntType>(tok);
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateIntLiteral(shared_from_this());
    }
    IntLiteral(const Token& tok)
        : Expr(tok.start, tok.end(), "simple_expr.int", {}),
          value(std::stoi(tok.attribute)),
          tok(tok) {
    }
};

class LongLiteral : public Expr,
                    public std::enable_shared_from_this<LongLiteral> {
public:
    long value;
    const Token tok;
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        return std::make_shared<LongType>(tok);
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateLongLiteral(shared_from_this());
    }
    LongLiteral(const Token& tok)
        : Expr(tok.start, tok.end(), "simple_expr.long", {}),
          value(std::stol(tok.attribute)),
          tok(tok) {
    }
};

class FloatLiteral : public Expr,
                     public std::enable_shared_from_this<FloatLiteral> {
public:
    float value;
    Token tok;
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        return std::make_shared<FloatType>(tok);
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateFloatLiteral(shared_from_this());
    }
    FloatLiteral(const Token& tok)
        : Expr(tok.start, tok.end(), "simple_expr.float", {}),
          value(std::stof(tok.attribute)),
          tok(tok) {
    }
};

class DoubleLiteral : public Expr,
                      public std::enable_shared_from_this<DoubleLiteral> {
public:
    double value;
    Token tok;
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        return std::make_shared<DoubleType>(tok);
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateDoubleLiteral(shared_from_this());
    }
    DoubleLiteral(const Token& tok)
        : Expr(tok.start, tok.end(), "simple_expr.double", {}),
          value(std::stod(tok.attribute)),
          tok(tok) {
    }
};

class BooleanLiteral : public Expr,
                       public std::enable_shared_from_this<BooleanLiteral> {
public:
    bool value;
    Token tok;
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        return std::make_shared<BooleanType>(tok);
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateBooleanLiteral(shared_from_this());
    }
    BooleanLiteral(const Token& tok)
        : Expr(tok.start, tok.end(), "simple_expr." + tok.attribute, {}),
          tok(tok) {
        value = tok.id == TRUE;
    }
};
class UnitLiteral : public Expr,
                    public std::enable_shared_from_this<UnitLiteral> {
public:
    Token tok;
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        return std::make_shared<UnitType>(tok);
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateUnitLiteral(shared_from_this());
    }
    UnitLiteral(const Token& tok)
        : Expr(tok.start, tok.end(), "simple_expr." + tok.attribute, {}),
          tok(tok) {
    }
};
class Tuple2Literal : public Expr,
                      public std::enable_shared_from_this<Tuple2Literal> {
public:
    std::shared_ptr<Expr> first, second;
    std::shared_ptr<Type> tupleType{};
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        tupleType = std::make_shared<Tuple2Type>(first->visit(scope),
                                                 second->visit(scope));
        return tupleType;
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateTuple2Literal(shared_from_this());
    }
    Tuple2Literal(size_t start, size_t end, std::shared_ptr<Expr> first,
                  std::shared_ptr<Expr> second)
        : Expr(start, end, "tuple2", {first, second}),
          first(first),
          second(second) {
    }
};

class Tuple3Literal : public Expr,
                      public std::enable_shared_from_this<Tuple3Literal> {
public:
    std::shared_ptr<Expr> first, second, third;
    std::shared_ptr<Type> tupleType{};
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        tupleType = std::make_shared<Tuple3Type>(
            first->visit(scope), second->visit(scope), third->visit(scope));
        return tupleType;
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateTuple3Literal(shared_from_this());
    }
    Tuple3Literal(size_t start, size_t end, std::shared_ptr<Expr> first,
                  std::shared_ptr<Expr> second, std::shared_ptr<Expr> third)
        : Expr(start, end, "tuple3", {first, second, third}),
          first(first),
          second(second),
          third(third) {
    }
};
