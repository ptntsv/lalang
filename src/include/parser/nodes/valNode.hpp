#pragma once
#include "astNode.hpp"
#include "defNode.hpp"
#include "exprNode.hpp"
#include "identNode.hpp"
#include "tools/exceptions.hpp"
#include "typeNode.hpp"
#include "valLike.hpp"

class Val : public ValLike, public std::enable_shared_from_this<Val> {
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
        return visitor->translateVal(shared_from_this());
    }

    Val(size_t start, std::shared_ptr<Identifier> ident,
        std::shared_ptr<Type> type, std::shared_ptr<Expr> e)
        : ValLike(start, ident, type, "val_def", e) {
    }
};
