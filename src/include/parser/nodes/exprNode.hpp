#pragma once
#include <memory>
#include <string>

#include "astNode.hpp"
#include "blockStmt.hpp"
#include "lexer/lexer.hpp"
#include "paramNode.hpp"

class Expr : public BlockStmt {
public:
    Expr(size_t start, size_t end, const std::string& attribute,
         subtrees_t subtrees = {})
        : BlockStmt(start, end, attribute, subtrees) {
    }
};

class Operator : public AstNode, public std::enable_shared_from_this<Operator> {
public:
    Token tok;
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        return nullptr;
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateOperator(shared_from_this());
    }
    Operator(const Token& tok)
        : AstNode(tok.start, tok.end(), "op", {}), tok(tok) {
    }
};

class BinaryExpr : public Expr,
                   public std::enable_shared_from_this<BinaryExpr> {
public:
    std::shared_ptr<Operator> op;
    std::shared_ptr<Expr> left;
    std::shared_ptr<Expr> right;
    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        auto tleft = left->visit(scope);
        auto tright = right->visit(scope);
        auto isLeftNumber =
            static_cast<bool>(std::dynamic_pointer_cast<NumberType>(tleft));
        auto isRightNumber =
            static_cast<bool>(std::dynamic_pointer_cast<NumberType>(tright));

        switch (op->tok.id) {
            case SLASH:
            case STAR:
            case MINUS:
            case PLUS: {
                if (!tleft->IsAssignableFrom(tright) &&
                        !tright->IsAssignableFrom(tleft) ||
                    !isRightNumber || !isLeftNumber) {
                    throw AccurateException(
                        scope->file_name,
                        "type mismatch: " + op->tok.attribute +
                            " expects assignable numbers, got " +
                            tleft->to_string() + " and " + tright->to_string(),
                        op->tok.line, op->tok.column);
                }

                if (tleft->to_string() == "long" &&
                        tright->to_string() == "int" ||
                    tleft->to_string() == "int" &&
                        tright->to_string() == "long" ||
                    tleft->to_string() == "long" &&
                        tright->to_string() == "long")
                    return std::make_shared<LongType>();
                if (tleft->to_string() == "double" &&
                        tright->to_string() == "float" ||
                    tleft->to_string() == "float" &&
                        tright->to_string() == "double" ||
                    tleft->to_string() == "double" &&
                        tright->to_string() == "int" ||
                    tleft->to_string() == "int" &&
                        tright->to_string() == "double" ||
                    tleft->to_string() == "double" &&
                        tright->to_string() == "double")
                    return std::make_shared<DoubleType>();
                if (tleft->to_string() == "int" && tright->to_string() == "int")
                    return std::make_shared<IntType>();
                if (tleft->to_string() == "float" &&
                    tright->to_string() == "float")
                    return std::make_shared<FloatType>();
            }
            case EQUAL:
            case GREATER:
            case GREATER_EQUAL:
            case LESS:
            case LESS_EQUAL: {
                if (isLeftNumber && isRightNumber ||
                    static_cast<bool>(
                        std::dynamic_pointer_cast<BooleanType>(tleft)) &&
                        static_cast<bool>(
                            std::dynamic_pointer_cast<BooleanType>(tright))) {
                    return std::make_shared<BooleanType>();
                }
                throw AccurateException(
                    scope->file_name,
                    "type mismatch: " + op->tok.attribute +
                        " expects numbers or boolean, got " +
                        tleft->to_string() + " and " + tright->to_string(),
                    op->tok.line, op->tok.column);
            }
            default:
                throw AccurateException(scope->file_name, "Unimplemented",
                                        op->tok.line, op->tok.column);
        }
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateBinaryExpr(shared_from_this());
    }
    BinaryExpr(std::shared_ptr<Expr> left, const Token& op_tok,
               std::shared_ptr<Expr> right)
        : Expr(left->start, right->end, "binary_op", {}),
          op(std::make_shared<Operator>(op_tok)),
          left(left),
          right(right) {
        subtrees = {op, left, right};
    }
};

class Lambda : public Expr, public std::enable_shared_from_this<Lambda> {
public:
    std::vector<std::shared_ptr<Param>> params;
    std::shared_ptr<Expr> e;
    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        scope->createScope();
        for (auto& p : params) { scope->populate(p->ident->tok, p); }
        std::shared_ptr<Type> domain_type = std::make_shared<NothingType>();
        if (params.size() == 1) {
            domain_type = params[0]->visit(scope);
        } else if (params.size() > 1) {
            domain_type = params[params.size() - 1]->visit(scope);
            for (int i = params.size() - 2; i >= 0; i--) {
                domain_type = std::make_shared<Tuple2Type>(
                    params[i]->visit(scope), domain_type);
            }
        }
        auto ret_type =
            std::make_shared<FuncType>(0, 0, domain_type, e->visit(scope));
        scope->removeScope();
        return ret_type;
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateLambda(shared_from_this());
    }
    Lambda(size_t start, size_t end,
           std::vector<std::shared_ptr<Param>>& params, std::shared_ptr<Expr> e)
        : Expr(start, end, "fun", {}), params(params), e(e) {
        for (auto& p : params) { subtrees.push_back(p); }
        subtrees.push_back(e);
    }
};

class Block : public Expr, public std::enable_shared_from_this<Block> {
public:
    std::vector<std::shared_ptr<BlockStmt>> stmts;
    std::shared_ptr<Type> blockType;

    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        scope->createScope();
        std::shared_ptr<Type> btype = std::make_shared<UnitType>();
        for (auto& s : stmts) { btype = s->visit(scope); }
        scope->removeScope();
        blockType = btype;
        return btype;
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateBlock(shared_from_this());
    }
    Block(size_t start, size_t end,
          const std::vector<std::shared_ptr<BlockStmt>>& stmts,
          std::shared_ptr<Type> type = std::make_shared<NothingType>())
        : Expr(start, end, "block"), stmts(stmts), blockType(type) {
        for (const auto& e : stmts) { subtrees.push_back(e); }
    }
};

class Nothing : public Expr, public std::enable_shared_from_this<Nothing> {
public:
    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        return std::make_shared<NothingType>();
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateNothing(shared_from_this());
    }
    Nothing() : Expr(0, 0, "nothing") {
    }
};
