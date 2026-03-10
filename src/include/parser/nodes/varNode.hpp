#pragma once
#include "valNode.hpp"

class Var : public ValLike, public std::enable_shared_from_this<Var> {
public:
    std::shared_ptr<Type> visit(::std::shared_ptr<Scope> scope) override {
        auto [_, inserted] = scope->populate(ident->tok, shared_from_this());
        if (!inserted) {
            throw AccurateException(scope->file_name,
                                   "redefinition: " + ident->tok.attribute,
                                   ident->tok.line, ident->tok.column);
        }
        auto etype = e->visit(scope);
        if (*type != etype) {
            throw AccurateException(scope->file_name,
                                   "type mismatch, expected " +
                                       type->to_string() + " got " +
                                       etype->to_string(),
                                   ident->tok.line, ident->tok.column);
        }
        return std::make_shared<UnitType>();
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateVar(shared_from_this());
    }
    Var(size_t start, std::shared_ptr<Identifier> ident,
        std::shared_ptr<Type> type, std::shared_ptr<Expr> e)
        : ValLike(start, ident, type, "var_def", e) {
    }
};
