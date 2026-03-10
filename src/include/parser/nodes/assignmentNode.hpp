#pragma once
#include <memory>

#include "exprNode.hpp"
#include "tools/exceptions.hpp"
#include "varNode.hpp"

class Assignment : public Expr, public std::enable_shared_from_this<Assignment> {
    std::shared_ptr<Identifier> lhs_;
    std::shared_ptr<Expr> rhs_;

public:
    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        auto needle = scope->find(lhs_->tok.attribute);
        if (!needle)
            throw AccurateException(scope->file_name,
                                   "not found: " + lhs_->tok.attribute,
                                   lhs_->tok.line, lhs_->tok.column);

        if (auto val = std::dynamic_pointer_cast<Val>(needle)) {
            throw AccurateException(scope->file_name,
                                   "assignment to val " + lhs_->tok.attribute,
                                   lhs_->tok.line, lhs_->tok.column);
        } else if (auto var = std::dynamic_pointer_cast<Var>(needle)) {
            auto expected = var->type;
            auto got = rhs_->visit(scope);
            if (*expected != got) {
                throw AccurateException(scope->file_name,
                                       "type mismatch, expected " +
                                           expected->to_string() + " got " +
                                           got->to_string(),
                                       0, 0);
            }
        }
        return std::make_shared<UnitType>();
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateAssignment(shared_from_this());
    }
    Assignment(size_t start, size_t end, std::shared_ptr<Identifier> lhs,
               std::shared_ptr<Expr> rhs)
        : Expr(start, end, "assignment", {lhs, rhs}), lhs_(lhs), rhs_(rhs) {
    }
};
