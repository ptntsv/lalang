#pragma once
#include <memory>
#include <numeric>

#include "astNode.hpp"
#include "exprNode.hpp"
#include "identNode.hpp"
#include "paramNode.hpp"
#include "tools/exceptions.hpp"

class Def : public AstNode, public std::enable_shared_from_this<Def> {
public:
    std::shared_ptr<Identifier> ident;
    std::vector<std::shared_ptr<Param>> params;
    std::shared_ptr<Type> retType;
    std::shared_ptr<Expr> body;

    std::shared_ptr<Type> visit(std::shared_ptr<Scope> scope) override {
        auto [node, inserted] = scope->populate(ident->tok, shared_from_this());
        if (!inserted) {
            throw AccurateException(scope->file_name,
                                    "redefinition: " + ident->tok.attribute,
                                    ident->tok.line, ident->tok.column);
        }
        scope->createScope();
        for (auto& p : params) { scope->populate(p->ident->tok, p); }
        auto etype = body->visit(scope);
        if (*etype != retType) {
            throw AccurateException(scope->file_name,
                                    "type mismatch, expected " +
                                        retType->to_string() + " got " +
                                        etype->to_string(),
                                    ident->tok.line, ident->tok.column);
        }
        scope->removeScope();
        return std::make_shared<UnitType>();
    }
    std::string accept(TranslationVisitor* visitor) override {
        return visitor->translateDef(shared_from_this());
    }
    bool operator==(const Def& that) {
        if (that.params.size() != params.size()) return false;
        return std::transform_reduce(
            that.params.begin(), that.params.end(), params.begin(), true,
            std::logical_and{},
            [](std::shared_ptr<Param> p1, std::shared_ptr<Param> p2) {
                return *p1->type == p2->type;
            });
    }

    Def(size_t start, size_t end, std::shared_ptr<Identifier> ident,
        std::vector<std::shared_ptr<Param>> params, std::shared_ptr<Type> type,
        std::shared_ptr<Expr> e)
        : AstNode(start, end, "def_def", {ident, type}),
          ident(ident),
          params(params),
          retType(type),
          body(e) {
        subtrees.insert(subtrees.end(), params.begin(), params.end());
        subtrees.push_back(e);
    }
};
