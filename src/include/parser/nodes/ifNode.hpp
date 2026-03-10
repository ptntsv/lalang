#pragma once

#include <memory>

#include "exprNode.hpp"

class IfExpr : public Expr, public std::enable_shared_from_this<IfExpr> {
public:
    std::shared_ptr<Expr> cond, then, otherwise;
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        auto cond_type = cond->visit(scope);
        if (std::dynamic_pointer_cast<BooleanType>(cond_type)) {
            if (!otherwise) {
                then->visit(scope);
                return std::make_shared<UnitType>();
            }
            auto then_type = then->visit(scope);
            auto otherwise_type = otherwise->visit(scope);
            if (then_type->IsAssignableFrom(otherwise_type)) return then_type;
            if (otherwise_type->IsAssignableFrom(then_type))
                return otherwise_type;
            throw AccurateException(
                scope->file_name,
                "type mismatch: expected assignable types, got " +
                    then_type->to_string() + ", " + otherwise_type->to_string(),
                0, 0);
        }
        throw AccurateException(
            scope->file_name,
            "type mismatch: expected boolean, got " + cond_type->to_string(), 0,
            0);
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateIfExpr(shared_from_this());
    }
    IfExpr(size_t start, std::shared_ptr<Expr> cond, std::shared_ptr<Expr> then,
           std::shared_ptr<Expr> otherwise)
        : Expr(start, -1, "if_else", {cond, then}),
          then(then),
          otherwise(otherwise),
          cond(cond) {
        if (otherwise) {
            subtrees.push_back(otherwise);
            end = otherwise->end;
        } else {
            end = then->end;
        }
    }
};
